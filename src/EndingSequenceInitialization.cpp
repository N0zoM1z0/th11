#include "DirectPositionAnimationFileView.hpp"
#include "EndingSequence.hpp"
#include "ChainRegistration.hpp"
#include "AsciiLifecycle.hpp"
#include "AnimationVmFactory.hpp"
#include "SecondaryActorRuntime.hpp"
#include "SecondaryGameplay.hpp"
#include "ResourceFile.hpp"
#include "ErrorLog.hpp"
#include <new>
#include <stddef.h>
#include <string.h>

extern unsigned int g_ReplayStageBonus;
extern char g_SecondaryProgramFilename[];

namespace
{
// The saved statistics trailer begins at +0x2ddd4. The twelve ending
// records occupy its +0x16..+0x21 bytes, followed by the completion byte.
struct EndingStatisticsView
{
    unsigned char unknown000[0x2ddea];
    unsigned char endingFlags[12];
    unsigned char completion;
};
typedef char EndingFlagsOffset[(offsetof(EndingStatisticsView, endingFlags) == 0x2ddea) ? 1 : -1];
typedef char EndingCompletionOffset[(offsetof(EndingStatisticsView, completion) == 0x2ddf6) ? 1 : -1];
enum { EndingSeen = 1, EndingDifficultyFlag = 0x10 };


struct EndingChainElement : ChainElement
{
    EndingChainElement()
    {
        flags &= ~1u;
        auxiliaryCallback = unknown0c = callback = 0;
        priority = 0;
        link.element = this;
        link.previous = link.next = 0;
    }
};
inline EndingChainElement *MakeEndingChain(EndingSequenceView *self, ChainCallback callback)
{
    EndingChainElement *element = new EndingChainElement;
    element->flags |= 3;
    element->callback = callback;
    element->unknown0c = 0;
    element->auxiliaryCallback = 0;
    element->context = self;
    return element;
}
}

// Complete native 0x40EC90..0x40EEBE. The ending index selects one of twelve
// eNN.msg files and updates the observed persistent seen/completion cells.
int __stdcall InitializeEndingSequence(EndingSequenceView *self)
{
    ChainElement *element = MakeEndingChain(self, EndingSequenceUpdateCallback);
    AddToUpdateChain(element, 28);
    self->update = element;
    element = MakeEndingChain(self, EndingSequenceDrawCallback);
    AddToDrawChain(element, 52);
    self->draw = element;

    CameraVector position = {480.0f, 392.0f, 0.0f};
    unsigned int &transition = g_AsciiManager->unknown184b4;
    if (!transition)
    {
        DirectPositionAnimationFileView *file = reinterpret_cast<DirectPositionAnimationFileView *>(g_AsciiManager->animation);
        transition = file->CreateDirectPositionAnimationVmId(&position, 16, 22).value;
    }

    self->ending = 3 * g_MeshEffectSelection0 + g_MeshEffectSelection1;
    if (!g_ReplayStageBonus) self->ending += 6;
    int ending = self->ending;
    EndingStatisticsView *statistics = reinterpret_cast<EndingStatisticsView *>(g_SecondaryGameplayStatistics);
    const ptrdiff_t offset = ending + offsetof(EndingStatisticsView, endingFlags);
    if (!reinterpret_cast<const unsigned char *>(statistics)[offset]) self->stateFlags |= 1;
    if (!statistics->completion) self->stateFlags |= 2;
    statistics->endingFlags[self->ending] = EndingSeen;
    if (g_SecondaryActorDifficulty >= 1)
        statistics->endingFlags[self->ending] |= EndingDifficultyFlag;
    if (self->ending >= 6) statistics->completion = 1;

    const char *filename = g_EndingScriptFilenames[self->ending];
    g_SecondaryProgramFilename[0] = 0;
    strcat(g_SecondaryProgramFilename, filename);
    self->data = LoadResourceFile(g_SecondaryProgramFilename, 0, 0);
    if (!self->data)
    {
        AppendLog(&g_RuntimeLog.buffer, g_EndingDataCorruptMessage);
        return -1;
    }
    self->text = new EndingTextPlayerView(self->data +
        *reinterpret_cast<const unsigned int *>(self->data + 4));
    return 0;
}
