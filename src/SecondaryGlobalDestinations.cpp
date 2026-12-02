#include "SecondaryActorState.hpp"

namespace
{
struct ScriptGlobals
{
    int integers[4];
    float reals[8];
};
__forceinline ScriptGlobals &Globals(SecondaryActorManagerView *actor)
{ return *reinterpret_cast<ScriptGlobals *>(actor->state.unknown124); }
__forceinline ScriptGlobals &FirstGlobals()
{ return Globals(g_SecondaryMaster->Slot(0)); }
__forceinline int *MasterInteger(unsigned int offset)
{ return reinterpret_cast<int *>(reinterpret_cast<unsigned char *>(g_SecondaryMaster) + offset); }
}

int *SecondaryActorManagerView::GlobalIntPointer(int reference)
{
    switch (reference)
    {
    case -9985: return &Globals(this).integers[0];
    case -9984: return &Globals(this).integers[1];
    case -9983: return &Globals(this).integers[2];
    case -9982: return &Globals(this).integers[3];
    case -9949: return MasterInteger(0x10);
    case -9948: return MasterInteger(0x14);
    case -9947: return MasterInteger(0x18);
    case -9943: return &FirstGlobals().integers[0];
    case -9942: return &FirstGlobals().integers[1];
    case -9941: return &FirstGlobals().integers[2];
    case -9940: return &FirstGlobals().integers[3];
    default: return 0;
    }
}

float *SecondaryActorManagerView::GlobalFloatPointer(int reference)
{
    switch (reference)
    {
    case -9981: return &Globals(this).reals[0];
    case -9980: return &Globals(this).reals[1];
    case -9979: return &Globals(this).reals[2];
    case -9978: return &Globals(this).reals[3];
    case -9935: return &Globals(this).reals[4];
    case -9934: return &Globals(this).reals[5];
    case -9933: return &Globals(this).reals[6];
    case -9932: return &Globals(this).reals[7];
    case -9939: return &FirstGlobals().reals[0];
    case -9938: return &FirstGlobals().reals[1];
    case -9937: return &FirstGlobals().reals[2];
    case -9936: return &FirstGlobals().reals[3];
    default: return 0;
    }
}
