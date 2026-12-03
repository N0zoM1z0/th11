#include "SecondaryActorInstructionAnimation.hpp"
#include "BulletCommands.hpp"
#include <string.h>

extern const char g_SecondaryBulletActorScript[];

int __fastcall SpawnSecondaryActorsFromBullets(SecondaryActorStateView *self)
{
    __declspec(align(8)) SecondaryHostSpawnArguments arguments;
    memset(&arguments, 0, sizeof(arguments));
    BulletUpdateRecordView *bullet =
        reinterpret_cast<BulletUpdateRecordView *>(g_BulletManager->bullets);
    arguments.value014 = 10;
    arguments.value00c = 10;
    arguments.value010 = -2;
    arguments.parameters = *reinterpret_cast<const SecondaryHostSpawnParameters *>(self->unknown124);

    for (int remaining = 2000; remaining; --remaining, ++bullet)
    {
        if (!(bullet->flags & 1) || bullet->state != 1)
            continue;
        short type = *reinterpret_cast<const short *>(bullet->unknown8bc + 0x50);
        if (g_BulletTypes[type].script != 0x40)
            continue;
        arguments.position = bullet->position;
        CreateSecondaryHostActor(g_SecondaryBulletActorScript, &arguments);
    }
    return 0;
}
