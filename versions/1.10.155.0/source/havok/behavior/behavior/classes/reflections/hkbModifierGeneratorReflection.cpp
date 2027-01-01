#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/behavior/behavior/generator/modifier/hkbmodifiergenerator.h"

extern hkClass hkbModifierGeneratorClass;

const hkClass &hkbModifierGenerator::staticClass() {
    return hkbModifierGeneratorClass;
}
