#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/system/error/hkdefaulterror.h"
#include "havok/common/base/system/error/hkerror.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/pointermap/hkpointermap.h"

hkDefaultError::hkDefaultError(void (*apValue)(const char *, void *), void *apBuffer) : m_errorFunction(apValue), m_errorObject(apBuffer),
                               m_minimumMessageLevel(hkError::MESSAGE_ALL) {}

void hkDefaultError::setMinimumMessageLevel(hkError::Message aeMessage) {
    m_minimumMessageLevel = aeMessage;
}

hkError::Message hkDefaultError::getMinimumMessageLevel() {
    return m_minimumMessageLevel;
}

void hkDefaultError::sectionBegin(int aiValue, const char *apString) {
    m_sectionIds.pushBack(aiValue);
}
