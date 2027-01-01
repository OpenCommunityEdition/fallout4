#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/generator/hkbgenerator.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"
#include "havok/source/behavior/custom/generator/bsbehaviorgraphswap/bsbehaviorgraphswapgenerator.h"
#include "havok/source/behavior/custom/generator/bsbehaviorgraphswap/ibehaviorgraphswapsingleton.h"

IBehaviorGraphSwapSingleton::~IBehaviorGraphSwapSingleton() {}

BSBehaviorGraphSwapGenerator::BSBehaviorGraphSwapGenerator() : hkbGenerator(static_cast<hkbNodeType>(22)) {
    m_userData |= FLAG_ACTIVE_ONLY;
    m_pDefaultGenerator = 0;
}

BSBehaviorGraphSwapGenerator::BSBehaviorGraphSwapGenerator(const BSBehaviorGraphSwapGenerator &arBehaviorGraphSwapGenerator) :
                                                           hkbGenerator(arBehaviorGraphSwapGenerator) {
    hkbGenerator *pDefaultGenerator = arBehaviorGraphSwapGenerator.m_pDefaultGenerator;
    m_userData |= FLAG_ACTIVE_ONLY;
    m_pDefaultGenerator = pDefaultGenerator;
}

hkbNode *BSBehaviorGraphSwapGenerator::cloneNode(hkbBehaviorGraph &arHkbBehaviorGraph) const {
    return new BSBehaviorGraphSwapGenerator(*this);
}

int BSBehaviorGraphSwapGenerator::getMaxNumChildren(int aiValue) {
    return m_pDefaultGenerator ? 1 : 0;
}

bool BSBehaviorGraphSwapGenerator::canRecycleOutput() const {
    return true;
}
