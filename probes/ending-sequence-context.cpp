#include "EndingSequence.hpp"
#include "AnimationVmFactory.hpp"
#include "ChainRegistration.hpp"
#include <new>

extern "C" int __stdcall EndingSequenceProbe(EndingSequenceView *self,
    void *memory, const unsigned char *script, AnimationFileView *file,
    int command, int layer, AnimationVmView *vm, ChainElement *element, int priority)
{
    new (memory) EndingTextPlayerView(script);
    InitializeSceneAnimationVm(vm, file, command);
    CreateAnimationVmId(file, command, layer);
    AddToUpdateChain(element, priority);
    AddToDrawChain(element, priority);
    return InitializeEndingSequence(self);
}
