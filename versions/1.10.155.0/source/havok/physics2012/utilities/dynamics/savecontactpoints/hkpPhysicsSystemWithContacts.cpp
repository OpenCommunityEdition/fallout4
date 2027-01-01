#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/physics2012/dynamics/world/hkpphysicssystem.h"
#include "havok/physics2012/utilities/dynamics/savecontactpoints/hkpphysicssystemwithcontacts.h"
#include "havok/physics2012/utilities/dynamics/savecontactpoints/hkpserializedagentnnentry.h"
#include "havok/source/common/base/container/array/hkarray.h"

hkpPhysicsSystem *hkpPhysicsSystemWithContacts::clone(hkpPhysicsSystem::CloneConstraintMode aeCloneConstraintMode) const {
    return 0;
}

void hkpPhysicsSystemWithContacts::addContact(hkpSerializedAgentNnEntry *apSerializedAgentNnEntry) {
    if (apSerializedAgentNnEntry) {
        apSerializedAgentNnEntry->addReference();
        m_contacts.pushBack(apSerializedAgentNnEntry);
    }
}
