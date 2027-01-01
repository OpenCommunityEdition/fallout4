#include "havok/behavior/behavior/generator/parametricmotion/hkbparametricmotiongenerator.h"
#include "havok/common/base/reflection/hkclass.h"

extern hkClass hkbParametricMotionGeneratorClass;

const hkClass &hkbParametricMotionGenerator::staticClass() {
    return hkbParametricMotionGeneratorClass;
}
