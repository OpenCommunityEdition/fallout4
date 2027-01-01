#include "bsaudio/bsaudio.h"
#include "bsaudio/bsaudiodefines.h"
#include "bsaudio/bsaudiomanager.h"
#include "bsaudio/bsaudiomanager.local.h"
#include "bsaudio/bsgamesound.h"
#include "bsaudio/bsireverbtype.h"
#include "bsaudio/bsisoundcategory.h"
#include "bsaudio/bsisounddescriptor.h"
#include "bsaudio/bsisoundoutputmodel.h"
#include "bsaudio/bsmultisound.h"
#include "bsaudio/bsnullimplaudio.h"
#include "bsaudio/bssoundhandle.h"
#include "bsaudio/bssoundinfo.h"
#include "bsaudio/bssoundmessage.h"
#include "bsaudio/bssoundmessagecontainers.h"
#include "bscore/bsautolock.h"
#include "bscore/bscoremath.h"
#include "bscore/bsrandom.h"
#include "bscore/bsreadwritelock.h"
#include "bscore/bsspinlock.h"
#include "bscore/bsstring.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstevent.h"
#include "bscore/bsthashmaputils.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bsmain/bsutilities.h"
#include "bssystem/bstcreatefactory.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#ifdef BETAVERSION
#include "bsaudio/bsaudiodebugdata.h"
#include "bscore/bsassert.h"
#include "bscore/memorymanager.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#endif

namespace { extern BSAudio *_tPlatformInstanceS; }
namespace BSAudioAPIInitializer {
void InitSDM();
void KillSDM();
}
namespace {
BSAudioManager *_tManagerInstanceS = nullptr;
BSAudio *_tPlatformInstanceS = nullptr;
FreeSoundInfoStack *pFreeSoundInfos = nullptr;
const BSResource::ID NullID;
const float fDefaultInvSpeedOfSoundMSC = 0.041666668f;
volatile unsigned int uiRequestedKBytes = 0;
volatile unsigned int uiNextID = 0;
void OverrideCacheValues(const BSGameSound &arSourceSound, BSGameSound &arCacheSound);
}

#ifdef BETAVERSION
namespace AudioLog { extern SettingT<INISettingCollection> bAudioLoggingEnabled; }
#undef BS_FILE
#define BS_FILE "BSAudioManager.cpp"
#endif

namespace AudioLog {

#ifdef BETAVERSION
bool QEnabled() {
    return bAudioLoggingEnabled.Bool();
}
#endif

}  // namespace AudioLog

