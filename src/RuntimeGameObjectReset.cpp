#include "RuntimeGameObjectReset.hpp"
#include "Laser.hpp"
#include "SecondaryActorState.hpp"
#include <new>

namespace
{
struct MasterResetView
{
    unsigned char unknown000[0x50];
    StageTimerView time;
    void *program;
    SecondaryActorNode *first, *last;
};
}

// 0x41F7F0: remove one laser from its intrusive list.
void __stdcall UnlinkRuntimeGameLaser(LaserDataInf *laser)
{
    laser->Unlink();
}

// 0x41F810: release all live lasers before replacing the gameplay scene.
void __cdecl ReleaseSecondaryGameplayObjects()
{
    LaserDataInf *next;
    for (LaserDataInf *laser = g_LaserManager->head.next; laser; laser = next)
    {
        next = laser->next;
        laser->Unknown10();
        laser->Unlink();
        delete laser;
    }
}

// 0x41F880: restart the master timer and clear its actor-list endpoints.
int __cdecl ResetRuntimeGameMasterState()
{
    MasterResetView *self = reinterpret_cast<MasterResetView *>(g_SecondaryMaster);
    self->time.SetFrame(-1);
    self->first = 0;
    self->last = 0;
    return 0;
}
