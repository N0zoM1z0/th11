#include "HintLoading.hpp"
#include "HintParsing.hpp"
#include "ResourceFile.hpp"
#include <stdlib.h>
#include <string.h>

extern HintNameValue g_HintBaseNames[61];
extern HintNameValue g_HintAlignmentNames[3];

// 0x420E50
HintTextRecord::HintTextRecord()
{
    memset(this, 0, sizeof(*this));
    link.Reset(this);
    scale = 1.0f;
    color = 0xffffffff;
    remaining = -1;
    time = 300;
}

// 0x40EA30
void HintRecordLink::Append(HintRecordLink *node)
{
    HintRecordLink *tail = this;
    while (tail->next)
        tail = tail->next;
    if (tail->next)
    {
        node->next = tail->next;
        tail->next->previous = node;
    }
    tail->next = node;
    node->previous = tail;
}

namespace
{
__forceinline void SplitHintHeader(const char *line, char *key, char *value)
{
    strcpy(key, line);
    char *colon = strchr(key, ':');
    if (!colon)
    {
        TrimHintText(key);
        return;
    }
    strcpy(value, colon + 1);
    *colon = 0;
    TrimHintText(key);
    TrimHintText(value);
}

__forceinline void SplitHintHeaderForward(const char *line, char *key, char *value)
{
    char *destination = key;
    const char *source = line;
    char ch;
    do
    {
        ch = *source++;
        *destination++ = ch;
    } while (ch);
    char *colon = strchr(key, ':');
    if (!colon)
    {
        TrimHintText(key);
        return;
    }
    strcpy(value, colon + 1);
    *colon = 0;
    TrimHintText(key);
    TrimHintText(value);
}

__forceinline HintRecordLink *HintStageHead(HintInf *self, int stage)
{
    return reinterpret_cast<HintRecordLink *>(&self->lists[stage]);
}
}

// 0x421BD0
int __stdcall LoadHints(HintInf *self, const char *path, int user)
{
    int stage = -1;
    int recordCount = 0;
    unsigned int fileSize;
    char *data = reinterpret_cast<char *>(LoadResourceFile(path, &fileSize, 1));
    if (!data)
        return -1;
    char *line = static_cast<char *>(malloc(0x1000));
    char *key = static_cast<char *>(malloc(0x1000));
    char *value = static_cast<char *>(malloc(0x1000));
    char *cursor = data;
    while (static_cast<int>(fileSize) > 0)
    {
        cursor = ReadHintTextLine(cursor, reinterpret_cast<int *>(&fileSize), line);
        // Both header splits are present in the native body.
        SplitHintHeaderForward(line, key, value);
        SplitHintHeader(line, key, value);
        if (!strcmp(key, "Version"))
        {
            if (strcmp(value, "0.0"))
            {
                FreeHintLists(self);
                break;
            }
        }
        else if (!strcmp(key, "Stage"))
        {
            stage = atoi(value);
            recordCount = 0;
            if (stage <= 0 || stage >= 8)
                stage = -1;
        }
        else if (!strcmp(key, "StageEnd"))
        {
            stage = -1;
        }
        else if (!strcmp(key, "Tips") && stage > 0)
        {
            if (recordCount >= 255)
            {
                stage = -1;
                continue;
            }
            HintTextRecord *record = new HintTextRecord;
            ++recordCount;
            record->unknown018 = 0;
            while (static_cast<int>(fileSize) > 0)
            {
                cursor = ReadHintTextLine(cursor, reinterpret_cast<int *>(&fileSize), line);
                SplitHintTextLine(line, key, value);
                if (!strcmp(key, "Pos"))
                {
                    char *comma = strchr(value, ',');
                    if (comma)
                    {
                        *comma = 0;
                        ++comma;
                        TrimHintText(value);
                        TrimHintText(comma);
                        record->x = static_cast<float>(atoi(value));
                        record->y = static_cast<float>(atoi(comma));
                    }
                }
                else if (!strcmp(key, "Text"))
                {
                    char *first = strchr(value, '"');
                    if (first)
                    {
                        ++first;
                        char *last = strrchr(first, '"');
                        if (!last)
                            break;
                        *last = 0;
                        strncpy(record->text, first, 65);
                    }
                }
                else if (!strcmp(key, "Count"))
                    record->count = atoi(value);
                else if (!strcmp(key, "Time"))
                    record->time = atoi(value);
                else if (!strcmp(key, "Base"))
                    record->base = LookupHintNameValue(g_HintBaseNames, 61, value);
                else if (!strcmp(key, "Align"))
                    record->alignment = LookupHintNameValue(g_HintAlignmentNames, 3, value);
                else if (!strcmp(key, "Remain"))
                    record->remaining = atoi(value);
                else if (!strcmp(key, "Scale"))
                {
                    record->scale = static_cast<float>(atof(value));
                    if (record->scale > 4.0f)
                        record->scale = 4.0f;
                    else if (record->scale < -4.0f)
                        record->scale = -4.0f;
                }
                else if (!strcmp(key, "Color"))
                {
                    char *component = value;
                    char *comma = strchr(component, ',');
                    if (comma)
                    {
                        *comma = 0;
                        ++comma;
                        component = TrimHintText(component);
                        record->channels.red = static_cast<unsigned char>(atoi(component));
                        component = comma;
                        comma = strchr(comma, ',');
                        if (comma)
                        {
                            *comma = 0;
                            TrimHintText(component);
                            record->channels.green = static_cast<unsigned char>(atoi(component));
                            component = TrimHintText(comma + 1);
                            record->channels.blue = static_cast<unsigned char>(atoi(component));
                        }
                    }
                }
                else if (!strcmp(key, "Alpha"))
                    record->channels.alpha =
                        static_cast<unsigned char>(atoi(value));
                else if (!strcmp(key, "End"))
                    break;
            }
            record->width = strlen(record->text) * record->scale * 15.0 * 0.5;
            HintStageHead(self, stage)->Append(&record->link);
            if (!user)
            {
                HintTextRecord *saved = new HintTextRecord;
                *saved = *record;
                saved->link.Reset(saved);
                HintStageHead(self, stage + 8)->Append(&saved->link);
            }
        }
    }
    free(line);
    free(key);
    free(value);
    free(data);
    return 0;
}
