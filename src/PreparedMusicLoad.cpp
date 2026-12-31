#include "SoundQueue.hpp"
#include "MainRuntime.hpp"
#include "RuntimeCritical.hpp"
#include <stdlib.h>
#include <string.h>

// These format strings have independently observed .rdata references at
// 0x497140 and 0x49715C; keep their data ownership external.
extern const char g_PreparedMusicPreloadTrace[];
extern const char g_PreparedMusicMissingFileTrace[];
void __cdecl TraceSoundQueue(const char *format, ...);
int __stdcall FindSoundTrack(const char *name, SoundManagerQueueView *self);

namespace
{
struct PreparedSampleCacheView
{
    unsigned char unknown000[0x1e80];
    SoundTrackRecord *tracks[16];
    unsigned char *loaded[16];
    unsigned char *playback[16];
    DWORD size[16];
};

__forceinline const char *WaveArchivePath(SoundManagerQueueView *self)
{
    // The original opens the distinct +0x5108 archive pathname, rather
    // than the slot's source file name at +0x4108+index*0x100.
    return reinterpret_cast<const char *>(self) + 0x5108;
}
__forceinline void EnterPreparedMusicSection()
{
    if (g_MainRuntime.flags & 0x8000)
    {
        EnterCriticalSection(&g_MainRuntime.criticalSections[2]);
        ++g_MainRuntime.criticalDepth[2];
    }
}
__forceinline void LeavePreparedMusicSection()
{
    if (g_MainRuntime.flags & 0x8000)
    {
        LeaveCriticalSection(&g_MainRuntime.criticalSections[2]);
        --g_MainRuntime.criticalDepth[2];
    }
}
}

// Native TH11 00449C70..00449E72: 515-byte complete prepared BGM loader.
// The source preserves the originally unchecked index, pathname and byte
// allocation, plus the separately observed two unlock/error exit paths.
int __stdcall LoadPreparedMusic(SoundManagerQueueView *self, int index, const char *name)
{
    PreparedSampleCacheView &cache = *reinterpret_cast<PreparedSampleCacheView *>(self);
    if (cache.loaded[index] &&
        strcmp(name, self->filenames[index]) == 0)
        return 0;

    // The comparison uses the caller's cache; publication targets the global cache.
    strcpy(g_SoundManagerQueue.filenames[index], name);
    if (!(reinterpret_cast<const unsigned char *>(&g_MainRuntime)[0x200] & 0x10) ||
        !self->enabled)
        return 0;

    if (cache.loaded[index])
    {
        free(cache.loaded[index]);
        cache.loaded[index] = 0;
    }
    TraceSoundQueue(g_PreparedMusicPreloadTrace, index);
    EnterPreparedMusicSection();

    HANDLE file = CreateFileA(WaveArchivePath(self), GENERIC_READ,
        FILE_SHARE_READ, 0, OPEN_EXISTING,
        FILE_ATTRIBUTE_NORMAL | FILE_FLAG_SEQUENTIAL_SCAN, 0);
    if (file == INVALID_HANDLE_VALUE)
    {
        TraceSoundQueue(g_PreparedMusicMissingFileTrace, WaveArchivePath(self));
        LeavePreparedMusicSection();
        return -1;
    }

    int track = FindSoundTrack(name, self);
    SetFilePointer(file, self->records[track].dataOffset, 0, FILE_BEGIN);
    const DWORD storedBytes = self->records[track].storedBytes;
    unsigned char *data = static_cast<unsigned char *>(malloc(storedBytes));
    if (!data)
    {
        CloseHandle(file);
        TraceSoundQueue(g_PreparedMusicMissingFileTrace, WaveArchivePath(self));
        LeaveRuntimeCriticalSection(&g_MainRuntime, 2);
        return -1;
    }
    DWORD read;
    ReadFile(file, data, self->records[track].storedBytes, &read, 0);
    CloseHandle(file);
    LeaveRuntimeCriticalSection(&g_MainRuntime, 2);
    cache.tracks[index] = &self->records[track];
    unsigned char *const sample = data;
    cache.loaded[index] = sample;
    cache.playback[index] = sample;
    cache.size[index] = cache.tracks[index]->storedBytes;
    return 0;
}
