#include "EndingSequence.hpp"
#include "AnimationVmFactory.hpp"
#include "AnimationRendererLifecycle.hpp"
#include "MainRuntime.hpp"
#include "RenderBatch.hpp"
#include <string.h>

extern AnimationFileView *g_StageSpellOverlayFile;

namespace
{
inline AnimationVmView *LookupEndingVm(AnimationRenderer *renderer, AnimationVmId id)
{
    if (!id.value) return 0;
    for (AnimationVmNode *node = renderer->activeHead; node; node = node->next)
        if (node->vm->unknown000 == id.value) return node->vm;
    for (AnimationVmNode *node = renderer->otherHead; node; node = node->next)
        if (node->vm->unknown000 == id.value) return node->vm;
    return 0;
}

inline AnimationVmView *FindEndingVm(AnimationRenderer *renderer, AnimationVmId &id)
{
    AnimationVmView *vm = LookupEndingVm(renderer, id);
    if (!vm) id.value = 0;
    return vm;
}
}

// Full 0x40F1D0..0x40F47E, including the three owned loop alignments.
// Timer and ThreadInf construction precede the whole-object reset. ThreadInf
// remains a real member so failed construction receives compiler EH cleanup.
EndingTextPlayerView::EndingTextPlayerView(const unsigned char *input)
{
    memset(this, 0, sizeof(*this));
    for (unsigned int index = 0; index < 5; ++index)
    {
        AnimationFileView *file = g_StageSpellOverlayFile;
        if (g_MainRuntime.flags & 0x8000)
        {
            EnterCriticalSection(&g_MainRuntime.criticalSections[9]);
            ++g_MainRuntime.criticalDepth[9];
        }
        AnimationVmView *vm = AllocateSceneAnimationVm();
        vm->flags.value |= 0x40000000;
        vm->persistent020 = 22;
        InitializeSceneAnimationVm(vm, file, 0x44 + index);
        AnimationVmId id = PublishSceneAnimationVm(vm);
        if (g_MainRuntime.flags & 0x8000)
        {
            LeaveCriticalSection(&g_MainRuntime.criticalSections[9]);
            --g_MainRuntime.criticalDepth[9];
        }
        lineIds[index] = id;
        AnimationRenderer *renderer = reinterpret_cast<AnimationRenderer *>(g_RenderBatch);
        reinterpret_cast<unsigned char *>(FindEndingVm(renderer, lineIds[index]))[0x41c] = 0x10;
        reinterpret_cast<unsigned char *>(FindEndingVm(renderer, lineIds[index]))[0x41d] = 0x10;
        FindEndingVm(renderer, lineIds[index])->flags2 |= 2;
    }
    script = input;
    timers[0].SetFrame(-1);
    timers[1].SetFrame(-1);
    timers[2].SetFrame(-1);
    flags |= 1;
    color = 0x00ffffff;
}

// 0x40EA90..0x40EB41: stop the worker before marking all five VM trees;
// the actual ThreadInf member destructor stops it again on member teardown.
EndingTextPlayerView::~EndingTextPlayerView()
{
    StopRuntimeThread(reinterpret_cast<RuntimeThreadView *>(&worker));
    AnimationRenderer *renderer = reinterpret_cast<AnimationRenderer *>(g_RenderBatch);
    for (unsigned int index = 0; index < 5; ++index)
    {
        AnimationVmView *vm = LookupEndingVm(renderer, lineIds[index]);
        if (vm)
        {
            vm->flags.value |= 0x04000000;
            if (!vm->drawNode.previous)
                for (AnimationVmNode *node = vm->drawNode.next; node; node = node->next)
                    node->vm->flags.value |= 0x04000000;
        }
        lineIds[index].value = 0;
    }
}
