#include "RuntimeCritical.hpp"

void __stdcall LeaveRuntimeCriticalSection(MainRuntimeView *self, int index)
{
    if (self->flags & 0x8000)
    {
        LeaveCriticalSection(&self->criticalSections[index]);
        const size_t depthOffset = offsetof(MainRuntimeView, criticalDepth) + index;
        --reinterpret_cast<unsigned char *>(self)[depthOffset];
    }
}
