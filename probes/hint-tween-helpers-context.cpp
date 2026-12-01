#include "HintTweenHelpers.hpp"

typedef const char *(__cdecl *HintCharacterLookup)(const char *, int);

extern "C" int __stdcall HintTweenHelpersProbe(AnimationFloatPairTween *tween,
    AnimationVmView *vm, const AnimationFloatPair *initial,
    const AnimationFloatPair *target, int duration, int mode,
    const char *text, int character, HintCharacterLookup callback)
{
    int result = ReadHintFloatPairTweenFrame(tween);
    result += ReadHintVmAlphaTweenDuration(vm);
    SetHintFloatPairTweenDuration(duration, tween);
    SetHintFloatPairTweenMode(tween, mode);
    SetHintFloatPairTweenInitial(tween, initial);
    SetHintFloatPairTweenTarget(tween, target);
    ResetHintFloatPairTweenTime(tween);
    HintCharacterLookup lookup = character ? callback : FindHintLastCharacter;
    const char *last = lookup(text, character);
    return result + (last ? static_cast<int>(last - text) : -1);
}
