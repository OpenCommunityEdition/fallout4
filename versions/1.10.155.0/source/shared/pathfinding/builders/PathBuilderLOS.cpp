#include "bspathfinding/bspathingsolution.h"
#include "bssystem/bstsmartpointer.h"
#include "shared/pathfinding/builders/pathbuilderlos.local.h"
#include "shared/pathfinding/searches/pathingrequestlos.h"

namespace PathBuilderLOS { bool BuildLOSPath(const BSTSmartPointer<PathingRequestLOS, BSTSmartPointerIntrusiveRefCount> &, const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> &); }

namespace PathBuilderLOS {

bool PathBuilderLOSPath::BuildPath(const BSTSmartPointer<PathingRequestLOS, BSTSmartPointerIntrusiveRefCount> &aspRequest,
                                   BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> &aspRetSolution) const {
    return BuildLOSPath(aspRequest, aspRetSolution);
}

}  // namespace PathBuilderLOS
