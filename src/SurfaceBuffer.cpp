#include "SurfaceBuffer.hpp"
#include <string.h>

bool SurfaceBufferView::ReadFromSurface(IDirect3DSurface9 *surface)
{
    if (!bitmap)
        return false;
    D3DSURFACE_DESC description;
    D3DLOCKED_RECT locked;
    surface->GetDesc(&description);
    RECT area = {0, 0, width, height};
    surface->LockRect(&locked, &area, D3DLOCK_READONLY);
    unsigned int bytes = static_cast<unsigned int>(pitch);
    unsigned char *destination = static_cast<unsigned char *>(pixels);
    unsigned char *source = static_cast<unsigned char *>(locked.pBits);
    int lockedPitch = locked.Pitch;
    if (description.Format == format)
    {
        for (int row = 0; row < height; ++row)
        {
            memcpy(destination, source, bytes);
            source += lockedPitch;
            destination += bytes;
        }
    }
    surface->UnlockRect();
    return true;
}

bool SurfaceBufferView::WriteToSurface(IDirect3DSurface9 *surface)
{
    if (!bitmap)
        return false;
    D3DSURFACE_DESC description;
    D3DLOCKED_RECT locked;
    surface->GetDesc(&description);
    RECT area = {0, 0, width, height};
    if (surface->LockRect(&locked, &area, 0) != D3D_OK)
        return false;
    unsigned char *source = static_cast<unsigned char *>(pixels);
    unsigned char *destination = static_cast<unsigned char *>(locked.pBits);
    unsigned int bytes = static_cast<unsigned int>(pitch);
    int lockedPitch = locked.Pitch;
    if (description.Format == format)
    {
        for (int row = 0; row < height; ++row)
        {
            memcpy(destination, source, bytes);
            destination += lockedPitch;
            source += bytes;
        }
    }
    surface->UnlockRect();
    return true;
}
