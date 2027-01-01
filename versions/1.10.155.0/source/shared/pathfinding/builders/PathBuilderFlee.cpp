#include "bspathfinding/bspathingsolution.h"
#include "bssystem/bstsmartpointer.h"
#include "shared/pathfinding/builders/pathbuilderflee.local.h"
#include "shared/pathfinding/searches/pathingrequestflee.h"

namespace PathBuilderFlee { bool BuildFleePath(const BSTSmartPointer<PathingRequestFlee, BSTSmartPointerIntrusiveRefCount> &, const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> &); }

namespace PathBuilderFlee {

bool PathBuilderFleePath::BuildPath(const BSTSmartPointer<PathingRequestFlee, BSTSmartPointerIntrusiveRefCount> &aspRequest,
                                    BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> &aspRetSolution) const {
    return BuildFleePath(aspRequest, aspRetSolution);
}

}  // namespace PathBuilderFlee
