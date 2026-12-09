#include "SecondaryActorInstructionRecords.hpp"
#include "RuntimeGameHelpers.hpp"
#include "AnimationExecution.hpp"
#include "SecondaryHostLookup.hpp"
#include "MenuPartnerSelection.hpp"
#include "PauseContinueMenu.hpp"
using namespace SecondaryHostInstructions;

namespace
{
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

int SecondaryActorStateView::ExecuteInstruction()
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
