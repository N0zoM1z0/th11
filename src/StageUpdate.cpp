#include "StageUpdate.hpp"
#include "AngleMath.hpp"
#include "MainRuntime.hpp"
#include <math.h>
#include <string.h>

namespace
{
inline double ColumnWaveStep() { return static_cast<double>(0.6981317400932312f); }
inline double RowWaveStep() { return static_cast<double>(1.2566370964050293f); }
inline double PhaseXStep() { return static_cast<double>(0.04908738657832146f); }
inline double PhaseYStep() { return static_cast<double>(0.039269909262657166f); }
inline double QuarterTurn() { return static_cast<double>(1.5707963705062866f); }
inline double Pi() { return static_cast<double>(3.1415927410125732f); }
}

static __forceinline StageMeshView *StageMesh(StageResourceView *self)
{
    return reinterpret_cast<StageMeshView *>(self->bindings);
}

// Each row starts with a fresh binding read, after the preceding row's
// mesh work and angle update. Preserve that read independently of the
// outer row-limit test.
static __forceinline StageMeshView *ReloadStageMesh(StageResourceView *self)
{
    return reinterpret_cast<StageMeshView *>(static_cast<volatile StageResourceView *>(self)->bindings);
}

static __forceinline void AddStageDisplacement(RenderVertex *vertex, const CameraVector &displacement)
{
    const volatile float &x = vertex->x;
    const volatile float &y = vertex->y;
    vertex->x = x + displacement.x;
    vertex->y = y + displacement.y;
}

static __forceinline float StageSine(float angle)
{
    return static_cast<float>(sin(static_cast<double>(angle)));
}

// Traverse the stage's signed object and primitive streams using an explicit
// owner pointer. The original private EBX entry is represented as ordinary
// C++ rather than a naked register-dependent function.
int __fastcall UpdateStageObjects(StageResourceView *self)
{
    int objectIndex = 0;
    while (objectIndex < self->data->objectCount)
    {
        StageObjectView *object =
            reinterpret_cast<StageObjectView *>(self->objects[objectIndex]);
        if (object->flags & 1)
        {
            StagePrimitiveView *primitive = reinterpret_cast<StagePrimitiveView *>(
                reinterpret_cast<unsigned char *>(object) + sizeof(StageObjectView));
            int liveVmCount = 0;
            while (primitive->kind >= 0)
            {
                int vmIndex = primitive->vmIndex;
                AnimationVmView *vm = reinterpret_cast<AnimationVmView *>(
                    reinterpret_cast<unsigned char *>(self->vms) +
                    vmIndex * static_cast<int>(sizeof(AnimationVmView)));
                ExecuteAnimationVm(vm);
                if (vm->instruction)
                    ++liveVmCount;
                primitive = reinterpret_cast<StagePrimitiveView *>(
                    reinterpret_cast<unsigned char *>(primitive) + primitive->byteSize);
            }
            if (!liveVmCount)
                object->flags = static_cast<unsigned char>(object->flags & 0xfe);
        }
        ++objectIndex;
    }
    return 0;
}

