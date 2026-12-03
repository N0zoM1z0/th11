#pragma once

#include "OutlinedText.hpp"
#include <string>

struct TextFontSettings
{
    HFONT handle;
    int width, height;
    std::string face;
    int weight;

    TextFontSettings();
    void AssignFace(const char *name);
    void CreateHandle();
    void ReleaseHandle();
    ~TextFontSettings()
    {
        if (handle)
        {
            DeleteObject(handle);
            handle = 0;
        }
    }
};

typedef char TextFontSettingsSize[(sizeof(TextFontSettings) == 0x2c) ? 1 : -1];

bool __stdcall DrawDefaultFontSurfaceText(TextSurfaceView *state, const char *text,
    int x, int y, int height, COLORREF foreground, COLORREF outline);
