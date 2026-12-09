#include "SecondaryActorInstructionRecords.hpp"
#include "RuntimeGameHelpers.hpp"
#include "AnimationExecution.hpp"
#include "SecondaryHostLookup.hpp"
using namespace SecondaryHostInstructions;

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