namespace {

BSNullImplAudio NullAudioPlatform;

void IncrementRequestedBytes(unsigned int auiBytes) {}

AudioLoadTask::~AudioLoadTask() {
    BSAtomicDecrement(uiTaskCount);
}

unsigned int AudioLoadTask::GetOutstandingTaskCount() {
    return uiTaskCount;
}

void AudioLoadTask::GenerateKey() {
    SetKey(IO_FILE_INDEX_SOUNDS, GetNextOffset(), GetPriority(), GetNextCounter());
}

bool AudioLoadTask::GetDescription(char *apDescription, unsigned int aiSize) const {
    BSsprintf(apDescription, aiSize, "AudioLoadTask '%s'", pSound ? pSound->QDebugIdentifier().QString() : "UNKNOWN");
    return false;
}

FreeSoundInfoStack::FreeSoundInfoStack(unsigned int auiInitialSize) : pTop(nullptr) {
    for (unsigned int i = 0; i < auiInitialSize; ++i) {
        BSSoundInfo *pnewInfo = new BSSoundInfo;
        Push(*pnewInfo);
    }
}

void FreeSoundInfoStack::Push(BSSoundInfo &arFree) {
    arFree.Clear();
    arFree.SetNext(pTop);
    pTop = &arFree;
}

BSSoundInfo *FreeSoundInfoStack::Pop() {
    BSSoundInfo *preturn = pTop;
    if (preturn) {
        pTop = preturn->GetNext();
        preturn->SetNext(nullptr);
    } else {
        preturn = new BSSoundInfo;
    }
    return preturn;
}

bool ValidCategoryMessage(SOUND_MSG aeMsg) {
    return aeMsg > MBEGIN_VALID_CATEGORY_MESSAGES && aeMsg < MEND_VALID_CATEGORY_MESSAGES;
}

void VolumeFadeDesc::SetupDuckReturn(unsigned short ausFadeDurMS, unsigned short ausDuckDurMS, unsigned short ausReturnDurMS,
                                     float afEndVolume) {
    if (ausDuckDurMS > 0) {
        const unsigned int uiduckStop = ausFadeDurMS + ausDuckDurMS;
        const unsigned int uireturnStop = ausReturnDurMS > 0 ? uiduckStop + ausReturnDurMS : uiduckStop + ausFadeDurMS;
        uiDuckEndMS = uiduckStop;
        uiReturnEndMS = uireturnStop;
        if (afEndVolume >= 0.0f)
            fEndVolume = afEndVolume;
    }
}

VolumeFadeDesc::VolumeFadeDesc(float afStartVolume, float afTargetVolume, unsigned short ausFadeDurMS, unsigned short ausDuckDurMS,
                               unsigned short ausReturnDurMS, float afEndVolume) :
    uiElapsedMS(0),
    fStartVolume(afStartVolume), fTargetVolume(afTargetVolume), fEndVolume(afStartVolume), uiFadeEndMS(ausFadeDurMS), uiDuckEndMS(0),
    uiReturnEndMS(0) {
    SetupDuckReturn(ausFadeDurMS, ausDuckDurMS, ausReturnDurMS, afEndVolume);
}

void VolumeFadeDesc::Reset(float afStartVolume, float afTargetVolume, unsigned short ausFadeDurMS, unsigned short ausDuckDurMS,
                           unsigned short ausReturnDurMS, float afEndVolume) {
    fStartVolume = afStartVolume;
    fTargetVolume = afTargetVolume;
    fEndVolume = afStartVolume;
    uiElapsedMS = 0;
    uiFadeEndMS = ausFadeDurMS;
    uiDuckEndMS = 0;
    uiReturnEndMS = 0;
    SetupDuckReturn(ausFadeDurMS, ausDuckDurMS, ausReturnDurMS, afEndVolume);
}

void VolumeFadeDesc::AdvanceFade(unsigned __int64 auiMS) {
    uiElapsedMS += auiMS;
}

bool VolumeFadeDesc::QDone() {
    return uiDuckEndMS > 0 ? uiElapsedMS > uiReturnEndMS : uiElapsedMS > uiFadeEndMS;
}

float VolumeFadeDesc::CalcCurrentVolume() {
    float fcurVol = fTargetVolume;
    if (uiElapsedMS < uiFadeEndMS) {
        fcurVol = FLerp(fStartVolume, fTargetVolume, 0.0f, static_cast<float>(uiFadeEndMS), static_cast<float>(uiElapsedMS));
    } else if (uiDuckEndMS && uiElapsedMS > uiDuckEndMS) {
        if (uiElapsedMS < uiReturnEndMS)
            fcurVol = FLerp(fTargetVolume, fEndVolume, static_cast<float>(uiDuckEndMS), static_cast<float>(uiReturnEndMS),
                            static_cast<float>(uiElapsedMS));
        else
            fcurVol = fEndVolume;
    }
    return fcurVol;
}

BSTHashMap<unsigned int, BSTSmartPointer<VolumeFadeDesc>> VolumeFadeMap;

CategoryFadeDesc::CategoryFadeDesc(unsigned short ausStartAtten, unsigned short ausTargetAtten, unsigned short ausMillisecs,
                                   BSISoundCategoryUtils::FadeType aeFadeType) :
    fStartAtten(ausStartAtten),
    fTargetAtten(ausTargetAtten), fElapsedMS(0.0f), fFadeEndMS(ausMillisecs), eFadeType(aeFadeType) {}

void CategoryFadeDesc::Reset(unsigned short ausStartAtten, unsigned short ausTargetAtten, unsigned short ausMillisecs,
                             BSISoundCategoryUtils::FadeType aeFadeType) {
    fStartAtten = ausStartAtten;
    fTargetAtten = ausTargetAtten;
    fElapsedMS = 0.0f;
    fFadeEndMS = ausMillisecs;
    eFadeType = aeFadeType;
}

void CategoryFadeDesc::AdvanceFade(unsigned __int64 auiMS) {
    fElapsedMS += auiMS;
}

bool CategoryFadeDesc::QDone() const {
    return fElapsedMS >= fFadeEndMS;
}

bool CategoryFadeDesc::QFirstUpdate() const {
    return fElapsedMS == 0.0f;
}

BSISoundCategoryUtils::FadeType CategoryFadeDesc::QFadeType() const {
    return eFadeType;
}

bool CategoryFadeDesc::QIsPauseType() const {
    return fTargetAtten != 0.0f &&
           (eFadeType == BSISoundCategoryUtils::BranchPauseUnpause || eFadeType == BSISoundCategoryUtils::ExclusivePauseUnpause);
}

bool CategoryFadeDesc::QIsUnpauseType() const {
    return fTargetAtten == 0.0f &&
           (eFadeType == BSISoundCategoryUtils::BranchPauseUnpause || eFadeType == BSISoundCategoryUtils::ExclusivePauseUnpause);
}

bool CategoryFadeDesc::QIsMuteType() const {
    return fTargetAtten != 0.0f &&
           (eFadeType == BSISoundCategoryUtils::BranchMuteUnmute || eFadeType == BSISoundCategoryUtils::ExclusiveMuteUnmute);
}

bool CategoryFadeDesc::QIsUnmuteType() const {
    return fTargetAtten == 0.0f &&
           (eFadeType == BSISoundCategoryUtils::BranchMuteUnmute || eFadeType == BSISoundCategoryUtils::ExclusiveMuteUnmute);
}

unsigned short CategoryFadeDesc::CalcCurrentAtten() const {
    if (fElapsedMS < fFadeEndMS)
        return static_cast<unsigned short>(FLerp(fStartAtten, fTargetAtten, 0.0f, fFadeEndMS, fElapsedMS));
    return static_cast<unsigned short>(fTargetAtten);
}

BSTHashMap<BSISoundCategory *, BSTSmartPointer<CategoryFadeEntry>> CategoryFadeMap;

CategoryChangeCrossfade::CategoryChangeCrossfade(const BSISoundCategory *apFromCat, const BSISoundCategory *apToCat,
                                                 unsigned int auiCrossfadeTime) :
    pFromCat(apFromCat),
    pToCat(apToCat), fElapsedMS(0.0f), fFadeEndMS(static_cast<float>(auiCrossfadeTime)) {}

void CategoryChangeCrossfade::AdvanceFade(unsigned __int64 auiMS) {
    fElapsedMS += auiMS;
}

bool CategoryChangeCrossfade::QDone() const {
    return fElapsedMS >= fFadeEndMS;
}

unsigned short CategoryChangeCrossfade::GetCurrentAttenuation() {
    float ffromAtten = pFromCat ? pFromCat->GetCategoryAttenuation(BSISoundCategoryUtils::EnumCount) : 0.0f;
    float ftoAtten = pToCat ? pToCat->GetCategoryAttenuation(BSISoundCategoryUtils::EnumCount) : 0.0f;
    return static_cast<unsigned short>(FLerp(ffromAtten, ftoAtten, 0.0f, fFadeEndMS, fElapsedMS));
}

BSTHashMap<unsigned int, BSTSmartPointer<CategoryChangeCrossfade>> CategoryChangeCrossfadeM;

SyncedSeekInfo::SyncedSeekInfo(unsigned int auiAllocSize) : WaitingSoundsA(auiAllocSize) {}

BSTHashMap<unsigned int, BSTSmartPointer<SyncedSeekInfo>> SyncedSeeksM;

unsigned int PackFadeDescription(const unsigned short ausFadeTarget, const unsigned short ausMilliseconds) {
    return (ausFadeTarget << 16) | ausMilliseconds;
}

void UnPackFadeDescription(unsigned int auiValue, unsigned short &ausrFadeTarget, unsigned short &ausrMilliseconds) {
    ausrMilliseconds = static_cast<unsigned short>(auiValue);
    ausrFadeTarget = static_cast<unsigned short>(auiValue >> 16);
}

FadeMessageInterface::FadeMessageInterface(BSSoundMessage &arMsg) : rMsg(arMsg) {}

bool FadeMessageInterface::QIsInitialized() {
    return rMsg.QPData() != nullptr;
}

void FadeMessageInterface::Initialize(unsigned __int64 auiCurrentTime, unsigned short ausInitialAttenuation) {
    if (!QIsInitialized()) {
        unsigned short usfollowupAction = static_cast<unsigned short>(rMsg.GetVector3().x);
        unsigned short ustargetAttenuation, usfadeTime;
        UnPackFadeDescription(static_cast<unsigned int>(rMsg.QIData()), ustargetAttenuation, usfadeTime);

        rMsg.SetCurveValue(uiStartAttnIndex, ausInitialAttenuation);
        rMsg.SetCurveValue(uiEndAttnIndex, ustargetAttenuation);
        rMsg.SetCurveValue(uiFollowupActionIndex, usfollowupAction);

        usfadeTime = BSMAX(static_cast<unsigned short>(100), usfadeTime);

        rMsg.SetIData(auiCurrentTime);
        rMsg.SetPData(reinterpret_cast<void *>(auiCurrentTime + usfadeTime));
    }
}

unsigned short FadeMessageInterface::QTargetAttenuation() {
    return rMsg.GetCurveValue(uiEndAttnIndex);
}

unsigned short FadeMessageInterface::QInitialAttenuation() {
    return rMsg.GetCurveValue(uiStartAttnIndex);
}

unsigned __int64 FadeMessageInterface::QStartTime() {
    return rMsg.QIData();
}

unsigned __int64 FadeMessageInterface::QEndTime() {
    return reinterpret_cast<unsigned __int64>(rMsg.QPData());
}

bool FadeMessageInterface::QDone(unsigned __int64 auiCurrentTime) {
    return auiCurrentTime >= QEndTime();
}

SOUND_MSG FadeMessageInterface::QFollowupAction() {
    return static_cast<SOUND_MSG>(rMsg.GetCurveValue(uiFollowupActionIndex));
}

SoundMessageList DeferredMessages;
BSReadWriteLock StateMapRWLock;
BSSpinLock MessageSpinLock;
BSSpinLock CacheSpinLock;
BSSpinLock OutputOverrideLock;
BSReadWriteLock MultisoundMapRWLock;

unsigned int GetNextID() {
    return BSAtomicIncrement(uiNextID);
}

const BSSoundMessage NullMessageC(MINVALID_MSG, 0, 0, nullptr, nullptr, NiPoint3::ZERO);

PendingAudioIO::PendingAudioIO(unsigned __int64 auiHash, unsigned int auiSource) : uiHash(auiHash), uiSource(auiSource), WaitingA(4) {}

BSTArray<PendingAudioIO> PendingIOA(16);

bool FindPendingAudioIO(unsigned __int64 auiHash, unsigned int auiSource, BSTArrayIterator<PendingAudioIO> &arIt) {
    bool bfound = false;
    arIt = PendingIOA.begin();
    while (!bfound && arIt != PendingIOA.end()) {
        if (auiHash == arIt->uiHash || (auiSource && arIt->uiSource == auiSource))
            bfound = true;
        else
            ++arIt;
    }
    return bfound;
}

bool TrackPendingIO(BSGameSound *apSound) {
    BSTArrayIterator<PendingAudioIO> it;
    bool bresult = FindPendingAudioIO(apSound->GetSoundHash(), apSound->QSourceID(), it);

    if (bresult)
        it->WaitingA.Add(apSound);
    else
        PendingIOA.Add(PendingAudioIO(apSound->GetSoundHash(), apSound->QSourceID()));
    return bresult;
}

void PendingIOComplete(BSGameSound *apSound, bool abSucceeded) {
    BSTArrayIterator<PendingAudioIO> it;
    if (FindPendingAudioIO(apSound->GetSoundHash(), apSound->QSourceID(), it)) {
        if (abSucceeded) {
            for (BSGameSound *pwaitingSound : it->WaitingA) {
                BSGameSound *ptempCopy = _tPlatformInstanceS->GetGameSound(NullID);
                ptempCopy->Copy(apSound, false);
                OverrideCacheValues(*pwaitingSound, *ptempCopy);
                pwaitingSound->Copy(ptempCopy, false);
                _tPlatformInstanceS->ReleaseGameSound(ptempCopy);
            }
        } else {
            for (BSGameSound *pwaitingSound : it->WaitingA)
                pwaitingSound->OpenCanceled();
        }
        PendingIOA.RemoveFast(it);
    }
}

void ApplyResolutionToGameSound(BSGameSound *apSound, const BSISoundDescriptor::Resolution &arResolution) {
    if (apSound) {
        apSound->SetSourceID(arResolution.uiSourceID);
        apSound->SetAlternateID(arResolution.uiAlternateID);
        apSound->SetCategory(arResolution.pCategory);
#ifdef BETAVERSION
        apSound->SetDebugID(arResolution.DebugName);
#endif

        if (arResolution.pPlayback) {
            apSound->SetFreqVariance(arResolution.pPlayback->GetFrequencyVariance());
            float ffreqShift = 1.0f + arResolution.pPlayback->GetFrequencyShift() * 0.01f;
            apSound->SetFrequency(ffreqShift);

            unsigned short usstatAttn = arResolution.pPlayback->GetStaticAttenuation();
            unsigned char ucstatAttnVar = arResolution.pPlayback->GetStaticAttenuationVariancedB();
            if (ucstatAttnVar > 0) {
                unsigned int uistatSum = usstatAttn + BSRandom::UnsignedInt(static_cast<unsigned int>(ucstatAttnVar * 100.0f));
                usstatAttn = static_cast<unsigned short>(BSMIN(uistatSum, static_cast<unsigned int>(0xFFFF)));
            }
            apSound->SetPriority(arResolution.pPlayback->GetPriority());
            apSound->SetStaticAttenuation(usstatAttn);
        }
        apSound->SetOutputModel(arResolution.pOutput);
        arResolution.MonitorsA.CopyTo(apSound->QMonitors());
    }
}

BSGameSound *GetGameSoundFromResolution(const BSISoundDescriptor::Resolution &arResolution, unsigned int auiFlags, unsigned int auiID) {
    BSGameSound *presult = _tPlatformInstanceS->GetGameSound(arResolution.File);
    if (presult) {
        unsigned int uiflags = arResolution.uiFlags;
        if (auiFlags & 0x7)
            uiflags &= ~0x7;
        if (auiFlags & 0x3800)
            uiflags &= ~0x3800;
        presult->SetSoundType(uiflags | auiFlags);
        presult->SetID(auiID);
        ApplyResolutionToGameSound(presult, arResolution);
    }
    return presult;
}

SourceInvalidator::SourceInvalidator(unsigned int auiSource, const BSISoundDescriptor *apDescriptor) :
    pDescriptor(apDescriptor), uiSource(auiSource) {}

SndCallbackEntry::SndCallbackEntry(void (*apfnCallback)(void *, bool), void *apContext) : pfnCallback(apfnCallback), pContext(apContext) {}

SndCallbackEntry::SndCallbackEntry() : pfnCallback(nullptr), pContext(nullptr) {}

void SndCallbackEntry::Call(bool abResult) {
    if (pfnCallback)
        pfnCallback(pContext, abResult);
}

BSTHashMap<unsigned int, SndCallbackEntry> CallBackMap;
BSTEventSource<BSAudioUtil::MasterVolumeChangedEvent> MasterVolumeChangedEventSource;

}  // namespace

