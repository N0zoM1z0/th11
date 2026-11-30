#pragma once
#include "MainRuntime.hpp"

struct RuntimeInputDeviceInstanceView
{
    DWORD size;
    GUID instance;
};
struct RuntimeInputObjectInstanceView
{
    DWORD size;
    GUID typeGuid;
    DWORD offset, type;
};
struct RuntimeInputPropertyHeader
{
    DWORD size, headerSize, object, how;
};
struct RuntimeInputRange
{
    RuntimeInputPropertyHeader header;
    LONG minimum, maximum;
};
struct RuntimeInputCapabilities
{
    DWORD size, flags, deviceType, axes, buttons, povs;
    DWORD samplePeriod, minimumResolution, firmware, hardware, driverVersion;
};
struct RuntimeInputDataFormat;
typedef BOOL (CALLBACK *RuntimeInputDeviceCallback)(const RuntimeInputDeviceInstanceView *, void *);
typedef BOOL (CALLBACK *RuntimeInputObjectCallback)(const RuntimeInputObjectInstanceView *, void *);

// Observed prefixes of the standard DirectInput8A/DirectInputDevice8A protocols.
struct __declspec(novtable) RuntimeInputDevice
{
    virtual HRESULT WINAPI QueryInterface(const GUID &, void **) = 0;
    virtual ULONG WINAPI AddRef() = 0;
    virtual ULONG WINAPI Release() = 0;
    virtual HRESULT WINAPI GetCapabilities(RuntimeInputCapabilities *) = 0;
    virtual HRESULT WINAPI EnumObjects(RuntimeInputObjectCallback, void *, DWORD) = 0;
    virtual HRESULT WINAPI GetProperty(const GUID &, RuntimeInputPropertyHeader *) = 0;
    virtual HRESULT WINAPI SetProperty(const GUID &, const RuntimeInputPropertyHeader *) = 0;
    virtual HRESULT WINAPI Acquire() = 0;
    virtual HRESULT WINAPI Unacquire() = 0;
    virtual HRESULT WINAPI GetDeviceState(DWORD, void *) = 0;
    virtual HRESULT WINAPI GetDeviceData(DWORD, void *, DWORD *, DWORD) = 0;
    virtual HRESULT WINAPI SetDataFormat(const RuntimeInputDataFormat *) = 0;
    virtual HRESULT WINAPI SetEventNotification(HANDLE) = 0;
    virtual HRESULT WINAPI SetCooperativeLevel(HWND, DWORD) = 0;
};
struct __declspec(novtable) RuntimeInputInterface
{
    virtual HRESULT WINAPI QueryInterface(const GUID &, void **) = 0;
    virtual ULONG WINAPI AddRef() = 0;
    virtual ULONG WINAPI Release() = 0;
    virtual HRESULT WINAPI CreateDevice(const GUID &, RuntimeInputDevice **, IUnknown *) = 0;
    virtual HRESULT WINAPI EnumDevices(DWORD, RuntimeInputDeviceCallback, void *, DWORD) = 0;
};

// Additional physical fields at the common runtime root.
struct RuntimeInputOwnerView
{
    unsigned char unknown000[12];
    RuntimeInputInterface *input;
    unsigned char unknown010[16];
    RuntimeInputDevice *keyboard, *joystick;
    unsigned int unknown028;
    RuntimeInputCapabilities capabilities;
    HWND window;
    unsigned char unknown05c[0x200 - 0x5c];
    unsigned int options;
};
typedef char RuntimeInputInterfaceOffset[(offsetof(RuntimeInputOwnerView, input) == 0xc) ? 1 : -1];
typedef char RuntimeInputCapsOffset[(offsetof(RuntimeInputOwnerView, capabilities) == 0x2c) ? 1 : -1];
typedef char RuntimeInputOptionsOffset[(offsetof(RuntimeInputOwnerView, options) == 0x200) ? 1 : -1];

int __stdcall InitializeRuntimeInput(MainRuntimeView *self);
void __stdcall ReleaseRuntimeInput(MainRuntimeView *self);
RuntimeInputInterface *__stdcall GetRuntimeInput(MainRuntimeView *self);
void __stdcall ClearRuntimeInputReference(MainRuntimeView *self);
RuntimeInputInterface **__stdcall RuntimeInputSlot(MainRuntimeView *self);
void __cdecl RefreshRuntimeInput();
void __cdecl ReinitializeRuntimeInput();
BOOL CALLBACK EnumerateRuntimeJoystick(const RuntimeInputDeviceInstanceView *instance, void *context);
BOOL CALLBACK ConfigureRuntimeInputAxis(const RuntimeInputObjectInstanceView *object, void *context);
