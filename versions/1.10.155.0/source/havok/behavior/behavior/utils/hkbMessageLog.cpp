#include "havok/behavior/behavior/utils/hkbmessagelog.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/source/common/base/container/array/hkarray.h"

int hkbMessageLog::getNumMessages() {
    return m_messages->getSize();
}

void hkbMessageLog::addMessage(const char *msg) {
    if (getNumMessages() < m_maxMessages) {
        hkStringPtr str(msg);
        m_messages->pushBack(str);
    }
}

void hkbMessageLog::setMaxMessages(int aiValue) {
    m_maxMessages = aiValue;
}
