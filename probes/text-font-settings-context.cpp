#include "TextFontSettings.hpp"

// Keep the outlined renderer available to a caller with its own font too.
extern "C" bool __stdcall TextFontSettingsProbe(TextSurfaceView *state, const char *text,
    int x, int y, int height, HFONT font, COLORREF foreground, COLORREF outline)
{
    bool result = DrawOutlinedSurfaceText(state, text, x, y, font, foreground, outline);
    return DrawDefaultFontSurfaceText(state, text, x, y, height, foreground, outline) || result;
}
