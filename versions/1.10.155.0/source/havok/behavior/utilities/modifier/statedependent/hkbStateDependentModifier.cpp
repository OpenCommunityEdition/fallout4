#include "havok/behavior/behavior/modifier/hkbmodifierutils.h"
#include "havok/behavior/utilities/modifier/statedependent/hkbstatedependentmodifier.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/context/hkbcontext.h"
#include "havok/source/behavior/behavior/generator/hkbgeneratoroutput.h"
#include "havok/source/behavior/behavior/modifier/hkbmodifier.h"
#include "havok/source/behavior/behavior/node/hkbbindable.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"
#include "havok/source/behavior/behavior/statemachine/hkbstatemachine.h"
#include "havok/source/common/base/container/array/hkarray.h"

void hkbStateDependentModifier::setModifier(hkbModifier *apHkbModifier) {
    m_modifier = apHkbModifier;
}

void hkbStateDependentModifier::setStateMachine(hkbStateMachine *apHkbStateMachine) {
    m_stateMachine = apHkbStateMachine;
}

hkbNode *hkbStateDependentModifier::cloneNode(hkbBehaviorGraph &arHkbBehaviorGraph) const {
    return new hkbStateDependentModifier(*this);
}

void hkbStateDependentModifier::predictiveModify(const hkbContext &arHkbContext, hkbGeneratorOutput &arHkbGeneratorOutput, float afValue) {
    if (m_isActive && m_modifier)
        hkbModifierUtils::modify(arHkbContext, *m_modifier, arHkbGeneratorOutput, afValue);
}

void hkbStateDependentModifier::modify(const hkbContext &arHkbContext, hkbGeneratorOutput &arHkbGeneratorOutput) {
    if (m_isActive && m_modifier)
        hkbModifierUtils::modify(arHkbContext, *m_modifier, arHkbGeneratorOutput, 0.0f);
}

void hkbStateDependentModifier::addStateId(int aiValue) {
    m_stateIds.pushBack(aiValue);
}
