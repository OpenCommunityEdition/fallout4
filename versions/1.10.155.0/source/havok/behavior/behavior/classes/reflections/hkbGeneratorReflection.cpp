#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/behavior/behavior/generator/hkbgenerator.h"

extern hkClass hkbGeneratorClass;

const hkClass &hkbGenerator::staticClass() {
    return hkbGeneratorClass;
}
