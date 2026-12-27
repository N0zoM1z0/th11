#include "StageAuxiliary.hpp"
#include "StageMesh.hpp"
#include "SecondaryPlayerController.hpp"
#include "SecondaryActorRuntime.hpp"
#include <new>

// These are real, independently bounded TH11 functions; the original
// compiler's private register allocations are not source-level ABIs.
extern SecondaryPlayerControllerView *g_SecondaryPlayerControllerInstance;
void __stdcall EndSecondarySpecialState(int value);
int __stdcall UpdateStageAuxiliaryMode2Effect(StageAuxiliaryView *self);

// Full original 0x407D10..0x407FA8, including radial screen-space distortion,
// the mode-specific cleanup, and the VM/player position publication.
namespace
{
inline CameraVector *Mode2Difference(CameraVector *output, const CameraVector &left, const CameraVector &right)
{
    output->x = left.x - right.x;
    output->y = left.y - right.y;
    output->z = left.z - right.z;
    return output;
}
inline void Mode2Scale(CameraVector &value, float scale)
{
    value.x = value.x * scale;
    value.y = value.y * scale;
    value.z = value.z * scale;
}
}

int __stdcall UpdateSecondarySpecialMode2(StageAuxiliaryView *self)
{
    CameraVector direction;
    AnimationVmView *vm = FindAnimationVmById(
        g_RenderBatch, reinterpret_cast<AnimationVmId &>(self->animationId040));
    if (!vm)
        self->animationId040 = 0;
    EndSecondarySpecialState(40);

    if (!vm)
    {
        VmBindingBlockView *block = self->bindings;
        if (block)
        {
            ReleaseVmBindingBlock(block);
            operator delete(block);
        }
        self->bindings = 0;
        return -1;
    }

    const CameraVector &playerPosition = g_SecondaryPlayerControllerInstance->position;
    self->origin = playerPosition;
    PositionSecondaryAnimationVm(vm, &playerPosition);
    UpdateStageAuxiliaryMode2Effect(self);

    const float vmRadius = vm->scale.y;
    self->radius = vmRadius;
    StageMeshView *mesh = reinterpret_cast<StageMeshView *>(self->bindings);
    CameraVector *position = mesh->positions;

    // The native x87 owner computes radius + 0.5*radius before rounding to
    // float, then builds a square whose side is twice that radius plus 40.
    float radius = static_cast<float>(static_cast<double>(vmRadius) * 0.5 + vmRadius);
    CameraVector center = {
        static_cast<float>(static_cast<double>(self->origin.x) + 32.0 + 192.0),
        static_cast<float>(static_cast<double>(self->origin.y) + 16.0),
        self->origin.z
    };
    float diameter = static_cast<float>(2.0 * radius + 40.0);
    float left = static_cast<float>((self->origin.x - radius) - 20.0);
    float top = static_cast<float>((self->origin.y - radius) - 20.0);
    ResetStageMesh(mesh, left, top, diameter, diameter);

    RenderVertex *vertex = reinterpret_cast<StageMeshView *>(self->bindings)->vertices;
    for (int row = 0; row < reinterpret_cast<StageMeshView *>(self->bindings)->rows; ++row)
    {
        for (int column = 0; column < reinterpret_cast<StageMeshView *>(self->bindings)->columns; ++column)
        {
            const double squaredRadius = static_cast<double>(radius) * radius;
            CameraVector difference;
            Mode2Difference(&difference, *position, center);
            direction = difference;
            float remainder = static_cast<float>(squaredRadius -
                static_cast<float>(difference.x * difference.x + difference.y * difference.y));
            if (remainder >= 0.0f)
            {
                vertex->color = 0xffff4040;
                float weight = static_cast<float>(remainder / squaredRadius);
                float magnitude = static_cast<float>(weight * 64.0);
                D3DXVec3Normalize(&direction, &direction);
                Mode2Scale(direction, magnitude);
                vertex->x += direction.x;
                vertex->y += direction.y;
                vertex->z = 0.0f;
                position->z = 0.0f;
            }
            else
                reinterpret_cast<unsigned char *>(&vertex->color)[3] = 0;
            ++position;
            ++vertex;
        }
    }
    return 0;
}
