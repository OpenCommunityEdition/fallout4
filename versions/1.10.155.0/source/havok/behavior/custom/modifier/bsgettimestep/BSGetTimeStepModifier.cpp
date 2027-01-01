#include "havok/behavior/custom/modifier/bsgettimestep/bsgettimestepmodifier.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/context/hkbcontext.h"
#include "havok/source/behavior/behavior/modifier/hkbmodifier.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"

BSGetTimeStepModifier::BSGetTimeStepModifier() : hkbModifier(static_cast<hkbNodeType>(111)) {
    m_userData |= 2;
    m_timeStep = 0.0f;
}

hkbNode *BSGetTimeStepModifier::cloneNode(hkbBehaviorGraph &arHkbBehaviorGraph) const {
    return new BSGetTimeStepModifier(*this);
}

void BSGetTimeStepModifier::update(const hkbContext &arHkbContext, float afValue) {
    m_timeStep = afValue;
}
