#include "HintPersistence.hpp"
#include "SharedFile.hpp"

extern "C" int __stdcall HintPersistenceProbe(HintInf *self, const char *filename,
    const void *buffer, unsigned int size)
{
    OpenSharedFileForWrite(filename);
    WriteSharedFile(buffer, size);
    return SaveRuntimeHintLists(self);
}
