#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/object/hkreferencedobject.local.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/common/base/object/hksingleton.h"
#include "havok/source/common/base/thread/criticalsection/hkcriticalsection.h"

const hkClass *hkReferencedObject::getClassType() const {
    return 0;
}

void hkReferencedObject::deinitializeLock() {
    if (hkSingleton<hkReferencedObjectLock>::s_instance)
        hkSingleton<hkReferencedObjectLock>::s_instance->removeReference();
    hkSingleton<hkReferencedObjectLock>::s_instance = 0;
}

void hkReferencedObject::setLockMode(hkReferencedObject::LockMode aeLockMode) {
    hkSingleton<hkReferencedObjectLock>::s_instance->m_lockMode = aeLockMode;
}

hkReferencedObject::LockMode hkReferencedObject::getLockMode() {
    return hkSingleton<hkReferencedObjectLock>::s_instance->m_lockMode;
}

void hkReferencedObject::deleteThisReferencedObject() const {
    delete this;
}

hkCriticalSection *hkReferencedObject::getLockCriticalSection() {
    return &hkSingleton<hkReferencedObjectLock>::s_instance->m_criticalSection;
}
