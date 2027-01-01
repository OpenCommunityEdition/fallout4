#include "bspathfinding/bspathingsolution.h"
#include "bssystem/bstsmartpointer.h"
#include "shared/pathfinding/builders/pathbuilderhide.local.h"
#include "shared/pathfinding/searches/pathingrequesthide.h"

namespace PathBuilderHide { bool BuildHidePath(const BSTSmartPointer<PathingRequestHide, BSTSmartPointerIntrusiveRefCount> &, const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> &); }

namespace PathBuilderHide {

bool PathBuilderHidePath::BuildPath(const BSTSmartPointer<PathingRequestHide, BSTSmartPointerIntrusiveRefCount> &aspRequest,
                                    BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> &aspRetSolution) const {
    return BuildHidePath(aspRequest, aspRetSolution);
}

}  // namespace PathBuilderHide
