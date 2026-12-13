#include "HintCallbacks.hpp"
#include "AnimationExecution.hpp"
#include "FormattedTextureText.hpp"
#include "SecondaryActorInstructionControl.hpp"
#include "StageMesh.hpp"
#include "VmBindings.hpp"
#include <math.h>
#include <new>

#include "RuntimeSurfaces.hpp"

namespace
{
struct HintVisualState
{
    unsigned int flags, unknown004;
    ChainElement *updateElement, *drawElement;
    int frame, selectionFrame;
    HintList lists[16];
    int previousSelection;
    unsigned int vmIds[10];
    CameraVector positions[10];
    float widths[10];
    int nextSlot;
};

struct HintRecordLink
{
    void *data;
    HintRecordLink *next, *previous;
};

struct HintVisualRecord
{
    CameraVector position;
    HintRecordLink link;
    unsigned int unknown018;
    char text[64];
    unsigned int unknown05c;
    int count, alignment, base, duration, remaining;
    unsigned int unknown074, unknown078;
    float scale, width;
    unsigned int color;

    void Unlink()
    {
        if (link.next) link.next->previous = link.previous;
        if (link.previous) link.previous->next = link.next;
        link.next = 0;
        link.previous = 0;
    }
};

typedef char HintVisualPositions[(offsetof(HintVisualState, positions) == 0x104) ? 1 : -1];
typedef char HintVisualWidths[(offsetof(HintVisualState, widths) == 0x17c) ? 1 : -1];
typedef char HintVisualSlot[(offsetof(HintVisualState, nextSlot) == 0x1a4) ? 1 : -1];
typedef char HintVisualSize[(sizeof(HintVisualState) == sizeof(HintInf)) ? 1 : -1];
typedef char HintRecordCount[(offsetof(HintVisualRecord, count) == 0x60) ? 1 : -1];
typedef char HintRecordScale[(offsetof(HintVisualRecord, scale) == 0x7c) ? 1 : -1];
typedef char HintRecordColor[(offsetof(HintVisualRecord, color) == 0x84) ? 1 : -1];

__forceinline AnimationVmView *HintVm(unsigned int &id)
{
    AnimationVmView *vm = 0;
    if (id) vm = reinterpret_cast<AnimationVmView *>(FindBoundVm(id));
    if (!vm) id = 0;
    return vm;
}

__forceinline AnimationVmView *FindCreatedHintVm(unsigned int &id)
{
    AnimationVmView *vm = FindAnimationVmById(g_RenderBatch, AnimationVmId(id));
    if (!vm) id = 0;
    return vm;
}

__forceinline void AnimateHintScale(AnimationVmView *vm,
    float targetX, float targetY, float initialX, float initialY)
{
    float initial[2] = {initialX, initialY};
    float target[2] = {targetX, targetY};
    SetAnimationScaleTween(vm, reinterpret_cast<const AnimationFloatPair *>(initial),
        reinterpret_cast<const AnimationFloatPair *>(target), 8, 4);
}

__forceinline void RetireHintVm(unsigned int &id)
{
    if (id)
    {
        BoundVmView *vm = FindBoundVm(id);
        if (vm)
        {
            vm->flags |= 0x04000000;
            if (!vm->marker018)
                for (BoundVmNodeView *node = vm->related; node; node = node->next)
                    node->vm->flags |= 0x04000000;
        }
    }
    id = 0;
}

__forceinline unsigned char &HintAlpha(AnimationVmView *vm)
{
    return reinterpret_cast<unsigned char *>(&vm->color)[3];
}

__forceinline void SetHintFontSize(AnimationVmView *vm, unsigned char size)
{
    vm->unknown40c[0x41d - 0x40c] = size;
    vm->unknown40c[0x41c - 0x40c] = size;
}
}

