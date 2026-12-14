#include "SecondaryActorInstructionRecords.hpp"
#include "Chain.hpp"

SecondaryCounterView *__stdcall GetRetainedActorManagerCounter(SecondaryActorManagerView *actor);
SecondaryInstruction *__stdcall GetRetainedCurrentInstruction(const SecondaryManager *manager);
void __stdcall CopyRetainedHostObjectPosition(SecondaryHostObjectView *self, const CameraVector *position);
void __stdcall SetRetainedHostObject054(SecondaryHostObjectView *self, float value);
void __stdcall SetRetainedHostObject05c(SecondaryHostObjectView *self, float value);
void __stdcall SetRetainedHostObject060(SecondaryHostObjectView *self, float value);
void __stdcall SetRetainedHostObject45c(SecondaryHostObjectView *self, float value);
void __stdcall ClearRetainedHostObjectId(SecondaryHostObjectView *self);
int __stdcall RetainedManagerHasInstruction(const SecondaryManager *manager);
void __stdcall InitializeRetainedChainElement(ChainElement *element);
void __stdcall InitializeRetainedChainCallback(ChainCallback callback, ChainElement *element);
extern "C" unsigned int __stdcall RetainedHostObjectPublicProbe(float, int);

extern "C" unsigned int __stdcall RetainedHostObjectProbe(SecondaryActorManagerView *actor, const SecondaryManager *manager, const CameraVector *position, SecondaryHostObjectView *object, ChainElement *element, ChainCallback callback, float value, int operation)
{
    switch (operation)
    {
    case 1: return reinterpret_cast<unsigned int>(GetRetainedActorManagerCounter(actor));
    case 2: return reinterpret_cast<unsigned int>(GetRetainedCurrentInstruction(manager));
    case 3: CopyRetainedHostObjectPosition(object, position); break;
    case 4: SetRetainedHostObject054(object, value); break;
    case 5: SetRetainedHostObject05c(object, value); break;
    case 6: SetRetainedHostObject060(object, value); break;
    case 7: SetRetainedHostObject45c(object, value); break;
    case 8: ClearRetainedHostObjectId(object); break;
    case 9: return RetainedManagerHasInstruction(manager);
    case 10: InitializeRetainedChainElement(element); break;
    case 11: InitializeRetainedChainCallback(callback, element); break;
    default: return RetainedHostObjectPublicProbe(value, operation);
    }
    return 0;
}
