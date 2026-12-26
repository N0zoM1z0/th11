// Compile-only context: one self-recursive caller with independent inputs.
#include "BulletCommands.hpp"
#include "AnimationExecution.hpp"
#include "AnimationVmFactory.hpp"
#include "SecondaryPlayerController.hpp"
#include "SecondaryActorState.hpp"
#include "Random.hpp"
#include "AngleMath.hpp"

int __stdcall SpawnBulletFromRecord(BulletInf *manager, SecondaryHostRecord *record, int column, int row, float aim);

extern "C" int __stdcall SpawnBulletFromRecordProbe(BulletInf *manager, SecondaryHostRecord *record, int column, int row, float aim, int *ctxOpen, int ctxDepth)
{
    int s = (int)(SpawnBulletFromRecord(manager, record, column, row, aim));
    if (ctxOpen)
    {
        RandomNext32((RandomStateView *)ctxOpen[0]);
        AddAngles(*(float *)(ctxOpen + 0), *(float *)(ctxOpen + 1));
        ResetAnimationVm((AnimationVmView *)ctxOpen[0]);
        BindAnimationFileScript((AnimationFileView *)ctxOpen[0], (AnimationVmView *)ctxOpen[1], *(int *)(ctxOpen + 2));
        ExecuteBulletPatternCommands((BulletUpdateRecordView *)ctxOpen[0]);
        ExecuteAnimationVm((AnimationVmView *)ctxOpen[0]);
    }
    if (ctxDepth) s += SpawnBulletFromRecordProbe(manager, record, column, row, aim, ctxOpen, ctxDepth - 1) * 3;
    return s + 1;
}
