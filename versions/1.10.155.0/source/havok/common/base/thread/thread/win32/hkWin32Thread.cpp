#include <windows.h>
#include "havok/source/common/base/thread/thread/hkthread.h"

hkThread::hkThread() : m_thread(0) {}

hkThread::~hkThread() {
    joinThread();
}

void hkThread::joinThread() {
    if (m_thread) {
        WaitForSingleObject(m_thread, 0xFFFFFFFF);
        CloseHandle(m_thread);
        m_thread = 0;
    }
}

unsigned __int64 hkThread::getMyThreadId() {
    return GetCurrentThreadId();
}

unsigned __int64 hkThread::getChildThreadId() {
    return m_threadId;
}

void *hkThread::getHandle() {
    return m_thread;
}
