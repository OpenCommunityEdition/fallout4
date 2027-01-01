#include "havok/cloth/cloth/constraint/transition/hcltransitionconstraintset.h"
#include "havok/common/base/reflection/hkclass.h"

extern hkClass hclTransitionConstraintSetClass;
extern hkClass hclTransitionConstraintSetPerParticleClass;

const hkClass &hclTransitionConstraintSet::PerParticle::staticClass() {
    return hclTransitionConstraintSetPerParticleClass;
}

const hkClass &hclTransitionConstraintSet::staticClass() {
    return hclTransitionConstraintSetClass;
}
