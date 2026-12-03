#include "SecondaryDialogue.hpp"
#include "StageMesh.hpp"

// Non-running link context with independent parents, script/sprite indices,
// files and both direct and lookup-derived IDs.
extern "C" int __stdcall DialogueAnimationNarrowProbe(SecondaryDialogueView *dialogue,
    unsigned int *parent, int script, AnimationDocumentView *file, int sprite,
    RenderBatchView *renderer, AnimationVmId input)
{
    if (dialogue)
        return RunSecondaryDialogue(dialogue);
    if (!parent)
        return FindAnimationVmById(renderer, input) != 0;

    AnimationVmId child = FindSecondaryDialogueChild(parent, script);
    if (file)
        BindSecondaryDialogueSprite(child, file, sprite);
    else
        ChangeSecondaryDialogueSprite(child, sprite);
    return child.value;
}
