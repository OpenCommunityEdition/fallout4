#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/character/hkbcharacter.h"
#include "havok/source/behavior/behavior/generator/hkbgenerator.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"
#include "havok/source/behavior/custom/generator/dynamicanimationtagginggenerator/dynamicanimationtagginggenerator.h"

DynamicAnimationTaggingGenerator::DynamicAnimationTaggingGenerator() : hkbGenerator(static_cast<hkbNodeType>(21)) {
    m_userData |= FLAG_ACTIVE_ONLY;
    m_pDefaultGenerator = 0;
}

DynamicAnimationTaggingGenerator::DynamicAnimationTaggingGenerator(const DynamicAnimationTaggingGenerator &arDynamicAnimationTaggingGenerator) : hkbGenerator(arDynamicAnimationTaggingGenerator) {
    hkbGenerator *pDefaultGenerator = arDynamicAnimationTaggingGenerator.m_pDefaultGenerator;
    m_userData |= FLAG_ACTIVE_ONLY;
    m_pDefaultGenerator = pDefaultGenerator;
}

hkbNode *DynamicAnimationTaggingGenerator::cloneNode(hkbBehaviorGraph &arHkbBehaviorGraph) const {
    return new DynamicAnimationTaggingGenerator(*this);
}

int DynamicAnimationTaggingGenerator::getMaxNumChildren(int aiValue) {
    return m_pDefaultGenerator ? 1 : 0;
}

bool DynamicAnimationTaggingGenerator::isValid(const hkbCharacter *apHkbCharacter, hkStringPtr &arStringPtr) const {
    if (!m_pDefaultGenerator)
        arStringPtr = "Default Generator not set.";
    return arStringPtr.getLength() == 0;
}

bool DynamicAnimationTaggingGenerator::canRecycleOutput() const {
    return true;
}
