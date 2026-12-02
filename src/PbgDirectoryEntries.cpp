#include "PbgDirectoryEntries.hpp"
#include <new>
#include <stdlib.h>
#include <string.h>

// Full native 0x441A60..0x441BCA, 363 bytes. Natural new[] must construct
// count+1 physical records with a four-byte vector cookie, using the real
// 9-byte entry constructor and 26-byte entry destructor for EH cleanup.
// The original retains an allocated but null name when malloc fails, and
// continues decoding that directory record without inventing early returns.
PbgResourceEntryView *__stdcall ParsePbgDirectoryEntries(
    const unsigned char *data, unsigned int count, unsigned int tailOffset)
{
    PbgResourceEntryView *entries = new PbgResourceEntryView[count + 1];
    if (!entries) return 0;

    const unsigned char *cursor = data;
    PbgResourceEntryView *entry = entries;
    for (int index = 0; index < static_cast<int>(count); ++index)
    {
        unsigned int nameBytes = strlen(reinterpret_cast<const char *>(cursor)) + 1;
        char *copy = static_cast<char *>(malloc(nameBytes));
        if (copy)
        {
            strcpy(copy, reinterpret_cast<const char *>(cursor));
        }
        entry->name = copy;
        int alignedNameBytes = static_cast<int>(strlen(reinterpret_cast<const char *>(cursor)) + 1);
        int remainder = alignedNameBytes % 4;
        if (remainder != 0) alignedNameBytes += 4 - remainder;
        cursor += alignedNameBytes;
        entry->unknown004 = *reinterpret_cast<const unsigned int *>(cursor);
        cursor += 4;
        entry->unknown008 = *reinterpret_cast<const unsigned int *>(cursor);
        cursor += 4;
        entry->unknown00c = *reinterpret_cast<const unsigned int *>(cursor);
        cursor += 4;
        ++entry;
    }
    entries[count].unknown004 = tailOffset;
    entries[count].unknown008 = 0;
    return entries;
}
