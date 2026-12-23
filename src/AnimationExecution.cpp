#include "AnimationExecution.hpp"
#include "AnimationProjectedQuad.hpp"
#include "AnimationQuad.hpp"
#include "AnimationSpriteBindingFile.hpp"
#include "AnimationFan.hpp"
#include "SecondaryEmitterAnimation.hpp"

#include "AngleMath.hpp"
#include "MainRuntime.hpp"
#include <math.h>
#include <stdlib.h>
#include <string.h>

AnimationVmView *__stdcall ClearMissingAnimationId(unsigned int *id);
int __stdcall OffsetSecondaryTimer(StageTimerView *self, float amount);
void __stdcall RewindSecondaryTimer(StageTimerView *self, int frame);

__declspec(noinline) void __fastcall BuildModeQuad(AnimationVmView *vm, CameraVector *quad)
{
    switch ((vm->flags.value >> 22) & 15)
    {
    case 0:
        BuildAnimationVmQuad(vm, &quad[0], &quad[1], &quad[2], &quad[3]);
        break;
    case 1:
        BuildRotatedAnimationVmQuad(vm, &quad[0], &quad[1], &quad[2], &quad[3]);
        break;
    case 2:
    case 3:
        BuildUnroundedAnimationVmQuad(vm, &quad[0], &quad[1], &quad[2], &quad[3]);
        break;
    }
}

