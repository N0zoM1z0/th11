#include "ReplayRecordCompleteStorage.hpp"
#include <new>

extern "C" ReplayRecordCompleteStorage *__stdcall ReplayRecordStorageConstructorProbe(
    ReplayRecordCompleteStorage *first, ReplayRecordCompleteStorage *second)
{
    new (first) ReplayRecordCompleteStorage;
    return new (second) ReplayRecordCompleteStorage;
}
