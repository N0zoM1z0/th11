void __cdecl SetRetainedRendererCacheC4();
void __cdecl InvalidateRetainedRendererGeometry();
void __cdecl InvalidateRetainedRendererPointFilter();
void __cdecl InvalidateRetainedRendererCacheC4();
void __cdecl InvalidateRetainedRendererCacheC3();
void __cdecl SetRetainedRendererBlendSeven();
void __cdecl InvalidateRetainedRendererCacheC1();
void __stdcall SetRetainedAnimationTimeScale(float scale);
int __cdecl ReadRetainedSpellPhase();
void __cdecl SetRetainedSpellFlag3();

extern "C" int __stdcall RetainedRendererStateControlsProbe(float scale, int operation)
{
    switch (operation)
    {
    case 0: SetRetainedRendererCacheC4(); break;
    case 1: InvalidateRetainedRendererGeometry(); break;
    case 2: InvalidateRetainedRendererPointFilter(); break;
    case 3: InvalidateRetainedRendererCacheC4(); break;
    case 4: InvalidateRetainedRendererCacheC3(); break;
    case 5: SetRetainedRendererBlendSeven(); break;
    case 6: InvalidateRetainedRendererCacheC1(); break;
    case 7: SetRetainedAnimationTimeScale(scale); break;
    case 8: return ReadRetainedSpellPhase();
    case 9: SetRetainedSpellFlag3(); break;
    }
    return 0;
}