namespace
{
__forceinline AnimationExecutionView *State(AnimationVmView *vm)
{ return vm; }
#pragma optimize("y", on)
__forceinline RandomStateView *ExecutionRandom(AnimationVmView *vm)
{ return (vm->flags.value & 0x40000000) ? &g_AnimationSceneRandomState : &g_TextRandomState; }
__forceinline float ExecutionRuntimeFloat(unsigned int offset)
{ return *reinterpret_cast<float *>(reinterpret_cast<unsigned char *>(&g_MainRuntime) + offset); }
float __stdcall ReadAnimationFloat(AnimationVmView *vm, float encoded)
{
    AnimationExecutionView *self = State(vm);
    float randomResult;
    switch (static_cast<int>(encoded))
    {
    case 10000: return static_cast<float>(self->integerVariables[0]);
    case 10001: return static_cast<float>(self->integerVariables[1]);
    case 10002: return static_cast<float>(self->integerVariables[2]);
    case 10003: return static_cast<float>(self->integerVariables[3]);
    case 10004: return self->floatVariables[0];
    case 10005: return self->floatVariables[1];
    case 10006: return self->floatVariables[2];
    case 10007: return self->floatVariables[3];
    case 10008: return static_cast<float>(self->integer3d4);
    case 10009: return static_cast<float>(self->integer3d8);
    case 10011: randomResult = AnimationRandomUnit(ExecutionRandom(vm)); goto animation_random_result;
    case 10012: randomResult = AnimationRandomSignedUnit(ExecutionRandom(vm)); goto animation_random_result;
    case 10010:
        if (vm->flags.value & 0x40000000)
            randomResult = AnimationRandomSignedRange(&g_AnimationSceneRandomState, 3.1415927f);
        else randomResult = AnimationRandomSignedRange(&g_TextRandomState, 3.1415927f);
        goto animation_random_result;
    case 10013: return self->position.x;
    case 10014: return self->position.y;
    case 10015: return self->position.z;
    case 10016: return ExecutionRuntimeFloat(0x434);
    case 10017: return ExecutionRuntimeFloat(0x438);
    case 10018: return ExecutionRuntimeFloat(0x43c);
    case 10019: return ExecutionRuntimeFloat(0x458);
    case 10020: return ExecutionRuntimeFloat(0x45c);
    case 10021: return ExecutionRuntimeFloat(0x460);
    case 10022: return static_cast<float>(RandomNext32(ExecutionRandom(vm)));
    default: return encoded;
    }
animation_random_result:
    return randomResult;
}
int __stdcall ReadAnimationInteger(AnimationVmView *vm, int encoded)
{
    AnimationExecutionView *self = State(vm);
    switch (encoded)
    {
    case 10000: return self->integerVariables[0];
    case 10001: return self->integerVariables[1];
    case 10002: return self->integerVariables[2];
    case 10003: return self->integerVariables[3];
    case 10004: return static_cast<int>(self->floatVariables[0]);
    case 10005: return static_cast<int>(self->floatVariables[1]);
    case 10006: return static_cast<int>(self->floatVariables[2]);
    case 10007: return static_cast<int>(self->floatVariables[3]);
    case 10008: return self->integer3d4;
    case 10009: return self->integer3d8;
    case 10022: return static_cast<int>(RandomNext32(ExecutionRandom(vm)));
    default: return encoded;
    }
}
int *__stdcall AnimationIntegerDestination(AnimationVmView *vm, int *encoded)
{
    AnimationExecutionView *self = State(vm);
    switch (*encoded)
    {
    case 10000: return &self->integerVariables[0];
    case 10001: return &self->integerVariables[1];
    case 10002: return &self->integerVariables[2];
    case 10003: return &self->integerVariables[3];
    case 10008: return &self->integer3d4;
    case 10009: return &self->integer3d8;
    default: return encoded;
    }
}
#pragma optimize("y", off)
__forceinline int *Words(AnimationInstruction *instruction)
{ return reinterpret_cast<int *>(instruction + 1); }
__forceinline float *Floats(AnimationInstruction *instruction)
{ return reinterpret_cast<float *>(instruction + 1); }
__forceinline int ReadI(AnimationVmView *vm, AnimationInstruction *instruction, int index)
{
    if (instruction->variables & (1u << index))
        return ReadAnimationInteger(vm, Words(instruction)[index]);
    return Words(instruction)[index];
}
__forceinline float ReadF(AnimationVmView *vm, AnimationInstruction *instruction, int index)
{
    return (instruction->variables & (1u << index))
        ? ReadAnimationFloat(vm, Floats(instruction)[index])
        : Floats(instruction)[index];
}
__forceinline int *IntegerDestination(AnimationVmView *vm, AnimationInstruction *instruction)
{
    int *value = Words(instruction);
    return (instruction->variables & 1) ? AnimationIntegerDestination(vm, value) : value;
}
__forceinline float *FloatDestination(AnimationVmView *vm, AnimationInstruction *instruction)
{
    float *value = Floats(instruction);
    return (instruction->variables & 1) ? AnimationFloatDestination(vm, value) : value;
}
__forceinline int Add(int left, int right)
{ return static_cast<int>(static_cast<unsigned int>(left) + right); }
__forceinline int Subtract(int left, int right)
{ return static_cast<int>(static_cast<unsigned int>(left) - right); }
__forceinline int Multiply(int left, int right)
{ return static_cast<int>(static_cast<unsigned int>(left) * right); }
__forceinline unsigned char &Byte(void *self, unsigned int offset)
{ return reinterpret_cast<unsigned char *>(self)[offset]; }
__forceinline void ReplaceBits(unsigned int &flags, unsigned int value, unsigned int mask)
{ flags ^= (value ^ flags) & mask; }
// Packed flag fields written by the interpreter at VM offsets 0x404 and 0x408.
struct AnimationExecutionFlagBits
{
    unsigned int bit00 : 1;
    unsigned int bits01 : 3;
    unsigned int bits04 : 3;
    unsigned int bits07 : 4;
    unsigned int bit11 : 1;
    unsigned int bit12 : 1;
    unsigned int bit13 : 1;
    unsigned int bit14 : 1;
    unsigned int bit15 : 1;
    unsigned int bits16 : 2;
    unsigned int bits18 : 2;
    unsigned int bits20 : 2;
    unsigned int bits22 : 4;
    unsigned int bit26 : 1;
    unsigned int bit27 : 1;
    unsigned int bit28 : 1;
    unsigned int bit29 : 1;
    unsigned int bit30 : 1;
    unsigned int bit31 : 1;
};
struct AnimationExecutionFlag2Bits
{
    unsigned int bits00 : 2;
    unsigned int bit02 : 1;
    unsigned int bits03 : 29;
};
typedef char AnimationExecutionFlagBitsSize[(sizeof(AnimationExecutionFlagBits) == sizeof(AnimationVmFlags)) ? 1 : -1];
typedef char AnimationExecutionFlag2BitsSize[(sizeof(AnimationExecutionFlag2Bits) == sizeof(unsigned int)) ? 1 : -1];
__forceinline AnimationExecutionFlagBits &FlagBits(AnimationVmView *vm)
{ return reinterpret_cast<AnimationExecutionFlagBits &>(vm->flags); }
__forceinline AnimationExecutionFlag2Bits &Flag2Bits(AnimationVmView *vm)
{ return reinterpret_cast<AnimationExecutionFlag2Bits &>(vm->flags2); }
__forceinline AnimationInstruction *Next(AnimationInstruction *instruction)
{ return reinterpret_cast<AnimationInstruction *>(reinterpret_cast<unsigned char *>(instruction) + instruction->byteSize); }
__forceinline CameraVector Sum(const CameraVector &left, const CameraVector &right)
{
    CameraVector result = {left.x + right.x, left.y + right.y, left.z + right.z};
    return result;
}
__forceinline void Tick(StageTimerView *timer)
{
    int previous = timer->current;
    timer->previous = previous;
    if (*timer->scale > static_cast<double>(0.99f) && *timer->scale < 1.01f)
    {
        timer->current = Add(previous, 1);
        timer->fraction = static_cast<float>(timer->fraction + 1.0);
    }
    else
    {
        timer->fraction = *timer->scale + timer->fraction;
        timer->current = static_cast<int>(timer->fraction);
    }
}
__forceinline void ZeroControls(StageVectorTween &tween)
{
    memcpy(&tween.control1, &g_AnimationExecutionZero, sizeof(tween.control1));
    memcpy(&tween.control2, &g_AnimationExecutionZero, sizeof(tween.control2));
}
__forceinline void InlineUv(AnimationFloatPair *output, const CameraVector *point)
{
    output->x = static_cast<float>(point->x / 640.0);
    output->y = static_cast<float>(point->y / 480.0);
    if (output->x < 0.0f) output->x = 0.0f;
    if (output->y < 0.0f) output->y = 0.0f;
}
__forceinline void RestoreAnimationCheckpoint(StageTimerView saved, AnimationInstruction *resume, AnimationExecutionView *self)
{
    self->time = saved;
    self->instruction = resume;
}

__forceinline RenderVertex *EmitStripPair(AnimationExecutionView *self, RenderVertex *vertex,
    unsigned int color, float angle, float v, const AnimationFloatPair *uv)
{
    const CameraVector &position = self->position;
    const CameraVector &otherPosition = self->otherPosition;
    const CameraVector &translation = self->translation;
    vertex[0].color = color;
    vertex[0].rhw = 1.0f;
    const float spriteU = uv[0].x;
    vertex[0].u = self->uOffset + spriteU;
    vertex[0].v = v + self->vOffset;
    reinterpret_cast<AnimationExecutionPolarPoint *>(&vertex[0])->Set(angle,
        static_cast<float>(self->scale.x * 0.5 + self->scale.y));
    vertex[0].z = 0.0f;
    const CameraVector base = {position.x + otherPosition.x,
        position.y + otherPosition.y, position.z + otherPosition.z};
    const float & component = translation.y;
    const CameraVector world = {base.x + translation.x,
        component + base.y, base.z + translation.z};
    vertex[0].x = vertex[0].x + world.x;
    vertex[0].y = world.y + vertex[0].y;
    vertex[0].z = static_cast<float>(world.z + 0.0);
    ++vertex;
    vertex[0].color = color;
    vertex[0].rhw = 1.0f;
    vertex[0].u = self->uOffset + uv[1].x;
    vertex[0].v = v + self->vOffset;
    reinterpret_cast<AnimationExecutionPolarPoint *>(&vertex[0])->Set(angle,
        static_cast<float>(self->scale.y - self->scale.x * 0.5));
    vertex[0].z = 0.0f;
    const CameraVector secondBase = {otherPosition.x + position.x,
        otherPosition.y + position.y, otherPosition.z + position.z};
    const CameraVector secondWorld = {secondBase.x + self->translation.x,
        secondBase.y + self->translation.y, secondBase.z + self->translation.z};
    vertex[0].x = vertex[0].x + secondWorld.x;
    vertex[0].y = secondWorld.y + vertex[0].y;
    vertex[0].z = static_cast<float>(secondWorld.z + 0.0);
    ++vertex;
    return vertex;
}
}

