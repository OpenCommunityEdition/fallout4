#include "bscore/bsprecisiontimer.h"
#include "bscore/bstevent.h"
#include "bssystemmonitor/bssystemmonitor.h"
#include "bssystemmonitor/bssystemmonitor.local.h"
#include "bssystemmonitor/bssystemmonitormessage.h"

extern Timer TimerAS[3];
namespace { extern BSTEventSource<BSSysMonFrameCaptured> FrameCapturedEventSource; }

namespace {

Timer::Timer() : fDuration(0.0f), fDurationPrev(0.0f) {}

SendModelInfoFunctor::SendModelInfoFunctor(BSSystemMonitor &arMonitor, BSSystemMonitorMessageModelInfoSendPacket &arPacketMessage) : Monitor(arMonitor), PacketMessage(arPacketMessage) {}

SendModelInfoFunctor::~SendModelInfoFunctor() {}

}  // namespace

void BSSystemMonitor::Initialize() {
    CreateThreads();
}

bool BSSystemMonitor::QSendCellInfoMessages() const {
    return SendCellInfoMessages;
}

void BSSystemMonitor::SetScreenshotCallback(void (*apScreenshotCallback)()) {
    pScreenshotCallback = apScreenshotCallback;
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
