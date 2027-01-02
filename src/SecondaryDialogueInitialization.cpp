#include "SecondaryDialogueInitialization.hpp"
#include "SecondaryClearing.hpp"
#include <string.h>

extern AnimationFileView *g_StageSpellOverlayFile;
void __cdecl ClearSecondaryDialogueActors();

namespace
{
inline AnimationVmId &DialogueId(unsigned int &value)
{ return *reinterpret_cast<AnimationVmId *>(&value); }

inline AnimationVmView *DialogueVm(RenderBatchView *renderer, AnimationVmId &id)
{
    AnimationVmView *vm = FindAnimationVmById(renderer, id);
    if (!vm) id.value = 0;
    return vm;
}

inline unsigned char &DialogueVmLayer(AnimationVmView *vm, int index)
{
    return vm->unknown40c[0x10 + index];
}

struct DialoguePositionValue : CameraVector
{
    __forceinline DialoguePositionValue(float x, float y, float z)
    {
        this->x = x;
        this->y = y;
        this->z = z;
    }
};
}

SecondaryDialogueInstance::SecondaryDialogueInstance(SecondaryDialogueInstruction *script)
{
    memset(this, 0, sizeof(*this));
    elapsed.SetFrame(-1);
    time.SetFrame(-1);
    unknown060 = 0;
    wait.SetFrame(-1);
    instruction = script;

    AnimationFileView *const &spellFile = g_StageSpellOverlayFile;
    DialogueId(text0) = CreateAnimationVmId(spellFile, 0, 22);
    DialogueId(text1) = CreateAnimationVmId(spellFile, 1, 22);
    RenderBatchView *renderer = g_RenderBatch;
    DialogueVmLayer(DialogueVm(renderer, DialogueId(text0)), 0) = 16;
    DialogueVmLayer(DialogueVm(renderer, DialogueId(text0)), 1) = 16;
    DialogueVmLayer(DialogueVm(renderer, DialogueId(text1)), 0) = 16;
    DialogueVmLayer(DialogueVm(renderer, DialogueId(text1)), 1) = 16;

    DialogueId(annotation0) = CreateAnimationVmId(spellFile, 2, 22);
    DialogueId(annotation1) = CreateAnimationVmId(spellFile, 3, 22);
    renderer = g_RenderBatch;
    DialogueVmLayer(DialogueVm(renderer, DialogueId(annotation0)), 0) = 16;
    DialogueVmLayer(DialogueVm(renderer, DialogueId(annotation0)), 1) = 16;
    DialogueVmLayer(DialogueVm(renderer, DialogueId(annotation1)), 0) = 16;
    DialogueVmLayer(DialogueVm(renderer, DialogueId(annotation1)), 1) = 16;

    positions[0] = DialoguePositionValue(8.0f, 0.0f, 0.0f);
    positions[1] = DialoguePositionValue(8.0f, 0.0f, 0.0f);
    const DialoguePositionValue last = DialoguePositionValue(8.0f, 0.0f, 0.0f);
    line = 0;
    initialized = 0;
    colors[0] = 0xf8f08f;
    colors[1] = 0x8088ff;
    colors[2] = 0xd8d8d8;
    speaker = 0;
    positions[2] = last;

    ClearSceneProjectiles(0);
    SecondaryClearObjectView *next;
    for (SecondaryClearObjectView *object = g_SecondaryClearManager->first; object; object = next)
    {
        next = object->next;
        if (object->state != 1) object->Clear(0, 0);
    }
    ClearSecondaryDialogueActors();
}
