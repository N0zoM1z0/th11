// Compile-only context: one self-recursive caller with independent inputs.
#include "HintCallbacks.hpp"
#include "HintLoading.hpp"
#include "AnimationExecution.hpp"
#include "FormattedTextureText.hpp"
#include "SecondaryActorInstructionControl.hpp"
#include "StageMesh.hpp"
#include "VmBindings.hpp"
#include "RuntimeSurfaces.hpp"

int __stdcall UpdateRuntimeHintManager(HintInf *storage);

extern "C" int __stdcall UpdateRuntimeHintManagerProbe(HintInf *storage, int ctxDepth)
{
    int s = (int)(UpdateRuntimeHintManager(storage));
    if (ctxDepth) s += UpdateRuntimeHintManagerProbe(storage, ctxDepth - 1) * 3;
    return s + 1;
}
