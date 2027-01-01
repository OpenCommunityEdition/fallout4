#include "bsdiag/debugcontexts.h"

DebugContext DebugContextTracker::GetUserContextInfo(DEBUG_CONTEXT aeUserContext) {
    DebugContext kDebugContext;
    kDebugContext.iId = aeUserContext;
    switch (aeUserContext) {
    case DEBUG_CONTEXT_USER_0:
        kDebugContext.pcName = "Artificial Intelligence";
        kDebugContext.iParentId = DEBUG_CONTEXT_NONE;
        break;
    case static_cast<DEBUG_CONTEXT>(13):
        kDebugContext.pcName = "Pathfinding";
        kDebugContext.iParentId = DEBUG_CONTEXT_USER_0;
        break;
    case static_cast<DEBUG_CONTEXT>(14):
        kDebugContext.pcName = "Combat AI";
        kDebugContext.iParentId = DEBUG_CONTEXT_USER_0;
        break;
    default:
        kDebugContext.pcName = 0;
        kDebugContext.iParentId = DEBUG_CONTEXT_NONE;
        break;
    }
    return kDebugContext;
}
