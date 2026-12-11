// Independent tween inputs retain the unspecialized argument boundary.
#include "AnimationExecution.hpp"
extern "C" void __stdcall Alpha2TweenProbe(AnimationVmView *vm, int duration, unsigned char mode, unsigned char initial, unsigned char target) { SetAnimationAlpha2Tween(vm, duration, mode, initial, target); }
