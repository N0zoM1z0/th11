#include "SecondaryScript.hpp"

// Retained manager-level counterparts of the actor-host operand adapters.
// Their receiver is already the script manager, not the enclosing actor.
int *__stdcall SecondaryManagerIntegerDestination(SecondaryManager *self)
{
    SecondaryVm *vm = self->current;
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

int __stdcall ReadSecondaryManagerIntegerValue(SecondaryManager *self, int index, int value)
{
    SecondaryVm *vm = self->current;
    if (vm->instruction->references & (1u << index))
        value = ReadSecondaryIntReference(vm, value);
    return value;
}

float __stdcall ReadSecondaryManagerRealValue(SecondaryManager *self, int index, float value)
{
    SecondaryVm *vm = self->current;
    return vm->instruction->references & (1u << index) ? ReadSecondaryFloatReference(vm, value) : value;
}
