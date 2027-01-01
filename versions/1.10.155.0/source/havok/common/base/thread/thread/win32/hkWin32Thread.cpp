#include "havok/source/common/base/thread/thread/hkthread.h"

unsigned __int64 hkThread::getChildThreadId() {
    return m_threadId;
}

void *hkThread::getHandle() {
    return m_thread;
}
