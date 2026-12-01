#include "BulletBoundary.hpp"
#include "AngleMath.hpp"
extern "C" int __stdcall BulletBoundaryProbe(BulletBoundaryView *self,float angle,float offset)
{
    int result = self->ReflectLeft();
    result += self->ReflectRight();
    result += self->ReflectBottom();
    result += static_cast<int>(AddAngles(angle,offset));
    return result;
}
