#include "D3DThreadInfLifecycle.hpp"
#include <new>

// The subclass has no additional destruction work. Its implicit virtual
// destructor invokes ThreadInf's actual worker-stop destructor.
D3DThreadInfView::D3DThreadInfView()
{
}

// The separate global construction entry initializes the existing object.
extern D3DThreadInfView g_D3DThreadInf;

D3DThreadInfView *__cdecl ConstructGlobalD3DThreadInf()
{
    return new (&g_D3DThreadInf) D3DThreadInfView;
}
