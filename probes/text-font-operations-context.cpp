#include "TextFontSettings.hpp"

extern "C" bool __stdcall TextFontOperationsProbe(TextFontSettings *settings,
    TextSurfaceView *surface, const char *face, const char *text, bool draw)
{
    if (!draw)
    {
        settings->ReleaseHandle();
        return true;
    }
    settings->AssignFace(face);
    settings->CreateHandle();
    return DrawOutlinedSurfaceText(surface, text, 0, 0, settings->handle, 0xffffff, 0);
}
