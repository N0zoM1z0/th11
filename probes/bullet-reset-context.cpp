#include "BulletUpdate.hpp"

extern "C" void __stdcall BulletResetProbe(BulletUpdateRecordView *record)
{
    ResetBulletRecord(record);
}
