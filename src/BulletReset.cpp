#include "BulletUpdate.hpp"

// 0x408270: disable the record and reset both standalone timers to frame -1.
void __stdcall ResetBulletRecord(BulletUpdateRecordView *self)
{
    self->state = 0;
    self->clearTime.SetFrame(-1);
    self->timer478.SetFrame(-1);
}
