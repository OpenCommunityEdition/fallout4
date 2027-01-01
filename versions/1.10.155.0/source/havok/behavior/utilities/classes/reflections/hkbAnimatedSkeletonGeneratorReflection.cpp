#include "havok/behavior/utilities/generator/animatedskeleton/hkbanimatedskeletongenerator.h"
#include "havok/common/base/reflection/hkclass.h"

extern hkClass hkbAnimatedSkeletonGeneratorClass;

const hkClass &hkbAnimatedSkeletonGenerator::staticClass() {
    return hkbAnimatedSkeletonGeneratorClass;
}
