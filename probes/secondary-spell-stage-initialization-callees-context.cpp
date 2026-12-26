// Compile-only context: keep VM, text, position and sound inputs independent.
#include "SecondarySpellStage.hpp"
#include "StageMesh.hpp"
#include "AnimationVmFactory.hpp"
#include "SecondaryActorRuntime.hpp"
#include "FormattedTextureText.hpp"
#include "MeshEffects.hpp"

extern "C" int __stdcall SpellInitCalleesProbe(const char *name, int index,
    int duration, RenderBatchView *renderer, AnimationFileView *file,
    AnimationVmId id, int script, int flags, int sound, const CameraVector *position)
{
    InitializeSecondarySpellStage(name, index, duration);
    AnimationVmView *vm = FindAnimationVmById(renderer, id);
    if (vm)
    {
        FormatRightAlignedTextureText(reinterpret_cast<FormattedTextVmView *>(vm),
            flags, sound, index, duration, name);
        BindAnimationScript(file, vm, script);
    }
    PositionSecondaryAnimation(id, position);
    g_SoundManagerQueue.QueueEffect(sound);
    return CreateAnimationVmId(file, script, flags).value;
}
