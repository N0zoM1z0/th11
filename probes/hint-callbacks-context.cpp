#include "HintCallbacks.hpp"
#include "AnimationExecution.hpp"
#include "FormattedTextureText.hpp"
#include "StageMesh.hpp"

extern "C" void __stdcall FormattedTextProbe(FormattedTextVmView *first,
    FormattedTextVmView *second, DWORD foreground, DWORD outline, int x,
    int fontChoice, int spacing, const char *format, unsigned int value, const char *text);

extern "C" int __stdcall HintCallbacksProbe(HintInf *self, HintNode *node,
    AnimationFileView *file, const CameraVector *position, AnimationVmView *vm,
    RenderBatchView *renderer, int script, int layer, const char *text,
    FormattedTextVmView *textVm)
{
    InitializeHintManager(self);
    ProcessRuntimeHintRecords(node, self);
    UpdateRuntimeHintManager(self);
    HintManagerUpdateCallback(self);
    HintManagerDrawCallback(self);
    file->CreatePositionedVmId(position, script, layer);
    FindAnimationVmById(renderer, AnimationVmId(script));
    SetAnimationScaleTween(vm, &vm->scale,
        reinterpret_cast<const AnimationFloatPair *>(position), script, static_cast<unsigned char>(layer));
    FormattedTextProbe(reinterpret_cast<FormattedTextVmView *>(vm), textVm,
        script, layer, script, layer, script, text, script, text);
    BindAnimationScript(file, script, vm);
    PublishSceneAnimationVm(vm);
    AllocateSceneAnimationVm();
    return 0;
}
