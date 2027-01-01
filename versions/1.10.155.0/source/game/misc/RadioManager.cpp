#include <float.h>
#include <math.h>
#include "bsaudio/bsaudiomanager.h"
#include "bsaudio/bssoundhandle.h"
#include "bscore/bsautolock.h"
#include "bscore/bscoretypes.h"
#include "bscore/bsreadwritelock.h"
#include "bscore/bsscraparray.h"
#include "bscore/bsstring.h"
#include "bscore/bstevent.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstset.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/win32/bsstring_win32.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "game/ai/actor.h"
#include "game/ai/bgsactorevents.h"
#include "game/ai/playercharacter.h"
#include "game/misc/radiomanager.h"
#include "game/misc/radiomanager.local.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/extradata/extradataobjects.h"
#include "shared/formcomponents/tesform.h"
#include "shared/misc/handletypes.h"
#include "shared/misc/workshop.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/gameplay/bgssoundcategory.h"
#include "shared/tesforms/gameplay/bgssoundoutput.h"
#include "shared/tesforms/gameplay/tessound.h"
#include "shared/tesforms/world/tesobjectcell.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#include "shared/tesforms/world/tesobjectrefr_events.h"

extern SettingT<GameSettingCollection> sRadioSignalLost;
extern SettingT<GameSettingCollection> sRadioStationDefaultName;
extern SettingT<GameSettingCollection> sRadioStationDiscovered;
namespace SendHUDMessage { void ShowRadioMessage(const char *apMessage); }
namespace { extern bool bFirstUpdate; }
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
extern __declspec(thread) MEM_CONTEXT etMemContextS;
namespace { void UpdateInteriorReception(TESObjectCELL &); }
void RegisterRadioTransmitterImpl(TESObjectREFR &, unsigned int, TESObjectREFR *, bool);
#undef BS_FILE
#define BS_FILE "Misc\\RadioManager.cpp"
namespace { extern InitialLoadListener TheInitialLoadListener; }
namespace MainStatus { void RegisterForStageEvents(BSTEventSink<StageEvent> *); }
namespace { extern LoadGameListener TheLoadGameListener; }
namespace TESObjectREFR_Events { void RegisterForLoadGame(BSTEventSink<TESLoadGameEvent> *); }
namespace { extern WorkshopListener TheWorkshopListener; }
namespace Workshop { void UnregisterForItemDestroyed(BSTEventSink<ItemDestroyedEvent> *); }
namespace TESObjectREFR_Events { void UnregisterForLoadGame(BSTEventSink<TESLoadGameEvent> *); }
namespace RadioManager { bool SetReceiverFrequency(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, float); }
namespace { void SetSoundPositionFromReceiver(BSSoundHandle &arHandle, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahReceiverRef); }
typedef BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > TESObjectREFRPtr;
typedef BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> BSAutoReadLock;
typedef BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> BSAutoWriteLock;
namespace { bool GetActiveReceivers(TransmitterData &arTransData, BSScrapArray<ReceiverData *> &arRcvrA); }
namespace { extern BSTHashMap<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, ReceiverData *, BSTDefaultScatterTable> ReceiverMap; }
namespace { ReceiverData *GetFirstActiveReceiver(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahTransRef); }
namespace { extern BSTHashMap<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, TransmitterData *, BSTDefaultScatterTable> TransmitterMap; }
namespace { void StopHandlesForReceiver(ReceiverData &arRcvrData, bool abStaticToo); }
namespace { bool SyncToTransmitter(ReceiverData &arNewRcvrData, TransmitterData &arTransData); }
namespace { bool TrySyncPlayback(ReceiverData &arNewRcvr); }
namespace { bool IsAnyOtherDetected(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > aQueryRepeater, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > aRepeaterSource); }
namespace { extern BSTHashMap<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, RepeaterData *, BSTDefaultScatterTable> RepeaterMap; }
namespace { extern StaticObjectCache<SceneChannel, 32> SceneChannelCache; }
namespace { extern StaticObjectCache<RangeInfo, 256> RangeInfoCache; }
namespace { extern BSTSet<float, BSTScatterTableDefaultHashPolicy> DiscoveredFreqs; }
namespace RadioManager { void SaveGame(BGSSaveGameBuffer *apSaveGameBuffer); }
namespace RadioManager { void StopSceneSounds(unsigned int auiSceneID); }
namespace { bool IsPlayingOrPaused(const BSSoundHandle &arHandle); }
namespace BGSAudio { BGSSoundCategory *QPipboyRadioSoundCategory(); }
namespace BGSAudio { const BGSSoundOutput *QPipboyVoiceOutputModel(); }
namespace BGSAudio { BGSSoundCategory *QWorldRadioSoundCategory(); }

