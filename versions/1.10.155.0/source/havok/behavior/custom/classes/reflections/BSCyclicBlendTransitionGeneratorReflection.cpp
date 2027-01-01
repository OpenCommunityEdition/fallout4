#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/behavior/custom/generator/bscyclicblendtransition/bscyclicblendtransitiongenerator.h"

extern hkClass BSCyclicBlendTransitionGeneratorClass;

const hkClass &BSCyclicBlendTransitionGenerator::staticClass() {
    return BSCyclicBlendTransitionGeneratorClass;
}
