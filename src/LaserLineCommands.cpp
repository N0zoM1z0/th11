#include "Laser.hpp"
#include "BulletCommands.hpp"
#include "MeshEffects.hpp"
#include "SecondaryPlayerController.hpp"

#include "LaserInitialPolarVector.hpp"

namespace
{
typedef char LineCommandSize[(sizeof(SecondaryHostPattern) == 0x18) ? 1 : -1];
typedef char LineCommandArraySize[(sizeof(SecondaryHostPatterns) == 0x1b0) ? 1 : -1];
__forceinline int Sound(LaserLineInf *self)
{ return self->params.commandSound; }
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
        SecondaryHostPatterns &commands = *reinterpret_cast<SecondaryHostPatterns *>(params.commands);
        unsigned int index = unknown418;
        const unsigned int &operation = reinterpret_cast<const unsigned int &>(commands.values[index].value4);
        SecondaryHostPattern *command = &commands.values[index];
        if (!operation || (!command->value5 && patternFlags)) return;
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
            break;
        case 4:
        {
            patternFlags |= 4;
            patterns[1].words[0].f = command->real0;
            float nextAngle;
            if (command->real1 <= -990.0) nextAngle = angle;
            else if (command->real1 >= 990.0) nextAngle = AngleToSecondaryPlayer(&position);
            else nextAngle = command->real1;
            patterns[1].words[1].f = nextAngle;
            SetStageTimer(&patterns[1].timer, 0);
            patterns[1].words[5].i = command->value2;
            reinterpret_cast<LaserInitialPolarVector *>(&patterns[1].words[2])->SetPolar(
                patterns[1].words[1].f, patterns[1].words[0].f);
            if (unknown418 && Sound(this) >= 0) g_SoundManagerQueue.QueueEffect(Sound(this));
            break;
        }
        case 8:
            patternFlags |= 8;
            patterns[2].words[0].f = command->real0;
            patterns[2].words[1].f = command->real1;
            SetStageTimer(&patterns[2].timer, 0);
            patterns[2].words[5].i = command->value2;
            if (unknown418 && Sound(this) >= 0) g_SoundManagerQueue.QueueEffect(Sound(this));
            break;
        case 0x10:
        case 0x20:
        case 0x40:
            patternFlags |= operation;
            patterns[3].words[1].f = command->real0;
            {
                float nextSpeed = command->real1 > -999.0 ? command->real1 : speed;
                patterns[3].words[0].f = nextSpeed;
            }
            patterns[3].timer.SetFrame(-1);
            patterns[3].words[5].i = command->value2;
            patterns[3].words[6].i = command->value3;
            patterns[3].words[7].i = 0;
            break;
        case 0x100:
            if (command->value2 <= 0) break;
            patternFlags |= operation;
            if (command->real0 >= 0.0f) patterns[4].words[0].f = command->real0;
            else patterns[4].words[0].f = speed;
            --command->value2;
            patterns[4].words[6].i = command->value2;
            patterns[4].words[5].i = 0;
            patterns[4].words[7].i = command->value3;
            break;
        case 0x200:
            *reinterpret_cast<int *>(unknown438) = command->value2;
            break;
        case 0x800:
        {
            int script = static_cast<int>(static_cast<unsigned int>(
                g_BulletTypes[command->value2].script) + command->value3);
            AnimationFileView *file = g_SecondaryActorFiles->file;
            AnimationVmView *animation = reinterpret_cast<AnimationVmView *>(&vm);
            ResetAnimationVm(animation);
            reinterpret_cast<unsigned char *>(animation)[0x41d] = 16;
            reinterpret_cast<unsigned char *>(animation)[0x41c] = 16;
            BindAnimationScript(file, animation, script);
            break;
        }
        case 0x1000:
            patternFlags |= operation;
            SetStageTimer(&patterns[5].timer, command->value2);
            break;
        case 0x2000:
            state = 3;
            break;
        case 0x4000:
            QueueSecondaryActorSound(command->value2, position.x);
            ++unknown418;
            continue;
        case 0x20000:
            patternFlags |= operation;
            SetStageTimer(&patterns[6].timer, command->value2);
            break;
        case 0x40000:
            patternFlags |= operation;
            SetLocalTimer(&patterns[6].timer, command->value2);
            break;
        case 0x200000:
            id = command->value2;
            unknown418 = index + 1;
            continue;
        case 0x400000:
            unknown418 = command->value2;
            continue;
        case 0x800000:
            patternFlags |= 0x800000u;
            patterns[8].words[0].f = command->real0;
            patterns[8].words[1].f = command->real1;
            SetStageTimer(&patterns[8].timer, 0);
            patterns[8].words[5].i = command->value2;
            break;
        default:
            break;
        }
        ++unknown418;
    }
}
