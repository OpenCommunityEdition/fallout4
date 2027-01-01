#include <windows.h>
#include "bscore/bseventflags.h"
#include "bscore/bsthread.h"
#include "bscore/bstsingleton.h"
#include "bssystem/bssystemfilestreamer.h"
#include "bssystem/bssystemfilestreamer.local.h"

BSSystemFileStreamer::Streamer::StreamerThread::StreamerThread() {
    pThis = 0;
    bRunning = false;
}

BSSystemFileStreamer::Streamer::ControlThread::ControlThread() {
}

BSSystemFileStreamer::Streamer::PhysicalReadThread::PhysicalReadThread() {
}

BSEventFlag * BSSystemFileStreamer::Streamer::GetThreadEventFlag() {
    return static_cast<BSEventFlag *>(TlsGetValue(ThreadEventTls));
}

BSEventFlag * BSSystemFileStreamer::Streamer::SetThreadEventFlag(BSEventFlag *apEventFlag) {
    BSEventFlag * presult = static_cast<BSEventFlag *>(TlsGetValue(ThreadEventTls));
    TlsSetValue(ThreadEventTls, apEventFlag);
    return presult;
}

unsigned int BSSystemFileStreamer::Streamer::ControlThread::ThreadProc() {
    if (pThis) {
        bRunning = true;
        pThis->RunControl();
        bRunning = false;
    }
    return 0;
}

unsigned int BSSystemFileStreamer::Streamer::PhysicalReadThread::ThreadProc() {
    if (pThis) {
        bRunning = true;
        pThis->RunPhysicalRead();
        bRunning = false;
    }
    return 0;
}

BSSystemFileStreamer::ID::~ID() {
}

namespace BSSystemFileStreamer {

void Enable(bool abEnable) {
    BSTSingletonImplicit<BSSystemFileStreamer::Streamer>::QInstance().Enable(abEnable);
}

void UncacheAll(bool abBlock) {
    BSTSingletonImplicit<BSSystemFileStreamer::Streamer>::QInstance().RequestUncache(abBlock);
}

void EnableBulkLoading(bool abEnable) {
}

}  // namespace BSSystemFileStreamer
