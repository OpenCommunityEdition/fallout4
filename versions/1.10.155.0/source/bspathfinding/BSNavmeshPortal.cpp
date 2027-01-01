#include "bspathfinding/bsnavmeshportal.h"
#include "bspathfinding/bspathingdoor.h"
#include "bspathfinding/bspathingnumericidvisitor.h"

void BSNavmeshTriangleEdgePortal::FixupNumericID(BSPathingNumericIDVisitor &arVisitor) {
    arVisitor.FixupNumericID(OtherMeshID);
}

void BSNavmeshTriangleDoorPortal::FixupNumericID(BSPathingNumericIDVisitor &arVisitor) {
    spDoor->FixupNumericID(arVisitor);
}
