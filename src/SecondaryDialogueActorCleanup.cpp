#include "SecondaryActorRuntime.hpp"

void __cdecl ClearSecondaryDialogueActors()
{
    SecondaryMasterView *master = g_SecondaryMaster;
    SecondaryActorNode *next;
    for (SecondaryActorNode *node = master->first; node; node = next)
    {
        SecondaryActorManagerView *actor = node->actor;
        next = node->next;
        unsigned int flags = actor->state.flags;
        if (((flags & 0xa0) || (flags & 0xc0400)) && !(flags & 0x100)) continue;
        int *settings = reinterpret_cast<int *>(actor->state.unknown1544);
        if (settings[1] >= 0)
        {
            AnimationFileView *file = *reinterpret_cast<AnimationFileView **>(
                reinterpret_cast<unsigned char *>(g_SecondaryMaster) + 0x40 +
                static_cast<unsigned int>(settings[2]) * 4);
            file->CreatePositionedVmId(&actor->state.world.position, settings[1], 3);
        }
        actor->state.flags |= 0x200000;
    }
    AdvanceStageTimer(reinterpret_cast<StageTimerView *>(
        reinterpret_cast<unsigned char *>(master) + 0x50));
}

// The dispatcher 173 branch selects the group stored at state + 0x11c.
void __stdcall ClearSecondaryHostActorsByGroup(int group)
{
    SecondaryMasterView *master = g_SecondaryMaster;
    SecondaryActorNode *next;
    for (SecondaryActorNode *node = master->first; node; node = next)
    {
        SecondaryActorManagerView *actor = node->actor;
        next = node->next;
        unsigned int flags = actor->state.flags;
        if (((flags & 0xa0) || (flags & 0xc0400)) && !(flags & 0x100)) continue;
        if (actor->state.unknown11c != group) continue;
        int *settings = reinterpret_cast<int *>(actor->state.unknown1544);
        if (settings[1] >= 0)
        {
            AnimationFileView *file = *reinterpret_cast<AnimationFileView **>(
                reinterpret_cast<unsigned char *>(g_SecondaryMaster) + 0x40 +
                static_cast<unsigned int>(settings[2]) * 4);
            file->CreatePositionedVmId(&actor->state.world.position, settings[1], 3);
        }
        actor->state.flags |= 0x200000;
    }
    AdvanceStageTimer(reinterpret_cast<StageTimerView *>(
        reinterpret_cast<unsigned char *>(master) + 0x50));
}
