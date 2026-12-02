// Non-runnable caller of the complete resource-initialization callback.
#include "RuntimeSessionResources.hpp"

extern "C" int __stdcall RuntimeSessionResourcesProbe()
{
    return InitializeRuntimeSessionResources();
}
