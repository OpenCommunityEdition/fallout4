#include "havok/behavior/behavior/generator/hkbgeneratoroutpututils.h"
#include "havok/behavior/behavior/transitioneffect/manualselector/hkbmanualselectortransitioneffect.h"
#include "havok/behavior/behavior/utils/hkbcustomidselector.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/character/hkbcharacter.h"
#include "havok/source/behavior/behavior/context/hkbcontext.h"
#include "havok/source/behavior/behavior/generator/hkbgenerator.h"
#include "havok/source/behavior/behavior/generator/hkbgeneratoroutput.h"
#include "havok/source/behavior/behavior/node/hkbbindable.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"
#include "havok/source/behavior/behavior/project/hkbprojectdata.h"
#include "havok/source/behavior/behavior/statemachine/hkbstatemachine.h"
#include "havok/source/behavior/behavior/transitioneffect/hkbtransitioneffect.h"
#include "havok/source/behavior/behavior/variables/hkbvariablebindingset.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"

hkbManualSelectorTransitionEffect::hkbManualSelectorTransitionEffect() : hkbTransitionEffect(HKB_NODE_TYPE_END_OF_SPU_TRANSITION_EFFECTS),
                                                                     m_selectedIndex(0) {
    m_indexSelector = 0;
    m_currentTransitionEffect = 0;
    m_parentStateMachine = 0;
    m_referenceBehavior = 0;
}

hkbManualSelectorTransitionEffect::~hkbManualSelectorTransitionEffect() {
    for (int i = 0; i < m_transitionEffects.getSize(); ++i) {
        if (m_transitionEffects[i])
            m_transitionEffects[i]->removeReference();
    }
}

hkbManualSelectorTransitionEffect::hkbManualSelectorTransitionEffect(const hkbManualSelectorTransitionEffect &te) : hkbTransitionEffect(te), m_selectedIndex(te.m_selectedIndex), m_indexSelector(te.m_indexSelector), m_currentTransitionEffect(0), m_parentStateMachine(0), m_referenceBehavior(0) {
    m_transitionEffects = te.m_transitionEffects;
    for (int i = 0; i < m_transitionEffects.getSize(); ++i) {
        if (m_transitionEffects[i])
            m_transitionEffects[i]->addReference();
    }
}

void hkbManualSelectorTransitionEffect::activate(const hkbContext &arHkbContext) {
    selectCurrentTransitionEffect(arHkbContext);
    m_selfTransitionMode = m_currentTransitionEffect->m_selfTransitionMode;
    m_eventMode = m_currentTransitionEffect->m_eventMode;
    m_defaultEventMode = arHkbContext.m_character->getProjectData()->m_defaultEventMode;
    if (m_referenceBehavior && m_currentTransitionEffect->getVariableBindings())
        m_currentTransitionEffect->computePatchedBindings(arHkbContext, *m_referenceBehavior);
    m_currentTransitionEffect->setFromGenerator(m_fromGenerator);
    m_currentTransitionEffect->setToGenerator(m_toGenerator);
}

void hkbManualSelectorTransitionEffect::deactivate(const hkbContext &arHkbContext) {
    m_currentTransitionEffect = 0;
}

int hkbManualSelectorTransitionEffect::getMaxNumChildren(int flags) {
    if (flags & 1)
        return 1;
    return m_transitionEffects.getSize();
}

hkbNode *hkbManualSelectorTransitionEffect::cloneNode(hkbBehaviorGraph &arHkbBehaviorGraph) const {
    return new hkbManualSelectorTransitionEffect(*this);
}

void hkbManualSelectorTransitionEffect::generate(const hkbContext &arHkbContext, const hkbGeneratorOutput **apHkbGeneratorOutput,
                                                 hkbGeneratorOutput &arHkbGeneratorOutput, float afValue) const {
    if (&arHkbGeneratorOutput != *apHkbGeneratorOutput)
        hkbGeneratorOutputUtils::copyGeneratorOutput(**apHkbGeneratorOutput, arHkbGeneratorOutput);
}

bool hkbManualSelectorTransitionEffect::isDone() {
    if (m_currentTransitionEffect)
        return m_currentTransitionEffect->isDone();
    return true;
}

void hkbManualSelectorTransitionEffect::setParentStateMachine(const hkbContext &arHkbContext, const hkbStateMachine &arHkbStateMachine) {
    m_parentStateMachine = &arHkbStateMachine;
}

float hkbManualSelectorTransitionEffect::getFromGeneratorBlendOutTime() {
    if (m_currentTransitionEffect)
        return m_currentTransitionEffect->getFromGeneratorBlendOutTime();
    return 0.0f;
}

float hkbManualSelectorTransitionEffect::getToGeneratorBlendInTime() {
    if (m_currentTransitionEffect)
        return m_currentTransitionEffect->getToGeneratorBlendInTime();
    return 0.0f;
}

void hkbManualSelectorTransitionEffect::computePatchedBindings(const hkbContext &arHkbContext, const hkbBehaviorGraph &arHkbBehaviorGraph) {
    hkbTransitionEffect::computePatchedBindings(arHkbContext, arHkbBehaviorGraph);
    m_referenceBehavior = &arHkbBehaviorGraph;
}
