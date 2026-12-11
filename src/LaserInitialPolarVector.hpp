#pragma once

// Physical XY vector used by the line laser initializer. The original
// helper leaves the third component of a surrounding 3D vector untouched.
struct LaserInitialPolarVector
{
    float x, y;
    void SetPolar(float angle, float magnitude);
};
