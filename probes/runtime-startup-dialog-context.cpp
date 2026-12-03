#include <Windows.h>

INT_PTR CALLBACK RuntimeStartupDialog(HWND, UINT, WPARAM, LPARAM);

extern "C" INT_PTR __stdcall RuntimeStartupDialogProbe(HINSTANCE instance)
{
    return DialogBoxParamA(instance, MAKEINTRESOURCEA(203), 0, RuntimeStartupDialog, 0);
}
