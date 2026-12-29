#include "MenuMusicRoom.hpp"
#include "AnimationExecution.hpp"
#include <string.h>

char *__stdcall SkipMenuMusicLine(char *cursor, int *remaining)
{
    while (*cursor != '\n' && *cursor != '\r')
    {
        if (!*remaining) return cursor;
        ++cursor;
        --*remaining;
    }
    if (*remaining)
        while ((*cursor == '\n' || *cursor == '\r') && *remaining)
        {
            ++cursor;
            --*remaining;
        }
    return cursor;
}

char *__stdcall CopyMenuMusicLine(char *cursor, int *remaining, char *destination)
{
    char *end = cursor;
    while (*end != '\n' && *end != '\r')
    {
        if (!*remaining) return end;
        ++end;
        --*remaining;
    }
    const int bytes = *remaining;
    if (bytes)
    {
        *end = 0;
        strcpy(destination, cursor);
        char next = *++end;
        int left = bytes - 1;
        *remaining = left;
        while (next == '\n' || next == '\r')
        {
            if (!left) break;
            next = *++end;
            *remaining = --left;
        }
    }
    return end;
}

void __stdcall TweenMenuMusicPosition(AnimationVmView *vm,
    const CameraVector *initial, const CameraVector *target)
{
    StageVectorTween *tween = reinterpret_cast<StageVectorTween *>(
        reinterpret_cast<unsigned char *>(vm) + 0x90);
    tween->duration = 4;
    memcpy(&tween->control1, &g_AnimationExecutionZero, sizeof(tween->control1));
    memcpy(&tween->control2, &g_AnimationExecutionZero, sizeof(tween->control2));
    tween->mode = 0;
    tween->initial = *initial;
    // The target is copied one word at a time, including its floating-point bits.
    unsigned int *to = reinterpret_cast<unsigned int *>(&tween->target);
    const unsigned int *from = reinterpret_cast<const unsigned int *>(target);
    to[0] = from[0];
    to[1] = from[1];
    to[2] = from[2];
    tween->time.SetFrame(-1);
}
