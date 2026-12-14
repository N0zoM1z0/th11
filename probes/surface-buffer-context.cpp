#include "SurfaceBuffer.hpp"

extern "C" int __stdcall SurfaceBufferTransferProbe(SurfaceBufferView *source,
    SurfaceBufferView *destination, IDirect3DSurface9 *first, IDirect3DSurface9 *second)
{
    int result = source->ReadFromSurface(first);
    result += destination->WriteToSurface(second);
    return result;
}