AudioLoadForPlaybackTask::AudioLoadForPlaybackTask(BSGameSound *apSound) : AudioLoadTask(apSound) {}

AudioLoadToCacheTask::AudioLoadToCacheTask(BSGameSound *apSound) : AudioLoadTask(apSound) {}

BSAudioManagerThread::BSAudioManagerThread() :
    SuspendSema(0, 1), SuspendedSema(0, 1), bExit(false), bSuspended(true), iSleepTime(1) {}

BSAudioManagerThread::~BSAudioManagerThread() {
    bExit = true;
}

void BSAudioManagerThread::WaitSuspended() {
    SuspendedSema.Wait();
}

void BSAudioManagerThread::Suspend() {
    bSuspended = true;
    SuspendedSema.Signal(1);
    SuspendSema.Wait();
    bSuspended = false;
}

bool BSAudioManagerThread::IsSuspended() const {
    return bSuspended;
}

void BSAudioManagerThread::Resume() {
    if (bSuspended)
        SuspendSema.Signal(1);
}

void BSAudioManagerThread::SetExiting() {
    bExit = true;
}

void BSAudioManagerThread::SetSleepTime(unsigned int auiNewSleepTime) {
    iSleepTime = auiNewSleepTime;
}

unsigned int BSAudioManagerThread::GetSleepTime() const {
    return iSleepTime;
}

