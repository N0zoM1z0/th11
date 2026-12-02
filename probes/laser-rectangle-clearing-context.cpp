#include "LaserRectangleClearing.hpp"

extern "C" int __stdcall LaserRectangleClearingProbe(LaserLineRectangleClearView *line,
    const CameraVector *center, const CameraVector *size, int generateDrops, int respectProtection)
{
    return line->ClearRectangle(center, size, generateDrops, respectProtection);
}
