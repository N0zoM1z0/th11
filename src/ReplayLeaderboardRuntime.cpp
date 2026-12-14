#include "ReplayLeaderboardRuntime.hpp"
#include "ResourceFile.hpp"
#include "Archive.hpp"
#include "ByteCipher.hpp"
#include "ReplayPayloadChecksum.hpp"
#include <new>
#include <stdlib.h>
#include <string.h>

namespace
{
struct ReplayLeaderboardFileHeader
{
    unsigned int signature;
    unsigned int unknown004;
    unsigned short version;
    unsigned short unknown00a;
    unsigned int checksum;
    unsigned int packedSize, decodedSize;
};
typedef char ReplayLeaderboardFileHeaderSize[
    (sizeof(ReplayLeaderboardFileHeader) == 0x18) ? 1 : -1];

// Both decoded record families share the same 12-byte on-disk header.
// Only the score record has a table index immediately after that header.
struct ReplayLeaderboardRecordHeader
{
    unsigned short signature, version;
    unsigned int checksum, length;
};
struct ReplayLeaderboardScoreHeader
{
    ReplayLeaderboardRecordHeader record;
    unsigned int index;
};
typedef char ReplayLeaderboardRecordHeaderSize[
    (sizeof(ReplayLeaderboardRecordHeader) == 0x0c) ? 1 : -1];
typedef char ReplayLeaderboardScoreIndexOffset[
    (offsetof(ReplayLeaderboardScoreHeader, index) == 0x0c) ? 1 : -1];

__forceinline void ResetReplayLeaderboardFileHeader(ReplayLeaderboardRuntimeView *state)
{
    state->sourceFile = static_cast<unsigned char *>(malloc(sizeof(ReplayLeaderboardFileHeader)));
    memset(state->sourceFile, 0, sizeof(ReplayLeaderboardFileHeader));
    reinterpret_cast<ReplayLeaderboardFileHeader *>(state->sourceFile)->signature = 0x31314854;
    reinterpret_cast<ReplayLeaderboardFileHeader *>(state->sourceFile)->version = 4;
    reinterpret_cast<ReplayLeaderboardFileHeader *>(state->sourceFile)->checksum = 0x100;
}
}

// Native 0x437740..0x4377C9. The native implementation uses the quotient of
// offset/0x68D4 to select each of seven score tables, not a copied table.
ReplayLeaderboardRuntimeView::ReplayLeaderboardRuntimeView()
{
    memset(this, 0, sizeof(*this));
    unsigned int bytesRead = 0;
    sourceFile = LoadResourceFile(g_ReplayLeaderboardArchiveName, &bytesRead, 1);
    InitializeReplaySeedArchive(&seed);
    unsigned char *cursor = reinterpret_cast<unsigned char *>(scores);
    int byteOffset = static_cast<int>(cursor - reinterpret_cast<unsigned char *>(this)) - 8;
    while (byteOffset / 0x68d4 < 7)
    {
        InitializeReplayScoreArchive(reinterpret_cast<ReplayScoreArchiveView *>(cursor));
        byteOffset += 0x68d4;
        cursor += 0x68d4;
    }
    LoadReplayLeaderboardRecords(this);
}

// Native 0x437800..0x43785F: allocate the whole owner, construct from its
// physical header/tables, and publish the singleton when allocation succeeds.
void __cdecl CreateReplayLeaderboardRuntime()
{
    g_ReplayLeaderboardRuntime = new ReplayLeaderboardRuntimeView;
}

// Native 0x4378F0..0x437A6C. The original tries to validate and read the
// resource archive first; failed/absent archive data is replaced by a fresh
// minimal 0x18-byte TH11 file header, without aborting initialization.
int __stdcall LoadReplayLeaderboardRecords(ReplayLeaderboardRuntimeView *self)
{
    ReplayLeaderboardFileHeader *header =
        reinterpret_cast<ReplayLeaderboardFileHeader *>(self->sourceFile);
    if (header)
    {
        if (header->signature == 0x31314854 && header->version == 4)
        {
            ScatterXorBlocks(self->sourceFile + sizeof(ReplayLeaderboardFileHeader), header->packedSize, 0xAC, 0x35,
                0x10, header->packedSize);
            header = reinterpret_cast<ReplayLeaderboardFileHeader *>(self->sourceFile);
            unsigned char *payload = self->sourceFile + sizeof(ReplayLeaderboardFileHeader);
            self->decodedFile = static_cast<unsigned char *>(malloc(header->decodedSize * 4));
            header = reinterpret_cast<ReplayLeaderboardFileHeader *>(self->sourceFile);
            DecompressArchiveData(header->decodedSize, payload, header->packedSize, self->decodedFile);

            int remaining = reinterpret_cast<ReplayLeaderboardFileHeader *>(self->sourceFile)->decodedSize;
            unsigned char *record = self->decodedFile;
            while (remaining > 0)
            {
                const ReplayLeaderboardRecordHeader &fields =
                    *reinterpret_cast<const ReplayLeaderboardRecordHeader *>(record);
                unsigned short signature = fields.signature;
                if (signature == 0x5243)
                {
                    if (!fields.version &&
                        reinterpret_cast<ReplayPayloadChecksumView *>(record)->SumPayloadBytes(sizeof(ReplayScoreArchiveView)) ==
                            fields.checksum &&
                        fields.length == sizeof(ReplayScoreArchiveView))
                    {
                        unsigned int index = reinterpret_cast<const ReplayLeaderboardScoreHeader *>(record)->index;
                        memcpy(&self->scores[index], record, sizeof(ReplayScoreArchiveView));
                    }
                }
                else if (signature == 0x5453)
                {
                    if (!fields.version &&
                        reinterpret_cast<ReplayPayloadChecksumView *>(record)->SumPayloadBytes(sizeof(ReplaySeedArchiveView)) ==
                            fields.checksum &&
                        fields.length == sizeof(ReplaySeedArchiveView))
                        memcpy(&self->seed, record, sizeof(ReplaySeedArchiveView));
                }
                else break;
                unsigned int length = fields.length;
                remaining = static_cast<int>(static_cast<unsigned int>(remaining) - length);
                if (remaining < 0) break;
                record += length;
            }
            return 0;
        }
        free(header);
        self->sourceFile = 0;
    }

    ResetReplayLeaderboardFileHeader(self);
    return 0;
}