BSAudioManager &BSAudioManager::QInstance() {
    return *_tManagerInstanceS;
}

BSAudio &BSAudioManager::QPlatformInstance() {
    return *_tPlatformInstanceS;
}

bool BSAudioManager::QInitialized() {
    return _tManagerInstanceS != nullptr && _tPlatformInstanceS != nullptr;
}

void BSAudioManager::InitSDM() {
    AutoMemContext tempMemContext22(MC_AUDIO_SYSTEM, true, "BSAudioManager.cpp", 1118);
    BSAudioAPIInitializer::InitSDM();
    _tManagerInstanceS = new BSAudioManager;
    _tPlatformInstanceS = &NullAudioPlatform;
}

void BSAudioManager::KillSDM() {
    AutoMemContext tempMemContext23(MC_AUDIO_SYSTEM, true, "BSAudioManager.cpp", 1127);
    if (_tPlatformInstanceS && _tPlatformInstanceS != &NullAudioPlatform) {
        BSTCreateFactoryManager<BSFixedString, BSAudio, 4>::Destroy(_tPlatformInstanceS->GetSystemName(), _tPlatformInstanceS);
    }
    _tPlatformInstanceS = nullptr;
    BSAudioAPIInitializer::KillSDM();

    delete _tManagerInstanceS;
    _tManagerInstanceS = nullptr;
}

