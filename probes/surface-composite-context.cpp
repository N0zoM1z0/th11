#include "SurfaceComposite.hpp"
extern "C" int __stdcall SurfaceCompositePairProbe(SurfaceCompositeView *first,
    SurfaceCompositeView *second, IDirect3DSurface9 *a, IDirect3DSurface9 *b,
    int x, int y, int width, int height, int secondX, int secondY, int secondWidth, int secondHeight)
{
    int result = first->BlendToSurface(a, x, y, width, height);
    result += second->BlendToSurface(b, secondX, secondY, secondWidth, secondHeight);
    return result;
}
