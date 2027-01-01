#include "havok/behavior/behavior/modifier/jiggler/hkbjigglergroup.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/context/hkbcontext.h"
#include "havok/source/behavior/behavior/generator/hkbgeneratoroutput.h"
#include "havok/source/behavior/behavior/modifier/jiggler/hkbjigglermodifier.h"
#include "havok/source/behavior/behavior/node/hkbbindable.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"
#include "havok/source/common/base/container/array/hkarray.h"

void hkbJigglerModifier::modify(const hkbContext &arHkbContext, hkbGeneratorOutput &arHkbGeneratorOutput) {
    predictiveModify(arHkbContext, arHkbGeneratorOutput, 0.0f);
}

void hkbJigglerModifier::update(const hkbContext &arHkbContext, float afValue) {
    m_timeStep = afValue + m_timeStep;
}

hkbNode *hkbJigglerModifier::cloneNode(hkbBehaviorGraph &arHkbBehaviorGraph) const {
    return new hkbJigglerModifier(*this);
}

void hkbJigglerModifier::addJigglerGroup(hkbJigglerGroup *apHkbJigglerGroup) {
    m_jigglerGroups.pushBack(apHkbJigglerGroup);
    apHkbJigglerGroup->addReference();
}
