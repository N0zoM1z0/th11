#include "BulletDrawing.hpp"

// Independent original entry. The registered draw callback additionally
// tests the game's paused-drawing flag; this operation does not.
int __stdcall DrawAllBulletLayers(BulletDrawManagerView *self)
{
    for (int layer = 0; layer < 6; ++layer)
        self->DrawLayer(layer);
    return 1;
}
