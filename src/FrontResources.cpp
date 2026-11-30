#include "Front.hpp"
#include "AsciiLifecycle.hpp"
#include "ErrorLog.hpp"
#include "ResourceFile.hpp"
#include "FileSystem.hpp"
#include "RuntimeSurfaces.hpp"
#include "RuntimeSoundInitialization.hpp"
#include "ReplayLeaderboardRuntime.hpp"
#include <new>
#include <string.h>

extern const char g_FrontAsciiInitializationError[];
extern const char g_RuntimeMusicFormatName[], g_RuntimeMusicInitializationError[];
int __cdecl LoadFrontDocuments();

namespace
{
__forceinline AsciiManagerObject *CreateFrontAsciiManager()
{
    AsciiManagerObject *ascii = new AsciiManagerObject;
    if (InitializeAsciiManager(ascii))
    {
        delete ascii;
        return 0;
    }
    return ascii;
}
}

// 0x4289E0: the resource worker uses the published HUD and consumes no argument.
unsigned int __cdecl LoadFrontResources()
{
    FrontInf *self = g_Front;
    self->animation = reinterpret_cast<AnimationFileView *>(AcquireAnimationDocument(1, "sig.anm"));
    if (!self->animation) goto failed;
    self->drawChain->flags |= 2;
    self->animationState = 1;
    if (!CreateFrontAsciiManager())
    {
        AppendLog(&g_RuntimeLog.buffer, g_FrontAsciiInitializationError);
        goto failed;
    }
    self->overlayState = 1;
    reinterpret_cast<RuntimeSurfaceOwnerView *>(&g_MainRuntime)->animation =
        reinterpret_cast<AnimationFileView *>(AcquireAnimationDocument(0, "text.anm"));
    if (!reinterpret_cast<RuntimeSurfaceOwnerView *>(&g_MainRuntime)->animation) goto failed;
    g_SoundManagerQueue.records = reinterpret_cast<SoundTrackRecord *>(
        LoadResourceFile(g_RuntimeMusicFormatName, 0, 0));
    if (!g_SoundManagerQueue.records)
        AppendLog(&g_RuntimeLog.buffer, g_RuntimeMusicInitializationError);
    InitializeRuntimeSoundEffects(&g_SoundManagerQueue);
    if (FileExists(g_RuntimeMusicArchiveName))
    {
        if (!(reinterpret_cast<unsigned char *>(&g_MainRuntime)[0x200] & 0x10))
            PrepareRuntimeMusicArchive(&g_SoundManagerQueue);
        else
            strcpy(reinterpret_cast<RuntimeSoundOwnerView *>(&g_SoundManagerQueue)->archiveName,
                "thbgm.dat");
    }
    LoadFrontDocuments();
    self->updateChain->flags |= 2;
    CreateReplayLeaderboardRuntime();
    return 0;
failed:
    *reinterpret_cast<int *>(reinterpret_cast<unsigned char *>(&g_MainRuntime) + 0x558) = 3;
    self->updateChain->flags |= 2;
    return 0;
}
