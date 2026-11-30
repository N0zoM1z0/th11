#include "HintPersistence.hpp"
#include "SharedFile.hpp"
#include <direct.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

struct HintNameValue
{
    const char *name;
    int value;
};
extern HintNameValue g_HintBaseNames[61];
extern HintNameValue g_HintAlignmentNames[3];

namespace
{
struct HintRecordView
{
    float x, y, z;
    unsigned char unknown00c[0x1c - 0x0c];
    char text[0x40];
    int unknown05c;
    int count, alignment, base, time, remaining;
    int unknown074, unknown078;
    float scale;
    unsigned int unknown080;
    unsigned char blue, green, red, alpha;
};
typedef char HintRecordTextOffset[(offsetof(HintRecordView, text) == 0x1c) ? 1 : -1];
typedef char HintRecordRemainingOffset[(offsetof(HintRecordView, remaining) == 0x70) ? 1 : -1];
typedef char HintRecordColorOffset[(offsetof(HintRecordView, blue) == 0x84) ? 1 : -1];

__forceinline void WriteHintBuffer(const char *buffer)
{
    WriteSharedFile(buffer, static_cast<unsigned int>(strlen(buffer)));
}

__forceinline void WriteHintRecordBuffer(const char *buffer)
{
    unsigned int size = static_cast<unsigned int>(strlen(buffer));
    if (g_SharedFile == INVALID_HANDLE_VALUE) return;
    DWORD written;
    WriteFile(g_SharedFile, buffer, size, &written, 0);
    if (size != written)
    {
        CloseHandle(g_SharedFile);
        UnlockSharedFile();
    }
}

inline const char *FindHintName(const HintNameValue *names, int count, int value)
{
    for (int i = 0; i < count; ++i)
        if (names[i].value == value) return names[i].name;
    return 0;
}
}

// 0x422650: save the second bank of eight lists into hint_auto.txt.
int __stdcall SaveRuntimeHintLists(HintInf *self)
{
    char *buffer = static_cast<char *>(malloc(0x1000));
    _mkdir("hint");
    if (!OpenSharedFileForWrite("hint/hint_auto.txt"))
    {
        sprintf(buffer, "# ========================================================= \r\n");
        WriteHintBuffer(buffer);
        sprintf(buffer, "# \223\214\225\373\225\227\220_\230^\201@\215U\227\252\203q\203\223\203g\203t\203@\203C\203\213 \r\n");
        WriteHintBuffer(buffer);
        sprintf(buffer, "#\r\n");
        WriteHintBuffer(buffer);
        sprintf(buffer, "# \202\261\202\314\203t\203@\203C\203\213\202\315\201A\216\251\223\256\223I\202\311\220\266\220\254\201A\217\343\217\221\202\253\202\263\202\352\202\334\202\267 \r\n");
        WriteHintBuffer(buffer);
        sprintf(buffer, "# \216\251\225\252\202\305\215U\227\252\203q\203\223\203g\202\360\215\\\220\254\202\265\202\275\202\242\217\352\215\207\202\315\201A\225\312\202\314\203t\203@\203C\203\213\202\360\216g\227p\202\265\202\304\202\255\202\276\202\263\202\242 \r\n");
        WriteHintBuffer(buffer);
        sprintf(buffer, "#\r\n");
        WriteHintBuffer(buffer);
        {
            __time64_t timestamp;
            _time64(&timestamp);
            tm *date = _localtime64(&timestamp);
            sprintf(buffer, "#                                Time-stamp: <%.4d/%.2d/%.2d %.2d:%.2d>\r\n",
                date->tm_year + 1900, date->tm_mon + 1, date->tm_mday, date->tm_hour, date->tm_min);
            WriteHintBuffer(buffer);
        }
        sprintf(buffer, "\r\n\r\n");
        WriteHintBuffer(buffer);
        sprintf(buffer, "Version = %s\r\n\r\n", "0.0");
        WriteHintBuffer(buffer);

        for (int stage = 0; stage < 8; ++stage)
        {
            int count = 0;
            HintNode *node = self->lists[stage + 8].first;
            if (node)
            {
                HintNode *next;
                do
                {
                    HintRecordView *record = static_cast<HintRecordView *>(node->data);
                    next = node->next;
                    if (!record->remaining)
                    {
                        node = next;
                        continue;
                    }
                    if (!count)
                    {
                        sprintf(buffer, "# ================================== \r\n");
                        WriteHintRecordBuffer(buffer);
                        sprintf(buffer, "Stage : %d\r\n\r\n", stage);
                        WriteHintRecordBuffer(buffer);
                    }
                    // The original delimiter calls also pass the stage vararg.
                    sprintf(buffer, "Tips\r\n", stage);
                    WriteHintRecordBuffer(buffer);
                    if (record->remaining > 0)
                        sprintf(buffer, "\tRemain\t: %d\r\n", record->remaining);
                    WriteHintRecordBuffer(buffer);
                    sprintf(buffer, "\tText\t: \"%s\"\r\n", record->text);
                    WriteHintRecordBuffer(buffer);
                    sprintf(buffer, "\tPos\t\t: %d, %d\r\n", static_cast<int>(record->x), static_cast<int>(record->y));
                    WriteHintRecordBuffer(buffer);
                    sprintf(buffer, "\tCount\t: %d\r\n", record->count);
                    WriteHintRecordBuffer(buffer);
                    sprintf(buffer, "\tBase\t: %s\r\n", FindHintName(g_HintBaseNames, 61, record->base));
                    WriteHintRecordBuffer(buffer);
                    sprintf(buffer, "\tAlign\t: %s\r\n", FindHintName(g_HintAlignmentNames, 3, record->alignment));
                    WriteHintRecordBuffer(buffer);
                    sprintf(buffer, "\tTime\t: %d\r\n", record->time);
                    WriteHintRecordBuffer(buffer);
                    sprintf(buffer, "\tAlpha\t: %d\r\n", record->alpha);
                    WriteHintRecordBuffer(buffer);
                    sprintf(buffer, "\tColor\t: %d, %d, %d\r\n", record->red, record->green, record->blue);
                    WriteHintRecordBuffer(buffer);
                    sprintf(buffer, "\tScale\t: %.1f\r\n", static_cast<double>(record->scale));
                    WriteHintRecordBuffer(buffer);
                    sprintf(buffer, "End\r\n\r\n", stage);
                    WriteHintRecordBuffer(buffer);
                    if (++count >= 255) break;
                    node = next;
                } while (next);
            }
            if (count)
            {
                sprintf(buffer, "StageEnd\r\n");
                WriteHintRecordBuffer(buffer);
            }
        }
    }
    CloseSharedFile();
    free(buffer);
    return 0;
}