int __stdcall ExecuteAnimationVm(AnimationVmView *vm)
{
    register AnimationInstruction *instruction = State(vm)->instruction;
    register AnimationExecutionView *self = State(vm);
    float v, angle;
    int integerValue;
    int *integerOperand;
    float floatResult;
    AnimationVmView *child;
    if (!instruction) return 1;
    if (self->flags.value & 0x20000) return 0;
    float savedScale = g_AnimationTimeScale;
    if (self->flags.value & 0x20000000) g_AnimationTimeScale = 1.0f;
    short event = self->event;
    if (event) goto animation_event;
    while ((instruction = self->instruction),
           instruction->frame <= self->time.current)
    {
        switch (instruction->opcode)
        {
#include "AnimationExecutionInstructions.inc"
        default:
            break;
        }
animation_next:
        self->instruction = Next(instruction);
        continue;

    }
    goto animation_update;
animation_pause:
    OffsetSecondaryTimer(&self->time, -1.0f);
animation_update:
#include "AnimationExecutionUpdate.inc"
    if (self->update && self->update(vm)) return 1;
    int previous = self->time.current;
    self->time.previous = previous;
    if (*self->time.scale > static_cast<double>(0.99f) && *self->time.scale < 1.01f)
    {
        self->time.current = Add(previous, 1);
        self->time.fraction = static_cast<float>(self->time.fraction + 1.0);
    }
    else
    {
        self->time.fraction = *self->time.scale + self->time.fraction;
        self->time.current = static_cast<int>(self->time.fraction);
    }
    g_AnimationTimeScale = savedScale;
    return 0;
}
