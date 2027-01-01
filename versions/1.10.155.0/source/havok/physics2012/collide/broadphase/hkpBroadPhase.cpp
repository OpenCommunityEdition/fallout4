#include <windows.h>
#include "havok/physics2012/collide/broadphase/hkpbroadphase.h"
#include "havok/source/common/base/thread/criticalsection/hkcriticalsection.h"

void hkpBroadPhase::enableMultiThreading(int aiValue) {
    if (!m_criticalSection) {
        m_criticalSection = new hkCriticalSection(aiValue);
        m_multiThreadCheck.enableChecks();
    }
}

void hkpBroadPhase::lockImplementation() {
    EnterCriticalSection(reinterpret_cast<_RTL_CRITICAL_SECTION *>(m_criticalSection));
}

void hkpBroadPhase::unlockImplementation() {
    LeaveCriticalSection(reinterpret_cast<_RTL_CRITICAL_SECTION *>(m_criticalSection));
}
