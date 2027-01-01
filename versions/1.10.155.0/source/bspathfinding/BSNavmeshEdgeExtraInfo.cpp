#include "bspathfinding/bsnavmeshedgeextrainfo.h"
#include "bspathfinding/bspathingnumericidvisitor.h"

void BSNavmeshEdgeExtraInfo::FixupNumericID(BSPathingNumericIDVisitor &arVisitor) {
    Portal.FixupNumericID(arVisitor);
}
