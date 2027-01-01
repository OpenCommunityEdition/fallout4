#include "havok/behavior/behavior/modifier/hkbmodifierutils.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/context/hkbcontext.h"
#include "havok/source/behavior/behavior/generator/hkbgeneratoroutput.h"
#include "havok/source/behavior/behavior/modifier/eventdriven/hkbeventdrivenmodifier.h"
#include "havok/source/behavior/behavior/modifier/hkbmodifier.h"
#include "havok/source/behavior/behavior/modifier/wrapper/hkbmodifierwrapper.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"
#include "havok/source/behavior/behavior/variables/hkbvariablebindingset.h"

hkbEventDrivenModifier::hkbEventDrivenModifier() : hkbModifierWrapper(HKB_NODE_TYPE_EVENT_DRIVEN_MODIFIER), m_activateEventId(-1),
    m_deactivateEventId(-1), m_activeByDefault('\0'), m_isActive('\0') {
    m_userData |= 1;
}

void hkbEventDrivenModifier::activate(const hkbContext &arHkbContext) {
    m_isActive = m_activeByDefault;
}

void hkbEventDrivenModifier::predictiveModify(const hkbContext &arHkbContext, hkbGeneratorOutput &arHkbGeneratorOutput, float afValue) {
    if (m_isActive)
        hkbModifierUtils::modify(arHkbContext, *m_modifier, arHkbGeneratorOutput, afValue);
}

void hkbEventDrivenModifier::modify(const hkbContext &arHkbContext, hkbGeneratorOutput &arHkbGeneratorOutput) {
    if (m_isActive)
        hkbModifierUtils::modify(arHkbContext, *m_modifier, arHkbGeneratorOutput, 0.0f);
}

hkbNode *hkbEventDrivenModifier::cloneNode(hkbBehaviorGraph &arHkbBehaviorGraph) const {
    return new hkbEventDrivenModifier(*this);
}
