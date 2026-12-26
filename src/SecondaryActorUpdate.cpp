#include "SecondaryActorReferences.hpp"
#include "SecondaryActorRuntime.hpp"
#include "MeshEffects.hpp"
#include "RuntimeSurfaces.hpp"
#include "AngleMath.hpp"
#include <math.h>
#pragma intrinsic(sin, fabs)

extern int g_SecondaryActorGrazeValues[5];

namespace
{
// The animation slots are four-byte VM ids.
__forceinline AnimationVmId &ActorAnimationId(SecondaryActorStateView *self, int slot)
{
    return reinterpret_cast<AnimationVmId &>(self->animationIds[slot]);
}
// D3DCOLOR channel view of a mesh vertex.
struct ActorVertexColor { unsigned char b, g, r, a; };
__forceinline ActorVertexColor &VertexColor(RenderVertex *vertex)
{
    return reinterpret_cast<ActorVertexColor &>(vertex->color);
}
struct SceneOffsetCameraView
{
    unsigned char unknown000[0xf0];
    CameraVector actorOffset;
};

// Tracking compares distances rounded to the game's single-precision coordinates.
__forceinline float TrackingDistance(float x, float origin)
{
    const float difference = x - origin;
    return static_cast<float>(fabs(static_cast<double>(difference)));
}
// The tween velocity subtracts straight from the returned value. Building the
// difference through a constructor is what gives native its frame layout.
struct ActorVector : CameraVector
{
    ActorVector(float vx, float vy, float vz) { x = vx; y = vy; z = vz; }
};
__forceinline CameraVector operator-(const CameraVector &a, const CameraVector &b)
{
    return ActorVector(a.x - b.x, a.y - b.y, a.z - b.z);
}
// Bit 16 selects the left/right animation scripts and is tested as a byte.
struct ActorFlagBits { unsigned int low : 16; unsigned int directional : 1; unsigned int rest : 15; };
__forceinline void AdvanceActorTimer(StageTimerView *timer)
{
    int previous = timer->current;
    timer->previous = previous;
    if (*timer->scale > static_cast<double>(0.99f) && *timer->scale < 1.01f)
    {
        timer->current = static_cast<int>(static_cast<unsigned int>(previous) + 1);
        timer->fraction = static_cast<float>(timer->fraction + 1.0);
    }
    else
    {
        timer->fraction = *timer->scale + timer->fraction;
        timer->current = static_cast<int>(timer->fraction);
    }
}
// The vertex operand is read first in both sums.
__forceinline void AddDisplacement(RenderVertex *vertex, const CameraVector &displacement)
{
    vertex->x = vertex->x + displacement.x;
    vertex->y = vertex->y + displacement.y;
}
__forceinline void SetVectorLength(CameraVector &v, float length)
{
    D3DXVec3Normalize(&v, &v);
    v.x *= length;
    v.y *= length;
    v.z *= length;
}
}

