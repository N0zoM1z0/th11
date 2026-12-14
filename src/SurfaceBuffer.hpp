#pragma once

#include "TextSurface.hpp"

// A method-bearing view of the reviewed text workspace layout.
// Original class identity is not established.
struct SurfaceBufferView : TextSurfaceView
{
    bool ReadFromSurface(IDirect3DSurface9 *surface);
    bool WriteToSurface(IDirect3DSurface9 *surface);
};

typedef char SurfaceBufferSize[(sizeof(SurfaceBufferView) == sizeof(TextSurfaceView)) ? 1 : -1];
