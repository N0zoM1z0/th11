#include "BulletDrawing.hpp"
#include "Bullet.hpp"
#include "AnimationImmediateDrawViews.hpp"

int __stdcall DrawAllBulletLayers(BulletDrawManagerView *);

extern "C" int __stdcall BulletDrawAllProbe(BulletDrawManagerView *self, int layer,
    RenderBatchView *renderer, AnimationVmView *vm)
{
    int result = DrawAllBulletLayers(self);
    result += self->DrawLayer(layer);
    result += reinterpret_cast<ImmediateVmView *>(vm)->DrawByMode(renderer);
    return result;
}