BSAudioManager::BSAudioManager() :
    iMessageListIndex(0), iMessageProcessingListIndex(1), uiCurrentCacheSize(0), uiAudioThreadID(0), pUpdateThread(nullptr),
    uiAudioThreadSleepTime(1), uiAudioHWThread(0), uiAudioCacheSize(0), uiMaxAudioCacheSize(0), uiMaxSizeForCachedSound(0),
    uiStateFlags(0), fMasterVolume(0.0f), ucAsyncPriorityThreshold(0x40), fInvSpeedInUnitsPerMS(fDefaultInvSpeedOfSoundMSC) {
    pFreeSoundInfos = new FreeSoundInfoStack(256);

    for (int i = 0; i < 2; ++i)
        pMessages[i] = new SoundMessageList;

    pFreeMessages = new SoundMessageStack;
    pGarbageMessages = new SoundMessageStack;
}

BSAudioManager::~BSAudioManager() {
    delete pFreeSoundInfos;

    for (int i = 0; i < 2; ++i)
        delete pMessages[i];

    delete pFreeMessages;
    delete pGarbageMessages;
}

void BSAudioManager::ClearMaps() {
    SoundMap.ClearEach([](unsigned int, BSGameSound *apValue) { _tPlatformInstanceS->ReleaseGameSound(apValue); }, false);
    BSContainer::ClearHashMap(SoundStateMap, false);
    BSContainer::ClearHashMap(MultisoundMap, false);
    CallBackMap.Clear(true);
    MovingRefrMap.Clear(false);
    OutputOverrideMap.Clear(false);
    OPMFrequencyOverrideMap.Clear(false);
    LocationOverrideMap.Clear(false);
}

