#include "SecondaryActorRuntime.hpp"
#include <stdlib.h>

// Compute the signed quotient and remainder together, as in the native timer path.
static __forceinline void DivideFrameTime(div_t &result, int value, const int &divisor)
{
    result.quot = value / divisor;
    result.rem = value % divisor;
}

const char *__fastcall SelectSecondaryActorTransition(SecondaryActorManagerView *self)
{
    SecondaryActorStateView &state = self->state;
    int life = state.counter.value;
    state.counter.unknown008 = life;
    state.counter.baseline = 0;
    // Locate the first eligible slot, then resolve it again by its index.
    unsigned int lifeSlot = 0;
    SecondaryActorSlot *scan = state.slots;
    for (; lifeSlot < 8; ++lifeSlot, ++scan)
        if (scan->lifeThreshold >= 0) goto life_found;
    goto frame_scan;
life_found:
    {
        state.counter.unknown008 = static_cast<int>(static_cast<unsigned int>(life) - self->state.slots[lifeSlot].lifeThreshold);
        state.counter.baseline = self->state.slots[lifeSlot].lifeThreshold;
        if (life <= self->state.slots[lifeSlot].lifeThreshold)
        {
            state.counter.value = self->state.slots[lifeSlot].lifeThreshold;
            self->state.slots[lifeSlot].lifeThreshold = -1;
            state.frame.SetFrame(-1);
            state.flags &= ~0x100000u;
            return self->state.slots[lifeSlot].lifeScript;
        }
    }
frame_scan:
    // The timed scan walks the frame-limit word of each physical slot.
    unsigned int frameSlot = 0;
    unsigned char *frameField = reinterpret_cast<unsigned char *>(&state.slots) + offsetof(SecondaryActorSlot, frameLimit);
    for (; frameSlot < 8; ++frameSlot, frameField += sizeof(SecondaryActorSlot))
    {
        SecondaryActorSlot *entry = reinterpret_cast<SecondaryActorSlot *>(
            frameField - offsetof(SecondaryActorSlot, frameLimit));
        if (entry->lifeThreshold >= 0 && *reinterpret_cast<int *>(frameField) > 0) goto frame_found;
    }
frame_miss:
    return 0;
frame_found:
    {
        SecondaryActorSlot &slot = self->state.slots[frameSlot];
        int remaining = static_cast<int>(static_cast<unsigned int>(slot.frameLimit) - state.frame.current);
        div_t duration;
        DivideFrameTime(duration, remaining, 60);
        int seconds = duration.quot;
        int hundredths = duration.rem * 100 / 60;
        g_SecondaryActorHud->seconds = seconds > 99 ? 99 : seconds;
        g_SecondaryActorHud->hundredths = seconds > 99 ? 99 : hundredths;
        if (state.frame.current < self->state.slots[frameSlot].frameLimit) goto frame_miss;
        state.counter.value = self->state.slots[frameSlot].lifeThreshold;
        self->state.slots[frameSlot].lifeThreshold = -1;
        state.frame.SetFrame(-1);
        state.flags |= 0x100000;
        SecondaryActorSpellView *spell = SecondaryActorSpell();
        unsigned int flags = spell->flags;
        if (!(flags & 8))
        {
            if (flags & 1)
            {
                if (spell->age >= 60)
                {
                    spell->value8e4 = 0;
                    spell->flags = flags & ~0x22u;
                }
                else if (SecondaryActorEnemy()->active &&
                    static_cast<unsigned int>(g_MeshEffectSelection1) +
                        static_cast<unsigned int>(g_MeshEffectSelection0) * 3 != 5)
                    spell->flags = flags | 0x20;
            }
            g_SecondaryMaster->value018 = 0;
        }
        return self->state.slots[frameSlot].frameScript;
    }
}
