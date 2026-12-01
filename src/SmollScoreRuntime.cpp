#include "SmollScoreRuntime.hpp"
#include "AnimationVmDraw.hpp"
#include "AnimationSpriteBinding.hpp"
#include "AnimationImmediateDrawViews.hpp"
#include "SecondaryPlayerController.hpp"
#include "MainRuntime.hpp"

struct AnimationVmDrawRendererView : RenderBatchView
{
    int DrawAnimationVm(AnimationVmView *vm, unsigned char flags);
};

// 0x438440: least-significant digit first; negative inputs select glyph ten.
void __stdcall ShowSmallScorePopup(int value, const CameraVector *position, unsigned int color)
{
    NumericPopupManagerView *self = reinterpret_cast<NumericPopupManagerView *>(g_ReplayFileBrowser);
    if (self->nextSlot >= 10)
        self->nextSlot = 0;
    NumericPopupSlotView *slot = &self->slots[self->nextSlot];
    slot->active = 1;
    int count = 0;
    do
    {
        if (value < 0)
        {
            slot->digits[0] = 10;
            count = 1;
            break;
        }
        while (value)
        {
            slot->digits[count] = static_cast<unsigned char>(value % 10);
            ++count;
            value /= 10;
        }
    } while (value);
    if (!count)
    {
        slot->digits[0] = 0;
        count = 1;
    }
    slot->digitCount = static_cast<unsigned char>(count);
    slot->color = color;
    slot->time.SetFrame(-1);
    slot->position = *position;
    ++self->nextSlot;
}

// 0x438020..0x4380C1. Only active slots age; they expire strictly after frame 60.
int __stdcall UpdateSmallScorePopups(NumericPopupManagerView *self)
{
    NumericPopupSlotView *slot = self->slots;
    for (int i = 0; i < 13; ++i, ++slot)
    {
        if (!slot->active)
            continue;
        slot->position.y = static_cast<float>(slot->position.y - g_AnimationTimeScale * 0.5);
        StageTimerView &time = slot->time;
        time.previous = time.current;
        if (*time.scale > static_cast<double>(0.99f) && *time.scale < 1.01f)
        {
            ++time.current;
            time.fraction = static_cast<float>(time.fraction + 1.0);
        }
        else
        {
            time.fraction = *time.scale + time.fraction;
            time.current = static_cast<int>(time.fraction);
        }
        if (time.current > 60)
            slot->active = 0;
    }
    return 1;
}

namespace
{
struct PopupRuntimeView
{
    unsigned char unknown000[0x200];
    unsigned int flags;
    unsigned char unknown204[0x990 - 0x204];
    int fogEnabled;
};
typedef char PopupRuntimeFogOffset[(offsetof(PopupRuntimeView, fogEnabled) == 0x990) ? 1 : -1];
}
extern SecondaryPlayerControllerView *g_SecondaryPlayerControllerInstance;

// 0x4380D0: draw the stored decimal glyphs from most to least significant.
int __stdcall DrawSmallScorePopups(NumericPopupManagerView *self)
{
    NumericPopupSlotView *slot = self->slots;
    PopupRuntimeView *runtime = reinterpret_cast<PopupRuntimeView *>(&g_MainRuntime);
    if (!(runtime->flags & 4) && runtime->fogEnabled)
    {
        FlushRenderBatch(g_RenderBatch);
        runtime->fogEnabled = 0;
        static_cast<IDirect3DDevice9 *>(g_MainRuntime.d3dDevice)->SetRenderState(D3DRS_FOGENABLE, FALSE);
    }
    SecondaryPlayerControllerView *player = g_SecondaryPlayerControllerInstance;
    for (int i = 0; i < 13; ++i, ++slot)
    {
        if (!slot->active)
            continue;
        float spacing;
        if (slot->time.current < 8)
            spacing = static_cast<float>(8.0 / slot->time.fraction);
        else
            spacing = 8.0f;
        self->vm.translation.x = static_cast<float>(slot->position.x - slot->digitCount * spacing * 0.5 + 32.0 + 192.0);
        self->vm.translation.y = static_cast<float>(slot->position.y + 16.0);
        self->vm.color = slot->color;
        float dx = player->position.x - slot->position.x;
        float dy = player->position.y - slot->position.y;
        int distance = static_cast<int>(dx * dx + dy * dy);
        int alpha;
        if (distance > 16384)
            alpha = 208;
        else if (distance > 4096)
            alpha = (distance - 4096) * 160 / 12288 + 48;
        else
            alpha = 48;
        unsigned char *digit = slot->digits + slot->digitCount - 1;
        for (int count = slot->digitCount; count > 0; --count, --digit)
        {
            AnimationVmView *vm = &self->vm;
            if (slot->time.current < 52 || *digit == 10)
                SetAnimationSpriteUv(vm, &self->animation->sprites[0xc4 + *digit]);
            else if (slot->time.current < 56)
                SetAnimationSpriteUv(vm, &self->animation->sprites[0xcf + *digit]);
            else
                SetAnimationSpriteUv(vm, &self->animation->sprites[0xd9 + *digit]);
            ImmediateVmView *drawVm = reinterpret_cast<ImmediateVmView *>(vm);
            drawVm->color.bytes.alpha = static_cast<unsigned char>(alpha);
            vm->width = drawVm->sprite->width;
            vm->flags.value |= 8;
            BuildAnimationVmQuad(vm, reinterpret_cast<CameraVector *>(&g_AnimationQuad[0]),
                reinterpret_cast<CameraVector *>(&g_AnimationQuad[1]),
                reinterpret_cast<CameraVector *>(&g_AnimationQuad[2]),
                reinterpret_cast<CameraVector *>(&g_AnimationQuad[3]));
            reinterpret_cast<AnimationVmDrawRendererView *>(g_RenderBatch)->DrawAnimationVm(vm, 1);
            self->vm.translation.x += spacing;
        }
        player = g_SecondaryPlayerControllerInstance;
    }
    return 1;
}

int __fastcall ReplayFileBrowserUpdateCallback(ReplayFileBrowserView *self)
{
    return UpdateSmallScorePopups(reinterpret_cast<NumericPopupManagerView *>(self));
}
int __fastcall ReplayFileBrowserDrawCallback(ReplayFileBrowserView *self)
{
    return DrawSmallScorePopups(reinterpret_cast<NumericPopupManagerView *>(self));
}
