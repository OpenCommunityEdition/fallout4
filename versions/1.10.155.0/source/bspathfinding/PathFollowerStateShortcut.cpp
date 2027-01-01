#include <float.h>
#include "bshavok/bhkcollisionquery.h"
#include "bspathfinding/pathfollowerstateshortcut.h"
#include "havok/source/physics/physics/collide/shape/convex/sphere/hknpsphereshape.h"

namespace bhkCollisionQuery { bhkCollisionQuery::ResultsState GetResults(const bhkCollisionQueryResultHandle &arRequestHandle, bhkCollisionQueryResult &arResults, bhkCollisionQueryRequest *apOriginalRequest); }

PathFollowerStateShortcut::PathFollowerStateShortcut() : fNextTraceTime(-FLT_MAX), uiCurrentPathNodeIndex(0xFFFFFFFF),
                                                     uiCurrentTraceNodeIndex(0xFFFFFFFF), bCanShortcut(false) {}

PathFollowerStateShortcut::TraceResult PathFollowerStateShortcut::CheckTraceResults() {
    int eResult = -1;
    if (hCastResult.IsValid()) {
        bhkCollisionQueryResult result;
        switch (bhkCollisionQuery::GetResults(hCastResult, result, 0)) {
        case bhkCollisionQuery::RS_READY:
            eResult = result.HasHit() ? 2 : 1;
            hCastResult.Invalidate();
            break;
        case bhkCollisionQuery::RS_PENDING:
            eResult = 0;
            break;
        case bhkCollisionQuery::RS_EXPIRED:
            hCastResult.Invalidate();
            eResult = 0;
            break;
        }
    }
    return static_cast<TraceResult>(eResult);
}
