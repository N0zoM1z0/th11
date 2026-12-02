#include "Laser.hpp"
#include "AnimationVm.hpp"
#include "MeshEffects.hpp"
#include "AngleMath.hpp"

int __stdcall AdvanceStageTimer(StageTimerView *self);

struct LaserPatternPolarVector
{
    float x, y;
    void SetPolar(float angle, float magnitude);
};

namespace
{
inline bool OutsideLaserField(const CameraVector &point, float width, float height)
{
    return point.x + width <= -192.0 || point.x - width >= 192.0 ||
        point.y + height <= 0.0 || point.y - height >= 448.0;
}
}

// Slot 13, 0x425AD0: the repeated angular step and speed taper.
void LaserLineInf::Unknown34()
{
    int duration = patterns[3].words[5].i;
    float magnitude;
    if (patterns[3].timer.current >= duration)
    {
        if (params.commandSound >= 0) QueueMeshEffectSound(params.commandSound);
        ++patterns[3].words[7].i;
        if (patterns[3].words[7].i >= patterns[3].words[6].i) patternFlags &= ~0x10u;
        angle += patterns[3].words[1].f;
        speed = patterns[3].words[0].f;
        magnitude = speed;
        patterns[3].timer.SetFrame(-1);
    }
    else
    {
        magnitude = speed - patterns[3].timer.fraction * speed / duration;
    }
    reinterpret_cast<LaserPatternPolarVector *>(&velocity)->SetPolar(angle, magnitude);
    AdvanceStageTimer(&patterns[3].timer);
}

// Slot 16, 0x425850: spawn reflected line lasers when the tip leaves the field.
void LaserLineInf::Unknown40()
{
    CameraVector tip;
    reinterpret_cast<LaserPatternPolarVector *>(&tip)->SetPolar(angle, unknown058);
    tip.x = position.x + tip.x;
    tip.y = position.y + tip.y;
    tip.z = 0.0f;
    if (!OutsideLaserField(tip, 0.0f, 0.0f)) return;

    int reflected = 0;
    if ((patterns[4].words[7].i & 1) && tip.y < 0.0f)
    {
        params.position = tip;
        params.position.y = -params.position.y;
        params.angle = -angle;
        params.speed = patterns[4].words[0].f;
        CreateSecondaryHostObject(&params, 0);
        reflected = 1;
    }
    if ((patterns[4].words[7].i & 2) && tip.y > 448.0)
    {
        params.position = tip;
        params.position.y = 896.0 - params.position.y;
        params.angle = -angle;
        params.speed = patterns[4].words[0].f;
        CreateSecondaryHostObject(&params, 0);
        reflected = 1;
    }
    if ((patterns[4].words[7].i & 4) && tip.x < -192.0f)
    {
        params.position = tip;
        params.position.x = -params.position.x - 384.0;
        params.angle = NormalizeAngle(static_cast<float>(-angle - static_cast<double>(3.1415927f)));
        params.speed = patterns[4].words[0].f;
        CreateSecondaryHostObject(&params, 0);
        reflected = 1;
    }
    if ((patterns[4].words[7].i & 8) && tip.x > 192.0f)
    {
        params.position = tip;
        params.position.x = 384.0 - params.position.x;
        params.angle = NormalizeAngle(static_cast<float>(-angle - static_cast<double>(3.1415927f)));
        params.speed = patterns[4].words[0].f;
        CreateSecondaryHostObject(&params, 0);
        reflected = 1;
    }
    if (reflected)
    {
        patternFlags &= ~0x100u;
        if (params.commandSound >= 0) QueueMeshEffectSound(params.commandSound);
    }
}
