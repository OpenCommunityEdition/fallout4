#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/object/hkreferencedobject.local.h"
#include "havok/source/common/base/object/hksingleton.h"
#include "havok/source/common/base/thread/criticalsection/hkcriticalsection.h"

hkCriticalSection *hkReferencedObject::getLockCriticalSection() {
    return &hkSingleton<hkReferencedObjectLock>::s_instance->m_criticalSection;
}
