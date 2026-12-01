#include "BulletUpdate.hpp"

extern "C" int __stdcall BulletUpdateProbe(BulletInf *manager,
    BulletUpdateRecordView *record)
{
    int result = BulletManagerUpdateCallback(manager);
    result += reinterpret_cast<BulletUpdateManagerView *>(manager)->Update();
    result += UpdateBulletRecord(record);
    ResetBulletRecord(record);
    return result;
}

// The original manager publishes this callback at 0x4084D2.
typedef int (__fastcall *BulletUpdateCallback)(BulletInf *);
extern "C" BulletUpdateCallback BulletUpdateCallbackAddress()
{
    return BulletManagerUpdateCallback;
}
