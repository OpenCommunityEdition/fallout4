#include "havok/behavior/behavior/generator/hkbgeneratoroutpututils.h"
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/character/hkbcharacter.h"
#include "havok/source/behavior/behavior/context/hkbcontext.h"
#include "havok/source/behavior/behavior/generator/behaviorreference/hkbbehaviorreferencegenerator.h"
#include "havok/source/behavior/behavior/generator/hkbgenerator.h"
#include "havok/source/behavior/behavior/generator/hkbgeneratoroutput.h"
#include "havok/source/behavior/behavior/node/hkbbindable.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"

hkbBehaviorReferenceGenerator::hkbBehaviorReferenceGenerator() : hkbGenerator(HKB_NODE_TYPE_BEHAVIOR_REFERENCE_GENERATOR) {}

hkbBehaviorReferenceGenerator::hkbBehaviorReferenceGenerator(const hkbBehaviorReferenceGenerator &arHkbBehaviorReferenceGenerator) :
                                                             hkbGenerator(arHkbBehaviorReferenceGenerator),
                                                             m_behaviorName(arHkbBehaviorReferenceGenerator.m_behaviorName) {
    hkbBehaviorGraph *pBehavior = arHkbBehaviorReferenceGenerator.m_behavior;
    m_behavior = pBehavior;
    if (pBehavior && m_userData == 0)
        pBehavior->addReference();
}

hkbBehaviorReferenceGenerator::~hkbBehaviorReferenceGenerator() {
    if (m_behavior && m_userData == 0)
        m_behavior->removeReference();
}

bool hkbBehaviorReferenceGenerator::isValid(const hkbCharacter *apHkbCharacter, hkStringPtr &arStringPtr) const {
    if (!m_behavior) {
        arStringPtr = "You must provide a behavior.";
        return false;
    }
    return true;
}

hkbNode *hkbBehaviorReferenceGenerator::cloneNode(hkbBehaviorGraph &arHkbBehaviorGraph) const {
    return new hkbBehaviorReferenceGenerator(*this);
}

void hkbBehaviorReferenceGenerator::generate(const hkbContext &arHkbContext, const hkbGeneratorOutput **apHkbGeneratorOutput,
                                             hkbGeneratorOutput &arHkbGeneratorOutput, float afValue) const {
    if (&arHkbGeneratorOutput != *apHkbGeneratorOutput)
        hkbGeneratorOutputUtils::copyGeneratorOutput(**apHkbGeneratorOutput, arHkbGeneratorOutput);
}

bool hkbBehaviorReferenceGenerator::canRecycleOutput() const {
    return true;
}

void hkbBehaviorReferenceGenerator::setBehavior(hkbBehaviorGraph *apHkbBehaviorGraph) {
    m_behavior = apHkbBehaviorGraph;
    if (apHkbBehaviorGraph && m_userData == 0)
        apHkbBehaviorGraph->addReference();
}
