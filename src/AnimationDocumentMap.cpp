#include "AnimationDocument.hpp"
#include "ResourceFile.hpp"
#include "FileSystem.hpp"
#include <stdio.h>
#include <string.h>

// Load the companion .map file and relocate its script/sprite offsets.
void __stdcall LoadAnimationDocumentMap(AnimationDocumentView *self, const char *filename)
{
    unsigned int size;
    char path[260];
    sprintf(path, "%s", filename);
    char *end = path + strlen(path);
    end[-3] = 'm';
    end[-2] = 'a';
    end[-1] = 'p';

    if (FileExists(path))
    {
        self->unknown130 = reinterpret_cast<unsigned int>(LoadResourceFile(path, &size, 1));
        for (int i = 0; i < self->scriptCount + self->spriteCount; ++i)
            reinterpret_cast<unsigned int *>(self->unknown130)[i] += self->unknown130;
    }
    else
        self->unknown130 = 0;
}
