#include "ScreenEffectRelease.hpp"
#include <new>

// The two retained deletion entries differ in null handling and return
// convention. Both release the existing update/draw chain registrations.
SecondaryHudScreenEffect *__stdcall DeleteRetainedScreenEffect(SecondaryHudScreenEffect *self)
{
    ReleaseSecondaryHudScreenEffect(self);
    ::operator delete(self);
    return self;
}

void __stdcall DeleteRetainedScreenEffectIfPresent(SecondaryHudScreenEffect *self)
{
    if (self)
    {
        ReleaseSecondaryHudScreenEffect(self);
        ::operator delete(self);
    }
}
