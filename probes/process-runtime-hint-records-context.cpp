// Compile-only context: one self-recursive caller with independent inputs.
#include "HintCallbacks.hpp"
#include "HintLoading.hpp"
#include "AnimationExecution.hpp"
#include "FormattedTextureText.hpp"
#include "SecondaryActorInstructionControl.hpp"
#include "StageMesh.hpp"
#include "VmBindings.hpp"
#include "RuntimeSurfaces.hpp"

int __stdcall ProcessRuntimeHintRecords(HintNode *node, HintInf *storage);

extern "C" int __stdcall ProcessRuntimeHintRecordsProbe(HintNode *node, HintInf *storage, int ctxDepth)
{
    int s = (int)(ProcessRuntimeHintRecords(node, storage));
    if (ctxDepth) s += ProcessRuntimeHintRecordsProbe(node, storage, ctxDepth - 1) * 3;
    return s + 1;
}
