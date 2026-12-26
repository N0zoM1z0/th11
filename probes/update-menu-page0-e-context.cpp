// Compile-only context: one self-recursive caller with independent inputs.
#include "MenuPrimary.hpp"
#include "TitleMenuLifecycle.hpp"
#include "AnimationVmFactory.hpp"
#include "MainRuntime.hpp"
#include "MeshEffects.hpp"
#include "MusicWaveRequest.hpp"
#include "StageScript.hpp"

int __stdcall UpdateMenuPage0E(MenuControllerView *self);

int __stdcall InsertPauseContinueScore(unsigned char *scoreBlock);

extern "C" int __stdcall UpdateMenuPage0EProbe(MenuControllerView *self, int *ctxOpen, int ctxDepth)
{
    int s = (int)(UpdateMenuPage0E(self));
    if (ctxOpen)
    {
        QueueMusicWaveRequest(*(int *)(ctxOpen + 0), (const char *)ctxOpen[1]);
        StartSecondaryGameplayAudio(*(int *)(ctxOpen + 0), *(int *)(ctxOpen + 1));
        StartMenuAnimation((MenuControllerView *)ctxOpen[0], *(int *)(ctxOpen + 1));
        CreateAnimationVmId((AnimationFileView *)ctxOpen[0], *(int *)(ctxOpen + 1), *(int *)(ctxOpen + 2));
        SetConfigurationMenuState((ConfigurationAudioMenuView *)ctxOpen[0], *(int *)(ctxOpen + 1));
        InsertPauseContinueScore((unsigned char *)ctxOpen[0]);
        MoveSecondaryDebugSelection((SecondaryDebugSelectionView *)ctxOpen[0], *(int *)(ctxOpen + 1));
        StopMenuAnimation((MenuControllerView *)ctxOpen[0], *(int *)(ctxOpen + 1));
        SetConfigurationMenuPage((ConfigurationAudioMenuView *)ctxOpen[0], *(int *)(ctxOpen + 1));
    }
    if (ctxDepth) s += UpdateMenuPage0EProbe(self, ctxOpen, ctxDepth - 1) * 3;
    return s + 1;
}
