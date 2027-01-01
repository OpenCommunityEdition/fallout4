#include <math.h>
#include <objbase.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>
#include "bsaudio/bsaudio.h"
#include "bsaudio/bsaudiolistener.h"
#include "bsaudio/bsgamesound.h"
#include "bsaudio/bsireverbtype.h"
#include "bsaudio/xaudio2/bsxaudio2audio.h"
#include "bsaudio/xaudio2/bsxaudio2audio.local.h"
#include "bsaudio/xaudio2/bsxaudio2datasrc.h"
#include "bsaudio/xaudio2/bsxaudio2gamesound.h"
#include "bscore/bsspinlock.h"
#include "bscore/bsstring.h"
#include "bscore/bstarray.h"
#include "bscore/bstsmallarray.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "bsresource/bsresourceid.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstsmartpointer.h"
#include "sdk/directx/include/audiodefs.h"
#include "sdk/directx/include/xapo.h"
#include "sdk/directx/include/xapobase.h"
#include "sdk/directx/include/xaudio2.h"

namespace { extern BSTSmartPointer<BSXAudio2Graph, BSTSmartPointerAutoPtr> spMainGraph; }
namespace { extern BSTSmartPointer<BSXAudio2Graph, BSTSmartPointerAutoPtr> spProtectedGraph; }
namespace { extern BSFixedString XAudio2Name; }
static AutoRegisterCreator<BSXAudio2Audio, BSTCreateFactoryManager<BSFixedString, BSAudio, 4> > *registerBSXAudio2Audio = 0;
#undef BS_FILE
#define BS_FILE "XAudio2\\BSXAudio2Audio.cpp"
extern AutoRegisterCreator<BSXAudio2Audio, BSTCreateFactoryManager<BSFixedString, BSAudio, 4> > *registerBSXAudio2Audio;
extern __declspec(thread) MEM_CONTEXT etMemContextS;
namespace { extern BSTSmallArray<XAudio2Monitor, 8> ActiveMonitorsA; }

namespace {

BSFixedString XAudio2Name("XAudio2");

int ReverbILerp(int aiItem1, int aiItem2, float afPct) {
    return static_cast<int>((static_cast<float>(aiItem2) - static_cast<float>(aiItem1)) * afPct + static_cast<float>(aiItem1));
}

long MonitorAPO::LockForProcess(unsigned int auiInputParamCount, const XAPO_LOCKFORPROCESS_BUFFER_PARAMETERS *apInputParams,
                                unsigned int auiOutputParamCount, const XAPO_LOCKFORPROCESS_BUFFER_PARAMETERS *apOutputParams) {
    if (auiInputParamCount != 0 && apInputParams) {
        uiChannelCount = apInputParams->pFormat->nChannels;
        fPeakDecayScalar = powf(powf(0.5f, 1.0f / (static_cast<float>(apInputParams->pFormat->nSamplesPerSec) * fPeakDecayHalflife)),
            static_cast<float>(apInputParams->MaxFrameCount));
    } else {
        uiChannelCount = 0;
        fPeakDecayScalar = 0.0f;
    }
    return CXAPOBase::LockForProcess(auiInputParamCount, apInputParams, auiOutputParamCount, apOutputParams);
}

BSSpinLock MonitorLock;
BSTSmallArray<XAudio2Monitor, 8> ActiveMonitorsA;
BSTSmallArray<XAudio2Monitor, 8> InactiveMonitorsA;

bool HasMonitor(unsigned int auiID) { return ActiveMonitorsA[auiID].pDSP && ActiveMonitorsA[auiID].pSubmixVoice; }

XAUDIO2_WINDOWS_PROCESSOR_SPECIFIER QPreferredProcessor() {
    return XAUDIO2_ANY_PROCESSOR;
}

unsigned int QXAudio2InitFlags() {
    return 0;
}

unsigned int QSourceVoiceFlags(bool abMusic) {
    return 0;
}

void CoInit() { CoInitializeEx(nullptr, COINIT_MULTITHREADED); }

void CoUninit() { CoUninitialize(); }

bool SetupXAudio2Debugging(IXAudio2 &arXAudio2) {
    return true;
}

BSXAudio2Graph::~BSXAudio2Graph() {
    if (pMasteringVoice) {
        pMasteringVoice->DestroyVoice();
        pMasteringVoice = 0;
    }
    if (pXAudio2) {
        if (bReverbInitialized)
            pXAudio2->UnregisterForCallbacks(this);
        pXAudio2->Release();
        pXAudio2 = 0;
    }
}

IXAudio2 *BSXAudio2Graph::QXAudio2Instance() const {
    return pXAudio2;
}

IXAudio2MasteringVoice *BSXAudio2Graph::QMasteringVoice() const {
    return pMasteringVoice;
}

unsigned int BSXAudio2Graph::QChannelMask() const {
    return uiMasterChannelMask;
}

unsigned int BSXAudio2Graph::QOutputChannels() const {
    return uiOutputChannels;
}

bool BSXAudio2Graph::QValid() const {
    return Valid;
}

void BSXAudio2Graph::StopEngine() {
    IXAudio2 *pXAudio22 = pXAudio2;
    if (pXAudio22)
        pXAudio22->StopEngine();
}

bool BSXAudio2Graph::CreateMonitorSubmix(IXAudio2SubmixVoice *&arpOutVoice, unsigned int aMonitorChannels, unsigned int aSampleRate,
                                         XAUDIO2_EFFECT_CHAIN *apMonitorEffect) {
    return pXAudio2->CreateSubmixVoice(&arpOutVoice, aMonitorChannels, aSampleRate, 0, 0xFFFFFFFF, 0, apMonitorEffect) >= 0;
}

void BSXAudio2Graph::OnProcessingPassStart() {}

void BSXAudio2Graph::OnCriticalError(long aiValue) {}

}  // namespace

