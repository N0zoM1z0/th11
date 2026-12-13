#include <windows.h>

// Look for a top-level window by its class, regardless of its title.
int __stdcall RuntimeWindowClassExists(const char *className)
{
    return FindWindowA(className, 0) != 0;
}
