// Compile-only context: one self-recursive caller with independent inputs.
#include "SecondaryGameplay.hpp"
#include "ReplayInputRepeat.hpp"
#include "Bullet.hpp"
#include "Item.hpp"
#include "StageAuxiliary.hpp"
#include "ReplayFileBrowserLifetime.hpp"
#include "SecondaryHostMiscLeaves.hpp"

int __fastcall UpdateSecondaryEclDebug(SecondaryEclDebugView *self);

void __stdcall PrepareSecondaryMasterDestruction(SecondaryMasterView *self);
void __stdcall ReleaseSecondaryDebugFilenames(SecondaryEclDebugView *self);

extern "C" int __stdcall UpdateSecondaryEclDebugProbe(SecondaryEclDebugView *self, int *ctxOpen, int ctxDepth)
{
    int s = 0;
    for (; ctxDepth; --ctxDepth)
    {
        s += (int)(UpdateSecondaryEclDebug(self));
    }
    if (ctxOpen)
    {
        UpdateReplayInputRepeatState((ReplayInputRepeatView *)ctxOpen[0]);
        PrepareSecondaryMasterDestruction((SecondaryMasterView *)ctxOpen[0]);
        MoveSecondaryDebugSelection((SecondaryDebugSelectionView *)ctxOpen[0], *(int *)(ctxOpen + 1));
        SetSecondaryGameplayRuntimeMode((MainRuntimeView *)ctxOpen[0], *(int *)(ctxOpen + 1));
        PauseSecondaryGameplayObject((void *)ctxOpen[0]);
        ReleaseSecondaryDebugFilenames((SecondaryEclDebugView *)ctxOpen[0]);
    }

    return s + 1;
}
