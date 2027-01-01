#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/behavior/custom/generator/dynamicanimationtagginggenerator/dynamicanimationtagginggenerator.h"

extern hkClass DynamicAnimationTaggingGeneratorClass;

const hkClass &DynamicAnimationTaggingGenerator::staticClass() {
    return DynamicAnimationTaggingGeneratorClass;
}
