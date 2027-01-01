#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/character/hkbboneindexarray.h"
#include "havok/source/behavior/behavior/context/hkbcontext.h"
#include "havok/source/behavior/behavior/node/hkbbindable.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"
#include "havok/source/behavior/custom/modifier/bsragdollcontactlistener/bsiragdollcontactlistenermodifiersingleton.h"
#include "havok/source/behavior/custom/modifier/bsragdollcontactlistener/bsragdollcontactlistenermodifier.h"

hkbNode *BSRagdollContactListenerModifier::cloneNode(hkbBehaviorGraph &arHkbBehaviorGraph) const {
    return new BSRagdollContactListenerModifier(*this);
}

void BSRagdollContactListenerModifier::collectBindables(hkbBindableCollector &arHkbBindableCollector) {
    arHkbBindableCollector.collectBindable(this);
    if (m_bones)
        m_bones->collectBindables(arHkbBindableCollector);
}

void BSRagdollContactListenerModifier::activate(const hkbContext &arHkbContext) {
    BSIRagdollContactListenerModifierSingleton::ModifyListenerAttachment(arHkbContext, *this, true);
}

void BSRagdollContactListenerModifier::deactivate(const hkbContext &arHkbContext) {
    BSIRagdollContactListenerModifierSingleton::ModifyListenerAttachment(arHkbContext, *this, false);
}
