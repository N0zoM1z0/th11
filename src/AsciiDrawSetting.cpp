#include "AsciiLifecycle.hpp"

// 0x42F510: publish the setting at +18494h in the active ASCII manager.
void __stdcall SetAsciiSetting18494(unsigned int value)
{
    g_AsciiManager->unknown18494 = value;
}
