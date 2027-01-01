#include "bsaudio/bssoundhandle.h"
#include "bscore/bsreadwritelock.h"
#include "bscore/bstevent.h"
#include "bscore/bstset.h"
#include "bsmain/xinisetting.h"
#include "game/ai/actor.h"
#include "game/ai/playercharacter.h"
#include "game/misc/radiomanager.h"
#include "game/misc/radiomanager.local.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/tesforms/world/tesobjectcell.h"
#include "shared/tesforms/world/tesobjectrefr.h"

extern NiPointer<PlayerCharacter> pPlayer;
namespace RadioManager { void Reset(bool); }
namespace { extern BSReadWriteLock RadioStateLock; }
namespace { extern ReceiverData *pPipboyReceiver; }
namespace { extern BSTEventSource<RadioManager::PipboyFrequencyDetectionEvent> PipboyFrequencyDetectionEventSource; }
namespace { extern BSTEventSource<RadioManager::PipboyTransmitterDetectionEvent> PipboyTransmitterDetectionEventSource; }
namespace { extern BSTEventSource<RadioManager::PipboyRadioTuningEvent> PipboyRadioTuningEventSource; }
namespace BSAudioUtil { unsigned int SecondsToMilliseconds(float); }
namespace BGSAudio { float QPipboyRadioMinFrequency(); }
namespace BGSAudio { float QPipboyRadioMaxFrequency(); }

namespace {

void RangeInfo::ForceRangeUpdateNextCycle() {
    fNextCheckCountdown = 0.0f;
    LastTransParent = 0;
}

RepeaterData::RepeaterData() {}

SettingT<INISettingCollection> fRadioPathSearchInterval("fRadioPathSearchInterval:General", 5.0f);
SettingT<INISettingCollection> fRadioRadiusCheckInterval("fRadioRadiusCheckInterval:General", 0.5f);
SettingT<INISettingCollection> fRadioStaleLocInterval("fRadioStaleLocInterval:General", 1.0f);
SettingT<INISettingCollection> fRadioMinSignalLevel("fRadioMinSignalLevel:General", 0.05f);
SettingT<INISettingCollection> uMaxRadioPathSearchesPerFrame("uMaxRadioPathSearchesPerFrame:General", 1u);
SettingT<INISettingCollection> fRadioPathSearchFailTimeMult("fRadioPathSearchFailTimeMult:General", 4.0f);

bool IsPlayingOrPaused(const BSSoundHandle &arHandle) {
    return arHandle.IsPlaying() || arHandle.IsPaused();
}

bool CanPipboyDetect(float afFreq) {
    return afFreq >= BGSAudio::QPipboyRadioMinFrequency() && afFreq <= BGSAudio::QPipboyRadioMaxFrequency();
}

void SceneChannel::Handles::Stop(unsigned short ausFadeMS) {
    if (hMusic.IsValid()) {
        if (ausFadeMS != 0)
            hMusic.FadeOutAndRelease(ausFadeMS);
        else
            hMusic.Release(false);
    }
    if (hVoice.IsValid()) {
        if (ausFadeMS != 0)
            hVoice.FadeOutAndRelease(ausFadeMS);
        else
            hVoice.Release(false);
    }
}

void SceneChannel::UpdateMusicState(BSSoundHandle &arhMusic) {
    if (arhMusic.IsPlaying()) {
        bSoundQueued = false;
        if (fDesiredDuration > 0.0f) {
            unsigned int uiSecondsToMilliseconds = BSAudioUtil::SecondsToMilliseconds(fDesiredDuration);
            unsigned __int64 uiDuration = arhMusic.GetDuration();
            if (static_cast<__int64>(uiDuration - uiSecondsToMilliseconds) > 0)
                arhMusic.Seek(uiDuration - uiSecondsToMilliseconds);
            fDesiredDuration = 0.0f;
        }
    }
}

void ReceiverData::StopStatic() {
    if (hStatic.IsValid())
        hStatic.Release(false);
}

bool IsPlayerInInterior() {
    return pPlayer && pPlayer->GetParentCell() && pPlayer->GetParentCell()->GetFullySeen();
}

}  // namespace

namespace RadioManager {

void Revert() {
    Reset(false);
}

float QCurrentPlayerFreq() {
    RadioStateLock.LockForRead();
    float fValue = pPipboyReceiver ? pPipboyReceiver->fCurrFreq : 0;
    RadioStateLock.UnlockRead();
    return fValue;
}

float QInvalidStation() {
    return 0.0f;
}

void RegisterPipboyFrequencyDetectionSink(BSTEventSink<PipboyFrequencyDetectionEvent> *aSink) {
    PipboyFrequencyDetectionEventSource.RegisterSink(aSink);
}

void UnregisterPipboyFrequencyDetectionSink(BSTEventSink<PipboyFrequencyDetectionEvent> *aSink) {
    PipboyFrequencyDetectionEventSource.UnregisterSink(aSink);
}

void RegisterPipboyTransmitterDetectionSink(BSTEventSink<PipboyTransmitterDetectionEvent> *apSink) {
    PipboyTransmitterDetectionEventSource.RegisterSink(apSink);
}

void UnregisterPipboyTransmitterDetectionSink(BSTEventSink<PipboyTransmitterDetectionEvent> *apSink) {
    PipboyTransmitterDetectionEventSource.UnregisterSink(apSink);
}

void RegisterPipboyRadioTuningSink(BSTEventSink<PipboyRadioTuningEvent> *aSink) {
    PipboyRadioTuningEventSource.RegisterSink(aSink);
}

void UnregisterPipboyRadioTuningSink(BSTEventSink<PipboyRadioTuningEvent> *aSink) {
    PipboyRadioTuningEventSource.UnregisterSink(aSink);
}

}  // namespace RadioManager
