#pragma once
#include <windows.h>
#include <stddef.h>

extern const unsigned int g_PbgFileVtable[];
extern const unsigned int g_PbgIFileVtable[];

// Shared Win32 size operation for standalone and inlined disk-file paths.
inline unsigned int PbgFileSizeFromHandle(HANDLE handle)
{
    if (handle == INVALID_HANDLE_VALUE) return 0;
    return GetFileSize(handle, 0);
}

// Physical Pbg::File stream layout from native vtable and CloseHandle paths.
// Historic class/TU names and compiler-generated scalar delete linkage are
// indeterminate even though both physical vtable addresses are reviewed.
struct PbgLowLevelFileView
{
    const unsigned int *vtable;
    HANDLE handle;
    unsigned int access;

    PbgLowLevelFileView() : vtable(g_PbgFileVtable),
        handle(INVALID_HANDLE_VALUE), access(0) {}
    ~PbgLowLevelFileView()
    {
        vtable = g_PbgFileVtable;
        if (handle != INVALID_HANDLE_VALUE)
        {
            CloseHandle(handle);
            handle = INVALID_HANDLE_VALUE;
            access = 0;
        }
        vtable = g_PbgIFileVtable;
    }
    PbgLowLevelFileView *DestroyAndMaybeDelete(unsigned int flags);
    unsigned char Open(const char *filename, const char *mode);
    void Close();
    unsigned int Read(void *destination, unsigned int length);
    unsigned char Write(const void *source, unsigned int length);
    unsigned int Tell();
    unsigned int Size();
    unsigned char Seek(int offset, unsigned int origin);
    void *ReadWhole(unsigned int maximumSize);
};
typedef char PbgLowLevelFileSize[(sizeof(PbgLowLevelFileView) == 0xc) ? 1 : -1];
typedef char PbgLowLevelFileHandleOffset[(offsetof(PbgLowLevelFileView, handle) == 4) ? 1 : -1];

void __fastcall ResolvePbgDiskPath(char *destination, const char *filename);
