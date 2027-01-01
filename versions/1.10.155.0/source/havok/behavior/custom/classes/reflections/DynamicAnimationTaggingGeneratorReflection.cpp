#include "havok/common/base/reflection/attributes/hkattributes.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/source/behavior/custom/generator/dynamicanimationtagginggenerator/dynamicanimationtagginggenerator.h"

extern const hkClass DynamicAnimationTaggingGeneratorClass;

const hkClass &DynamicAnimationTaggingGenerator::staticClass() {
    return DynamicAnimationTaggingGeneratorClass;
}
