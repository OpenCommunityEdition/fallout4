#include "bspathfinding/bspathingsolution.h"
#include "bssystem/bstsmartpointer.h"
#include "shared/pathfinding/builders/pathbuilderoptimallocation.local.h"
#include "shared/pathfinding/searches/pathingrequestoptimallocation.h"

namespace PathBuilderOptimalLocation { bool BuildOptimalLocationPath(const BSTSmartPointer<PathingRequestOptimalLocation, BSTSmartPointerIntrusiveRefCount> &, const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> &); }

namespace PathBuilderOptimalLocation {

bool PathBuilderOptimalLocationPath::BuildPath(const BSTSmartPointer<PathingRequestOptimalLocation,
                                               BSTSmartPointerIntrusiveRefCount> &aspRequest,
                                               BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> &aspRetSolution) const {
    return BuildOptimalLocationPath(aspRequest, aspRetSolution);
}

}  // namespace PathBuilderOptimalLocation
