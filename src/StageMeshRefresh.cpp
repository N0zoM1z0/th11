#include "StageMesh.hpp"

// Refresh the render vertices from their current mesh positions.
void __stdcall RefreshStageMeshVertices(StageMeshView *self)
{
    if (!self->rows)
        return;
    RenderVertex *vertex = self->vertices;
    CameraVector *source = self->positions;
    for (int row = 0; row < self->rows; ++row)
    {
        for (int column = 0; column < self->columns; ++column, ++source, ++vertex)
        {
            *reinterpret_cast<CameraVector *>(vertex) = *source;
            vertex->u = static_cast<float>(source->x / 640.0);
            vertex->v = static_cast<float>(source->y / 480.0);
            if (vertex->u < 0.0f)
                vertex->u = 0.0f;
            if (vertex->v < 0.0f)
                vertex->v = 0.0f;
        }
    }
}

void __stdcall SetStageMeshRowFlags(StageMeshView *self, unsigned int flags)
{
    for (int row = 0; row < self->rows - 1; ++row)
    {
        StageMeshVmView *vm = reinterpret_cast<StageMeshVmView *>(self->rowVms[row]);
        vm->flags = (vm->flags & ~0x70u) | ((flags & 7u) << 4);
    }
}
