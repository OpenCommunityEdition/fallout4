#pragma once
#include <windows.h>
#include "bscore/bscoretypes.h"
#include "sdk/directx/include/xapobase.h"
#include "sdk/directx/include/xaudio2.h"
#include "sdk/directx/include/xaudio2fx.h"

class BSIReverbType;
struct IXAudio2;
struct IXAudio2MasteringVoice;
struct IXAudio2SourceVoice;
struct IXAudio2SubmixVoice;
struct IXAudio2VoiceCallback;
struct XAPO_LOCKFORPROCESS_BUFFER_PARAMETERS;
struct XAPO_PROCESS_BUFFER_PARAMETERS;
struct XAUDIO2_EFFECT_CHAIN;
struct XAUDIO2_SEND_DESCRIPTOR;
struct tWAVEFORMATEX;
template <class T, int U, template <class, int> class V> class BSStringT;
template <class T, int U> class BSTSmallArray;
template <class T, int U> class DynamicMemoryManagementPol;
template <class T> class BSScrapArray;
namespace BSAudioMonitor { class Request; }

namespace `anonymous-namespace' {

struct ReverbSendData {
    ReverbSendData();
    XAUDIO2FX_REVERB_I3DL2_PARAMETERS CurrentParams;  // 0x0
    XAUDIO2FX_REVERB_I3DL2_PARAMETERS TargetParams;  // 0x34
    IUnknown * pEffectAPO;  // 0x68
    IXAudio2SubmixVoice * pReverbVoice;  // 0x70
    unsigned __int64 uiTransitionStart;  // 0x78
    unsigned __int64 uiTransitionEnd;  // 0x80
};

class MonitorAPO : public CXAPOBase {
public:
    MonitorAPO(float);
    void Reset(float);
    virtual void Process(unsigned int, const XAPO_PROCESS_BUFFER_PARAMETERS *, unsigned int, XAPO_PROCESS_BUFFER_PARAMETERS *, int);
    virtual long LockForProcess(unsigned int, const XAPO_LOCKFORPROCESS_BUFFER_PARAMETERS *, unsigned int, const XAPO_LOCKFORPROCESS_BUFFER_PARAMETERS *);
    static const float fMinHalflifeC;
    unsigned int uiChannelCount;  // 0x30
    float fPeak;  // 0x34
    float fPeakDecayScalar;  // 0x38
    float fPeakDecayHalflife;  // 0x3c
};

struct XAudio2Monitor {
    `anonymous-namespace'::MonitorAPO * pDSP;  // 0x0
    IXAudio2SubmixVoice * pSubmixVoice;  // 0x8
};

struct MonitorReleaser {
    BSContainer::ForEachResult operator()(`anonymous-namespace'::XAudio2Monitor &);
};

class BSXAudio2Graph : public IXAudio2EngineCallback {
    bool SetupMasteringVoice(bool);
    bool SetupReverb();
    IXAudio2SubmixVoice * QReverbVoiceForIndex(unsigned char);
    void BuildSendList(BSScrapArray<XAUDIO2_SEND_DESCRIPTOR> &, const BSTSmallArray<BSAudioMonitor::Request, 3> &, unsigned char);
public:
    BSXAudio2Graph(bool);
    ~BSXAudio2Graph();
    IXAudio2 * QXAudio2Instance() const;
    IXAudio2MasteringVoice * QMasteringVoice() const;
    unsigned int QChannelMask() const;
    unsigned int QOutputChannels() const;
    bool QValid() const;
    void StopEngine();
    bool CreateMonitorSubmix(IXAudio2SubmixVoice *&, unsigned int, unsigned int, XAUDIO2_EFFECT_CHAIN *);
    IXAudio2SourceVoice * GetCompatableSourceVoice(const tWAVEFORMATEX *, const BSTSmallArray<BSAudioMonitor::Request, 3> &, IXAudio2VoiceCallback *, bool, unsigned char);
    void PatchVoiceToReverbIndex(IXAudio2SourceVoice *, const unsigned int, const BSTSmallArray<BSAudioMonitor::Request, 3> &, unsigned char, float);
    void ApplyReverbType(unsigned char, const BSIReverbType *, unsigned __int64);
    void SetReverbSendOnVoice(IXAudio2SourceVoice *, const unsigned int, const float, unsigned char);
    void SetMonitorSendOnVoice(IXAudio2SourceVoice *, unsigned int, unsigned int, float);
    void GetDeviceInfo(BSStringT<char, -1, DynamicMemoryManagementPol> &);
    virtual void OnProcessingPassEnd();
    virtual void OnProcessingPassStart();
    virtual void OnCriticalError(long);
private:
    IXAudio2 * pXAudio2;  // 0x8
    IXAudio2MasteringVoice * pMasteringVoice;  // 0x10
    `anonymous-namespace'::ReverbSendData ReverbSendA[2];  // 0x18
    unsigned int uiMasterChannelMask;  // 0x128
    unsigned int uiOutputChannels;  // 0x12c
    bool bReverbInitialized;  // 0x130
    bool Valid;  // 0x131
    bool CanMonitor;  // 0x132
};

}  // namespace `anonymous-namespace'
