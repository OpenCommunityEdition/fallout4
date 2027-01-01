#include "havok/behavior/behavior/modifier/ragdoll/hkbkeyframebonesmodifier.h"
#include "havok/behavior/behavior/modifier/ragdoll/hkbragdollmodifierutils.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/character/hkbboneindexarray.h"
#include "havok/source/behavior/behavior/context/hkbcontext.h"
#include "havok/source/behavior/behavior/generator/hkbgeneratoroutput.h"
#include "havok/source/behavior/behavior/node/hkbbindable.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"

void hkbKeyframeBonesModifier::collectBindables(hkbBindableCollector &arHkbBindableCollector) {
    arHkbBindableCollector.collectBindable(this);
    if (m_keyframedBonesList)
        m_keyframedBonesList->collectBindables(arHkbBindableCollector);
}

hkbNode *hkbKeyframeBonesModifier::cloneNode(hkbBehaviorGraph &arHkbBehaviorGraph) const {
    return new hkbKeyframeBonesModifier(*this);
}

void hkbKeyframeBonesModifier::modify(const hkbContext &arHkbContext, hkbGeneratorOutput &arHkbGeneratorOutput) {
    hkbRagdollModifierUtils::keyframeBonesModifierModify(*this, arHkbGeneratorOutput);
}
