#include "StageAuxiliary.hpp"
#include "StageMesh.hpp"
#include "Random.hpp"
#include "SecondaryActorRuntime.hpp"
#include <new>

// The 212-byte game-specific collision/effect postpass at 0x406F90 has its
// own separate owner. Its private register ABI is not declared in C++.
int __stdcall UpdateStageAuxiliaryMode3Effect(StageAuxiliaryView *self);

namespace
{
// The target uses FILD of the random 32-bit integer, adds 2^32 for a
// negative signed sample, then computes (2 * sample/2^32 - 1) before
// rounding once to float. A second float store rounds the 8x jitter.
static __forceinline float NextMeshUnit()
{
    const unsigned int sample = RandomNext32(&g_TextRandomState);
    const float centered = static_cast<float>(
        static_cast<float>(sample) * (2.0 / 4294967296.0) - 1.0);
    return centered;
}
}

// Native 0x406D10..0x406E73 (356 bytes): live-VM gate, two independently
// jittered adjacent rows in the mesh, then a separate collision postpass.
int __stdcall UpdateSecondarySpecialMode3(StageAuxiliaryView *self)
{
    unsigned int *id = &self->animationId040;
    AnimationVmView *vm = FindAnimationVmById(g_RenderBatch, AnimationVmId(*id));
    int column = 0;
    if (!vm)
    {
        *id = reinterpret_cast<unsigned int>(vm);
        return -1;
    }

    if (self->timer014.current > 90)
    {
        SignalSecondaryAnimation(id);
        VmBindingBlockView *block = self->bindings;
        if (block)
        {
            ReleaseVmBindingBlock(block);
            operator delete(block);
        }
        self->bindings = 0;
        return -1;
    }

    StageMeshView *mesh = reinterpret_cast<StageMeshView *>(self->bindings);
    RenderVertex *vertex = mesh->vertices;
    for (; column < reinterpret_cast<StageMeshView *>(self->bindings)->columns - 1; ++column, ++vertex)
    {
        float offset = NextMeshUnit();
        mesh = reinterpret_cast<StageMeshView *>(self->bindings);
        int count = mesh->columns;
        const CameraVector *source = mesh->positions;
        offset = static_cast<float>(static_cast<const volatile float &>(offset) * 8.0);
        vertex[count].x = static_cast<float>(source[count + column].x + static_cast<const volatile float &>(offset));

        offset = NextMeshUnit();
        mesh = reinterpret_cast<StageMeshView *>(self->bindings);
        count = mesh->columns;
        source = mesh->positions;
        offset = static_cast<float>(static_cast<const volatile float &>(offset) * 8.0);
        vertex[2 * count].x = static_cast<float>(source[2 * count + column].x + static_cast<const volatile float &>(offset));
    }
    UpdateStageAuxiliaryMode3Effect(self);
    return 0;
}
