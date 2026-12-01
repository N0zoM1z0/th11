#pragma once
#include "AnimationVm.hpp"

const char *__cdecl FindHintLastCharacter(const char *text, int character);
int __stdcall ReadHintFloatPairTweenFrame(const AnimationFloatPairTween *self);
int __stdcall ReadHintVmAlphaTweenDuration(const AnimationVmView *self);
void __stdcall SetHintFloatPairTweenDuration(int duration, AnimationFloatPairTween *self);
void __stdcall SetHintFloatPairTweenMode(AnimationFloatPairTween *self, int mode);
void __stdcall SetHintFloatPairTweenInitial(AnimationFloatPairTween *self,
                                         const AnimationFloatPair *value);
void __stdcall SetHintFloatPairTweenTarget(AnimationFloatPairTween *self,
                                        const AnimationFloatPair *value);
void __stdcall ResetHintFloatPairTweenTime(AnimationFloatPairTween *self);
