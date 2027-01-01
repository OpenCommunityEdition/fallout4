#include "bscore/bsthread.h"
#include "bsshader/bsdirectorymonitor.h"
#include "bsshader/bsdirectorymonitor.local.h"

bool BSDirectoryMonitorThread::Init() {
    Initialize(BSThread::SS_16K, "Directory Monitor");
    SetThreadPriority(-1);
    SetName("Directory Monitor");
    return true;
}

BSDirectoryMonitor::BSDirectoryMonitor() : pThread(0) {}

BSDirectoryMonitor::~BSDirectoryMonitor() {
    delete pThread;
    pThread = 0;
}
