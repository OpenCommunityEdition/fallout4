#include <windows.h>
#include "bscore/bssemaphore.h"
#include "bscore/bsthread.h"
#include "bsshader/bsdirectorymonitor.h"
#include "bsshader/bsdirectorymonitor.local.h"

BSDirectoryMonitorThread::BSDirectoryMonitorThread(const char *apDirectoryPath_,
    BSDirectoryMonitor::NotificationReceiver &arNotificationReceiver) : SuspendSema(0, 1), SuspendedSema(0, 1) {
    pReceiver = &arNotificationReceiver;
    pDirectoryPath = apDirectoryPath_;
    bExit = false;
    bSuspended = true;
}

BSDirectoryMonitorThread::~BSDirectoryMonitorThread() {
    bExit = true;
    pReceiver = 0;
}

bool BSDirectoryMonitorThread::Init() {
    Initialize(BSThread::SS_16K, "Directory Monitor");
    SetThreadPriority(-1);
    SetName("Directory Monitor");
    return true;
}

void BSDirectoryMonitorThread::Resume() {
    if (bSuspended)
        SuspendSema.Signal();
}

BSDirectoryMonitor::BSDirectoryMonitor() : pThread(0) {}

BSDirectoryMonitor::~BSDirectoryMonitor() {
    delete pThread;
    pThread = 0;
}
