#include "havok/behavior/behavior/character/hkbboneweightarray.h"
#include "havok/behavior/behavior/modifier/ragdoll/hkbpoweredragdollcontrolsmodifier.h"
#include "havok/behavior/behavior/modifier/ragdoll/hkbragdollmodifierutils.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/character/hkbboneindexarray.h"
#include "havok/source/behavior/behavior/context/hkbcontext.h"
#include "havok/source/behavior/behavior/generator/hkbgeneratoroutput.h"
#include "havok/source/behavior/behavior/node/hkbbindable.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"

void hkbPoweredRagdollControlsModifier::collectBindables(hkbBindableCollector &arHkbBindableCollector) {
    arHkbBindableCollector.collectBindable(this);
    if (m_boneWeights)
        m_boneWeights->collectBindables(arHkbBindableCollector);
    if (m_bones)
        m_bones->collectBindables(arHkbBindableCollector);
}

hkbNode *hkbPoweredRagdollControlsModifier::cloneNode(hkbBehaviorGraph &arHkbBehaviorGraph) const {
    return new hkbPoweredRagdollControlsModifier(*this);
}

void hkbPoweredRagdollControlsModifier::modify(const hkbContext &arHkbContext, hkbGeneratorOutput &arHkbGeneratorOutput) {
    hkbRagdollModifierUtils::poweredRagdollControlsModifierModify(*this, arHkbGeneratorOutput);
}
