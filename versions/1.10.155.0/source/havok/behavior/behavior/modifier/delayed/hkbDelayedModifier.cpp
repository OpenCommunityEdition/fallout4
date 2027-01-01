#include "havok/behavior/behavior/modifier/delayed/hkbdelayedmodifier.h"
#include "havok/behavior/behavior/modifier/hkbmodifierutils.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/context/hkbcontext.h"
#include "havok/source/behavior/behavior/generator/hkbgeneratoroutput.h"
#include "havok/source/behavior/behavior/modifier/hkbmodifier.h"
#include "havok/source/behavior/behavior/modifier/wrapper/hkbmodifierwrapper.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"
#include "havok/source/behavior/behavior/variables/hkbvariablebindingset.h"

hkbDelayedModifier::hkbDelayedModifier() : hkbModifierWrapper(HKB_NODE_TYPE_DELAYED_MODIFIER), m_delaySeconds(0.0f),
    m_durationSeconds(0.0f), m_secondsElapsed(0.0f), m_isActive('\0') {
}

hkbDelayedModifier::hkbDelayedModifier(const hkbDelayedModifier &apArg2) : hkbModifierWrapper(apArg2),
    m_delaySeconds(apArg2.m_delaySeconds), m_durationSeconds(apArg2.m_durationSeconds), m_secondsElapsed(0.0f), m_isActive('\0') {
}

void hkbDelayedModifier::activate(const hkbContext &arHkbContext) {
    m_secondsElapsed = 0.0f;
    m_isActive = isChildActive();
}

hkbNode *hkbDelayedModifier::cloneNode(hkbBehaviorGraph &arHkbBehaviorGraph) const {
    return new hkbDelayedModifier(*this);
}

void hkbDelayedModifier::predictiveModify(const hkbContext &arHkbContext, hkbGeneratorOutput &arHkbGeneratorOutput, float afValue) {
    if (m_isActive)
        hkbModifierUtils::modify(arHkbContext, *m_modifier, arHkbGeneratorOutput, afValue);
}

void hkbDelayedModifier::modify(const hkbContext &arHkbContext, hkbGeneratorOutput &arHkbGeneratorOutput) {
    if (m_isActive)
        hkbModifierUtils::modify(arHkbContext, *m_modifier, arHkbGeneratorOutput, 0.0f);
}

bool hkbDelayedModifier::isChildActive() const {
    return m_modifier && m_secondsElapsed >= m_delaySeconds &&
        (m_durationSeconds == 0.0f || m_secondsElapsed - m_delaySeconds <= m_durationSeconds);
}
