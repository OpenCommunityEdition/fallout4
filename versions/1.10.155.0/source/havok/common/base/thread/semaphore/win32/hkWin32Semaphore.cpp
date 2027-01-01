#include <windows.h>
#include "havok/source/common/base/thread/semaphore/hksemaphore.h"

hkSemaphore::~hkSemaphore() {
    CloseHandle(m_semaphore);
}

void hkSemaphore::acquire() {
    WaitForSingleObject(m_semaphore, 0xFFFFFFFF);
}

void hkSemaphore::release(int aiValue) {
    ReleaseSemaphore(m_semaphore, aiValue, 0);
}

void hkSemaphore::acquire(hkSemaphore *apSemaphore) {
    apSemaphore->acquire();
}

void hkSemaphore::release(hkSemaphore *apSemaphore, int aiValue) {
    apSemaphore->release(aiValue);
}
