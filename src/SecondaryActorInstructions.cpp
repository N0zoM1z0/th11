#include "SecondaryActorInstructionRecords.hpp"
#include "SecondaryEmitterFileView.hpp"
#include "DirectPositionAnimationFileView.hpp"
#include "RuntimeGameHelpers.hpp"
#include "AnimationExecution.hpp"
#include "SecondaryHostLookup.hpp"
#include "MenuPartnerSelection.hpp"
#include "PauseContinueMenu.hpp"
#include "Bullet.hpp"
#include "Laser.hpp"
#include "SecondaryHostMiscLeaves.hpp"
#include "SecondaryHud.hpp"
#include "SecondaryDialogueLifetime.hpp"
#include "SmollScoreRuntime.hpp"
#include "StageScript.hpp"
#include "SecondaryStageProgress.hpp"

void __stdcall FinishSecondarySpellStage();
int __stdcall UpdateSceneProjectileBoundaryEffects(int effects);
void __cdecl ClearSecondaryDialogueActors();
using namespace SecondaryHostInstructions;

namespace SecondaryHostMotionOperands
{
extern const double Missing;
extern const double HalfPi;
extern const double Pi;
extern const double TwoPi;
}


// The host bullet-effects and circular-sampling owners use this same
// two-float member at 0x4197B0, not the separate SecondaryVector2 polar copy.
struct SecondaryHostBulletPolarVector
{
    float x, y;
    void SetPolar(float angle, float magnitude);
};

// Its only call uses the dispatcher's private LTCG register convention.
inline __declspec(noinline) void __stdcall ResetSecondaryHostVector(CameraVector *position)
{
    *position = g_AnimationExecutionZero;
}

