#include "havok/common/base/reflection/attributes/hkattributes.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/source/behavior/behavior/attributes/hkbattributes.h"
#include "havok/source/behavior/custom/generator/bsoffsetanimation/bsoffsetanimationgenerator.h"

extern const hkClass BSOffsetAnimationGeneratorClass;

const hkClass &BSOffsetAnimationGenerator::staticClass() {
    return BSOffsetAnimationGeneratorClass;
}
