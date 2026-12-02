#include "EndingSequence.hpp"
#include "AnimationVmFactory.hpp"
#include "ChainRegistration.hpp"
#include <new>
#include "ResourceFile.hpp"
#include "LogBuffer.hpp"
#include "SecondaryActorRuntime.hpp"
AnimationVmId __stdcall CreateDirectPositionAnimationVmId(AnimationFileView *file,
 const CameraVector *position, int script, int layer);

extern "C" int __stdcall EndingSequenceProbe(EndingSequenceView *self,
    void *memory, const unsigned char *script, AnimationFileView *file,
    int command, int layer, AnimationVmView *vm, ChainElement *element, int priority, const CameraVector *position, const char *filename,
    unsigned int *size, LogBufferView *log, const char *format)
{
    new (memory) EndingTextPlayerView(script);
    InitializeSceneAnimationVm(vm, file, command);
    CreateAnimationVmId(file, command, layer);
    AddToUpdateChain(element, priority);
    AddToDrawChain(element, priority);
    CreateDirectPositionAnimationVmId(file, position, command, layer);
    LoadResourceFile(filename, size, command);
    AppendLog(log, format, &g_SecondaryActorDifficulty);
    return InitializeEndingSequence(self);
}
