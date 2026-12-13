#include "BulletUpdate.hpp"

extern "C" void __stdcall BulletCommandCallerProbe(BulletUpdateRecordView *record)
{
    ExecuteBulletPatternCommands(record);
}
