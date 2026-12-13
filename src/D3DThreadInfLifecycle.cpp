#include "D3DThreadInfLifecycle.hpp"

// The subclass has no additional destruction work. Its implicit virtual
// destructor invokes ThreadInf's actual worker-stop destructor.
D3DThreadInfView::D3DThreadInfView()
{
}
