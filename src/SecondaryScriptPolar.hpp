#pragma once

// The script interpreter's own polar result, set by the copy at 45D890.
struct SecondaryScriptPolarVector
{
    // Only x and y are written; the interpreter frame reserves all three.
    float x, y, z;
    void SetPolar(float angle, float magnitude);
};
