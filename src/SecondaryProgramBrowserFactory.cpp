#include "SecondaryProgramBrowser.hpp"
#include <new>

SecondaryProgramBrowserView *__fastcall ConstructSecondaryProgramBrowserStorage(
    SecondaryProgramBrowserView *browser);
void __stdcall DestroySecondaryProgramBrowser(SecondaryProgramBrowserView *browser);

// 438A30: allocation and explicit construction of the original ECL browser.
SecondaryProgramBrowserView *__cdecl CreateSecondaryProgramBrowser()
{
    SecondaryProgramBrowserView *storage = static_cast<SecondaryProgramBrowserView *>(
        ::operator new(sizeof(SecondaryProgramBrowserView)));
    SecondaryProgramBrowserView *browser;
    if (storage)
        browser = ConstructSecondaryProgramBrowserStorage(storage);
    else
        browser = 0;
    if (RegisterSecondaryProgramBrowserChains(browser))
    {
        if (browser)
        {
            DestroySecondaryProgramBrowser(browser);
            ::operator delete(browser);
        }
        return 0;
    }
    return browser;
}
