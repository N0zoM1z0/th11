#include "LaserInfiniteRectangleClearing.hpp"
extern "C" int __stdcall LaserInfiniteRectangleClearingProbe(LaserInfiniteRectangleClearView *line,
    const CameraVector *center, const CameraVector *size, int generateDrops, int respectProtection)
{
    return line->ClearRectangle(center, size, generateDrops, respectProtection);
}
