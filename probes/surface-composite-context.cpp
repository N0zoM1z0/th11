#include "SurfaceComposite.hpp"
extern "C" int __stdcall SurfaceCompositeProbe(SurfaceCompositeView *self,
    IDirect3DSurface9 *surface, int x, int y, int width, int height)
{
    return self->BlendToSurface(surface, x, y, width, height);
}
