#include "havok/behavior/behavior/modifier/ragdoll/hkbragdollmodifierutils.h"
#include "havok/behavior/behavior/modifier/ragdoll/hkbrigidbodyragdollcontrolsmodifier.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/character/hkbboneindexarray.h"
#include "havok/source/behavior/behavior/context/hkbcontext.h"
#include "havok/source/behavior/behavior/generator/hkbgeneratoroutput.h"
#include "havok/source/behavior/behavior/node/hkbbindable.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"

void hkbRigidBodyRagdollControlsModifier::collectBindables(hkbBindableCollector &arHkbBindableCollector) {
    arHkbBindableCollector.collectBindable(this);
    if (m_bones)
        m_bones->collectBindables(arHkbBindableCollector);
}

hkbNode *hkbRigidBodyRagdollControlsModifier::cloneNode(hkbBehaviorGraph &arHkbBehaviorGraph) const {
    return new hkbRigidBodyRagdollControlsModifier(*this);
}

void hkbRigidBodyRagdollControlsModifier::modify(const hkbContext &arHkbContext, hkbGeneratorOutput &arHkbGeneratorOutput) {
    hkbRagdollModifierUtils::rigidBodyRagdollControlsModifierModify(*this, arHkbGeneratorOutput);
}
