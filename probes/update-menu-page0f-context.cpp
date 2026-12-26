// Compile-only context: one self-recursive caller with independent inputs.
#include "MenuPrimary.hpp"
#include "TitleMenuLifecycle.hpp"
#include "TitleMenuRecord.hpp"
#include "ReplayRecordFactories.hpp"
#include "SecondaryReplayState.hpp"
#include "SecondaryActorRuntime.hpp"
#include "AnimationVmFactory.hpp"
#include "MainRuntime.hpp"
#include "MeshEffects.hpp"
#include "MusicWaveRequest.hpp"

int __stdcall UpdateMenuPage0F(MenuControllerView *self);

void __stdcall DeletePauseMenuReplay(TitleMenuRecordView *record);
int __fastcall WritePauseMenuReplay(const char *filename, const char *name, int mode);

extern "C" int __stdcall UpdateMenuPage0fProbe(MenuControllerView *self, int *ctxOpen, int ctxDepth)
{
    int s = 0;
    for (; ctxDepth; --ctxDepth)
    {
        s += (int)(UpdateMenuPage0F(self));
    }
    if (ctxOpen)
    {
        CreateReplayPlayback((const char *)ctxOpen[0]);
        CreateAnimationVmId((AnimationFileView *)ctxOpen[0], *(int *)(ctxOpen + 1), *(int *)(ctxOpen + 2));
        SetConfigurationMenuState((ConfigurationAudioMenuView *)ctxOpen[0], *(int *)(ctxOpen + 1));
        MoveSecondaryDebugSelection((SecondaryDebugSelectionView *)ctxOpen[0], *(int *)(ctxOpen + 1));
        DeletePauseMenuReplay((TitleMenuRecordView *)ctxOpen[0]);
        WritePauseMenuReplay((const char *)ctxOpen[0], (const char *)ctxOpen[1], *(int *)(ctxOpen + 2));
        StopMenuAnimation((MenuControllerView *)ctxOpen[0], *(int *)(ctxOpen + 1));
        SignalSecondaryAnimation((unsigned int *)ctxOpen[0]);
        SetConfigurationMenuPage((ConfigurationAudioMenuView *)ctxOpen[0], *(int *)(ctxOpen + 1));
        PopConfigurationSelection((SecondaryDebugSelectionView *)ctxOpen[0]);
        QueueMusicWaveRequest(*(int *)(ctxOpen + 0), (const char *)ctxOpen[1]);
        StartSecondaryGameplayAudio(*(int *)(ctxOpen + 0), *(int *)(ctxOpen + 1));
    }

    return s + 1;
}
