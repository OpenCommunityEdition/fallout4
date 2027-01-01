#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/pointermap/hkmap.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/system/error/hkdefaulterror.h"
#include "havok/common/base/system/error/hkerror.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/pointermap/hkpointermap.h"

hkDefaultError::hkDefaultError(void (*apValue)(const char *, void *), void *apBuffer) : m_errorFunction(apValue), m_errorObject(apBuffer),
                               m_minimumMessageLevel(hkError::MESSAGE_ALL) {}

void hkDefaultError::enableAll() {
    m_minimumMessageLevel = MESSAGE_ALL;
    m_disabledAssertIds.clear();
}

void hkDefaultError::setMinimumMessageLevel(hkError::Message aeMessage) {
    m_minimumMessageLevel = aeMessage;
}

hkError::Message hkDefaultError::getMinimumMessageLevel() {
    return m_minimumMessageLevel;
}

int hkDefaultError::message(hkError::Message msg, int id, const char *description, const char *file, int line) {
    if (id == -1 && m_sectionIds.getSize())
        id = m_sectionIds.back();
    if (msg < getMinimumMessageLevel())
        return 0;
    if (!isEnabled(id))
        return 0;
    const char *what = "";
    hkBool kBool(false);
    switch (msg) {
    case MESSAGE_ALL:
        what = "Report";
        break;
    case MESSAGE_WARNING:
        what = "Warning";
        break;
    case MESSAGE_ASSERT:
        what = "Assert";
        kBool = hkBool(true);
        break;
    case MESSAGE_ERROR:
        what = "Error";
        kBool = hkBool(true);
        break;
    }
    showMessage(what, id, description, file, line, kBool);
    return msg == MESSAGE_ASSERT || msg == MESSAGE_ERROR;
}

void hkDefaultError::sectionBegin(int aiValue, const char *apString) {
    m_sectionIds.pushBack(aiValue);
}
