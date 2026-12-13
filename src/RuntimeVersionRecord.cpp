#include "MainRuntime.hpp"
#include <stdio.h>
#include <string.h>
#pragma intrinsic(strcmp)

namespace
{
struct RuntimeVersionRecordView
{
    unsigned char unknown000[0x9a0];
    unsigned int size;
    char *data;
};
}

// Search the version resource for the named pair of version numbers.
int __stdcall CheckRuntimeVersionRecord(MainRuntimeView *runtime,
    const char *name, int major, int minor)
{
    RuntimeVersionRecordView *state =
        reinterpret_cast<RuntimeVersionRecordView *>(runtime);
    const char *cursor = state->data;
    if (!cursor)
        return 0;
    unsigned int remaining = state->size;
    if (!strncmp(name, "debug", 5))
        return 0;
    if (!strcmp("0100a", "debug"))
        return 0;

    if (remaining > 0)
    {
        do
        {
            if (!strncmp(name, cursor, 5))
            {
                int recordMajor, recordMinor;
                cursor += 6;
                sscanf(cursor, "%d %d", &recordMajor, &recordMinor);
                if (recordMajor == major && recordMinor == minor)
                    return 0;
            }
            const char *previous = cursor;
            cursor = strchr(cursor, '\n') + 1;
            remaining -= cursor - previous;
        } while (remaining);
    }
    return -1;
}
