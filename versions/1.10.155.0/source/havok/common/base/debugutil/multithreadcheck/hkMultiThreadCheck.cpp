#include "havok/source/common/base/debugutil/multithreadcheck/hkmultithreadcheck.h"
#include "havok/source/common/base/system/stacktracer/hkstacktracer.h"
#include "havok/source/common/base/thread/criticalsection/hkcriticalsection.h"
#include "havok/source/common/base/thread/thread/hkthread.h"

hkStackTracer hkMultiThreadCheck::s_stackTracer;

void hkMultiThreadCheck::markForReadImpl(hkMultiThreadCheck::ReadMode mode) {
    if (!(!(32768 & m_markCount) && m_criticalSection))
        return;
    hkCriticalSectionLock lock(m_criticalSection);
    unsigned int threadId = m_threadId;
    if (threadId == 4294967281 || threadId == 4294967265 || threadId == 4294967233)
        m_threadId = mode == RECURSIVE ? 4294967265 : 4294967233;
    m_markBitStack <<= 1;
    ++m_markCount;
}

void hkMultiThreadCheck::markForWriteImpl() {
    if (!(!(32768 & m_markCount) && m_criticalSection))
        return;
    hkCriticalSectionLock lock(m_criticalSection);
    unsigned int threadId = hkThread::getMyThreadId();
    ++m_markCount;
    m_markBitStack = m_markBitStack << 1 | 1;
    if (m_threadId == 4294967281)
        m_threadId = threadId;
}

bool hkMultiThreadCheck::isMarkedForWriteImpl() {
    if (!(!(32768 & m_markCount) && m_criticalSection))
        return true;
    hkCriticalSectionLock lock(m_criticalSection);
    unsigned int threadId = hkThread::getMyThreadId();
    if (m_threadId == threadId)
        return true;
    return false;
}

void hkMultiThreadCheck::unmarkForReadImpl() {
    if (!(!(32768 & m_markCount) && m_criticalSection))
        return;
    hkCriticalSectionLock lock(m_criticalSection);
    --m_markCount;
    m_markBitStack >>= 1;
    if (!m_markCount)
        m_threadId = 4294967281;
}

void hkMultiThreadCheck::unmarkForWriteImpl() {
    if (!(!(32768 & m_markCount) && m_criticalSection))
        return;
    hkCriticalSectionLock lock(m_criticalSection);
    --m_markCount;
    m_markBitStack >>= 1;
    if (!m_markCount)
        m_threadId = 4294967281;
}

void hkMultiThreadCheck::accessCheck(hkMultiThreadCheck::AccessType aeAccessType) const {}

void hkMultiThreadCheck::accessCheckWithParent(const hkMultiThreadCheck *apMultiThreadCheck, hkMultiThreadCheck::AccessType aeAccessType,
                                               const hkMultiThreadCheck &arMultiThreadCheck,
                                               hkMultiThreadCheck::AccessType aeAccessType2) {}

void hkMultiThreadCheck::disableChecks() {
    m_markCount |= 0x8000;
}

void hkMultiThreadCheck::enableChecks() {
    if ((m_markCount & 0x8000) != 0 || !m_criticalSection) {
        m_threadId = 0xFFFFFFF1;
        m_markCount = 0;
    }
}

void hkMultiThreadCheck::reenableChecks() {
    m_markCount &= ~0x8000;
}

void hkMultiThreadCheck::globalCriticalSectionLock() {}

void hkMultiThreadCheck::globalCriticalSectionUnlock() {}
