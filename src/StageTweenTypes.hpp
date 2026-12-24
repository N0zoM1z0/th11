#pragma once

#include "Camera.hpp"
#include "StageResource.hpp"

// The tween's arithmetic value. Its user-provided constructor and per-member
// sum are what shape the four interpolation modes.
struct TweenVector : CameraVector
{
    TweenVector() {}
    TweenVector(float nx, float ny, float nz) { x = nx; y = ny; z = nz; }
    TweenVector operator+(const TweenVector &other) const
    {
        TweenVector result;
        result.x = x + other.x;
        result.y = y + other.y;
        result.z = z + other.z;
        return result;
    }
    // Sum with a stored vector. VC9 otherwise commutes the native z addition,
    // and no volatile-free spelling found so far keeps its order.
    TweenVector operator+(const CameraVector &other) const
    {
        TweenVector result;
        result.x = x + other.x;
        result.y = y + other.y;
        const volatile float &otherZ = other.z;
        result.z = otherZ + z;
        return result;
    }
    TweenVector operator-(const TweenVector &other) const
    { return TweenVector(x - other.x, y - other.y, z - other.z); }
    TweenVector operator*(float scale) const
    { return TweenVector(x * scale, y * scale, z * scale); }
};

// The vector tween returns a distinct class, built from a by-value base copy:
// the callee publishes its arithmetic result with three integer moves and
// callers keep a returned-object temporary.
struct StageTweenResult : CameraVector
{
    StageTweenResult(CameraVector value) : CameraVector(value) {}
};

struct StageVectorTween
{
    struct StageTweenResult Step();
    CameraVector initial, target, control1, control2;
    StageTimerView time;
    int duration, mode;
};

struct StageFogView
{
    float start, end;
    float channels[4];
    unsigned int packed;

    void Pack();
    StageFogView operator+(const StageFogView &other) const;
    StageFogView operator-(const StageFogView &other) const;
    StageFogView operator*(float scale) const;
};

struct StageFogResult : StageFogView
{
    StageFogResult(StageFogView value) : StageFogView(value) {}
};

struct StageFogTween
{
    struct StageFogResult Step();
    StageFogView initial, target, control1, control2;
    StageTimerView time;
    int duration, mode;
};

typedef char StageVectorTweenSize[(sizeof(StageVectorTween) == 0x4c) ? 1 : -1];
typedef char StageFogSize[(sizeof(StageFogView) == 0x1c) ? 1 : -1];
