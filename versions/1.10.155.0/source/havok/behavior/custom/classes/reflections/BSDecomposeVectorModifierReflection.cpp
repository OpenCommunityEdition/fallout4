#include "havok/behavior/custom/modifier/bsdecomposevector/bsdecomposevectormodifier.h"
#include "havok/common/base/reflection/hkclass.h"

extern hkClass BSDecomposeVectorModifierClass;

const hkClass &BSDecomposeVectorModifier::staticClass() {
    return BSDecomposeVectorModifierClass;
}
