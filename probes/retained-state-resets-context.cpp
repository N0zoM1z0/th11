#include "SecondaryActorInstructionAnimation.hpp"
#include "RetainedInputState.hpp"
SecondaryHostSpawnArguments *__stdcall ClearRetainedSpawnArguments(SecondaryHostSpawnArguments *);
void __cdecl ClearRetainedRendererTexture();
void __cdecl ClearRetainedRendererSprite();
extern "C" int __stdcall RetainedStateResetsProbe(SecondaryHostSpawnArguments *args, const RetainedInputStateView *input, unsigned int mask, int operation)
{
    switch (operation)
    {
    case 0: return ClearRetainedSpawnArguments(args) != 0;
    case 1: return input->PressedOrRepeated(mask);
    case 2: ClearRetainedRendererTexture(); break;
    case 3: ClearRetainedRendererSprite(); break;
    }
    return 0;
}
