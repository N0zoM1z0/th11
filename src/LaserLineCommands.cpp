#include "Laser.hpp"
#include "BulletCommands.hpp"
#include "MeshEffects.hpp"
#include "SecondaryPlayerController.hpp"

struct LaserLinePolarVector
{
    float x, y;
    void SetPolar(float angle, float magnitude);
};

namespace
{
struct LineCommand
{
    LaserPatternWord values[4];
    unsigned int operation;
    int concurrent;
};
typedef char LineCommandSize[(sizeof(LineCommand) == 0x18) ? 1 : -1];
__forceinline int Sound(LaserLineInf *self)
{ return *reinterpret_cast<int *>(self->params.unknown000 + 0x1e0); }
__forceinline void SetLocalTimer(StageTimerView *time, int frame)
{
    if (!(time->flags & 1))
    {
        time->fraction = 0.0f;
        time->current = 0;
        time->previous = -999999;
        time->scale = &g_AnimationTimeScale;
        time->flags |= 1;
    }
    time->current = frame;
    time->previous = static_cast<int>(static_cast<unsigned int>(frame) - 1);
    time->fraction = static_cast<float>(frame);
}
}

void LaserLineInf::Unknown00()
{
    while (static_cast<int>(unknown418) < 18)
    {
        LineCommand *commands = reinterpret_cast<LineCommand *>(params.unknown000 + 0x2c);
        unsigned int index = unknown418;
        const unsigned int &operation = commands[index].operation;
        LineCommand *command = &commands[index];
        if (!operation || (!command->concurrent && patternFlags)) return;
        if (operation == 0x80000000u)
        {
            unknown418 = index + 1;
            continue;
        }
        switch (operation)
        {
        case 1:
            patternFlags |= 1;
            SetStageTimer(&patterns[0].timer, 0);
            patterns[0].words[4].f = 0.0f;
            ++unknown418;
            break;
        case 4:
        {
            patternFlags |= 4;
            patterns[1].words[0].f = command->values[0].f;
            float nextAngle;
            if (command->values[1].f <= -990.0) nextAngle = angle;
            else if (command->values[1].f >= 990.0) nextAngle = AngleToSecondaryPlayer(&position);
            else nextAngle = command->values[1].f;
            patterns[1].words[1].f = nextAngle;
            SetStageTimer(&patterns[1].timer, 0);
            patterns[1].words[5].i = command->values[2].i;
            reinterpret_cast<LaserLinePolarVector *>(&patterns[1].words[2])->SetPolar(
                patterns[1].words[1].f, patterns[1].words[0].f);
            if (unknown418 && Sound(this) >= 0) QueueMeshEffectSound(Sound(this));
            ++unknown418;
            break;
        }
        case 8:
            patternFlags |= 8;
            patterns[2].words[0].f = command->values[0].f;
            patterns[2].words[1].f = command->values[1].f;
            SetStageTimer(&patterns[2].timer, 0);
            patterns[2].words[5].i = command->values[2].i;
            if (unknown418 && Sound(this) >= 0) QueueMeshEffectSound(Sound(this));
            ++unknown418;
            break;
        case 0x10:
        case 0x20:
        case 0x40:
            patternFlags |= operation;
            patterns[3].words[1].f = command->values[0].f;
            {
                float nextSpeed = command->values[1].f > -999.0 ? command->values[1].f : speed;
                patterns[3].words[0].f = nextSpeed;
            }
            patterns[3].timer.SetFrame(-1);
            patterns[3].words[5].i = command->values[2].i;
            patterns[3].words[6].i = command->values[3].i;
            patterns[3].words[7].i = 0;
            ++unknown418;
            break;
        case 0x100:
            if (command->values[2].i <= 0) { ++unknown418; break; }
            patternFlags |= operation;
            patterns[4].words[0].f = command->values[0].f >= 0.0f ? command->values[0].f : speed;
            --command->values[2].i;
            patterns[4].words[6].i = command->values[2].i;
            patterns[4].words[5].i = 0;
            patterns[4].words[7].i = command->values[3].i;
            ++unknown418;
            break;
        case 0x200:
            *reinterpret_cast<int *>(unknown438) = command->values[2].i;
            ++unknown418;
            break;
        case 0x800:
        {
            int script = static_cast<int>(static_cast<unsigned int>(
                g_BulletTypes[command->values[2].i].script) + command->values[3].i);
            AnimationFileView *file = g_SecondaryActorFiles->file;
            AnimationVmView *animation = reinterpret_cast<AnimationVmView *>(&vm);
            ResetAnimationVm(animation);
            reinterpret_cast<unsigned char *>(animation)[0x41d] = 16;
            reinterpret_cast<unsigned char *>(animation)[0x41c] = 16;
            BindAnimationScript(file, script, animation);
            ++unknown418;
            break;
        }
        case 0x1000:
            patternFlags |= operation;
            SetStageTimer(&patterns[5].timer, command->values[2].i);
            ++unknown418;
            break;
        case 0x2000:
            state = 3;
            ++unknown418;
            break;
        case 0x4000:
            QueueSecondaryActorSound(command->values[2].i, position.x);
            ++unknown418;
            break;
        case 0x20000:
            patternFlags |= operation;
            SetStageTimer(&patterns[6].timer, command->values[2].i);
            ++unknown418;
            break;
        case 0x40000:
            patternFlags |= operation;
            SetLocalTimer(&patterns[6].timer, command->values[2].i);
            ++unknown418;
            break;
        case 0x200000:
            id = command->values[2].i;
            unknown418 = index + 1;
            break;
        case 0x400000:
            unknown418 = command->values[2].i;
            continue;
        case 0x800000:
            patternFlags |= operation;
            patterns[8].words[0].f = command->values[0].f;
            patterns[8].words[1].f = command->values[1].f;
            SetStageTimer(&patterns[8].timer, 0);
            patterns[8].words[5].i = command->values[2].i;
            ++unknown418;
            break;
        default:
            ++unknown418;
            break;
        }
    }
}
