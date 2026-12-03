#include "TextFontSettings.hpp"

// Use the ordinary VC9 library instantiation at the observed assign boundary.
extern template std::string &std::basic_string<char>::assign(const char *, std::string::size_type);

TextFontSettings::TextFontSettings()
{
    handle = 0;
    weight = 600;
    height = 16;
    width = 0;
    face.assign(g_FontFaceGothic, 13);
}

bool __stdcall DrawDefaultFontSurfaceText(TextSurfaceView *state, const char *text,
    int x, int y, int height, COLORREF foreground, COLORREF outline)
{
    TextFontSettings font;
    font.width = 0;
    font.height = height;
    if (font.handle)
    {
        DeleteObject(font.handle);
        font.handle = 0;
    }
    font.handle = CreateFontA(font.height, font.width, 0, 0, font.weight,
        FALSE, FALSE, FALSE, DEFAULT_CHARSET, 0, 0, 0, 0x30, font.face.c_str());
    return DrawOutlinedSurfaceText(state, text, x, y, font.handle, foreground, outline);
}