namespace
{
namespace DispatcherOperands
{
__forceinline bool Present(float value)
{
    return value > SecondaryHostMotionOperands::Missing;
}
__forceinline float MirroredAngle(float value)
{
    float difference = static_cast<float>(value - SecondaryHostMotionOperands::HalfPi);
    float wrapped = NormalizeAngle(difference);
    difference = static_cast<float>(SecondaryHostMotionOperands::HalfPi - wrapped);
    return NormalizeAngle(difference);
}

__forceinline float Real(SecondaryActorStateView *self, int index)
{
    SecondaryActorManagerView *manager = self->owner;
    return ReadSecondaryFloatArgument(manager->current, index);
}
__forceinline int Integer(SecondaryActorStateView *self, int index)
{
    SecondaryActorManagerView *manager = self->owner;
    return ReadSecondaryIntArgument(manager->current, index);
}
}

__forceinline int SpawnInteger(SecondaryActorStateView *self, SecondaryInstruction *instruction,
    int words, int operand)
{
    return ReadSecondaryHostIntegerValue(self, operand, SpawnPayload(instruction)[words + operand - 1].integer);
}

__forceinline SecondaryHostRecord &RelativeHostRecord(unsigned char *recordBase)
{
    return reinterpret_cast<SecondaryActorRecord *>(recordBase + offsetof(SecondaryActorStateView, records))->parameters;
}

__forceinline void StoreRankedSpeed(SecondaryActorStateView *self, int index, int first)
{
    SecondaryActorManagerView *manager = self->owner;
    self->records[index].parameters.speed = ReadSecondaryFloatArgument(manager->current, first);
    manager = self->owner;
    self->records[index].parameters.speed2 = ReadSecondaryFloatArgument(manager->current, first + 1);
}

__forceinline void StoreLowerRankedSpeed(SecondaryActorStateView *self, int index, int rank, int threshold)
{
    if (rank >= threshold) StoreRankedSpeed(self, index, 3);
    else StoreRankedSpeed(self, index, 1);
}

__forceinline void StoreRankedCount(SecondaryActorStateView *self, int recordIndex, int index)
{
    self->records[recordIndex].parameters.count0 = static_cast<short>(ReadSecondaryHostInteger(self, index));
    self->records[recordIndex].parameters.count1 = static_cast<short>(ReadSecondaryHostInteger(self, index + 1));
}

__forceinline void StoreLowerRankedCount(SecondaryActorStateView *self, int recordIndex,
    int rank, int middleThreshold)
{
    if (rank >= middleThreshold) StoreRankedCount(self, recordIndex, 3);
    else StoreRankedCount(self, recordIndex, 1);
}

__forceinline CameraVector AddPacketPosition(const CameraVector &base,
    const CameraVector &offset)
{
    CameraVector position = {base.x + offset.x, base.y + offset.y, base.z + offset.z};
    return position;
}

__forceinline void SumRecordPosition(CameraVector &value, const CameraVector &a, const CameraVector &b)
{
    value.x = a.x + b.x;
    value.y = a.y + b.y;
    value.z = a.z + b.z;
}

__forceinline void StorePacketPosition(CameraVector &output, SecondaryActorStateView *self, int index)
{
    const CameraVector &world = self->world.position;
    const CameraVector &local = RecordLocal(self, index);
    const CameraVector &offset = RecordOffset(self, index);
    if (offset.z > 0.89999997615814209)
    {
        const double &localX = local.x;
        const CameraVector position = { static_cast<float>(localX + offset.x),
            local.y + self->recordOffset[index].y, local.z + offset.z };
        output = position;
        output.z = 0.0f;
    }
    else
    {
        const CameraVector position = { world.x + self->recordLocal[index].x,
            local.y + world.y, local.z + world.z };
        output = position;
    }
}

__forceinline void StoreLinePacketPosition(CameraVector &output, SecondaryActorStateView *self, int index)
{
    const CameraVector &world = self->world.position;
    const CameraVector &local = RecordLocal(self, index);
    const CameraVector &offset = RecordOffset(self, index);
    if (offset.z > 0.89999997615814209)
    {
        const CameraVector position = { local.x + offset.x, local.y + offset.y,
            self->recordOffset[index].z + self->recordLocal[index].z };
        output = position;
        output.z = 0.0f;
    }
    else
    {
        const CameraVector position = AddPacketPosition(local, world);
        output = position;
    }
}

// The unflagged beam retains the same X input across the offset test.
__forceinline void StoreBeamPosition(CameraVector &output, SecondaryActorStateView *self, int index)
{
    const CameraVector &local = RecordLocal(self, index);
    const CameraVector &offset = RecordOffset(self, index);
    if (offset.z > 0.89999997615814209)
    {
        const CameraVector position = { self->recordLocal[index].x + offset.x,
            self->recordLocal[index].y + offset.y, local.z + offset.z };
        output = position;
        output.z = 0.0f;
    }
    else
    {
        const CameraVector position = AddPacketPosition(self->recordLocal[index], self->world.position);
        output = position;
    }
}

__forceinline void StoreFlaggedBeamPosition(CameraVector &output, SecondaryActorStateView *self, int index)
{
    const CameraVector &local = RecordLocal(self, index);
    const CameraVector &offset = RecordOffset(self, index);
    CameraVector position;
    if (offset.z > 0.89999997615814209)
    {
        position.x = self->recordLocal[index].x + offset.x;
        position.y = offset.y + local.y;
        position.z = self->recordOffset[index].z + self->recordLocal[index].z;
        output = position;
        output.z = 0.0f;
    }
    else
    {
        position = AddPacketPosition(self->recordLocal[index], self->world.position);
        output = position;
    }
}


// The emitter and its caller use the same bullet-manager singleton.
__forceinline void ClearMotionModeBits(unsigned int &offset, unsigned int &local, unsigned int mode)
{
    const unsigned int retain = ~mode;
    offset &= retain;
    local &= retain;
}

__forceinline void TranslateAxis(float &current, float delta)
{
    const double &previous = current;
    current = static_cast<float>(previous + delta);
}

__forceinline void MergeOffsetMotion(SecondaryActorStateView *self)
{
    CameraVector &position = self->offset.position;
    const float offsetX = position.x;
    SecondaryMotionView &offset = self->offset;
    self->local.position.x = offsetX + self->local.position.x;
    self->local.position.y = position.y + self->local.position.y;
    self->local.position.z = position.z + self->local.position.z;
    ResetSecondaryHostVector(&position);
    self->offset.speed = 0.0f;
    self->local.speed = 0.0f;
    memcpy(&self->offset.velocity, &g_AnimationExecutionZero, sizeof(CameraVector));
    memcpy(&self->local.velocity, &g_AnimationExecutionZero, sizeof(CameraVector));
    ClearMotionModeBits(offset.flags, self->local.flags, 1u);
    ClearMotionModeBits(offset.flags, self->local.flags, 2u);
}

__forceinline float &BulletSpawnCutoff()
{
    return *reinterpret_cast<float *>(reinterpret_cast<unsigned char *>(g_BulletManager) + 0x60);
}

__forceinline const AnimationVmId &AnimationId(const unsigned int &value)
{
    return reinterpret_cast<const AnimationVmId &>(value);
}

__forceinline void SubtractSecondaryVmTime(SecondaryActorManagerView *manager, float amount)
{
    manager->current->time -= amount;
}

__forceinline void FinishActorAnimationReplacement(SecondaryActorStateView *self,
    unsigned int *id, int slot, AnimationVmView *vm)
{
    if (slot == 0) HitDimensions(self, vm);
    if (self->flags & 0x20) HideMenuAnimationTree(AnimationId(*id));
}

__forceinline void SetLifeSlot(SecondaryActorManagerView *owner, int slot, int life,
    int limit, const char *script)
{
    owner->state.slots[slot].lifeThreshold = life;
    if (life >= 0) SetSecondaryHostSlot(owner, slot, limit, script);
}
}

int __thiscall SecondaryActorStateView::ExecuteInstruction()
{
    SecondaryActorStateView *self = this;
    SecondaryInstruction *instruction = owner->current->instruction;
    union { unsigned short bits; short selector; } opcode;
    opcode.bits = instruction->opcode;
    AnimationVmView *angleVm;
    int angleIndex;
    using DispatcherOperands::Integer;
    using DispatcherOperands::Real;
    using DispatcherOperands::Present;
    using DispatcherOperands::MirroredAngle;
    using SecondaryHostMotionOperands::Pi;
    using SecondaryHostMotionOperands::TwoPi;
    switch (opcode.selector)
    {
#include "SecondaryActorInstructionCases.inc"
    }
    return 0;
}
