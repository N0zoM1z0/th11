#include "SecondaryPlayerWrapItems.hpp"
#include "InputBackend.hpp"
#include "MeshEffects.hpp"
#include "ReplayInputRepeat.hpp"

namespace
{
__forceinline int Add(int left, int right)
{ return static_cast<int>(static_cast<unsigned int>(left) + right); }
__forceinline void Advance(SecondaryPlayerMovementView *owner)
{ owner->unknown924 = Add(owner->unknown924, 1); }
__forceinline void Refresh(SecondaryPlayerMovementView *owner)
{
    owner->emitters[0].refresh = 1;
    for (int i = 7; i > 0; --i) owner->emitters[i].refresh = 1;
}
}

void __stdcall UpdateSecondaryPlayerHorizontalWrap(SecondaryDamageReferencesView *self)
{
    SecondaryPlayerMovementView *owner = reinterpret_cast<SecondaryPlayerMovementView *>(self);
    int state = owner->fireCount;
    if (!state) return;
    // A phase reset publishes zero separately from its first counter advance.
    volatile int &resetCounter = owner->unknown924;
    SecondaryControllerHudView *hud = reinterpret_cast<SecondaryControllerHudView *>(g_SecondaryActorHud);
    SecondaryControllerHostView *host = reinterpret_cast<SecondaryControllerHostView *>(g_SecondaryProgramHost);
    const ReplayInputRepeatView &gameplayInput = reinterpret_cast<const ReplayInputRepeatView &>(g_InputState);
    if (state < 99 && ((gameplayInput.current & 9) || hud->blocked || (host && !host->enabled)))
        goto cancel;

    if (state == 1)
    {
        int direction = owner->direction;
        if (!direction)
        {
            resetCounter = 0;
            Advance(owner);
            owner->fireCount = 2;
            return;
        }
        if (direction == 3) goto advance;
        owner->fireCount = 0;
        Advance(owner);
        return;
    }
    if (state == 2)
    {
        if (owner->unknown924 > 8) goto cancel;
        if (owner->direction != 3 || hud->blocked || !host || !host->enabled) goto advance;
        owner->fireCount = 99;
        resetCounter = 0;
        g_SoundManagerQueue.QueueEffect(47);
        ResetSecondaryPlayerEmitters(self);
        Advance(owner);
        return;
    }
    if (state == 3)
    {
        int direction = owner->direction;
        if (!direction)
        {
            resetCounter = 0;
            Advance(owner);
            owner->fireCount = 4;
            return;
        }
        if (direction == 4) goto advance;
        owner->fireCount = 0;
        Advance(owner);
        return;
    }
    if (state == 4)
    {
        if (owner->unknown924 > 8) goto cancel;
        if (owner->direction != 4 || hud->blocked || !host || !host->enabled) goto advance;
        owner->fireCount = 100;
        resetCounter = 0;
        g_SoundManagerQueue.QueueEffect(48);
        ResetSecondaryPlayerEmitters(self);
        Advance(owner);
        return;
    }
    {
        int x;
        if (state == 99)
        {
            x = owner->fixedPosition.x;
            if (x > -0x6800) goto checkWrapTime;
            x = Add(x, 0xd000);
        }
        else if (state == 100)
        {
            x = owner->fixedPosition.x;
            if (x < 0x6800) goto checkWrapTime;
            x = Add(x, -0xd000);
        }
        else goto advance;
        owner->fixedPosition.x = x;
        Refresh(owner);
    }
checkWrapTime:
    if (owner->unknown924 < 45) goto advance;
cancel:
    owner->fireCount = 0;
    resetCounter = 0;
advance:
    Advance(owner);
}

void __stdcall AttractSecondaryPlayerItems()
{
    SecondaryPatternOwnerView *player = reinterpret_cast<SecondaryPatternOwnerView *>(g_SecondaryActorReferences);
    SecondaryAttractionItemView *item = &g_SecondaryAttractionItems->items[0];
    for (int index = 0; index < 0x896; ++index, ++item)
    {
        if (item->state && item->state == 1)
        {
            item->parameter = reinterpret_cast<SecondaryAttractionConfigurationView *>(player->configuration)->parameter;
            item->state = 3;
        }
    }
}