int __stdcall UpdateSecondaryActorState(SecondaryActorStateView *self)
{
    if (self->flags & 0x4000) return 0;
    self->flags |= 0x4000;
    self->snapshot = self->world;
    SecondaryVector2 pair;
    if (self->pairTweens[0].duration)
    {
        StepSecondaryPairTween(&pair, &self->pairTweens[0]);
        if (!(self->local.flags & 1)) self->local.angle = NormalizeAngle(pair.x);
        self->local.speed = pair.y;
    }
    if (self->pairTweens[2].duration)
    {
        StepSecondaryPairTween(&pair, &self->pairTweens[2]);
        self->local.radius = pair.x;
        self->local.radialVelocity = pair.y;
    }
    if (self->pairTweens[1].duration)
    {
        StepSecondaryPairTween(&pair, &self->pairTweens[1]);
        if (!(self->offset.flags & 1)) self->offset.angle = NormalizeAngle(pair.x);
        self->offset.speed = pair.y;
    }
    if (self->pairTweens[3].duration)
    {
        StepSecondaryPairTween(&pair, &self->pairTweens[3]);
        self->offset.radius = pair.x;
        self->offset.radialVelocity = pair.y;
    }
    if (self->localTween.duration)
    {
        self->local.velocity = self->localTween.Step() - self->local.position;
    }
    else AdvanceSecondaryMotion(&self->local);
    if (self->offsetTween.duration)
    {
        self->offset.velocity = self->offsetTween.Step() - self->offset.position;
    }
    else AdvanceSecondaryMotion(&self->offset);
    ComposeSecondaryMotion(&self->local);
    if (self->flags & 0x400000)
    {
        const RuntimeSurfaceOwnerView &runtime = reinterpret_cast<const RuntimeSurfaceOwnerView &>(g_MainRuntime);
        const CameraVector &offset = reinterpret_cast<const SceneOffsetCameraView &>(runtime.cameras[0]).actorOffset;
        CameraVector &position = self->offset.position;
        position.x = position.x + offset.x;
        position.y = position.y + offset.y;
        position.z = offset.z + position.z;
    }
    ComposeSecondaryMotion(&self->offset);
    UpdateSecondaryActorPosition(self);
    double halfWidth = self->hitWidth * 0.5;
    if (self->world.position.x + halfWidth < -192.0 || self->world.position.x - halfWidth > 192.0)
    {
        if ((self->flags & 0x1000) && !(self->flags & 4)) return -1;
    }
    else
    {
        double halfHeight = self->hitHeight * 0.5;
        if (self->world.position.y + halfHeight < 0.0 || self->world.position.y - halfHeight > 448.0)
        {
            if ((self->flags & 0x1000) && !(self->flags & 8)) return -1;
        }
        else self->flags |= 0x1000;
    }
    if (self->flags & 0x1000000)
    {
        if (SecondaryActorEnemy()->active && !(self->flags & 0x2000000))
        {
            self->scriptBase = self->script1584;
            ChangeSecondaryAnimationScript(&self->animationIds[0], self->script1584);
            self->flags |= 0x2000001;
        }
        else if (!SecondaryActorEnemy()->active && (self->flags & 0x2000000))
        {
            self->scriptBase = self->script1588;
            ChangeSecondaryAnimationScript(&self->animationIds[0], self->script1588);
            self->flags &= ~0x2000001u;
        }
    }
    float speed = *self->frame.scale;
    if (UpdateSecondaryScripts(self->owner, speed)) return -1;
    if (self->hook1630 && self->hook1630(self)) return -1;
    if ((self->flags & 0x80000) && !(self->flags & 0x20))
    {
        SecondaryActorSpellView *spell = SecondaryActorSpell();
        if ((spell->flags & 1) && spell->phase >= 0xa5 && spell->phase <= 0xae &&
            SecondaryActorEnemy()->active && !(g_SecondaryActorReferences->flags & 4))
        {
            if (!ValidateSecondaryAnimationId(&self->animationIds[9]))
                self->animationIds[9] = CreateAnimationVmId(SecondaryActorFile(0x48), 0x15, 9).value;
            PositionSecondaryAnimation(ActorAnimationId(self, 9), &self->world.position);
            self->extentY = self->extentX = 192.0f;
        }
        else if (ValidateSecondaryAnimationId(&self->animationIds[9]))
        {
            SignalSecondaryAnimation(&self->animationIds[9]);
            self->animationIds[9] = 0;
            self->extentY = self->extentX = 48.0f;
        }
    }
    self->flags &= ~0x20000u;
    if (!(self->flags & 0x21))
    {
        int damage = self->hook1634 ? self->hook1634(self) :
            SampleSecondaryActorDamage(&self->world.position, &self->extentX);
        int mode = g_SecondaryActorReferences->damageMode;
        if (mode == 2 || mode == 0) damage /= 5;
        SecondaryActorSpellView *spell = SecondaryActorSpell();
        unsigned int active = spell->flags & 1;
        if ((spell->flags & 1) && spell->phase >= 0x9e && spell->phase <= 0xa1 &&
            (SecondaryActorEnemy()->active || SecondaryActorReferenceStatus()) &&
            !(g_SecondaryActorReferences->flags & 4)) damage /= 5;
        if (active && SecondaryActorSpell()->phase >= 0xa5 && SecondaryActorSpell()->phase <= 0xae &&
            SecondaryActorEnemy()->active && !(g_SecondaryActorReferences->flags & 4)) damage = 0;
        if (damage)
        {
            if (SecondaryGlobalStatusBits()) damage /= 7;
            if (!(self->flags & 0x10) && self->timer1558.current <= 0)
                self->counter.Subtract(damage);
            const char *name = SelectSecondaryActorTransition(self->owner);
            if (name)
            {
                SetStageTimer(&self->frame, 0);
                ReleaseSecondaryAuxiliaryThreads(self->owner);
                ResetSecondaryMainThread(self->owner);
                SecondaryActorManagerView *owner = self->owner;
                owner->current->instruction = FindSecondarySubroutine(owner->program, name);
                owner->current->time = 0.0f;
                float speed = *self->frame.scale;
                if (UpdateSecondaryScripts(self->owner, speed)) return -1;
            }
            if ((self->counter.value <= 0) & !(self->flags & 0x80))
            {
                AddSecondaryActorScore(self->unknown14ec);
                if (FinishSecondaryActorEffect(self->owner)) return 1;
            }
            self->flags |= 0x20000;
        }
    }
    const char *name = SelectSecondaryActorTransition(self->owner);
    if (name)
    {
        SetStageTimer(&self->frame, 0);
        ReleaseSecondaryAuxiliaryThreads(self->owner);
        ResetSecondaryMainThread(self->owner);
        SecondaryActorManagerView *owner = self->owner;
        owner->current->instruction = FindSecondarySubroutine(owner->program, name);
        owner->current->time = 0.0f;
    }
    if (!(self->flags & 0x22) && self->timer156c.current <= 0 && !(self->flags & 0x400000))
    {
        if (self->hook1638) self->hook1638(self);
        else
        {
            int result = CheckSecondaryActorCollision(&self->world.position,
                static_cast<float>(self->extentZ * 0.5));
            if ((self->flags & 0x200) && result == 2 && self->frame.current % 3 == 0)
            {
                IncrementSecondaryCollisionCount();
                g_SecondaryActorFiles->file->CreatePositionedVmId(
                    &g_SecondaryActorReferences->position, 0x9c, 0x16);
                AddSecondaryCollisionValue(g_SecondaryActorGrazeValues[g_SecondaryActorDifficulty]);
                QueueSecondaryActorSound(0x1c, g_SecondaryActorReferences->position.x);
            }
        }
    }
    if (reinterpret_cast<const ActorFlagBits &>(self->flags).directional)
    {
        int direction;
        int script = 0;
        if (self->world.velocity.x < static_cast<double>(-0.1f)) direction = -1;
        else if (self->world.velocity.x > static_cast<double>(0.1f)) direction = 1;
        else direction = 0;
        if (self->direction != direction)
        {
            switch (self->direction)
            {
            case -1: script = direction ? 2 : 3; break;
            case 0: script = direction == -1 ? 1 : 2; break;
            case 1: script = direction ? 1 : 4; break;
            }
            AnimationVmId *mainId = &ActorAnimationId(self, 0);
            AnimationFileView *file = ClearMissingAnimationId(&mainId->value)->file;
            self->direction = direction;
            ReleaseSecondaryAnimation(*mainId);
            mainId->value = 0;
            *mainId = CreateAnimationVmId(file,
                static_cast<int>(static_cast<unsigned int>(self->scriptBase) + script), 7);
        }
    }
    AnimationVmId *id = reinterpret_cast<AnimationVmId *>(&self->animationIds[0]);
    if (!(self->flags & 0x400000))
    {
        for (int i = 0; i < 8; ++i, ++id)
        {
            AnimationVmView *vm = FindAnimationVmById(g_RenderBatch, *id);
            if (!vm) id->value = 0;
            else
            {
                PositionSecondaryAnimationVm(vm, &self->world.position);
                if (vm->flags.value & 0x8000000)
                {
                    reinterpret_cast<SecondaryActorAnimationView *>(vm)->angle = self->world.angle;
                    vm->flags.value |= 4;
                }
            }
        }
    }
    else
        for (int i = 0; i < 8; ++i, ++id)
            PositionSecondaryAnimationRaw(*id, &self->world.position);
    if (!(self->flags & 0x21) && !(self->flags & 0xc00000))
    {
        SecondaryActorReferencesView *references = g_SecondaryActorReferences;
        if (!references->tracked ||
            TrackingDistance(references->tracked->state.world.position.x, references->position.x) <
                TrackingDistance(self->world.position.x, references->position.x))
        {
            TrackSecondaryActor(self->owner);
            references->trackingLocked = 1;
        }
    }
    AnimationVmView *vm = FindAnimationVmById(g_RenderBatch, ActorAnimationId(self, 0));
    if (!vm) ActorAnimationId(self, 0) = 0;
    else if (!self->flashFrames)
    {
        SecondaryActorAnimationView *animation = reinterpret_cast<SecondaryActorAnimationView *>(vm);
        if (self->flags & 0x8000000)
        {
            if (self->frame.current % 4 == 0)
            {
                vm->flags.value |= 0x8000;
                animation->color = 0xffff00ff;
            }
            else vm->flags.value &= ~0x8000u;
        }
        if (self->flags & 0x20000)
        {
            vm->flags.value |= 0x8000;
            animation->color = 0xff0000ff;
            self->flashFrames = 4;
            SecondaryActorSpellView *spell = SecondaryActorSpell();
            if ((self->flags & 0x4080000) && (!(spell->flags & 1) || !(spell->flags & 8)) &&
                (((spell->flags & 1) && self->owner->state.counter.unknown008 < 200) ||
                 (!(spell->flags & 1) && self->owner->state.counter.unknown008 < 900)))
                QueueSecondaryActorSound(0x23, self->world.position.x);
            else QueueSecondaryActorSound(0x13, self->world.position.x);
        }
        else if (self->frame.current % 4 == 0)
        {
            if (self->flags & 0x4080000)
            {
                SecondaryActorSpellView *spell = SecondaryActorSpell();
                if ((!(spell->flags & 1) || !(spell->flags & 8)) &&
                    (((spell->flags & 1) && self->owner->state.counter.unknown008 < 100) ||
                     (!(spell->flags & 1) && self->owner->state.counter.unknown008 < 500)))
                {
                    vm->flags.value |= 0x8000;
                    animation->color = 0xff0000ff;
                }
            }
        }
        else vm->flags.value &= ~0x8000u;
    }
    else
    {
        vm->flags.value &= ~0x8000u;
        if (self->flags & 0x80000) g_SecondaryActorHud->flags &= ~0x8000u;
        self->flashFrames = static_cast<int>(static_cast<unsigned int>(self->flashFrames) - 1);
    }
    if (self->mesh)
    {
        float radius = self->meshProgress;
        CameraVector *point = self->mesh->positions;
        float phaseX, phaseY;
        memcpy(&phaseX, &self->meshPhaseX, sizeof(phaseX));
        memcpy(&phaseY, &self->meshPhaseY, sizeof(phaseY));
        float amplitude = SecondaryActorSpell()->phase == 0xad ? 1.0f : 8.0f;
        if (self->meshProgress < self->meshLimit)
            self->meshProgress = static_cast<float>(self->meshProgress + 2.0);
        unsigned char alpha = 255;
        if (self->meshProgress < 32.0f) alpha = 0;
        else if (self->meshProgress < 64.0f)
            alpha = static_cast<unsigned char>(static_cast<int>(
                (self->meshProgress - 32.0) * 255.0 * 0.03125));
        const CameraVector &position = self->world.position;
        CameraVector center = position;
        float extent = static_cast<float>(radius * 2.0 + 40.0);
        ResetStageMesh(self->mesh, static_cast<float>((center.x - radius) - 20.0),
            static_cast<float>((center.y - radius) - 20.0), extent, extent);
        center.x = static_cast<float>(position.x + 32.0 + 192.0);
        center.y = static_cast<float>(position.y + 16.0);
        center.z = position.z;
        RenderVertex *vertex = self->mesh->vertices;
        CameraVector displacement, delta;
        for (int row = 0; row < self->mesh->rows; ++row)
        {
            for (int column = 0; column < self->mesh->columns; ++column, ++point, ++vertex)
            {
                double squaredRadius = static_cast<double>(radius) * radius;
                displacement.x = point->x - center.x;
                displacement.y = point->y - center.y;
                displacement.z = point->z - center.z;
                delta = displacement;
                float factor = displacement.x * displacement.x + displacement.y * displacement.y;
                factor = static_cast<float>(squaredRadius - factor);
                if (factor >= 0.0f)
                {
                    factor = static_cast<float>(factor / squaredRadius);
                    vertex->color = self->meshColor;
                    VertexColor(vertex).r = static_cast<unsigned char>(static_cast<int>(255.0 - factor * (255 - VertexColor(vertex).r)));
                    VertexColor(vertex).g = static_cast<unsigned char>(static_cast<int>(255.0 - (255 - VertexColor(vertex).g) * factor));
                    VertexColor(vertex).b = static_cast<unsigned char>(static_cast<int>(255.0 - (255 - VertexColor(vertex).b) * factor));
                    if (SecondaryActorSpell()->phase == 0xad)
                    {
                        VertexColor(vertex).a = static_cast<unsigned char>(static_cast<int>(alpha * factor));
                        SetVectorLength(delta, static_cast<float>(factor * 4.0));
                    }
                    else
                    {
                        VertexColor(vertex).a = 255;
                        SetVectorLength(delta, static_cast<float>(factor * 32.0));
                    }
                    delta.x = static_cast<float>(sin(static_cast<double>(phaseX))) * factor * amplitude + delta.x;
                    delta.y = static_cast<float>(sin(static_cast<double>(phaseY))) * factor * amplitude + delta.y;
                    AddDisplacement(vertex, delta);
                    vertex->z = 0.0f;
                    point->z = 0.0f;
                }
                else VertexColor(vertex).a = 0;
                phaseX = NormalizeAngle(static_cast<float>(phaseX + 0.09817477315664291));
                phaseY = NormalizeAngle(static_cast<float>(phaseY - 0.04908738657832146));
            }
        }
        self->meshPhaseX = NormalizeAngle(static_cast<float>(self->meshPhaseX + 0.19634954631328583));
        self->meshPhaseY = NormalizeAngle(static_cast<float>(self->meshPhaseY + 0.09817477315664291));
    }
    if (self->timer1558.current > 0) OffsetSecondaryTimer(&self->timer1558, -1.0f);
    if (self->timer156c.current > 0) OffsetSecondaryTimer(&self->timer156c, -1.0f);
    AdvanceActorTimer(&self->frame);
    return 0;
}
