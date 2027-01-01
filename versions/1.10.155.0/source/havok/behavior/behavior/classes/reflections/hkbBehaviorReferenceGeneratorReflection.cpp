#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/behavior/behavior/generator/behaviorreference/hkbbehaviorreferencegenerator.h"

extern hkClass hkbBehaviorReferenceGeneratorClass;

const hkClass &hkbBehaviorReferenceGenerator::staticClass() {
    return hkbBehaviorReferenceGeneratorClass;
}
