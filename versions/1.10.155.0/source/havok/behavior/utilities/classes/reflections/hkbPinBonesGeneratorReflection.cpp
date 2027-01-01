#include "havok/behavior/utilities/generator/pinbones/hkbpinbonesgenerator.h"
#include "havok/common/base/reflection/hkclass.h"

extern hkClass hkbPinBonesGeneratorClass;

const hkClass &hkbPinBonesGenerator::staticClass() {
    return hkbPinBonesGeneratorClass;
}
