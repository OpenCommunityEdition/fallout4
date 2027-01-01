#include "havok/cloth/cloth/constraint/antipinch/hclantipinchconstraintset.h"
#include "havok/common/base/reflection/hkclass.h"

extern hkClass hclAntiPinchConstraintSetClass;
extern hkClass hclAntiPinchConstraintSetPerParticleClass;

const hkClass &hclAntiPinchConstraintSet::PerParticle::staticClass() {
    return hclAntiPinchConstraintSetPerParticleClass;
}

const hkClass &hclAntiPinchConstraintSet::staticClass() {
    return hclAntiPinchConstraintSetClass;
}
