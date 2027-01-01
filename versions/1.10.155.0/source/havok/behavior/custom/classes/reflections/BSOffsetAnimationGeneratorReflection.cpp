#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/behavior/custom/generator/bsoffsetanimation/bsoffsetanimationgenerator.h"

extern hkClass BSOffsetAnimationGeneratorClass;

const hkClass &BSOffsetAnimationGenerator::staticClass() {
    return BSOffsetAnimationGeneratorClass;
}
