#include "havok/behavior/behavior/generator/blender/hkbblendergenerator.h"
#include "havok/common/base/reflection/hkclass.h"

extern hkClass hkbBlenderGeneratorClass;
extern hkClass hkbBlenderGeneratorChildInternalStateClass;

const hkClass &hkbBlenderGenerator::ChildInternalState::staticClass() {
    return hkbBlenderGeneratorChildInternalStateClass;
}

const hkClass &hkbBlenderGenerator::staticClass() {
    return hkbBlenderGeneratorClass;
}