unsigned int BSAudioManager::GetAudioThreadSleepTime() const {
    if (pUpdateThread)
        return pUpdateThread->GetSleepTime();
    return 0;
}

void BSAudioManager::SetPosition(unsigned int auiSoundID, const NiPoint3 &arPos) {
    ComposeMessage(MSET_POS, auiSoundID, 0, 0, 0, arPos);
}

void BSAudioManager::SetBeamEnd(unsigned int auiSoundID, const NiPoint3 &arPos) {
    ComposeMessage(MSET_BEAM_END, auiSoundID, 0, 0, 0, arPos);
}

void BSAudioManager::SetCompletionCallback(unsigned int auiSoundID, void (*apfnCallback)(void *, bool), void *apSoundContext) {
    ComposeMessage(MSET_COMPLETION_CALLBACK, auiSoundID, reinterpret_cast<__int64>(apSoundContext), apfnCallback, 0, NiPoint3::ZERO);
}

void BSAudioManager::SetSoundCategory(unsigned int auiSoundID, const BSISoundCategory *apCategory, unsigned short ausTransitionOver) {
    if (apCategory)
        ComposeMessage(MSET_CATEGORY, auiSoundID, ausTransitionOver, const_cast<BSISoundCategory *>(apCategory), 0, NiPoint3::ZERO);
}

