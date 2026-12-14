#include "AnimationTweenTypes.hpp"

void __stdcall SetRetainedIntScalarDuration(int, AnimationIntScalarTween *);
void __stdcall SetRetainedIntScalarControl1(AnimationIntScalarTween *, const int *);
void __stdcall SetRetainedIntScalarControl2(AnimationIntScalarTween *, const int *);
void __stdcall SetRetainedIntScalarMode(AnimationIntScalarTween *, int);
void __stdcall SetRetainedIntScalarInitial(AnimationIntScalarTween *, const int *);
void __stdcall SetRetainedIntScalarTarget(AnimationIntScalarTween *, const int *);

extern "C" void __stdcall RetainedAnimationIntScalarProbe(AnimationIntScalarTween *self,
    const int *value, int setting, int operation)
{
    switch (operation)
    {
    case 0: SetRetainedIntScalarDuration(setting, self); break;
    case 1: SetRetainedIntScalarControl1(self, value); break;
    case 2: SetRetainedIntScalarControl2(self, value); break;
    case 3: SetRetainedIntScalarMode(self, setting); break;
    case 4: SetRetainedIntScalarInitial(self, value); break;
    case 5: SetRetainedIntScalarTarget(self, value); break;
    }
}
