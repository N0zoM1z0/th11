#include "StageResource.hpp"
#include "ResourceFile.hpp"
#include "ErrorLog.hpp"
#include <stdlib.h>
#include <string.h>

int __stdcall LoadStageResource(StageResourceView *self, const char *filename)
{
    if (!self->source)
    {
        g_StageResourceName[0] = '\0';
        strcat(g_StageResourceName, filename);
        self->source = LoadResourceFile(g_StageResourceName, &self->sourceSize, 0);
        if (!self->source)
            return -1;
    }
    unsigned int bytes = self->sourceSize;
    self->data = static_cast<StageBlobHeaderView *>(malloc(bytes));
    bytes = self->sourceSize;
    const void *source = self->source;
    memcpy(self->data, source, bytes);
    self->animation = AcquireAnimationDocument((self->variant & 1) + 3,
        self->data->animationFilename);
    if (!self->animation)
    {
        AppendLog(&g_RuntimeLog.buffer, g_StageAnimationError);
        return -1;
    }
    unsigned char *base = reinterpret_cast<unsigned char *>(self->data);
    // Object offsets start immediately after the 0x90-byte stage blob header.
    self->objects = reinterpret_cast<unsigned char **>(self->data + 1);
    self->section004 = base + self->data->section004Offset;
    self->section008 = base + self->data->section008Offset;
    for (int i = 0; i < self->data->objectCount; ++i)
        self->objects[i] += reinterpret_cast<unsigned int>(self->data);
    // Allocate one real native-size VM record for every declared VM slot.
    int vmCount = self->data->vmCount;
    self->vms = malloc(vmCount * sizeof(StageEmbeddedVm));
    return 0;
}
