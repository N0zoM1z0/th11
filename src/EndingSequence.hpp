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
    unsigned char unknown058[0x70 - 0x58];
    const char *loadingFilename;
    unsigned int flags;
    int nextLine;
    unsigned int color;
    AnimationDocumentView *files[4];
    unsigned char animationIdStorage[0xd0 - 0x90];
    ThreadInfView worker;
    int loadingSlot;

    AnimationVmId &AnimationAt(int index)
    {
        return reinterpret_cast<AnimationVmId *>(animationIdStorage)[index];
    }
};
typedef char EndingTextPlayerSize[(sizeof(EndingTextPlayerView) == 0xf0) ? 1 : -1];
typedef char EndingTextPlayerIds[(offsetof(EndingTextPlayerView, lineIds) == 0x40) ? 1 : -1];
typedef char EndingTextPlayerWorker[(offsetof(EndingTextPlayerView, worker) == 0xd0) ? 1 : -1];
typedef char EndingTextPlayerFilename[(offsetof(EndingTextPlayerView, loadingFilename) == 0x70) ? 1 : -1];
typedef char EndingTextPlayerFiles[(offsetof(EndingTextPlayerView, files) == 0x80) ? 1 : -1];
typedef char EndingTextPlayerSlot[(offsetof(EndingTextPlayerView, loadingSlot) == 0xec) ? 1 : -1];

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
    unsigned int stateFlags;
    int frame;
};
typedef char EndingSequenceSize[(sizeof(EndingSequenceView) == 0x28) ? 1 : -1];

int __stdcall InitializeEndingSequence(EndingSequenceView *self);
int __stdcall ProcessEndingTextInstructions(EndingTextPlayerView *self);
int __stdcall UpdateEndingSequence(EndingSequenceView *self);
unsigned char *__stdcall ReplaceEndingMessage(const char *filename);
unsigned int __cdecl LoadEndingAnimationFile();
extern EndingSequenceView *g_EndingSequence;
void *__cdecl CreateEnding();
void __cdecl DeleteEnding();
int __fastcall EndingSequenceUpdateCallback(void *context);
int __fastcall EndingSequenceDrawCallback(void *context);
extern const char *const g_EndingScriptFilenames[12];
extern const char g_EndingDataCorruptMessage[];
