#include "RuntimeCritical.hpp"

// 0x42B730: acquire the section and track nesting when locking is enabled.
void __stdcall EnterRuntimeCriticalSection(MainRuntimeView *self, int index)
{
    if (self->flags & 0x8000)
    {
        EnterCriticalSection(&self->criticalSections[index]);
        const size_t depthOffset = offsetof(MainRuntimeView, criticalDepth) + index;
        ++reinterpret_cast<unsigned char *>(self)[depthOffset];
    }
}
