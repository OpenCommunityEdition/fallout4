#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/character/hkbcharacter.h"
#include "havok/source/behavior/behavior/context/hkbcontext.h"
#include "havok/source/behavior/behavior/generator/hkbgenerator.h"
#include "havok/source/behavior/behavior/node/hkbbindable.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"
#include "havok/source/behavior/behavior/transitioneffect/generator/hkbgeneratortransitioneffect.h"
#include "havok/source/common/base/types/hkbasetypes.h"

hkbGeneratorTransitionEffect::~hkbGeneratorTransitionEffect() {}

void hkbGeneratorTransitionEffect::deactivate(const hkbContext &arHkbContext) {
    m_timeInTransition = m_duration;
}

int hkbGeneratorTransitionEffect::getMaxNumChildren(int aiValue) {
    return 3;
}

bool hkbGeneratorTransitionEffect::isValid(const hkbCharacter *apHkbCharacter, hkStringPtr &arStringPtr) const {
    if (!m_transitionGenerator) {
        arStringPtr = "A child generator must be provided.";
        return false;
    }
    return true;
}

bool hkbGeneratorTransitionEffect::isDone() {
    return m_timeInTransition > 0.0f && m_duration - m_timeInTransition <= 0.0f && m_toGeneratorState.val() == 3;
}

void hkbGeneratorTransitionEffect::setTransitionGenerator(hkbGenerator *apHkbGenerator) {
    m_transitionGenerator = apHkbGenerator;
}

hkbGenerator *hkbGeneratorTransitionEffect::getTransitionGenerator() const {
    return m_transitionGenerator;
}

hkbNode *hkbGeneratorTransitionEffect::cloneNode(hkbBehaviorGraph &arHkbBehaviorGraph) const {
    return new hkbGeneratorTransitionEffect(*this);
}

float hkbGeneratorTransitionEffect::getFromGeneratorBlendOutTime() {
    return m_effectiveBlendInDuration;
}

float hkbGeneratorTransitionEffect::getToGeneratorBlendInTime() {
    return m_effectiveBlendOutDuration;
}
