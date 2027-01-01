#include "havok/behavior/behavior/utils/hkbmessagelog.h"
#include "havok/source/common/base/container/array/hkarray.h"

int hkbMessageLog::getNumMessages() {
    return m_messages->getSize();
}

void hkbMessageLog::setMaxMessages(int aiValue) {
    m_maxMessages = aiValue;
}
