#include "SecondaryDebugSessionLifecycle.hpp"
#include <new>
#include <string.h>

extern SecondaryEclDebugOwner *g_SecondaryDebugSession;

SecondaryEclDebugOwner::SecondaryEclDebugOwner()
{
    // The original clears the entire session after its members are constructed.
    memset(this, 0, sizeof(*this));
    flags |= 2;
    g_SecondaryDebugSession = this;
}

SecondaryEclDebugOwner *__cdecl CreateSecondaryDebugSession()
{
    SecondaryEclDebugOwner *session = new SecondaryEclDebugOwner;
    if (RegisterSecondaryDebugSessionChains(session))
    {
        delete session;
        return 0;
    }
    return session;
}
