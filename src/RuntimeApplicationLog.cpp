#include "RuntimeApplication.hpp"
#include "ErrorLog.hpp"
#include "WholeFile.hpp"
#include <string.h>

extern const char g_RuntimeApplicationLogSeparator[];
extern const char g_RuntimeApplicationLogTitle[];
extern const char g_RuntimeApplicationLogFilename[];

// 0x445270: finish and persist an accumulated nonempty application log.
void __cdecl FlushRuntimeLog()
{
    if (g_RuntimeLog.buffer.end != g_RuntimeLog.buffer.text)
    {
        AppendLog(&g_RuntimeLog.buffer, g_RuntimeApplicationLogSeparator);
        if (g_RuntimeLog.hasError)
            MessageBoxA(0, g_RuntimeLog.buffer.text, g_RuntimeApplicationLogTitle, MB_ICONERROR);
        WriteWholeFile(g_RuntimeApplicationLogFilename, g_RuntimeLog.buffer.text,
            static_cast<unsigned int>(strlen(g_RuntimeLog.buffer.text)));
    }
}
