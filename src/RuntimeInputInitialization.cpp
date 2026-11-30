#include "RuntimeInputInitialization.hpp"
#include "ErrorLog.hpp"

extern "C" HRESULT WINAPI DirectInput8Create(HINSTANCE, DWORD, const GUID &, void **, IUnknown *);
extern const GUID g_RuntimeInput8InterfaceId, g_RuntimeSystemKeyboardId;
extern const RuntimeInputDataFormat g_RuntimeKeyboardDataFormat, g_RuntimeJoystickDataFormat;
extern const char g_RuntimeInputUnavailable[], g_RuntimeInputFormatError[], g_RuntimeInputCooperativeError[];
extern const char g_RuntimeInputReady[], g_RuntimeJoystickReady[];

namespace
{
__forceinline RuntimeInputOwnerView &Input(MainRuntimeView *self)
{
    return *reinterpret_cast<RuntimeInputOwnerView *>(self);
}
__forceinline void ReleaseInterface(RuntimeInputOwnerView &input)
{
    if (input.input) { input.input->Release(); input.input = 0; }
}
__forceinline void ReleaseKeyboard(RuntimeInputOwnerView &input)
{
    if (input.keyboard) { input.keyboard->Release(); input.keyboard = 0; }
}
struct RuntimeInputAvailability
{
    unsigned int unknown0 : 10;
    unsigned int keyboard : 1;
    unsigned int joystick : 1;
    unsigned int : 20;
};
__forceinline void RefreshInputAvailability()
{
    g_MainRuntime.flags &= ~0xc00u;
    InitializeRuntimeInput(&g_MainRuntime);
    RuntimeInputAvailability &flags = *reinterpret_cast<RuntimeInputAvailability *>(&g_MainRuntime.flags);
    flags.keyboard = Input(&g_MainRuntime).keyboard != 0;
    flags.joystick = Input(&g_MainRuntime).joystick != 0;
}
}

void __stdcall ReleaseRuntimeInput(MainRuntimeView *self)
{
    ReleaseInterface(Input(self));
}

RuntimeInputInterface *__stdcall GetRuntimeInput(MainRuntimeView *self)
{
    return Input(self).input;
}

void __stdcall ClearRuntimeInputReference(MainRuntimeView *self)
{
    Input(self).input = 0;
}

RuntimeInputInterface **__stdcall RuntimeInputSlot(MainRuntimeView *self)
{
    return &Input(self).input;
}

int __stdcall InitializeRuntimeInput(MainRuntimeView *self)
{
    RuntimeInputOwnerView &input = Input(self);
    HINSTANCE instance = *reinterpret_cast<HINSTANCE *>(
        reinterpret_cast<unsigned char *>(&g_MainRuntime) + 0xb10);
    if (input.options & 8) return -1;
    if (FAILED(DirectInput8Create(instance, 0x800, g_RuntimeInput8InterfaceId,
        reinterpret_cast<void **>(&input.input), 0)))
    {
        input.input = 0;
        AppendLog(&g_RuntimeLog.buffer, g_RuntimeInputUnavailable);
        return -1;
    }
    if (FAILED(input.input->CreateDevice(g_RuntimeSystemKeyboardId, &input.keyboard, 0)))
    {
        ReleaseInterface(input);
        AppendLog(&g_RuntimeLog.buffer, g_RuntimeInputUnavailable);
        return -1;
    }
    if (FAILED(input.keyboard->SetDataFormat(&g_RuntimeKeyboardDataFormat)))
    {
        ReleaseKeyboard(input);
        ReleaseInterface(input);
        AppendLog(&g_RuntimeLog.buffer, g_RuntimeInputFormatError);
        return -1;
    }
    if (FAILED(input.keyboard->SetCooperativeLevel(input.window, 0x16)))
    {
        ReleaseKeyboard(input);
        ReleaseRuntimeInput(self);
        AppendLog(&g_RuntimeLog.buffer, g_RuntimeInputCooperativeError);
        return -1;
    }
    input.keyboard->Acquire();
    AppendLog(&g_RuntimeLog.buffer, g_RuntimeInputReady);
    input.input->EnumDevices(4, EnumerateRuntimeJoystick, 0, 1);
    if (input.joystick)
    {
        input.joystick->SetDataFormat(&g_RuntimeJoystickDataFormat);
        input.joystick->SetCooperativeLevel(input.window, 0x0a);
        RuntimeInputCapabilities &capabilities = Input(&g_MainRuntime).capabilities;
        capabilities.size = sizeof(capabilities);
        input.joystick->GetCapabilities(&capabilities);
        input.joystick->EnumObjects(ConfigureRuntimeInputAxis, 0, 0);
        AppendLog(&g_RuntimeLog.buffer, g_RuntimeJoystickReady);
    }
    return 0;
}

void __cdecl RefreshRuntimeInput()
{
    RefreshInputAvailability();
}

BOOL CALLBACK EnumerateRuntimeJoystick(const RuntimeInputDeviceInstanceView *instance, void *)
{
    RuntimeInputOwnerView &input = Input(&g_MainRuntime);
    if (!input.joystick)
        if (FAILED(input.input->CreateDevice(instance->instance, &input.joystick, 0))) return TRUE;
    return FALSE;
}

BOOL CALLBACK ConfigureRuntimeInputAxis(const RuntimeInputObjectInstanceView *object, void *)
{
    if (object->type & 3)
    {
        RuntimeInputRange range;
        range.header.size = sizeof(range);
        range.header.headerSize = sizeof(range.header);
        range.header.object = object->type;
        range.header.how = 2;
        range.minimum = -1000;
        range.maximum = 1000;
        const GUID &rangeProperty = *reinterpret_cast<const GUID *>(4);
        if (FAILED(Input(&g_MainRuntime).joystick->SetProperty(rangeProperty, &range.header)))
            return FALSE;
    }
    return TRUE;
}

void __cdecl ReinitializeRuntimeInput()
{
    RefreshInputAvailability();
}
