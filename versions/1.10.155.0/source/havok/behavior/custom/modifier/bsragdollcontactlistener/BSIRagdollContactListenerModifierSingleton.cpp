#include "havok/source/behavior/behavior/context/hkbcontext.h"
#include "havok/source/behavior/custom/modifier/bsragdollcontactlistener/bsiragdollcontactlistenermodifiersingleton.h"
#include "havok/source/behavior/custom/modifier/bsragdollcontactlistener/bsragdollcontactlistenermodifier.h"

BSIRagdollContactListenerModifierSingleton::BSIRagdollContactListenerModifierSingleton() {}

BSIRagdollContactListenerModifierSingleton::~BSIRagdollContactListenerModifierSingleton() {}

void BSIRagdollContactListenerModifierSingleton::ModifyListenerAttachment(const hkbContext &arHkbContext,
                                                                          BSRagdollContactListenerModifier &arRagdollContactListenerModifier, bool abValue) {
    if (pInstanceS)
        pInstanceS->ModifyListenerAttachmentImpl(arHkbContext, arRagdollContactListenerModifier, abValue);
}

bool BSIRagdollContactListenerModifierSingleton::ShouldBodiesCollide(unsigned int auiValue, unsigned int auiValue2) {
    return !pInstanceS || pInstanceS->ShouldBodiesCollideImpl(auiValue, auiValue2);
}
