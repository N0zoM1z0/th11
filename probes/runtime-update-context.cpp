#include "RuntimeUpdate.hpp"
#include "RuntimeCritical.hpp"
#include "Chain.hpp"

extern "C" int __stdcall RuntimeUpdateProbe(MainRuntimeView *self, ChainElement *element, int section)
{
    element->callback = reinterpret_cast<ChainCallback>(UpdateRuntimeFrame);
    int result = UpdateRuntimeFrame(self) + UpdateRuntimeScene(self);
    LeaveRuntimeCriticalSection(self, section);
    return result;
}
