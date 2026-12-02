// The native member destructor receives this in ECX.
// Preserve that ordinary member boundary without changing its /GL owner.
#include "PbgResourceSession.hpp"
extern "C" void __stdcall PbgSessionDestructorBoundary(PbgResourceSessionView *session)
{
    session->~PbgResourceSessionView();
}
