#include "BulletCommands.hpp"
#include "SecondaryPlayerController.hpp"
#include "SecondaryActorRuntime.hpp"

int __stdcall EmitSecondaryHostRecord(SecondaryHostRecord *record)
{
    BulletInf *manager = g_BulletManager;
    float aim = AngleToSecondaryPlayer(&record->position);
    for (int row = 0; row < record->count1; ++row)
    {
        for (int column = 0; column < record->count0; ++column)
        {
            int result = SpawnBulletFromRecord(manager, record, column, row, aim);
            if (result == 0) continue;
            if (result == 1) goto sound;
        }
    }
sound:
    if (record->flags & 0x80)
        QueueSecondaryActorSound(record->value204, record->position.x);
    return 0;
}
