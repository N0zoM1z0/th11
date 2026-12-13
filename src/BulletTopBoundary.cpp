#include "BulletBoundary.hpp"

// Independent top-edge reflection, at 0x40A8B0. The physical bullet
// fields are the same as for the three other boundary methods.
struct BulletTopBoundaryView : BulletBoundaryView
{
    int ReflectTop();
};

int BulletTopBoundaryView::ReflectTop()
{
    if (y < 0.0f)
    {
        angle = -angle;
        y = -y;
        return 1;
    }
    return 0;
}