// 0x421300: materialize records whose countdown has expired, then unlink them.
int __stdcall ProcessRuntimeHintRecords(HintNode *node, HintInf *storage)
{
    HintVisualState *self = reinterpret_cast<HintVisualState *>(storage);
    while (node)
    {
        HintNode *next = node->next;
        HintVisualRecord *record = static_cast<HintVisualRecord *>(node->data);
        if (!record->base || record->base == g_SecondaryHostSelectionState.selection)
            --record->count;
        if (record->count <= 0)
        {
            RetireHintVm(self->vmIds[self->nextSlot]);
            record->position.y = static_cast<float>(record->position.y + record->scale * 8.0);
            AnimationVmView *vm;
            if (record->scale <= 1.0f)
            {
                AnimationFileView *file = reinterpret_cast<RuntimeSurfaceOwnerView *>(&g_MainRuntime)->animation;
                AnimationVmId id = file->CreatePositionedVmId(
                    &record->position, self->nextSlot + 4, 22);
                self->vmIds[self->nextSlot] = id.value;
                vm = HintVm(self->vmIds[self->nextSlot]);
                SetHintFontSize(vm, 15);
                AnimateHintScale(vm, record->scale, record->scale,
                    static_cast<float>(record->scale * 1.5), 0.0f);
            }
            else if (record->scale <= 2.0f)
            {
                AnimationFileView *file = reinterpret_cast<RuntimeSurfaceOwnerView *>(&g_MainRuntime)->animation;
                AnimationVmId id = file->CreatePositionedVmId(
                    &record->position, self->nextSlot + 14, 22);
                self->vmIds[self->nextSlot] = id.value;
                vm = FindCreatedHintVm(self->vmIds[self->nextSlot]);
                SetHintFontSize(vm, static_cast<unsigned char>(record->scale * 15.0));
                AnimateHintScale(vm,
                    static_cast<float>(record->scale * 0.5), static_cast<float>(record->scale * 0.5),
                    static_cast<float>(record->scale * 0.5 * 1.5), 0.0f);
            }
            else
            {
                AnimationFileView *file = reinterpret_cast<RuntimeSurfaceOwnerView *>(&g_MainRuntime)->animation;
                AnimationVmId id = file->CreatePositionedVmId(
                    &record->position, self->nextSlot + 14, 22);
                self->vmIds[self->nextSlot] = id.value;
                vm = FindCreatedHintVm(self->vmIds[self->nextSlot]);
                SetHintFontSize(vm, 30);
                AnimateHintScale(vm,
                    static_cast<float>(record->scale * 0.5), static_cast<float>(record->scale * 0.5),
                    static_cast<float>(record->scale * 0.5 * 1.5), 0.0f);
            }
            switch (record->alignment)
            {
            case 0:
                self->positions[self->nextSlot] = vm->translation;
                self->widths[self->nextSlot] = record->width;
                FormatCenteredTextureText(reinterpret_cast<FormattedTextVmView *>(vm),
                    0xffffff, 0, 0, 0, record->text);
                break;
            case 1:
                self->positions[self->nextSlot] = vm->translation;
                self->positions[self->nextSlot].x = static_cast<float>(
                    self->positions[self->nextSlot].x + record->width * 0.5);
                self->widths[self->nextSlot] = record->width;
                FormatTextureText(reinterpret_cast<FormattedTextVmView *>(vm),
                    0xffffff, 0, 0, 0, 0, record->text);
                vm->flags.value = (vm->flags.value & ~0x80000u) | 0x40000;
                break;
            case 2:
                self->positions[self->nextSlot] = vm->translation;
                self->positions[self->nextSlot].x = static_cast<float>(
                    self->positions[self->nextSlot].x - record->width * 0.5);
                self->widths[self->nextSlot] = record->width;
                FormatRightAlignedTextureText(reinterpret_cast<FormattedTextVmView *>(vm),
                    0xffffff, 0, 0, 0, record->text);
                vm->flags.value = (vm->flags.value & ~0x40000u) | 0x80000;
                break;
            }
            vm->color = record->color;
            HintAlpha(vm) = 0;
            vm->integerVariables[0] = record->duration;
            vm->integerVariables[1] = reinterpret_cast<unsigned char *>(&record->color)[3];
            self->nextSlot = (self->nextSlot + 1) % 10;
            record->Unlink();
            ::operator delete(record);
        }
        node = next;
    }
    return 0;
}

// 0x421860: process the stage list and fade ten active hints near the player.
int __stdcall UpdateRuntimeHintManager(HintInf *storage)
{
    HintVisualState *self = reinterpret_cast<HintVisualState *>(storage);
    if (self->previousSelection != g_SecondaryHostSelectionState.selection)
        self->selectionFrame = 0;
    ProcessRuntimeHintRecords(self->lists[g_StageVariant].first, storage);
    float playerX = static_cast<float>(g_SecondaryActorReferences->position.x + 32.0 + 192.0);
    float playerY = static_cast<float>(g_SecondaryActorReferences->position.y + 16.0);
    for (int index = 0; index < 10; ++index)
    {
        unsigned int id = self->vmIds[index];
        AnimationVmView *vm = id ? reinterpret_cast<AnimationVmView *>(FindBoundVm(id)) : 0;
        if (!vm) self->vmIds[index] = 0;
        if (vm && vm->alphaTween.duration == 0)
        {
            float dx = fabsf(playerX - self->positions[index].x);
            float dy = fabsf(playerY - self->positions[index].y);
            if (dx < self->widths[index] * 0.5 && dy < static_cast<float>(vm->height * vm->scale.y) * 0.5)
                HintAlpha(vm) = static_cast<unsigned char>(vm->integerVariables[1]) >> 2;
            else if (dx < self->widths[index] * 0.5 + 32.0 && dy < static_cast<float>(vm->height * vm->scale.y) * 0.5)
                HintAlpha(vm) = static_cast<unsigned char>(vm->integerVariables[1] -
                    (self->widths[index] * 0.5 + 32.0 - dx) * (vm->integerVariables[1] * 3 / 4) * 0.03125);
            else if (dx < self->widths[index] * 0.5 && dy < static_cast<float>(vm->height * vm->scale.y) * 0.5 + 32.0)
                HintAlpha(vm) = static_cast<unsigned char>(vm->integerVariables[1] -
                    (static_cast<float>(vm->height * vm->scale.y) * 0.5 + 32.0 - dy) * (vm->integerVariables[1] * 3 / 4) * 0.03125);
            else
                HintAlpha(vm) = static_cast<unsigned char>(vm->integerVariables[1]);
        }
    }
    ++self->frame;
    ++self->selectionFrame;
    return 1;
}

int __fastcall HintManagerUpdateCallback(HintInf *self)
{
    return UpdateRuntimeHintManager(self);
}

int __fastcall HintManagerDrawCallback(HintInf *)
{
    return 1;
}
