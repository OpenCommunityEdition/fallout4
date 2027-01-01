#include <windows.h>
#include "bscore/bscriticalsection.h"
#include "bscore/bsthread.h"

void SetThreadName(unsigned long dwThreadID, char const *const szThreadName) {}

BSThread::~BSThread() {
    if (m_ThreadHandle) {
        bThreadIsActive = false;
        CriticalSection.Enter();
        CloseHandle(m_ThreadHandle);
        m_ThreadHandle = 0;
        CriticalSection.Leave();
    }
}

void BSThread::Close() {
    if (m_ThreadHandle) {
        bThreadIsActive = false;
        CriticalSection.Lock();
        CloseHandle(m_ThreadHandle);
        m_ThreadHandle = 0;
        CriticalSection.Unlock();
    }
}

void BSThread::SetName(const char *apName) {}

void BSThread::SetThreadProcessor(unsigned int auiValue) {}

void BSThread::Exit(unsigned __int64 auiReturnCode) {
    ExitThread(auiReturnCode);
}
