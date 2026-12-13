#include "SecondaryProgramBrowser.hpp"
SecondaryProgramBrowserView *__cdecl CreateSecondaryProgramBrowser();

extern "C" SecondaryProgramBrowserView *__stdcall SecondaryBrowserFactoryProbe()
{
    return CreateSecondaryProgramBrowser();
}

void __stdcall DestroySecondaryProgramBrowser(SecondaryProgramBrowserView *);
// The destructor has an original stack-argument entry, also used by
// independent storage-release adapters. Keep the callable public contract.
typedef void (__stdcall *BrowserCleanup)(SecondaryProgramBrowserView *);
extern "C" __declspec(dllexport) BrowserCleanup __stdcall SecondaryBrowserCleanupEntry()
{
    return DestroySecondaryProgramBrowser;
}
