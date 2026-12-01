#include "BulletDrawing.hpp"
#include "Bullet.hpp"
#include "AnimationImmediateDrawViews.hpp"

extern "C" int __stdcall BulletDrawingProbe(BulletInf *self, int layer,
    RenderBatchView *renderer, AnimationVmView *vm)
{
    int result = BulletManagerDrawCallback(self);
    result += reinterpret_cast<BulletDrawManagerView *>(self)->DrawLayer(layer);
    result += reinterpret_cast<ImmediateVmView *>(vm)->DrawByMode(renderer);
    return result;
}

// The manager publishes this entry to its draw chain at native 0x408527.
typedef int (__fastcall *BulletDrawCallback)(BulletInf *);
extern "C" BulletDrawCallback BulletDrawingCallbackAddress()
{
    return BulletManagerDrawCallback;
}
