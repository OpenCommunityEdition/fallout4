#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/behavior/custom/generator/bsbehaviorgraphswap/bsbehaviorgraphswapgenerator.h"

extern hkClass BSBehaviorGraphSwapGeneratorClass;

const hkClass &BSBehaviorGraphSwapGenerator::staticClass() {
    return BSBehaviorGraphSwapGeneratorClass;
}
