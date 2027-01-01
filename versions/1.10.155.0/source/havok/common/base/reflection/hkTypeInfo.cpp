#include "havok/common/base/reflection/hktypeinfo.h"

void hkTypeInfo::finishLoadedObject(void *apBuffer, int aiValue) const {
    if (m_finishLoadedObjectFunction)
        m_finishLoadedObjectFunction(apBuffer, aiValue);
}

void hkTypeInfo::finishLoadedObjectWithoutTracker(void *apBuffer, int aiValue) const {
    if (m_finishLoadedObjectFunction)
        m_finishLoadedObjectFunction(apBuffer, aiValue);
}

void hkTypeInfo::cleanupLoadedObject(void *apBuffer) const {
    if (m_cleanupLoadedObjectFunction)
        m_cleanupLoadedObjectFunction(apBuffer);
}
