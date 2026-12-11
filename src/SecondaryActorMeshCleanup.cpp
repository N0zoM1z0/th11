#include "SecondaryActorInstructionRecords.hpp"
#include "VmBindings.hpp"

// The mesh storage has the same six-word layout as the VM binding block.
// Release its animation bindings and owned buffers before freeing the mesh.
void __stdcall DestroySecondaryHostMesh(StageMeshView *mesh)
{
    ReleaseVmBindingBlock(reinterpret_cast<VmBindingBlockView *>(mesh));
    delete mesh;
}
