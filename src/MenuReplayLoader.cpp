#include "TitleMenuLifecycle.hpp"
#include "ReplayRecordFactories.hpp"
#include <direct.h>
#include <stdio.h>

// 0x43DC50: first read numbered replays, then enumerate user recordings.
// Cancellation is checked after each attempted read and does not skip cleanup.
void __cdecl LoadMenuReplaySelection()
{
    TitleMenuView *menu = g_TitleMenu;
    char filename[64];
    for (int number = 1; number <= 25; ++number)
    {
        sprintf(filename, "th11_%.2d.rpy", number);
        menu->records[number - 1] = CreateReplayPlayback(filename);
        if (menu->flags5b74 & 4) break;
    }

    _mkdir("replay");
    _chdir("replay");
    WIN32_FIND_DATAA file;
    HANDLE search = FindFirstFileA("th11_ud????.rpy", &file);
    if (search != INVALID_HANDLE_VALUE)
    {
        int slot = 25;
        do
        {
            _chdir("../");
            menu->records[slot] = CreateReplayPlayback(file.cFileName);
            _chdir("replay");
            if (menu->flags5b74 & 4) break;
            if (!FindNextFileA(search, &file)) break;
            ++slot;
        } while (slot < 75);
    }
    FindClose(search);
    _chdir("../");
    menu->flags5b74 = (menu->flags5b74 & ~4u) | 8u;
}

unsigned int __cdecl LoadMenuReplaySelectionCallback()
{
    LoadMenuReplaySelection();
    return 0;
}
