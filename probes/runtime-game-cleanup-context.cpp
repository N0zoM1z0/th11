#include "RuntimeGameLifetime.hpp"
#include "StageAuxiliary.hpp"
#include "Bullet.hpp"
#include "Item.hpp"
#include "Laser.hpp"
#include "HintLifetime.hpp"
#include "PauseContinueMenu.hpp"
#include "SecondaryDebugHudLifetime.hpp"
#include "SecondaryPlayerController.hpp"
#include "SecondaryActorState.hpp"
#include "SecondaryAuxiliaryOwner.hpp"
#include "SecondarySpellStageOwned.hpp"
#include "ReplayFileBrowserLifetime.hpp"
#include "SoundQueue.hpp"

void __stdcall DestructSecondaryPlayerStorage(SecondaryPlayerControllerView *self);
void __stdcall DestroySecondaryMaster(SecondaryMasterView *self);
void __stdcall PrepareSecondaryMasterDestruction(SecondaryMasterView *self);
AnimationVmId __stdcall CreateDirectPositionAnimationVmId(AnimationFileView *file,
    const CameraVector *position, int script, int layer);

// Generic callee consumers preserve real destructor and callback interfaces.
extern "C" void __stdcall RuntimeGameCleanupProbe(GameInf *self, void **owners,
    ChainManagerView *manager, ChainElement *element, SoundManagerQueueView *sound,
    const char *text, AnimationFileView *file, const CameraVector *position, int script, int layer,
    AnimationVmView *vm)
{
    static_cast<TitleMenuRecordView *>(owners[0])->~TitleMenuRecordView();
    static_cast<StageResourceView *>(owners[1])->~StageResourceView();
    static_cast<PauseContinueMenuView *>(owners[2])->~PauseContinueMenuView();
    static_cast<SecondaryDebugHudOwned *>(owners[3])->~SecondaryDebugHudOwned();
    DestructSecondaryPlayerStorage(static_cast<SecondaryPlayerControllerView *>(owners[4]));
    static_cast<BulletInf *>(owners[5])->~BulletInf();
    static_cast<ItemInf *>(owners[6])->~ItemInf();
    static_cast<LaserInf *>(owners[7])->~LaserInf();
    DestroyRuntimeHintManager(static_cast<HintInf *>(owners[8]));
    DestroyReplayFileBrowser(static_cast<ReplayFileBrowserView *>(owners[9]));
    DestroySecondaryMaster(static_cast<SecondaryMasterView *>(owners[10]));
    PrepareSecondaryMasterDestruction(static_cast<SecondaryMasterView *>(owners[10]));
    DestroySecondaryAuxiliaryOwner(static_cast<SecondaryAuxiliaryOwnerView *>(owners[11]));
    static_cast<StageAuxiliaryView *>(owners[12])->~StageAuxiliaryView();
    static_cast<SecondarySpellStageOwned *>(owners[13])->~SecondarySpellStageOwned();
    UnregisterChainElement(manager, element);
    EnqueueSoundCommand(sound, script, layer, text);
    CreateDirectPositionAnimationVmId(file, position, script, layer);
    BindAnimationScript(file, script, vm);
    PublishSceneAnimationVm(vm);
    AllocateSceneAnimationVm();
    DestroyRuntimeGameScene(self);
}
