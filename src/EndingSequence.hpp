#pragma once
#include "Chain.hpp"
#include "StageResource.hpp"
#include "ThreadInfLifecycle.hpp"
#include "AnimationVmId.hpp"
#include <stddef.h>

struct EndingTextPlayerView
{
    explicit EndingTextPlayerView(const unsigned char *script);
    ~EndingTextPlayerView();

    unsigned int unknown000;
    StageTimerView timers[3];
    AnimationVmId lineIds[5];
    const unsigned char *script;
    unsigned char unknown058[0x74 - 0x58];
    unsigned int flags;
    unsigned int unknown078;
    unsigned int color;
    unsigned char unknown080[0xd0 - 0x80];
    ThreadInfView worker;
    unsigned int unknown0ec;
};
typedef char EndingTextPlayerSize[(sizeof(EndingTextPlayerView) == 0xf0) ? 1 : -1];
typedef char EndingTextPlayerIds[(offsetof(EndingTextPlayerView, lineIds) == 0x40) ? 1 : -1];
typedef char EndingTextPlayerWorker[(offsetof(EndingTextPlayerView, worker) == 0xd0) ? 1 : -1];

struct EndingSequenceView
{
    EndingSequenceView();
    ~EndingSequenceView();

    unsigned int flags, unknown004;
    ChainElement *update, *draw;
    unsigned int unknown010;
    unsigned char *data;
    EndingTextPlayerView *text;
    int ending;
    unsigned int stateFlags, unknown024;
};
typedef char EndingSequenceSize[(sizeof(EndingSequenceView) == 0x28) ? 1 : -1];

int __stdcall InitializeEndingSequence(EndingSequenceView *self);
extern EndingSequenceView *g_EndingSequence;
void *__cdecl CreateEnding();
void __cdecl DeleteEnding();
int __fastcall EndingSequenceUpdateCallback(void *context);
int __fastcall EndingSequenceDrawCallback(void *context);
extern const char *const g_EndingScriptFilenames[12];
extern const char g_EndingDataCorruptMessage[];
