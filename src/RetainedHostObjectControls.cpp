#include "SecondaryActorInstructionRecords.hpp"
#include "Chain.hpp"

// Independent retained operations over the existing host and chain layouts.

SecondaryCounterView *__stdcall GetRetainedActorManagerCounter(SecondaryActorManagerView *actor)
{
    return &actor->state.counter;
}

SecondaryInstruction *__stdcall GetRetainedCurrentInstruction(const SecondaryManager *manager)
{
    return manager->current->instruction;
}

void __stdcall CopyRetainedHostObjectPosition(SecondaryHostObjectView *self, const CameraVector *position)
{
    self->position = *position;
}

void __stdcall SetRetainedHostObject054(SecondaryHostObjectView *self, float value)
{
    self->value054 = value;
}

void __stdcall SetRetainedHostObject05c(SecondaryHostObjectView *self, float value)
{
    self->value05c = value;
}

void __stdcall SetRetainedHostObject060(SecondaryHostObjectView *self, float value)
{
    self->value060 = value;
}

void __stdcall SetRetainedHostObject45c(SecondaryHostObjectView *self, float value)
{
    self->value45c = value;
}

void __stdcall ClearRetainedHostObjectId(SecondaryHostObjectView *self)
{
    self->id = 0;
}

void __stdcall SetRetainedProjectileScale(float value)
{
    SecondaryHostInstructions::ProjectileScale() = value;
}

int __stdcall RetainedManagerHasInstruction(const SecondaryManager *manager)
{
    return manager->current->instruction != 0;
}

void __stdcall InitializeRetainedChainElement(ChainElement *element)
{
    element->flags &= ~1u;
    element->callback = 0;
    element->unknown0c = 0;
    element->auxiliaryCallback = 0;
    element->priority = 0;
    element->link.element = element;
    element->link.next = 0;
    element->link.previous = 0;
}

void __stdcall InitializeRetainedChainCallback(ChainCallback callback, ChainElement *element)
{
    element->flags &= ~1u;
    element->callback = callback;
    element->unknown0c = 0;
    element->auxiliaryCallback = 0;
    element->priority = 0;
    element->link.element = element;
    element->link.next = 0;
    element->link.previous = 0;
}
