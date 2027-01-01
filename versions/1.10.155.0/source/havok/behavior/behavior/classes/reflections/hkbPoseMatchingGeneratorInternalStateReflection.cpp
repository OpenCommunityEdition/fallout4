#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/behavior/behavior/generator/posematching/hkbposematchinggeneratorinternalstate.h"

extern hkClass hkbPoseMatchingGeneratorInternalStateClass;

const hkClass &hkbPoseMatchingGeneratorInternalState::staticClass() {
    return hkbPoseMatchingGeneratorInternalStateClass;
}
