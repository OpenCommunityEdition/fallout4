#include "bsmain/bscombinedtrishape.h"
#include "bsmain/bsmergeinstancedtrishape.h"
#include "gamebryo/corelibs/nimain/bsgeometry.h"
#include "gamebryo/corelibs/nimain/niobject.h"

bool BSGeometry::IsEqual(NiObject *pkObject) {
    return false;
}

BSGeometry * BSGeometry::IsGeometry() {
    return this;
}

BSCombinedTriShape * BSGeometry::IsBSCombinedTriShape() {
    return 0;
}

BSMergeInstancedTriShape * BSGeometry::IsBSMergeInstancedTriShape() {
    return 0;
}