int __fastcall UpdateStage(StageResourceView *self)
{
    if (self->flags2ff0 & 8)
        return 1;
    if (self->flags2ff0 & 4)
    {
        if (self->timer2ff4.current >= 60)
            return 1;
    }

    self->camera.view.offsetX = 0.0f;
    self->camera.view.offsetY = 0.0f;
    CameraVector cameraOffset = {0.0f, 0.0f, 0.0f};
    self->camera.updateOffset = cameraOffset;
    D3DXVec3Normalize(reinterpret_cast<CameraVector *>(self->camera.view.unknown024),
        &self->camera.view.targetOffset);
    self->tint = 0x00808080;
    if (!(self->flags2ff0 & 4) || self->timer2ff4.current < 30)
    {
        UpdateStageObjects(self);
        ExecuteStageScript(self);
        StageEmbeddedVm *vm = self->vms180;
        for (int i = 0; i < 8; ++i, ++vm)
            ExecuteAnimationVm(reinterpret_cast<AnimationVmView *>(vm));
        if (self->accent)
        {
            float scale = g_AnimationTimeScale;
            g_AnimationTimeScale = 1.0f;
            ExecuteAnimationVm(reinterpret_cast<AnimationVmView *>(&self->vms2348[0]));
            ExecuteAnimationVm(reinterpret_cast<AnimationVmView *>(&self->vms2348[1]));
            ExecuteAnimationVm(reinterpret_cast<AnimationVmView *>(&self->vms2348[2]));
            g_AnimationTimeScale = scale;
        }
    }
    self->accent = 0;
    *reinterpret_cast<StageCameraView *>(reinterpret_cast<unsigned char *>(&g_MainRuntime) + 0x434) = self->camera;
    if (self->bindings)
    {
        CameraVector displacement;
        CameraVector *position = StageMesh(self)->positions;
        RenderVertex *vertex = 0;
        int column = 0;
        float phaseX;
        float phaseY;
        memcpy(&phaseX, &self->phaseX, sizeof(phaseX));
        memcpy(&phaseY, &self->phaseY, sizeof(phaseY));
        if (self->distortionMode == 1)
        {
            ResetStageMesh(StageMesh(self), -192.0f, 0.0f, 384.0f, 448.0f);
            int row = 0;
            vertex = StageMesh(self)->vertices;
            if (row < StageMesh(self)->rows)
            {
                do
                {
                    column = 0;
                    if (column < ReloadStageMesh(self)->columns)
                    {
                        float offsetY = static_cast<float>(StageSine(phaseY) * 12.0);
                        do
                        {
                            reinterpret_cast<unsigned char *>(&vertex->color)[3] = 0xc0;
                            displacement.x = static_cast<float>(StageSine(phaseX) * 12.0);
                            displacement.y = offsetY;
                            if (row && column && row != StageMesh(self)->rows - 1 && column != StageMesh(self)->columns - 1)
                            {
                                AddStageDisplacement(vertex, displacement);
                                vertex->z = 0.0f;
                                position->z = 0.0f;
                            }
                            phaseX = NormalizeAngle(static_cast<float>(phaseX + ColumnWaveStep()));
                            ++position;
                            ++vertex;
                            ++column;
                        } while (column < StageMesh(self)->columns);
                    }
                    phaseY = NormalizeAngle(static_cast<float>(phaseY - RowWaveStep()));
                    ++row;
                } while (row < StageMesh(self)->rows);
            }
            self->phaseX = NormalizeAngle(static_cast<float>(self->phaseX + PhaseXStep()));
            self->phaseY = NormalizeAngle(static_cast<float>(self->phaseY + PhaseYStep()));
        }
        else if (self->distortionMode == 2)
        {
            float radius = self->radius;
            if (self->radius > self->minimumRadius)
                self->radius = static_cast<float>(self->radius - 2.0);
            float diameter = static_cast<float>(radius * 2.0);
            ResetStageMesh(StageMesh(self), -radius, static_cast<float>(224.0 - radius), diameter, diameter);
            int row = 0;
            vertex = StageMesh(self)->vertices;
            for (; row < StageMesh(self)->rows; ++row)
            {
                column = 0;
                if (column < ReloadStageMesh(self)->columns)
                {
                    double radiusSquared = radius * radius;
                    do
                    {
                        cameraOffset.x = static_cast<float>(position->x - 224.0);
                        cameraOffset.y = static_cast<float>(position->y - 240.0);
                        // The unnormalized Z difference carries across vertices and rows.
                        cameraOffset.z = position->z - cameraOffset.z;
                        displacement = cameraOffset;
                        float distance = cameraOffset.x * cameraOffset.x + cameraOffset.y * cameraOffset.y;
                        float remaining = static_cast<float>(radiusSquared - distance);
                        if (remaining >= 0.0f)
                        {
                            float factor = static_cast<float>(remaining / radiusSquared);
                            vertex->color = 0xffffffff;
                            reinterpret_cast<unsigned char *>(&vertex->color)[3] = 0x60;
                            reinterpret_cast<unsigned char *>(&vertex->color)[2] = static_cast<unsigned char>(static_cast<int>(255.0 - (255 - reinterpret_cast<unsigned char *>(&vertex->color)[2]) * factor));
                            reinterpret_cast<unsigned char *>(&vertex->color)[1] = static_cast<unsigned char>(static_cast<int>(255.0 - (255 - reinterpret_cast<unsigned char *>(&vertex->color)[1]) * factor));
                            reinterpret_cast<unsigned char *>(&vertex->color)[0] = static_cast<unsigned char>(static_cast<int>(255.0 - (255 - reinterpret_cast<unsigned char *>(&vertex->color)[0]) * factor));
                            float magnitude = static_cast<float>(factor * 32.0);
                            D3DXVec3Normalize(&displacement, &displacement);
                            displacement.x *= magnitude;
                            displacement.y *= magnitude;
                            displacement.z *= magnitude;
                            displacement.x = static_cast<float>(StageSine(phaseX) * factor * 8.0 + displacement.x);
                            displacement.y = static_cast<float>(StageSine(phaseY) * factor * 8.0 + displacement.y);
                            AddStageDisplacement(vertex, displacement);
                            vertex->z = 0.0f;
                            position->z = 0.0f;
                        }
                        else
                            reinterpret_cast<unsigned char *>(&vertex->color)[3] = 0;
                        phaseX = NormalizeAngle(static_cast<float>(phaseX + QuarterTurn()));
                        phaseY = NormalizeAngle(static_cast<float>(phaseY - ColumnWaveStep()));
                        ++position;
                        ++vertex;
                        ++column;
                    } while (column < StageMesh(self)->columns);
                }
            }
            self->phaseX = NormalizeAngle(static_cast<float>(self->phaseX + PhaseXStep()));
            float random = static_cast<float>(static_cast<float>(RandomNext32(&g_TextRandomState)) *
                (1.0 / 4294967296.0));
            const double step = static_cast<float>(random * Pi() / 40.0 + PhaseYStep());
            self->phaseY = NormalizeAngle(static_cast<float>(step + self->phaseY));
        }
    }
    self->reset300c = static_cast<int>(static_cast<unsigned int>(self->reset300c) + 1);
    return 1;
}
