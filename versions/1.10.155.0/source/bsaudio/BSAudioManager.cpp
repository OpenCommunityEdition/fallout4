#include "bsaudio/bsaudiodefines.h"
#include "bsaudio/bsaudiomanager.h"
#include "bsaudio/bsaudiomanager.local.h"
#include "bsaudio/bsisoundcategory.h"
#include "bsaudio/bsisounddescriptor.h"
#include "bsaudio/bssoundmessage.h"
#include "bssystem/bstsmartpointer.h"

namespace {

void IncrementRequestedBytes(unsigned int auiBytes) {}

unsigned int AudioLoadTask::GetOutstandingTaskCount() {
    return uiTaskCount;
}

void VolumeFadeDesc::AdvanceFade(unsigned __int64 auiMS) {
    uiElapsedMS += auiMS;
}

bool VolumeFadeDesc::QDone() {
    if (uiDuckEndMS > 0)
        return uiElapsedMS > uiReturnEndMS;
    return uiElapsedMS > uiFadeEndMS;
}

bool CategoryFadeDesc::QDone() const {
    return fFadeEndMS <= fElapsedMS;
}

bool CategoryFadeDesc::QFirstUpdate() const {
    return 0.0f == fElapsedMS;
}

BSISoundCategoryUtils::FadeType CategoryFadeDesc::QFadeType() const {
    return eFadeType;
}

bool CategoryFadeDesc::QIsPauseType() const {
    return 0.0f != fTargetAtten && (eFadeType == BSISoundCategoryUtils::BranchPauseUnpause || eFadeType == BSISoundCategoryUtils::ExclusivePauseUnpause);
}

bool CategoryFadeDesc::QIsUnpauseType() const {
    return 0.0f == fTargetAtten && (eFadeType == BSISoundCategoryUtils::BranchPauseUnpause || eFadeType == BSISoundCategoryUtils::ExclusivePauseUnpause);
}

bool CategoryFadeDesc::QIsMuteType() const {
    return 0.0f != fTargetAtten && (eFadeType == BSISoundCategoryUtils::BranchMuteUnmute || eFadeType == BSISoundCategoryUtils::ExclusiveMuteUnmute);
}

bool CategoryFadeDesc::QIsUnmuteType() const {
    return 0.0f == fTargetAtten && (eFadeType == BSISoundCategoryUtils::BranchMuteUnmute || eFadeType == BSISoundCategoryUtils::ExclusiveMuteUnmute);
}

CategoryChangeCrossfade::CategoryChangeCrossfade(const BSISoundCategory *apFromCat, const BSISoundCategory *apToCat, unsigned int auiCrossfadeTime) : pFromCat(apFromCat), pToCat(apToCat), fElapsedMS(0.0f), fFadeEndMS(static_cast<float>(auiCrossfadeTime)) {}

bool CategoryChangeCrossfade::QDone() const {
    return fFadeEndMS <= fElapsedMS;
}

unsigned int PackFadeDescription(unsigned short ausFadeTarget, unsigned short ausMilliseconds) {
    return ausMilliseconds | ausFadeTarget << 16;
}

void UnPackFadeDescription(unsigned int auiValue, unsigned short &ausrFadeTarget, unsigned short &ausrMilliseconds) {
    ausrMilliseconds = auiValue;
    ausrFadeTarget = auiValue >> 16;
}

FadeMessageInterface::FadeMessageInterface(BSSoundMessage &arMsg) : rMsg(arMsg) {}

bool FadeMessageInterface::QIsInitialized() {
    return rMsg.QPData() != 0;
}

unsigned __int64 FadeMessageInterface::QStartTime() {
    return rMsg.QIData();
}

SourceInvalidator::SourceInvalidator(unsigned int auiSource, const BSISoundDescriptor *apDescriptor) : pDescriptor(apDescriptor), uiSource(auiSource) {}

SndCallbackEntry::SndCallbackEntry(void (*apfnCallback)(void *, bool), void *apContext) : pfnCallback(apfnCallback), pContext(apContext) {}

SndCallbackEntry::SndCallbackEntry() : pfnCallback(0), pContext(0) {}

}  // namespace

void BSAudioManagerThread::SetExiting() {
    bExit = true;
}

void BSAudioManagerThread::SetSleepTime(unsigned int auiNewSleepTime) {
    iSleepTime = auiNewSleepTime;
}

unsigned int BSAudioManager::GetAudioCacheSize() const {
    return uiAudioCacheSize;
}

void BSAudioManager::PostProcessingCallback() {
    AudioCallbacks.pPostProcessCallback();
}
