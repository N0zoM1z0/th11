#include "MainWindow.hpp"
#include "ReplayHeaderStorageInitialization.hpp"

// Dialog 203 reads/writes the persisted startup options in MainRuntime.
INT_PTR CALLBACK RuntimeStartupDialog(HWND dialog, UINT message, WPARAM command, LPARAM)
{
    ReplayHeaderStorageView &settings = *reinterpret_cast<ReplayHeaderStorageView *>(
        reinterpret_cast<unsigned char *>(&g_MainRuntime) + 0x1c8);
    WindowRuntimeView &window = *reinterpret_cast<WindowRuntimeView *>(&g_MainRuntime);
    switch (message)
    {
    case WM_COMMAND:
        if (LOWORD(command) != 208)
            break;
        if (IsDlgButtonChecked(dialog, 202) == BST_CHECKED)
            settings.flags |= 0x100;
        else
            settings.flags &= ~0x100u;
        if (IsDlgButtonChecked(dialog, 204) == BST_CHECKED)
            settings.byte01d = 0;
        else if (IsDlgButtonChecked(dialog, 205) == BST_CHECKED)
            settings.byte01d = 1;
        else if (IsDlgButtonChecked(dialog, 206) == BST_CHECKED)
            settings.byte01d = 2;
        else
            settings.byte01d = IsDlgButtonChecked(dialog, 207) == BST_CHECKED ? 3 : 0;
        window.resizeFlags &= ~0x60u;
        EndDialog(dialog, IDYES);
        // Fall through to the shared close handling.
    case WM_CLOSE:
        if ((window.resizeFlags & 0x60) == 0x40)
            window.resizeFlags = (window.resizeFlags & ~0x40u) | 0x20;
        EndDialog(dialog, IDYES);
        return TRUE;
    case WM_INITDIALOG:
        if (settings.flags & 0x100)
            SendMessageA(GetDlgItem(dialog, 202), BM_SETCHECK, BST_CHECKED, 0);
        switch (settings.byte01d)
        {
        case 0: SendMessageA(GetDlgItem(dialog, 204), BM_SETCHECK, BST_CHECKED, 0); break;
        case 1: SendMessageA(GetDlgItem(dialog, 205), BM_SETCHECK, BST_CHECKED, 0); break;
        case 2: SendMessageA(GetDlgItem(dialog, 206), BM_SETCHECK, BST_CHECKED, 0); break;
        case 3: SendMessageA(GetDlgItem(dialog, 207), BM_SETCHECK, BST_CHECKED, 0); break;
        }
        window.resizeFlags = (window.resizeFlags & ~0x20u) | 0x40;
        break;
    }
    return FALSE;
}
