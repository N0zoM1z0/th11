#pragma once

#include "TextSurface.hpp"

// The compositor uses the same DIB-backed workspace as the row transfers.
struct SurfaceCompositeView : TextSurfaceView
{
    bool BlendToSurface(IDirect3DSurface9 *surface, int x, int y,
        int copyWidth, int copyHeight);
};

typedef char SurfaceCompositeSize[(sizeof(SurfaceCompositeView) == sizeof(TextSurfaceView)) ? 1 : -1];
