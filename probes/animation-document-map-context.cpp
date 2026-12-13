#include "AnimationDocument.hpp"
void __stdcall LoadAnimationDocumentMap(AnimationDocumentView *self, const char *filename);
extern "C" void __stdcall AnimationDocumentMapProbe(AnimationDocumentView *self, const char *filename)
{
    LoadAnimationDocumentMap(self, filename);
}
