#pragma once

// The script interpreter's own polar result, set by the copy at 45D890.
struct SecondaryScriptPolarVector
{
    float x, y;
    void SetPolar(float angle, float magnitude);
};
