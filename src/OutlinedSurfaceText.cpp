#include "OutlinedText.hpp"

bool __stdcall DrawOutlinedSurfaceText(TextSurfaceView *state, const char *text,
    int x, int y, HFONT font, COLORREF foreground, COLORREF outline)
{
    if (!text)
        return false;
    const struct { int width, height; } dimensions = {state->width, state->height};
    HDC dc = state->dc;
    struct { HGDIOBJ previous; int outlineBottom; } draw;
    draw.previous = SelectObject(dc, font);
    SetBkMode(dc, TRANSPARENT);

    // The first outline and the foreground precede the other five RECTs in the frame.
    RECT rectangles[7];
    if (outline != CLR_INVALID)
    {
        SetTextColor(dc, outline);
        rectangles[0].left = x;
        rectangles[0].top = y;
        rectangles[0].right = x + dimensions.width - 2;
        rectangles[0].bottom = y + dimensions.height - 2;
        DrawTextA(dc, text, -1, &rectangles[0], 0);
        rectangles[2].left = x + 2;
        rectangles[2].top = y;
        rectangles[2].right = x + dimensions.width + 2;
        rectangles[2].bottom = y + dimensions.height;
        rectangles[3].left = x + 1;
        rectangles[3].top = y + 2;
        rectangles[3].right = x + dimensions.width + 1;
        draw.outlineBottom = y + dimensions.height + 2;
        rectangles[3].bottom = draw.outlineBottom;
        rectangles[4].left = x + 2;
        rectangles[4].top = y;
        rectangles[4].right = x + dimensions.width + 2;
        rectangles[4].bottom = y + dimensions.height;
        rectangles[5].left = x;
        rectangles[5].top = y + 2;
        rectangles[5].right = x + dimensions.width;
        rectangles[5].bottom = draw.outlineBottom;
        rectangles[6].left = x + 2;
        rectangles[6].top = y + 2;
        rectangles[6].right = x + dimensions.width + 2;
        rectangles[6].bottom = draw.outlineBottom;
        DrawTextA(dc, text, -1, &rectangles[2], 0);
        DrawTextA(dc, text, -1, &rectangles[3], 0);
        DrawTextA(dc, text, -1, &rectangles[4], 0);
        DrawTextA(dc, text, -1, &rectangles[5], 0);
        DrawTextA(dc, text, -1, &rectangles[6], 0);
    }
    SetTextColor(dc, foreground);
    rectangles[1].left = x + 1;
    rectangles[1].top = y + 1;
    rectangles[1].right = dimensions.width + 1 + x;
    rectangles[1].bottom = dimensions.height + 1 + y;
    DrawTextA(dc, text, -1, &rectangles[1], 0);
    SelectObject(dc, draw.previous);
    return true;
}
