#include "StageDrawing.hpp"
#include "AnimationVm.hpp"

void __fastcall EnableRetainedStageTint(unsigned int color)
{
    StageRenderTintView &tint = *reinterpret_cast<StageRenderTintView *>(g_RenderBatch);
    tint.enabled = 1;
    tint.tint = color;
}

void __stdcall SetRetainedVmScale(AnimationVmView *self, float x, float y)
{
    self->flags.value |= 8;
    self->scale.x = x;
    self->scale.y = y;
}

void __stdcall SetRetainedVmScaleY(AnimationVmView *self, float y)
{
    self->flags.value |= 8;
    self->scale.y = y;
}

void __stdcall SetRetainedVmScaleX(AnimationVmView *self, float x)
{
    self->flags.value |= 8;
    self->scale.x = x;
}

void __stdcall SetRetainedVmRotationZ(AnimationVmView *self, float z)
{
    self->flags.value |= 4;
    self->rotation.z = z;
}
