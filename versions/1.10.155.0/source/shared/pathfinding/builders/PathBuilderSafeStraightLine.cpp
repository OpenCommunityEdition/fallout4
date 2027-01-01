#include "bspathfinding/bspathingsolution.h"
#include "bssystem/bstsmartpointer.h"
#include "shared/pathfinding/builders/pathbuildersafestraightline.local.h"
#include "shared/pathfinding/searches/pathingrequestsafestraightline.h"

namespace PathBuilderSafeStraightLine { bool BuildPathToSafeStraightLine(const BSTSmartPointer<PathingRequestSafeStraightLine, BSTSmartPointerIntrusiveRefCount> &, const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> &); }

namespace PathBuilderSafeStraightLine {

bool PathBuilderSafeStraightLinePath::BuildPath(const BSTSmartPointer<PathingRequestSafeStraightLine,
                                                BSTSmartPointerIntrusiveRefCount> &aspRequest,
                                                BSTSmartPointer<BSPathingSolution,
                                                BSTSmartPointerIntrusiveRefCount> &aspRetSolution) const {
    return BuildPathToSafeStraightLine(aspRequest, aspRetSolution);
}

}  // namespace PathBuilderSafeStraightLine
