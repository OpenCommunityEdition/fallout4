#include "havok/source/behavior/custom/generator/bsbehaviorgraphswap/bsbehaviorgraphswapgenerator.h"
#include "havok/source/behavior/custom/generator/bsbehaviorgraphswap/ibehaviorgraphswapsingleton.h"

IBehaviorGraphSwapSingleton::~IBehaviorGraphSwapSingleton() {}

bool BSBehaviorGraphSwapGenerator::canRecycleOutput() const {
    return true;
}
