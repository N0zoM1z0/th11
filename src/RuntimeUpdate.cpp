#include "RuntimeUpdate.hpp"
#include "InputBackend.hpp"
#include "GameInf.hpp"
#include "RuntimeCritical.hpp"

struct FrontInf;
struct TitleMenuView;
struct SecondaryGameplaySelectionView;
FrontInf *__cdecl CreateFront();
GameInf *__stdcall CreateGame(int mode);
void __cdecl DeleteGame();
void *__cdecl CreateEnding();
void __cdecl DeleteEnding();
TitleMenuView *__cdecl StartTitleMenu();
void __cdecl DeleteTitleMenu();
void __cdecl ReleaseRuntimeSceneOwners();
int __cdecl ProcessSoundQueue();
void __cdecl AdvanceRuntimeMusicFade();
int __cdecl UpdateAnimationDocumentSlots();
void __cdecl TraceRuntimeScene(const char *format, ...);
extern const char g_RuntimeSceneTrace[];
extern unsigned int g_TitleMenuStartupErrorFlags;
extern int g_MenuEntryMode, g_MenuPreviousVariant;
extern unsigned int g_StageVariant;
extern unsigned char g_RuntimeStageSelections[];
extern SecondaryGameplaySelectionView *g_SecondaryGameplaySelectionEC8;

namespace
{
struct RuntimeSceneView
{
    unsigned char unknown000[0x554];
    int current, next, previous, unknown560, restarting;
    unsigned char unknown568[0x800 - 0x568];
    int pendingWorker, unknown804, unknown808, frameResult;
    unsigned char unknown810[0x9a8 - 0x810];
    FrontInf *front;
    unsigned char unknown9ac[0x9c0 - 0x9ac];
    unsigned int clearColor;
};
struct RuntimeResizeState
{
    unsigned int enabled : 1;
    unsigned int pending : 1;
    unsigned int cycle : 2;
    unsigned int : 28;
    int delay;
};
struct RuntimeVariantState
{
    unsigned int current;
    int previous;
};
__forceinline RuntimeSceneView &Scene(MainRuntimeView *self)
{
    return *reinterpret_cast<RuntimeSceneView *>(self);
}
}

// 0x429030: frame housekeeping precedes scene changes.
int __fastcall UpdateRuntimeFrame(MainRuntimeView *self)
{
    if ((self->flags & 0x180) == 0x80 && !Scene(self).pendingWorker)
        g_TitleMenuStartupErrorFlags = 3;
    ProcessSoundQueue();
    AdvanceRuntimeMusicFade();
    PollKeyboardInput();
    if (UpdateAnimationDocumentSlots()) return 4;
    RuntimeResizeState &resize = *reinterpret_cast<RuntimeResizeState *>(
        reinterpret_cast<unsigned char *>(&g_MainRuntime) + 0xb40);
    if (!resize.delay || --resize.delay <= 0)
    {
        if (g_InputState.pressed & 0x800000)
        {
            resize.pending = 1;
            ++resize.cycle;
        }
    }
    int result = Scene(self).frameResult;
    if (result) return result == 2 ? 4 : 1;
    result = UpdateRuntimeScene(self);
    if (result != 1) return result;
    return 1;
}

// 0x42B0E0: both selector tables belong to this complete scene-transition owner.
int __stdcall UpdateRuntimeScene(MainRuntimeView *self)
{
    RuntimeSceneView &scene = Scene(self);
    if (scene.current != scene.next)
    {
        if (self->flags & 0x8000)
        {
            EnterCriticalSection(&self->criticalSections[5]);
            ++self->criticalDepth[5];
        }
        scene.previous = scene.current;
        TraceRuntimeScene(g_RuntimeSceneTrace, scene.current, scene.next);
        scene.clearColor = 0xff000000;
        switch (scene.next)
        {
        case 0:
            scene.next = 1;
            scene.front = CreateFront();
            if (scene.front) break;
            scene.next = 3;
        case 3:
            ReleaseRuntimeSceneOwners();
            LeaveRuntimeCriticalSection(self, 5);
            return 4;
        case 4:
            switch (scene.current)
            {
            case 1:
            case 2:
                StartTitleMenu();
                break;
            case 7:
                DeleteGame();
                StartTitleMenu();
                break;
            case 15:
                DeleteEnding();
                StartTitleMenu();
                break;
            }
            break;
        case 16:
            switch (scene.current)
            {
            case 2:
                break;
            case 7:
                DeleteGame();
                break;
            case 15:
                DeleteEnding();
                break;
            default:
                goto finished;
            }
            scene.next = 4;
            g_MenuEntryMode = 3;
            StartTitleMenu();
            break;
        case 7:
            if (scene.current == 4) DeleteTitleMenu();
            scene.restarting = 1;
            CreateGame(0);
            break;
        case 13:
            if (scene.current == 4) DeleteTitleMenu();
            scene.next = 7;
            scene.restarting = 1;
            CreateGame(1);
            break;
        case 12:
        {
            int mode = g_Game->mode;
            scene.restarting = 0;
            if (scene.current == 7) DeleteGame();
            scene.next = 7;
            CreateGame(mode);
            break;
        }
        case 10:
        {
            DeleteGame();
            scene.restarting = 1;
            scene.next = 7;
            RuntimeVariantState &variant = *reinterpret_cast<RuntimeVariantState *>(&g_StageVariant);
            variant.current = variant.previous;
            g_SecondaryGameplaySelectionEC8 = reinterpret_cast<SecondaryGameplaySelectionView *>(
                g_RuntimeStageSelections + variant.current * 0x40);
            CreateGame(0);
            break;
        }
        case 11:
        {
            DeleteGame();
            scene.restarting = 1;
            scene.next = 7;
            RuntimeVariantState &variant = *reinterpret_cast<RuntimeVariantState *>(&g_StageVariant);
            variant.current = variant.previous;
            g_SecondaryGameplaySelectionEC8 = reinterpret_cast<SecondaryGameplaySelectionView *>(
                g_RuntimeStageSelections + variant.current * 0x40);
            CreateGame(1);
            break;
        }
        case 14:
            DeleteGame();
            scene.restarting = 1;
            scene.next = 7;
            CreateGame(0);
            break;
        case 15:
            if (scene.current == 7) DeleteGame();
            CreateEnding();
            break;
        case 17:
            ReleaseRuntimeSceneOwners();
            LeaveRuntimeCriticalSection(self, 5);
            return 5;
        }
finished:
        scene.current = scene.next;
        if (self->flags & 0x8000)
        {
            LeaveCriticalSection(&self->criticalSections[5]);
            --self->criticalDepth[5];
        }
    }
    return 1;
}
