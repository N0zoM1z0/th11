#include "SecondaryActorInstructionRecords.hpp"
#include "RuntimeGameHelpers.hpp"
#include "AnimationExecution.hpp"
#include "SecondaryHostLookup.hpp"
#include "MenuPartnerSelection.hpp"
#include "PauseContinueMenu.hpp"
#include "Bullet.hpp"
#include "SecondaryHostMiscLeaves.hpp"
#include "SecondaryHud.hpp"
#include "SecondaryDialogueLifetime.hpp"
#include "SmollScoreRuntime.hpp"
#include "StageScript.hpp"
#include "SecondaryStageProgress.hpp"

void __stdcall FinishSecondarySpellStage();
int __stdcall UpdateSceneProjectileBoundaryEffects(int effects);
void __cdecl ClearSecondaryDialogueActors();
using namespace SecondaryHostInstructions;

// The host bullet-effects and circular-sampling owners use this same
// two-float member at 0x4197B0, not the separate SecondaryVector2 polar copy.
struct SecondaryHostBulletPolarVector
{
    float x, y;
    void SetPolar(float angle, float magnitude);
};

namespace
{
// The emitter and its caller use the same bullet-manager singleton.
__forceinline float &BulletSpawnCutoff()
{
    return *reinterpret_cast<float *>(reinterpret_cast<unsigned char *>(g_BulletManager) + 0x60);
}

__forceinline const AnimationVmId &AnimationId(const unsigned int &value)
{
    return reinterpret_cast<const AnimationVmId &>(value);
}

__forceinline void FinishActorAnimationReplacement(SecondaryActorStateView *self,
    unsigned int *id, int slot, AnimationVmView *vm)
{
    if (slot == 0) HitDimensions(self, vm);
    if (self->flags & 0x20) HideMenuAnimationTree(AnimationId(*id));
}
}

int SecondaryActorManagerView::ExecuteInstruction()
{
    return state.ExecuteInstruction();
}

int __thiscall SecondaryActorStateView::ExecuteInstruction()
{
    SecondaryActorStateView *self = this;
    SecondaryInstruction *instruction = owner->current->instruction;
    unsigned short opcode = instruction->opcode;
    short signedOpcode = static_cast<short>(opcode);
    AnimationVmView *angleVm;
    int angleIndex;
    switch (signedOpcode)
    {
#include "SecondaryActorInstructionCases.inc"
    }
    return 0;
}
