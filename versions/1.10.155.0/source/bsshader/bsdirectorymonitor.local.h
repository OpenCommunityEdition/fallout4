#pragma once
#include "bscore/bssemaphore.h"
#include "bscore/bsthread.h"
#include "bsshader/bsdirectorymonitor.h"

class BSDirectoryMonitorThread : public BSThread {
public:
    BSDirectoryMonitorThread(const char * apDirectoryPath_, BSDirectoryMonitor::NotificationReceiver & arNotificationReceiver);
    virtual ~BSDirectoryMonitorThread();
    bool Init();
    virtual unsigned int ThreadProc();
    void WaitSuspended();
    void Suspend();
    bool IsSuspended() const;
    void Resume();
    void Exited();
    void SetExiting();
private:
    BSSemaphore SuspendSema;  // 0x50
    BSSemaphore SuspendedSema;  // 0x58
    BSDirectoryMonitor::NotificationReceiver * pReceiver;  // 0x60
    const char * pDirectoryPath;  // 0x68
    bool bExit;  // 0x70
    bool bSuspended;  // 0x71
};
