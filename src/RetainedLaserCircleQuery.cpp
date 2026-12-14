#include "Laser.hpp"
#include "SecondaryClearing.hpp"

namespace
{
// The ninth virtual slot is the reviewed point/radius query. Keep
// the older partial clearing view's remaining slots intact.
struct LaserCircleQueryView : SecondaryClearObjectView
{
    virtual void Unknown20() = 0;
    virtual int ProbeCircle(const CameraVector *point, float radius) = 0;
};
}

int __stdcall QueryRetainedLaserCircles(LaserInf *manager,
    const CameraVector *point, float radius)
{
    int count = 0;
    LaserDataInf *laser = manager->head.next;
    while (laser)
    {
        LaserDataInf *next = laser->next;
        if (laser->state != 1)
            count += reinterpret_cast<LaserCircleQueryView *>(laser)->ProbeCircle(point, radius);
        laser = next;
    }
    return count;
}
