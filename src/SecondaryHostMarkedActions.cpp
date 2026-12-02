#include "SecondaryHostMarkedActions.hpp"

namespace
{
inline void DamageCounter(SecondaryCounterView &counter, int amount)
{
    if (counter.flags & 1)
    {
        counter.scaled = static_cast<int>(static_cast<unsigned int>(counter.scaled) - amount);
        int base = static_cast<int>(static_cast<unsigned int>(counter.baseline) * 7);
        int difference = static_cast<int>(static_cast<unsigned int>(counter.scaled) - base);
        counter.value = static_cast<int>(static_cast<unsigned int>(difference / 7) + counter.baseline);
    }
    else counter.value = static_cast<int>(static_cast<unsigned int>(counter.value) - amount);
}
}

int __fastcall DamageSecondaryMarkedHosts(SecondaryActorStateView *)
{
    SecondaryActorNode *node = g_SecondaryMaster->first;
    while (node)
    {
        SecondaryActorNode *next = node->next;
        SecondaryActorStateView &state = node->actor->state;
        if (state.flags & 0x400) DamageCounter(state.counter, 99999);
        node = next;
    }
    return 0;
}

int __fastcall ActivateSecondaryMarkedHosts(SecondaryActorStateView *)
{
    SecondaryActorNode *node = g_SecondaryMaster->first;
    while (node)
    {
        SecondaryActorNode *next = node->next;
        SecondaryActorStateView &state = node->actor->state;
        if (state.flags & 0x400)
            *reinterpret_cast<int *>(state.unknown124 + 4) = 1;
        node = next;
    }
    return 0;
}

int __fastcall ReleaseSecondaryMarkedHosts(SecondaryActorStateView *)
{
    SecondaryActorNode *node = g_SecondaryMaster->first;
    while (node)
    {
        SecondaryActorNode *next = node->next;
        SecondaryActorStateView &state = node->actor->state;
        if (state.flags & 0x400)
            state.flags = (state.flags & ~0x400u) | 0x100u;
        node = next;
    }
    return 0;
}