void BSAudioManager::SetSoundOutputModel(unsigned int auiSoundID, const BSISoundOutputModel *apOutputModel) {
    if (apOutputModel)
        ComposeMessage(MSET_OUTPUT_MODEL, auiSoundID, 0, const_cast<BSISoundOutputModel *>(apOutputModel), 0, NiPoint3::ZERO);
}

void BSAudioManager::Precache(const char *apToCache, float afDistance, unsigned int auiFlags) {
    AutoMemContext tempMemContext(MC_AUDIO_SOUND, false, __FILE__, __LINE__);
    const BSISoundDescriptor *pdescriptor = 0;
    bool bResult = AudioCallbacks.pfnNameCallback && AudioCallbacks.pfnNameCallback(apToCache, pdescriptor) && pdescriptor;
    if (bResult)
        PrecacheDescriptor(*pdescriptor, afDistance, auiFlags, 0);
}

void BSAudioManager::PositionListener(const NiPoint3 &arNewPosition) {
    ComposeMessage(MSET_LISTENER_POSITION, 0, 0, 0, 0, arNewPosition);
}

void BSAudioManager::OrientListener(const NiPoint3 &arFront, const NiPoint3 &arTop) {
    ComposeMessage(MSET_LISTENER_ORIENTATION_FRONT, 0, 0, 0, 0, arFront);
    ComposeMessage(MSET_LISTENER_ORIENTATION_TOP, 0, 0, 0, 0, arTop);
}

const NiPoint3 &BSAudioManager::GetListenerPosition() const {
    return _tPlatformInstanceS->GetListenerPosition();
}

const NiPoint3 &BSAudioManager::GetListenerFront() const {
    return _tPlatformInstanceS->GetListenerFront();
}

const NiPoint3 &BSAudioManager::GetListenerTop() const {
    return _tPlatformInstanceS->GetListenerTop();
}

float BSAudioManager::GetListenerDistanceSq(const NiPoint3 &arEmitterPosition) const {
    const NiPoint3 &klistenerPos = GetListenerPosition();
    return (arEmitterPosition - klistenerPos).SqrLength();
}

void BSAudioManager::ApplyReverbType(unsigned char aucReverbIndex, const BSIReverbType *apReverbType, unsigned __int64 auiTransitionMS) {
    _tPlatformInstanceS->ApplyReverbType(aucReverbIndex, apReverbType, auiTransitionMS);
}

void BSAudioManager::SetMasterVolume(float afNewVol) {
    BSClamp(afNewVol, 0.0f, 1.0f);
    fMasterVolume = afNewVol;
    VolumeChanged();
    MasterVolumeChangedEventSource.Notify(BSAudioUtil::MasterVolumeChangedEvent(afNewVol));
}

void BSAudioManager::MasterVolumeChangedSinkRegistrar(bool aAdd, BSTEventSink<BSAudioUtil::MasterVolumeChangedEvent> *apSink) {
    if (aAdd)
        MasterVolumeChangedEventSource.RegisterSink(apSink);
    else
        MasterVolumeChangedEventSource.UnregisterSink(apSink);
}

namespace {

bool IsPossibleMultiMessage(SOUND_MSG aeMsg) {
    bool bretval = false;
    switch (aeMsg) {
    case MMUTE:
    case MPLAY:
    case MPAUSE:
    case MUNPAUSE:
    case MSTOP:
    case MPLAY_AFTER:
    case MSET_VOLUME:
    case MFADE_VOLUME:
    case MSET_FREQUENCY:
    case MSET_FREQUENCY_VARIANCE:
    case MFADE_TO:
    case MSET_POS:
    case MSET_BEAM_END:
    case MSET_STATIC_ATTENUATION:
    case MRELEASE_SOUND_ID:
    case MREGISTER_MOVING_SOUND:
    case MUNREGISTER_MOVING_SOUND:
    case MSEEK:
    case MSET_AT_LISTENER:
    case MSET_PRIORITY:
    case MSET_CATEGORY:
    case MSET_OUTPUT_MODEL:
    case MSET_EFFECT_CHAIN:
    case MSET_REVERB_INDEX:
        bretval = true;
        break;
    default:
        break;
    }
    return bretval;
}

bool GetSkipsOPMOverride(BSGameSound &arSound) {
    return arSound.QCategory() && arSound.QCategory()->GetSkipOPMOverrides();
}

}  // namespace

