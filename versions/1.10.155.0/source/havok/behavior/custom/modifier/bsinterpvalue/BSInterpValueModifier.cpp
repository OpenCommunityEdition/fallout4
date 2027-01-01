#include "havok/behavior/custom/modifier/bsinterpvalue/bsinterpvaluemodifier.h"
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/character/hkbcharacter.h"
#include "havok/source/behavior/behavior/context/hkbcontext.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"

namespace BSCustomUtils { float CalcTimeDeltaAdjustedGain(float, float); }

hkbNode *BSInterpValueModifier::cloneNode(hkbBehaviorGraph &arHkbBehaviorGraph) const {
    return new BSInterpValueModifier(*this);
}

void BSInterpValueModifier::activate(const hkbContext &arHkbContext) {
    m_timeStep = 0.0f;
}

void BSInterpValueModifier::update(const hkbContext &arHkbContext, float afValue) {
    m_timeStep = afValue;
    m_result = BSCustomUtils::CalcTimeDeltaAdjustedGain(m_gain, afValue) * (m_target - m_source) + m_source;
}

bool BSInterpValueModifier::isValid(const hkbCharacter *apHkbCharacter, hkStringPtr &arStringPtr) const {
    return true;
}