namespace {

SceneChannel::SceneChannel() : PrimaryReceiver(BSUntypedPointerHandle<21, 5>::hNull), uiSoundID(0xFFFFFFFF), fDesiredDuration(0.0f),
                           bSoundQueued(false) {}

TransmitterData::TransmitterData() : hRef(BSUntypedPointerHandle<21, 5>::hNull), hRepeaterSource(BSUntypedPointerHandle<21, 5>::hNull),
                                 fFreq(0.0f), usRegCount(0), bPlayerDetected(false) {}

void RangeInfo::ForceRangeUpdateNextCycle() {
    fNextCheckCountdown = 0.0f;
    LastTransParent = 0;
}

ReceiverData::ReceiverData() : hRcvrRef(BSUntypedPointerHandle<21, 5>::hNull), pOutputModel(0), fTunedFreq(0.0f), fCurrFreq(0.0f),
                           fVolume(1.0f), fLastTotalStatic(1.0f), fFreqStatic(1.0f), bEnabled(false) {}

ReceiverData::~ReceiverData() {
    ClearRangeMap();
}

float ReceiverData::GetTunedFreqDist() {
    if (fTunedFreq == 0.0f)
        return FLT_MAX;
    return fabsf(fCurrFreq - fTunedFreq);
}

RepeaterData::RepeaterData() {}

SettingT<INISettingCollection> fRadioPathSearchInterval("fRadioPathSearchInterval:General", 5.0f);
SettingT<INISettingCollection> fRadioRadiusCheckInterval("fRadioRadiusCheckInterval:General", 0.5f);
SettingT<INISettingCollection> fRadioStaleLocInterval("fRadioStaleLocInterval:General", 1.0f);
SettingT<INISettingCollection> fRadioMinSignalLevel("fRadioMinSignalLevel:General", 0.05f);
SettingT<INISettingCollection> uMaxRadioPathSearchesPerFrame("uMaxRadioPathSearchesPerFrame:General", 1u);
SettingT<INISettingCollection> fRadioPathSearchFailTimeMult("fRadioPathSearchFailTimeMult:General", 4.0f);
BSReadWriteLock RadioStateLock;

bool IsPlayingOrPaused(const BSSoundHandle &arHandle) {
    return arHandle.IsPlaying() || arHandle.IsPaused();
}

void SetSoundPositionFromReceiver(BSSoundHandle &arHandle, BSPointerHandle<TESObjectREFR> ahReceiverRef) {
    TESObjectREFRPtr spreceiverRef(ahReceiverRef);
    if (spreceiverRef) {
        NiAVObject *p3d = spreceiverRef->Get3D();
        if (p3d)
            arHandle.SetObjectToFollow(p3d);
        else
            arHandle.SetPosition(spreceiverRef->GetLocationOnReference());
    }
}

bool GetActiveReceivers(TransmitterData &arTransData, BSScrapArray<ReceiverData *> &arRcvrA) {
    ReceiverMap.ForEach([&](BSPointerHandle<TESObjectREFR>, ReceiverData *apRcvrData) -> BSContainer::ForEachResult {
        if (apRcvrData->ActivelyReceives(arTransData))
            arRcvrA.Add(apRcvrData);
        return BSContainer::Continue;
    });
    return arRcvrA.QSize() > 0;
}

ReceiverData *GetFirstActiveReceiver(BSPointerHandle<TESObjectREFR> ahTransRef) {
    ReceiverData *pretval = nullptr;
    TransmitterData *ptransData = nullptr;
    if (TransmitterMap.GetAt(ahTransRef, ptransData)) {
        ReceiverMap.ForEach([&](BSPointerHandle<TESObjectREFR>, ReceiverData *apRcvrData) -> BSContainer::ForEachResult {
            if (apRcvrData->ActivelyReceives(*ptransData))
                pretval = apRcvrData;
            return pretval ? BSContainer::Stop : BSContainer::Continue;
        });
    }
    return pretval;
}

void StopHandlesForReceiver(ReceiverData &arRcvrData, bool abStaticToo) {
    TransmitterMap.ForEach([&](BSPointerHandle<TESObjectREFR>, TransmitterData *apTransData) -> BSContainer::ForEachResult {
        apTransData->SceneMap.ForEach([&](unsigned int, SceneChannel *apChannel) -> BSContainer::ForEachResult {
            SceneChannel::Handles handles;
            if (apChannel->ReceiverMap.RemoveAt(arRcvrData.hRcvrRef, handles))
                handles.Stop(0);
            return BSContainer::Continue;
        });

        RangeInfo *prangeInfo;
        if (arRcvrData.RangeMap.GetAt(apTransData->hRef, prangeInfo))
            prangeInfo->IsSynced = false;
        return BSContainer::Continue;
    });

    if (abStaticToo)
        arRcvrData.StopStatic();
}

bool SyncToTransmitter(ReceiverData &arNewRcvrData, TransmitterData &arTransData) {
    bool bsynced = false;
    arTransData.SceneMap.ForEach([&](unsigned int, SceneChannel *apChannel) -> BSContainer::ForEachResult {
        apChannel->ReceiverMap.ForEach([&](BSPointerHandle<TESObjectREFR> ahReceiver, SceneChannel::Handles ahHandles) -> BSContainer::ForEachResult {
            BSContainer::ForEachResult bresult = BSContainer::Continue;
            if (ahReceiver != arNewRcvrData.hRcvrRef && (ahHandles.hMusic.IsValid() || ahHandles.hVoice.IsValid())) {
                bsynced = true;
                SceneChannel::Handles newHandles;
                bool bisPipboy = &arNewRcvrData == pPipboyReceiver;
                const BGSSoundCategory *pradioCat = bisPipboy ? BGSAudio::QPipboyRadioSoundCategory() : BGSAudio::QWorldRadioSoundCategory();

                auto handleSyncer = [&](BSSoundHandle &arSource, BSSoundHandle &arNew, bool abVoice, unsigned int auiFlags) {
                    BSAudioManager::QInstance().GetSyncedPlaybackSoundHandle(arNew, arSource, auiFlags);
                    apChannel->PrimaryReceiver = ahReceiver;
                    if (!bisPipboy)
                        SetSoundPositionFromReceiver(arNew, arNewRcvrData.hRcvrRef);
                    const BGSSoundOutput *poutputModel = abVoice && bisPipboy ? BGSAudio::QPipboyVoiceOutputModel() : arNewRcvrData.pOutputModel;
                    arNew.SetOutputModel(poutputModel);
                    arNew.SetSoundCategory(pradioCat, 0);
                    if (IsPlayingOrPaused(arSource))
                        arNew.Play();
                };
                if (ahHandles.hMusic.IsValid())
                    handleSyncer(ahHandles.hMusic, newHandles.hMusic, false, 0x8090);
                if (ahHandles.hVoice.IsValid())
                    handleSyncer(ahHandles.hVoice, newHandles.hVoice, true, 0x90);

                apChannel->ReceiverMap.SetAt(arNewRcvrData.hRcvrRef, newHandles);
                bresult = BSContainer::Stop;
            }
            return bresult;
        });
        return BSContainer::Continue;
    });

    RangeInfo *prangeInfo;
    if (arNewRcvrData.RangeMap.GetAt(arTransData.hRef, prangeInfo))
        prangeInfo->IsSynced = true;
    return bsynced;
}

bool TrySyncPlayback(ReceiverData &arNewRcvr) {
    bool bsynced = false;
    TransmitterMap.ForEach([&](BSPointerHandle<TESObjectREFR>, TransmitterData *apTransData) -> BSContainer::ForEachResult {
        if (arNewRcvr.ActivelyReceives(*apTransData))
            bsynced = SyncToTransmitter(arNewRcvr, *apTransData) || bsynced;
        return BSContainer::Continue;
    });
    return bsynced;
}

BSEventNotifyControl PlayerCellListener::ProcessEvent(const BGSActorCellEvent &arActorCellEvent,
                                                      BSTEventSource<BGSActorCellEvent> *apTEventSource) {
    AutoMemContext memContext(MC_AUDIO_SOUND, true, __FILE__, __LINE__);
    if (arActorCellEvent.eType == BGSActorCellEvent::ENTERING_CELL) {
        TESForm *pFormByNumericID = TESForm::GetFormByNumericID(arActorCellEvent.uiCellID);
        if (pFormByNumericID && pFormByNumericID->GetFormTypeAsChar() == 63)
            UpdateInteriorReception(*static_cast<TESObjectCELL *>(pFormByNumericID));
    }
    return Continue;
}

BSEventNotifyControl WorkshopListener::ProcessEvent(const Workshop::ItemDestroyedEvent &arItemDestroyedEvent,
                                                    BSTEventSource<Workshop::ItemDestroyedEvent> *apTEventSource) {
    arItemDestroyedEvent.spObjectDestroyed->MakeTransmitterRepeater(0, 0.0f, 0.0f, false);
    return Continue;
}

bool CanPipboyDetect(float afFreq) {
    return afFreq >= BGSAudio::QPipboyRadioMinFrequency() && afFreq <= BGSAudio::QPipboyRadioMaxFrequency();
}

#ifdef BETAVERSION
SettingT<INISettingCollection> uiRadioLogEchoLevel("uiRadioLogEchoLevel:General", 1u);

SettingT<INISettingCollection> bRadioLoggingEnabled("bRadioLoggingEnabled:General", false);

SettingT<INISettingCollection> bRadioLogRangeUpdates("bRadioLogRangeUpdates:General", false);
#endif

void PlayDetectionMessage(bool abFound, TESObjectREFR *apTransRef) {
    if (bFirstUpdate)
        return;
    SettingT<GameSettingCollection> *s = abFound ? &sRadioStationDiscovered : &sRadioSignalLost;
    const char *pstationName = apTransRef ? apTransRef->GetDisplayFullName() : 0;
    if (BSstrempty(pstationName))
        pstationName = sRadioStationDefaultName.uValue.str;
    char message[1024];
    BSsprintf(message, 1024, s->uValue.str, pstationName);
    SendHUDMessage::ShowRadioMessage(message);
}

bool IsAnyOtherDetected(BSPointerHandle<TESObjectREFR> aQueryRepeater, BSPointerHandle<TESObjectREFR> aRepeaterSource) {
    TransmitterData *potherTransData = nullptr;
    bool otherDetected = TransmitterMap.GetAt(aRepeaterSource, potherTransData) && potherTransData->bPlayerDetected;
    if (!otherDetected) {
        RepeaterData *prepeaters;
        if (RepeaterMap.GetAt(aRepeaterSource, prepeaters)) {
            prepeaters->RepeaterRefs.ForEach([&](BSPointerHandle<TESObjectREFR> aRepeaterRef) -> BSContainer::ForEachResult {
                otherDetected = aRepeaterRef != aQueryRepeater && TransmitterMap.GetAt(aRepeaterRef, potherTransData) && potherTransData->bPlayerDetected;
                return otherDetected ? BSContainer::Stop : BSContainer::Continue;
            });
        }
    }
    return otherDetected;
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

SceneChannel::~SceneChannel() {
    ReceiverMap.ClearEach([](BSPointerHandle<TESObjectREFR>, Handles arHandles) -> BSContainer::ForEachResult {
        arHandles.Stop(0);
        return BSContainer::Continue;
    }, true);
}

TransmitterData::~TransmitterData() {
    SceneMap.ClearEach([](unsigned int, SceneChannel *apChannel) -> BSContainer::ForEachResult {
        SceneChannelCache.Release(apChannel);
        return BSContainer::Continue;
    }, true);
}

void ReceiverData::StopStatic() {
    if (hStatic.IsValid())
        hStatic.Release(false);
}

bool IsPlayerInInterior() {
    return pPlayer && pPlayer->GetParentCell() && pPlayer->GetParentCell()->GetFullySeen();
}

void ReceiverData::ClearRangeMap() {
    RangeMap.ClearEach([](BSPointerHandle<TESObjectREFR>, RangeInfo *apRangeInfo) -> BSContainer::ForEachResult {
        RangeInfoCache.Release(apRangeInfo);
        return BSContainer::Continue;
    }, true);
}

}  // namespace

namespace RadioManager {

void InitSDM() {
    AutoMemContext memContext(MC_AUDIO_SOUND, true, BS_FILE, 1618);
    MainStatus::RegisterForStageEvents(&TheInitialLoadListener);
    TESObjectREFR_Events::RegisterForLoadGame(&TheLoadGameListener);
}

void KillSDM() {
    AutoMemContext memContext(MC_AUDIO_SOUND, true, BS_FILE, 1625);
    Workshop::UnregisterForItemDestroyed(&TheWorkshopListener);
    TESObjectREFR_Events::UnregisterForLoadGame(&TheLoadGameListener);
    Reset(true);
}

void RegisterRadioTransmitter(TESObjectREFR &arTransmitterRef, unsigned int auiQuestID, TESObjectREFR *apTransmitterToRepeat) {
    RegisterRadioTransmitterImpl(arTransmitterRef, auiQuestID, apTransmitterToRepeat, true);
}

void SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) {
    apSaveGameBuffer->SaveVariableSizedValue(DiscoveredFreqs.QSize());
    DiscoveredFreqs.ForEach([&](float ffreq) -> BSContainer::ForEachResult {
        apSaveGameBuffer->SaveData(&ffreq, sizeof(ffreq), 0);
        return BSContainer::Continue;
    });
}

void Revert() {
    Reset(false);
}

void TunePlayerRadio(float afFreq, bool abTemporary) {
    AutoMemContext memContext(MC_AUDIO_SOUND, true, BS_FILE, 1965);
    SetReceiverFrequency(pPlayer->GetHandle(), afFreq);
    PipboyRadioTuningEvent kPipboyRadioTuningEvent(afFreq, abTemporary);
    PipboyRadioTuningEventSource.Notify(kPipboyRadioTuningEvent);
}

void StopSceneSounds(unsigned int auiSceneID) {
    AutoMemContext tempMemContext48(MC_AUDIO_SOUND, true, __FILE__, __LINE__);
    BSAutoWriteLock writeLock(RadioStateLock);
    TransmitterMap.ForEach([&](BSPointerHandle<TESObjectREFR>, TransmitterData *apTransData) -> BSContainer::ForEachResult {
        SceneChannel *pchannel = nullptr;
        if (apTransData->SceneMap.RemoveAt(auiSceneID, pchannel))
            SceneChannelCache.Release(pchannel);
        return BSContainer::Continue;
    });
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