const BSFixedString &BSXAudio2Audio::GetSystemName() {
    return XAudio2Name;
}

void BSXAudio2Audio::InitSDM() {
    registerBSXAudio2Audio = new AutoRegisterCreator<BSXAudio2Audio, BSTCreateFactoryManager<BSFixedString, BSAudio, 4> >(XAudio2Name);
}

void BSXAudio2Audio::KillSDM() {
    BSXAudio2DataSrc::KillSDM();
    delete registerBSXAudio2Audio;
    registerBSXAudio2Audio = 0;
}

BSXAudio2Audio::~BSXAudio2Audio() {
    delete pListener;
    pListener = 0;
    BSXAudio2GameSound::ClearDefaultOutputMatrices();
}

unsigned int BSXAudio2Audio::QChannelMask() const {
    return spMainGraph->QChannelMask();
}

BSGameSound *BSXAudio2Audio::GetGameSound(const BSResource::ID &arFile) {
    AutoMemContext memContext(MC_AUDIO_SOUND, true, BS_FILE, 895);
    return new BSXAudio2GameSound(arFile);
}

void BSXAudio2Audio::ReleaseGameSound(BSGameSound *apSound) {
    AutoMemContext memContext(MC_AUDIO_SOUND, true, BS_FILE, 903);
    delete apSound;
}

IXAudio2 *BSXAudio2Audio::QXAudio2InstancePtr() const {
    if (spMainGraph)
        return spMainGraph->QXAudio2Instance();
    return 0;
}

IXAudio2SourceVoice *BSXAudio2Audio::GetCompatableSourceVoice(const tWAVEFORMATEX *apFormat,
    const BSTSmallArray<BSAudioMonitor::Request, 3> &arMonitorsA, IXAudio2VoiceCallback *apCallbackInterface, bool abMusicVoice,
    unsigned char aucDesiredReverb, bool aProtected) {
    return (*(aProtected && spProtectedGraph.GetPtr() ? &spProtectedGraph : &spMainGraph))->GetCompatableSourceVoice(apFormat,
        arMonitorsA, apCallbackInterface, abMusicVoice, aucDesiredReverb);
}

void BSXAudio2Audio::PatchVoiceToReverbIndex(IXAudio2SourceVoice *apVoice, unsigned int auiSrcChannels,
    const BSTSmallArray<BSAudioMonitor::Request, 3> &arMonitorsA, unsigned char aucDesiredReverb, float afReverbLevel, bool aProtected) {
    BSTSmartPointer<BSXAudio2Graph, BSTSmartPointerAutoPtr> *target;
    if (aProtected && spProtectedGraph.GetPtr())
        target = &spProtectedGraph;
    else
        target = &spMainGraph;
    (*target)->PatchVoiceToReverbIndex(apVoice, auiSrcChannels, arMonitorsA, aucDesiredReverb, afReverbLevel);
}

void BSXAudio2Audio::SetReverbSendOnVoice(IXAudio2SourceVoice *apVoice, unsigned int auiVoiceChannelsC, float afSendLevelC,
    unsigned char aucDesiredReverb, bool aProtected) {
    BSTSmartPointer<BSXAudio2Graph, BSTSmartPointerAutoPtr> *slot;
    if (aProtected && spProtectedGraph.GetPtr())
        slot = &spProtectedGraph;
    else
        slot = &spMainGraph;
    (*slot)->SetReverbSendOnVoice(apVoice, auiVoiceChannelsC, afSendLevelC, aucDesiredReverb);
}

void BSXAudio2Audio::SetMonitorSendOnVoice(IXAudio2SourceVoice *apVoice, unsigned int auiInChannels, unsigned int auiMonitorID,
    float afSendLevel, bool aProtected) {
    BSTSmartPointer<BSXAudio2Graph, BSTSmartPointerAutoPtr> *slot;
    if (aProtected && spProtectedGraph.GetPtr())
        slot = &spProtectedGraph;
    else
        slot = &spMainGraph;
    (*slot)->SetMonitorSendOnVoice(apVoice, auiInChannels, auiMonitorID, afSendLevel);
}

void BSXAudio2Audio::ApplyReverbType(unsigned char aucReverbIndex, const BSIReverbType *apReverb, unsigned __int64 auiTransitionMS) {
    if (spMainGraph.GetPtr())
        spMainGraph->ApplyReverbType(aucReverbIndex, apReverb, auiTransitionMS);
    if (spProtectedGraph.GetPtr())
        spMainGraph->ApplyReverbType(aucReverbIndex, apReverb, auiTransitionMS);
}

void BSXAudio2Audio::ReleaseSourceVoice(IXAudio2SourceVoice *apVoice) {
    AutoMemContext memContext(MC_AUDIO_SOUND, true, BS_FILE, 984);
    if (apVoice)
        apVoice->DestroyVoice();
}

void BSXAudio2Audio::GetDeviceInfo(BSStringT<char, -1, DynamicMemoryManagementPol> &arInfoString) {
    if (spMainGraph)
        spMainGraph->GetDeviceInfo(arInfoString);
}
