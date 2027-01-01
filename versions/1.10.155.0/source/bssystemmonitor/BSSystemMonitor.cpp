#include <windows.h>
#include "bscore/bseventflags.h"
#include "bscore/bsprecisiontimer.h"
#include "bscore/bstevent.h"
#include "bscore/bsthread.h"
#include "bscore/scrapheap.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bssocketserver.h"
#include "bssystemmonitor/bssystemmonitor.h"
#include "bssystemmonitor/bssystemmonitor.local.h"
#include "bssystemmonitor/bssystemmonitormessage.h"
#ifdef BETAVERSION
#include "bsmain/xinisetting.h"
#endif

extern Timer TimerAS[3];
namespace { extern BSTEventSource<BSSysMonFrameCaptured> FrameCapturedEventSource; }
extern BSFixedString SocketThreadNameC;
extern BSFixedString MemOpsThreadNameC;

#ifdef BETAVERSION
SettingT<INISettingCollection> uiWaitAtStart("uiWaitAtStart:Debug", 0u);
#endif

namespace {

Timer::Timer() : fDuration(0.0f), fDurationPrev(0.0f) {}

SendModelInfoFunctor::SendModelInfoFunctor(BSSystemMonitor &arMonitor, BSSystemMonitorMessageModelInfoSendPacket &arPacketMessage) :
                                           Monitor(arMonitor), PacketMessage(arPacketMessage) {}

SendModelInfoFunctor::~SendModelInfoFunctor() {}

}  // namespace

void BSSystemMonitor::Initialize() {
    CreateThreads();
}

void BSSystemMonitor::Destroy() {
    ClientMemOpMessageEvent.Signal();
    ThreadMemOps.Close();
    ThreadSocket.Close();
    Socket.Disconnect();
}

bool BSSystemMonitor::QSendCellInfoMessages() const {
    return SendCellInfoMessages;
}

void BSSystemMonitor::SetScreenshotCallback(void (*apScreenshotCallback)()) {
    pScreenshotCallback = apScreenshotCallback;
}

void BSSystemMonitor::CreateThreads() {
    ThreadSocket.Initialize(BSThread::SS_64K, SocketThreadNameC.QString());
    ThreadSocket.SetThreadPriority(-1);
    ThreadMemOps.Initialize(BSThread::SS_64K, MemOpsThreadNameC.QString());
    ThreadMemOps.SetThreadPriority(-1);
}

void BSSystemMonitor::TerminateThreads() {
    ClientMemOpMessageEvent.Signal();
    ThreadMemOps.Close();
    ThreadSocket.Close();
}

void BSSystemMonitor::SetVersionString(const char *apVersionStringC) {
    VersionString = BSFixedString(apVersionStringC);
}

float BSSystemMonitor::QTimerDuration(BSSystemMonitor::TIMER aeTimerC) {
    return TimerAS[aeTimerC].fDurationPrev;
}

void BSSystemMonitor::RegisterSink(BSTEventSink<BSSysMonFrameCaptured> *apSink) {
    FrameCapturedEventSource.RegisterSink(apSink);
}

void BSSystemMonitor::UnregisterSink(BSTEventSink<BSSysMonFrameCaptured> *apSink) {
    FrameCapturedEventSource.UnregisterSink(apSink);
}

unsigned int BSSystemMonitor::SocketThread::ThreadProc() {
    ScrapHeap::SetMaxMemory(0x100000);
    pMonitor->DoSocketThreadProc();
    return 0;
}

unsigned int BSSystemMonitor::MemOpsThread::ThreadProc() {
    ScrapHeap::SetMaxMemory(0x100000);
    pMonitor->DoMemOpsThreadProc();
    return 0;
}
