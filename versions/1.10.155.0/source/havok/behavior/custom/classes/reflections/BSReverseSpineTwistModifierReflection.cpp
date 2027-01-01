#include "havok/behavior/custom/modifier/bsreversespinetwist/bsreversespinetwistmodifier.h"
#include "havok/common/base/reflection/hkclass.h"

extern hkClass BSSpringStateClass;
extern hkClass BSReverseSpineTwistModifierClass;

const hkClass &BSReverseSpineTwistModifier::staticClass() {
    return BSReverseSpineTwistModifierClass;
}

const hkClass &BSSpringState::staticClass() {
    return BSSpringStateClass;
}
