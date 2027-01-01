#include <windows.h>
#include "bscore/bscoretypes.h"
#include "bscore/bstevent.h"
#include "bsmain/xinisetting.h"
#include "bssystemmonitor/bsperfbudgetmanager.h"
#include "game/misc/robothelper.local.h"

namespace { extern TACToRobotMessenger T2RMessenger; }
namespace TACEvents { void RegisterForEvent(BSTEventSink<TACEvent> *); }
namespace TACEvents { void UnregisterForEvent(BSTEventSink<TACEvent> *); }

namespace {

SettingT<INISettingCollection> sGraphicsTestDir("sGraphicsTestDir:General", "GraphicsTest");

SettingT<INISettingCollection> sHitchTrackingDir("sHitchTrackingDir:General", "HitchCatcher");

SettingT<INISettingCollection> fMinHitchTime("fMinHitchTime:General", 1e+02f);

SettingT<INISettingCollection> fMinCategoryTime("fMinCategoryTime:General", 0.5f);

CategoryTimingFunctor::CategoryTimingFunctor() : fRendererEndTime(0.0f) {}

CategoryTimingFunctor::~CategoryTimingFunctor() {}

float CategoryTimingFunctor::QRendererEndTime() {
    return fRendererEndTime;
}

BSContainer::ForEachResult CategoryTimingFunctor::operator()(const BSPerfBudget::FrameInfo &arInfo, unsigned int uiFrameCount,
                                                           unsigned int auiFrame) {
    return BSContainer::Continue;
}

BSContainer::ForEachResult CategoryTimingFunctor::operator()(const BSPerfBudget::ThreadInfo &arInfo) {
    return BSContainer::Continue;
}

BSEventNotifyControl CategoryTimingFunctor::ProcessEvent(const BSPerfBudget::FrameCaptured &arFrameCaptured,
                                                         BSTEventSource<BSPerfBudget::FrameCaptured> *apTEventSource) {
    return Continue;
}

void SendNotificationString(const char *apBuffer) {}

void EndTest() {
    Sleep(500);
}

}  // namespace

namespace RobotHelper {

void InitSDM() {
    TACEvents::RegisterForEvent(&T2RMessenger);
}

void KillSDM() {
    TACEvents::UnregisterForEvent(&T2RMessenger);
}

}  // namespace RobotHelper

namespace RobotMemoryPath {

void PlayerPathEvent::SetPathID(unsigned int auiEvent) {
    uiEventID = auiEvent;
}

void PlayerPathEvent::SetBetaComments(bool abB) {
    bCommentOnPathFailures = abB;
}

bool PlayerPathEvent::QBetaComments() {
    return bCommentOnPathFailures;
}

}  // namespace RobotMemoryPath
