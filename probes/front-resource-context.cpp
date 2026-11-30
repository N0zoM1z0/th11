#include "Front.hpp"
#include "ResourceFile.hpp"
#include "RuntimeSoundInitialization.hpp"
#include "AnimationSpriteBinding.hpp"

extern "C" int __stdcall FrontResourceProbe(int slot, AnimationDocumentView *document,
    const char *filename, unsigned int *bytes, int fromDisk, SoundManagerQueueView *sound,
    AnimationVmView *vm)
{
    int result = LoadFrontResources();
    result += AcquireAnimationDocument(slot, filename) != 0;
    DestroyAnimationDocument(document);
    result += LoadResourceFile(filename, bytes, fromDisk) != 0;
    result += InitializeRuntimeSoundEffects(sound) + PrepareRuntimeMusicArchive(sound);
    result += BindAnimationSprite(document, slot, vm);
    ResetAnimationVm(vm);
    return result;
}
