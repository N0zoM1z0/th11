#include "DirectPositionAnimationFileView.hpp"
#include "EndingSequence.hpp"
#include "AnimationVmFactory.hpp"
#include "ChainRegistration.hpp"
#include <new>
#include "ResourceFile.hpp"
#include "LogBuffer.hpp"
#include "SecondaryActorRuntime.hpp"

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
    reinterpret_cast<DirectPositionAnimationFileView *>(file)->CreateDirectPositionAnimationVmId(position, command, layer);
    LoadResourceFile(filename, size, command);
    AppendLog(log, format, &g_SecondaryActorDifficulty);
    return InitializeEndingSequence(self);
}
