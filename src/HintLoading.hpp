#pragma once
#include "Hint.hpp"

struct HintTextRecord;
struct HintRecordLink
{
    HintTextRecord *data;
    HintRecordLink *next, *previous;

    void Append(HintRecordLink *node);
    __forceinline void Reset(HintTextRecord *record)
    {
        data = record;
        next = 0;
        previous = 0;
    }
};

struct HintTextRecord
{
    HintTextRecord();

    float x, y, z;
    HintRecordLink link;
    unsigned int unknown018;
    char text[64];
    int unknown05c;
    int count, alignment, base, time, remaining;
    int unknown074, unknown078;
    float scale, width;
    struct ColorChannels
    {
        unsigned char blue, green, red, alpha;
    };
    union
    {
        unsigned int color;
        ColorChannels channels;
    };
};
typedef char HintTextRecordSize[(sizeof(HintTextRecord) == 0x88) ? 1 : -1];
typedef char HintTextRecordLinkOffset[(offsetof(HintTextRecord, link) == 0xc) ? 1 : -1];
typedef char HintTextRecordTextOffset[(offsetof(HintTextRecord, text) == 0x1c) ? 1 : -1];
typedef char HintTextRecordCountOffset[(offsetof(HintTextRecord, count) == 0x60) ? 1 : -1];
typedef char HintTextRecordScaleOffset[(offsetof(HintTextRecord, scale) == 0x7c) ? 1 : -1];
