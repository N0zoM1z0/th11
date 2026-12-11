#include "SecondaryActorInstructionControl.hpp"

int __stdcall ReadSecondaryHostInteger(SecondaryActorStateView *self, int index)
{
    // Load the manager, then the current VM, at the integer adapter boundary.
    SecondaryActorManagerView *volatile &owner = self->owner;
    SecondaryActorManagerView *manager = owner;
    SecondaryVm *volatile &current = manager->current;
    return ReadSecondaryIntArgument(current, index);
}

float __stdcall ReadSecondaryHostReal(SecondaryActorStateView *self, int index)
{
    // Preserve the separate owner and current-VM reads of the tail adapter.
    SecondaryActorManagerView *volatile &owner = self->owner;
    SecondaryActorManagerView *manager = owner;
    SecondaryVm *volatile &current = manager->current;
    return ReadSecondaryFloatArgument(current, index);
}

int *__stdcall SecondaryHostIntegerDestination(SecondaryActorStateView *self)
{
    SecondaryVm *vm = self->owner->current;
    if (vm->instruction->references & 1)
    {
        const int &reference = reinterpret_cast<SecondaryValue *>(vm->instruction + 1)->integer;
        if (reference >= 0)
        {
            SecondaryStack *stack = &vm->stack;
            return reinterpret_cast<int *>(stack->data + (stack->frame + reference));
        }
        SecondaryManager *manager = vm->owner;
        return manager->GlobalIntPointer(reference);
    }
    return 0;
}

float *__stdcall SecondaryHostFloatDestination(SecondaryActorStateView *self)
{
    // Retain the owner/current chain at the indexed VM destination boundary.
    SecondaryActorManagerView *volatile &owner = self->owner;
    SecondaryActorManagerView *manager = owner;
    SecondaryVm *volatile &current = manager->current;
    return SecondaryFloatDestination(current, 0);
}

__declspec(noinline) int __stdcall ReadSecondaryHostIntegerValue(SecondaryActorStateView *self, int index, int value)
{
    SecondaryVm *vm = self->owner->current;
    if (vm->instruction->references & (1u << index))
        value = ReadSecondaryIntReference(vm, value);
    return value;
}

float __stdcall ReadSecondaryHostRealValue(SecondaryActorStateView *self, int index, float value)
{
    SecondaryVm *vm = self->owner->current;
    return vm->instruction->references & (1u << index) ? ReadSecondaryFloatReference(vm, value) : value;
}
