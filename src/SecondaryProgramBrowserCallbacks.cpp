#include "SecondaryProgramBrowser.hpp"
#include "TitleMenuLifecycle.hpp"

// Native 004390B0: the ECL browser's draw-chain adapter preserves ESI while
// passing the callback receiver on to the full debug-text drawing owner.
int __fastcall SecondaryProgramBrowserDrawCallback(SecondaryProgramBrowserView *browser)
{
    return DrawSecondaryProgramBrowser(browser);
}

// Native 004390A0: the registered update-chain entry is a tail jump to the
// complete 934-byte ECL browser state machine, preserving its ECX receiver.
int __fastcall SecondaryProgramBrowserUpdateCallback(SecondaryProgramBrowserView *browser)
{
    return UpdateSecondaryProgramBrowser(browser);
}

// Native 004390D0: the original TitleInf vtable at 0049637C points here.
// This receiver-independent query returns the size of the title/menu owner.
unsigned int __cdecl TitleMenuStorageSize()
{
    return sizeof(TitleMenuView);
}
