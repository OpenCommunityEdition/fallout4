#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/behavior/behavior/generator/posematching/hkbposematchinggenerator.h"

extern hkClass hkbPoseMatchingGeneratorClass;

const hkClass &hkbPoseMatchingGenerator::staticClass() {
    return hkbPoseMatchingGeneratorClass;
}
