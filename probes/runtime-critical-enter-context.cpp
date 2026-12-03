#include "RuntimeCritical.hpp"

void __stdcall EnterRuntimeCriticalSection(MainRuntimeView *self, int index);
typedef int (__cdecl *CriticalWork)(MainRuntimeView *, int);

extern "C" int __stdcall RuntimeCriticalEnterProbe(MainRuntimeView *self, int index, CriticalWork work)
{
    if (static_cast<unsigned>(index) >= 12)
        return -1;

    EnterRuntimeCriticalSection(self, index);
    int result = work(self, index);
    LeaveRuntimeCriticalSection(self, index);
    return result;
}
