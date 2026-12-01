#include "HintTweenHelpers.hpp"
#include <string.h>

// 0x423070
const char *__cdecl FindHintLastCharacter(const char *text, int character)
{
    return strrchr(text, character);
}

// 0x423080
int __stdcall ReadHintFloatPairTweenFrame(const AnimationFloatPairTween *self)
{
    return self->time.current;
}

// 0x423090
int __stdcall ReadHintVmAlphaTweenDuration(const AnimationVmView *self)
{
    return self->alphaTween.duration;
}

// 0x4230A0
void __stdcall SetHintFloatPairTweenDuration(int duration, AnimationFloatPairTween *self)
{
    self->duration = duration;
}

// 0x4230B0
void __stdcall SetHintFloatPairTweenMode(AnimationFloatPairTween *self, int mode)
{
    self->mode = mode;
}

// 0x4230C0
void __stdcall SetHintFloatPairTweenInitial(AnimationFloatPairTween *self,
                                         const AnimationFloatPair *value)
{
    self->initial = *value;
}

// 0x4230D0
void __stdcall SetHintFloatPairTweenTarget(AnimationFloatPairTween *self,
                                        const AnimationFloatPair *value)
{
    self->target = *value;
}

// 0x4230E0
void __stdcall ResetHintFloatPairTweenTime(AnimationFloatPairTween *self)
{
    self->time.SetFrame(-1);
}
