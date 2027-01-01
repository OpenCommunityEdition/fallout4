#include "havok/cloth/cloth/constraint/boneplanes/hclboneplanesconstraintset.h"
#include "havok/common/base/reflection/hkclass.h"

extern hkClass hclBonePlanesConstraintSetClass;
extern hkClass hclBonePlanesConstraintSetBonePlaneClass;

const hkClass &hclBonePlanesConstraintSet::BonePlane::staticClass() {
    return hclBonePlanesConstraintSetBonePlaneClass;
}

const hkClass &hclBonePlanesConstraintSet::staticClass() {
    return hclBonePlanesConstraintSetClass;
}
