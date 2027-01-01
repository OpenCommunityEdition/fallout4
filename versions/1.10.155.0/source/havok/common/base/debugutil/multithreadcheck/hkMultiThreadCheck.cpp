#include "havok/source/common/base/debugutil/multithreadcheck/hkmultithreadcheck.h"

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