void BSAudioManager::GetSoundHandleByName(BSSoundHandle &arHandle, const char *apSoundName, float afDistance,
    unsigned int auiUsageFlags, BSISoundDescriptor::ExtraResolutionData *apData) {
    const BSISoundDescriptor *pdescriptor;
    bool (*pfncallback)(const char *, const BSISoundDescriptor *&) = AudioCallbacks.pfnNameCallback;
    pdescriptor = 0;
    if (pfncallback) {
        if (pfncallback(apSoundName, pdescriptor)) {
            GetSoundHandle(arHandle, *pdescriptor, afDistance, auiUsageFlags, apData);
            return;
        }
    }
    arHandle.Clear();
}

void BSAudioManager::SetAudioCacheSize(unsigned int auiNewSize) {
    if (auiNewSize == 0) {
        uiStateFlags &= ~0x8;
        ClearCache();
    }
    uiAudioCacheSize = auiNewSize <= uiMaxAudioCacheSize ? auiNewSize : uiMaxAudioCacheSize;
}

unsigned int BSAudioManager::GetAudioCacheSize() const {
    return uiAudioCacheSize;
}

void BSAudioManager::SetCacheEnabled(bool abEnableCache) {
    if (abEnableCache) {
        uiStateFlags |= 8;
    } else {
        uiStateFlags &= ~0x8;
        ClearCache();
    }
}

bool BSAudioManager::GetCacheEnabled() const {
    return ((uiStateFlags >> 3) & 1) != 0;
}

#ifdef BETAVERSION
bool BSAudioManager::QDebugDataReady() {
    return pDebugData && pDebugData->QReady();
}

BSAudioDebugData &BSAudioManager::QDebugData() {
    BSASSERT(3849, pDebugData != 0, "BSAudioManager::QDebugData() called without checking QDebugDataReady() first.");
    return *pDebugData;
}

void BSAudioManager::ResetDebugData() {
    if (pDebugData)
        pDebugData->Reset();
}

void BSAudioManager::KillDebugData() {
    BSAudioDebugData *pDebugData2 = pDebugData;
    delete pDebugData2;
    pDebugData = 0;
}
#endif

namespace {

AudioLoadTask::AudioLoadTask(BSGameSound *apSound) :
    QueuedFile(apSound->GetPriority() > 0x80 ? IO_TASK_PRIORITY_LOW : IO_TASK_PRIORITY_CRITICAL, nullptr, true), pSound(apSound) {
    BSAtomicIncrement(uiTaskCount);
}

}  // namespace

BSAudioManager::SyncedPlaybackManager::~SyncedPlaybackManager() {
    ClearArray(SyncFamilies, true);
}

void BSAudioManager::DoStartPlayback(BSGameSound &arSound) {
    arSound.SetVolume(arSound.GetVolume());
    if (!SyncManager.HandlePlayStart(arSound)) {
        arSound.CalcInitialFrequency();
        arSound.DoApplyFrequency();
        arSound.Play();
        if (arSound.QCategory() && arSound.QCategory()->CategoryPaused())
            arSound.Pause(true);
    }
    arSound.SetHasPlayed(true);
}

void BSAudioManager::DoApplySeek(BSGameSound &arSound, unsigned int auiSeekMS) {
    if (!SyncManager.HandleSeek(arSound, auiSeekMS))
        arSound.Seek(auiSeekMS);
}

void BSAudioManager::SetLocationOverride(const NiAVObject *apAVObj, const NiPoint3A &arLoc) {
    if (apAVObj)
        ComposeMessage(MSET_LOCATION_OVERRIDE, 0, 0, const_cast<NiAVObject *>(apAVObj), 0, arLoc);
}

void BSAudioManager::PostProcessingCallback() {
    AudioCallbacks.pPostProcessCallback();
}
