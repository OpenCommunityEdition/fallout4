#pragma once
#include <windows.h>
#include <objbase.h>
#include "sdk/directx/include/audiodefs.h"
#include "sdk/sdkenums.h"

// As in the SDK: no padding in the structures of XAudio2
#pragma pack(push, 1)

struct IXAudio2EngineCallback;
struct IXAudio2MasteringVoice;
struct IXAudio2SourceVoice;
struct IXAudio2SubmixVoice;
struct IXAudio2Voice;
struct IXAudio2VoiceCallback;
struct XAUDIO2_BUFFER;
struct XAUDIO2_BUFFER_WMA;
struct XAUDIO2_DEBUG_CONFIGURATION;
struct XAUDIO2_DEVICE_DETAILS;
struct XAUDIO2_EFFECT_CHAIN;
struct XAUDIO2_EFFECT_DESCRIPTOR;
struct XAUDIO2_FILTER_PARAMETERS;
struct XAUDIO2_PERFORMANCE_DATA;
struct XAUDIO2_SEND_DESCRIPTOR;
struct XAUDIO2_VOICE_DETAILS;
struct XAUDIO2_VOICE_SENDS;
struct XAUDIO2_VOICE_STATE;
struct tWAVEFORMATEX;

enum XAUDIO2_WINDOWS_PROCESSOR_SPECIFIER {
    Processor1 = 1,
    Processor2,
    Processor3 = 4,
    Processor4 = 8,
    Processor5 = 16,
    Processor6 = 32,
    Processor7 = 64,
    Processor8 = 128,
    Processor9 = 256,
    Processor10 = 512,
    Processor11 = 0x400,
    Processor12 = 0x800,
    Processor13 = 0x1000,
    Processor14 = 0x2000,
    Processor15 = 0x4000,
    Processor16 = 0x8000,
    Processor17 = 0x10000,
    Processor18 = 0x20000,
    Processor19 = 0x40000,
    Processor20 = 0x80000,
    Processor21 = 0x100000,
    Processor22 = 0x200000,
    Processor23 = 0x400000,
    Processor24 = 0x800000,
    Processor25 = 0x1000000,
    Processor26 = 0x2000000,
    Processor27 = 0x4000000,
    Processor28 = 0x8000000,
    Processor29 = 0x10000000,
    Processor30 = 0x20000000,
    Processor31 = 0x40000000,
    Processor32 = -2147483648,
    XAUDIO2_ANY_PROCESSOR = -1,
    XAUDIO2_DEFAULT_PROCESSOR = -1,
};

enum XAUDIO2_DEVICE_ROLE {
    NotDefaultDevice,
    DefaultConsoleDevice,
    DefaultMultimediaDevice,
    DefaultCommunicationsDevice = 4,
    DefaultGameDevice = 8,
    GlobalDefaultDevice = 15,
    InvalidDeviceRole = -16,
};

struct XAUDIO2_DEVICE_DETAILS {
    wchar_t DeviceID[256];  // 0x0
    wchar_t DisplayName[256];  // 0x200
    XAUDIO2_DEVICE_ROLE Role;  // 0x400
    WAVEFORMATEXTENSIBLE OutputFormat;  // 0x404
};

struct XAUDIO2_VOICE_DETAILS {
    unsigned int CreationFlags;  // 0x0
    unsigned int InputChannels;  // 0x4
    unsigned int InputSampleRate;  // 0x8
};

struct XAUDIO2_SEND_DESCRIPTOR {
    unsigned int Flags;  // 0x0
    IXAudio2Voice * pOutputVoice;  // 0x4
};

struct XAUDIO2_VOICE_SENDS {
    unsigned int SendCount;  // 0x0
    XAUDIO2_SEND_DESCRIPTOR * pSends;  // 0x4
};

struct XAUDIO2_EFFECT_DESCRIPTOR {
    IUnknown * pEffect;  // 0x0
    int InitialState;  // 0x8
    unsigned int OutputChannels;  // 0xc
};

struct XAUDIO2_EFFECT_CHAIN {
    unsigned int EffectCount;  // 0x0
    XAUDIO2_EFFECT_DESCRIPTOR * pEffectDescriptors;  // 0x4
};

struct XAUDIO2_FILTER_PARAMETERS {
    XAUDIO2_FILTER_TYPE Type;  // 0x0
    float Frequency;  // 0x4
    float OneOverQ;  // 0x8
};

struct XAUDIO2_BUFFER {
    unsigned int Flags;  // 0x0
    unsigned int AudioBytes;  // 0x4
    const unsigned char * pAudioData;  // 0x8
    unsigned int PlayBegin;  // 0x10
    unsigned int PlayLength;  // 0x14
    unsigned int LoopBegin;  // 0x18
    unsigned int LoopLength;  // 0x1c
    unsigned int LoopCount;  // 0x20
    void * pContext;  // 0x24
};

struct XAUDIO2_BUFFER_WMA {
    const unsigned int * pDecodedPacketCumulativeBytes;  // 0x0
    unsigned int PacketCount;  // 0x8
};

struct XAUDIO2_VOICE_STATE {
    void * pCurrentBufferContext;  // 0x0
    unsigned int BuffersQueued;  // 0x8
    unsigned __int64 SamplesPlayed;  // 0xc
};

struct XAUDIO2_PERFORMANCE_DATA {
    unsigned __int64 AudioCyclesSinceLastQuery;  // 0x0
    unsigned __int64 TotalCyclesSinceLastQuery;  // 0x8
    unsigned int MinimumCyclesPerQuantum;  // 0x10
    unsigned int MaximumCyclesPerQuantum;  // 0x14
    unsigned int MemoryUsageInBytes;  // 0x18
    unsigned int CurrentLatencyInSamples;  // 0x1c
    unsigned int GlitchesSinceEngineStarted;  // 0x20
    unsigned int ActiveSourceVoiceCount;  // 0x24
    unsigned int TotalSourceVoiceCount;  // 0x28
    unsigned int ActiveSubmixVoiceCount;  // 0x2c
    unsigned int ActiveResamplerCount;  // 0x30
    unsigned int ActiveMatrixMixCount;  // 0x34
    unsigned int ActiveXmaSourceVoices;  // 0x38
    unsigned int ActiveXmaStreams;  // 0x3c
};

struct XAUDIO2_DEBUG_CONFIGURATION {
    unsigned int TraceMask;  // 0x0
    unsigned int BreakMask;  // 0x4
    int LogThreadID;  // 0x8
    int LogFileline;  // 0xc
    int LogFunctionName;  // 0x10
    int LogTiming;  // 0x14
};

class __declspec(uuid("5A508685-A254-4FBA-9B82-9A24B00306AF")) XAudio2;
class __declspec(uuid("DB05EA35-0329-4D4B-A53A-6DEAD03D3852")) XAudio2_Debug;

struct __declspec(uuid("8BCF1F58-9FE7-4583-8AC6-E2ADC465C8BB")) IXAudio2 : public IUnknown {
    virtual long GetDeviceCount(unsigned int *) = 0;
    virtual long GetDeviceDetails(unsigned int, XAUDIO2_DEVICE_DETAILS *) = 0;
    virtual long Initialize(unsigned int, XAUDIO2_WINDOWS_PROCESSOR_SPECIFIER) = 0;
    virtual long RegisterForCallbacks(IXAudio2EngineCallback *) = 0;
    virtual void UnregisterForCallbacks(IXAudio2EngineCallback *) = 0;
    virtual long CreateSourceVoice(IXAudio2SourceVoice **, const tWAVEFORMATEX *, unsigned int, float, IXAudio2VoiceCallback *, const XAUDIO2_VOICE_SENDS *, const XAUDIO2_EFFECT_CHAIN *) = 0;
    virtual long CreateSubmixVoice(IXAudio2SubmixVoice **, unsigned int, unsigned int, unsigned int, unsigned int, const XAUDIO2_VOICE_SENDS *, const XAUDIO2_EFFECT_CHAIN *) = 0;
    virtual long CreateMasteringVoice(IXAudio2MasteringVoice **, unsigned int, unsigned int, unsigned int, unsigned int, const XAUDIO2_EFFECT_CHAIN *) = 0;
    virtual long StartEngine() = 0;
    virtual void StopEngine() = 0;
    virtual long CommitChanges(unsigned int) = 0;
    virtual void GetPerformanceData(XAUDIO2_PERFORMANCE_DATA *) = 0;
    virtual void SetDebugConfiguration(const XAUDIO2_DEBUG_CONFIGURATION *, void *) = 0;
    virtual long QueryInterface(const _GUID &, void **) = 0;
    virtual unsigned long AddRef() = 0;
    virtual unsigned long Release() = 0;
};

struct IXAudio2Voice {
    virtual void GetVoiceDetails(XAUDIO2_VOICE_DETAILS *) = 0;
    virtual long SetOutputVoices(const XAUDIO2_VOICE_SENDS *) = 0;
    virtual long SetEffectChain(const XAUDIO2_EFFECT_CHAIN *) = 0;
    virtual long EnableEffect(unsigned int, unsigned int) = 0;
    virtual long DisableEffect(unsigned int, unsigned int) = 0;
    virtual void GetEffectState(unsigned int, int *) = 0;
    virtual long SetEffectParameters(unsigned int, const void *, unsigned int, unsigned int) = 0;
    virtual long GetEffectParameters(unsigned int, void *, unsigned int) = 0;
    virtual long SetFilterParameters(const XAUDIO2_FILTER_PARAMETERS *, unsigned int) = 0;
    virtual void GetFilterParameters(XAUDIO2_FILTER_PARAMETERS *) = 0;
    virtual long SetOutputFilterParameters(IXAudio2Voice *, const XAUDIO2_FILTER_PARAMETERS *, unsigned int) = 0;
    virtual void GetOutputFilterParameters(IXAudio2Voice *, XAUDIO2_FILTER_PARAMETERS *) = 0;
    virtual long SetVolume(float, unsigned int) = 0;
    virtual void GetVolume(float *) = 0;
    virtual long SetChannelVolumes(unsigned int, const float *, unsigned int) = 0;
    virtual void GetChannelVolumes(unsigned int, float *) = 0;
    virtual long SetOutputMatrix(IXAudio2Voice *, unsigned int, unsigned int, const float *, unsigned int) = 0;
    virtual void GetOutputMatrix(IXAudio2Voice *, unsigned int, unsigned int, float *) = 0;
    virtual void DestroyVoice() = 0;
};

struct IXAudio2SourceVoice : public IXAudio2Voice {
    virtual long Start(unsigned int, unsigned int) = 0;
    virtual long Stop(unsigned int, unsigned int) = 0;
    virtual long SubmitSourceBuffer(const XAUDIO2_BUFFER *, const XAUDIO2_BUFFER_WMA *) = 0;
    virtual long FlushSourceBuffers() = 0;
    virtual long Discontinuity() = 0;
    virtual long ExitLoop(unsigned int) = 0;
    virtual void GetState(XAUDIO2_VOICE_STATE *) = 0;
    virtual long SetFrequencyRatio(float, unsigned int) = 0;
    virtual void GetFrequencyRatio(float *) = 0;
    virtual long SetSourceSampleRate(unsigned int) = 0;
    virtual void GetVoiceDetails(XAUDIO2_VOICE_DETAILS *) = 0;
    virtual long SetOutputVoices(const XAUDIO2_VOICE_SENDS *) = 0;
    virtual long SetEffectChain(const XAUDIO2_EFFECT_CHAIN *) = 0;
    virtual long EnableEffect(unsigned int, unsigned int) = 0;
    virtual long DisableEffect(unsigned int, unsigned int) = 0;
    virtual void GetEffectState(unsigned int, int *) = 0;
    virtual long SetEffectParameters(unsigned int, const void *, unsigned int, unsigned int) = 0;
    virtual long GetEffectParameters(unsigned int, void *, unsigned int) = 0;
    virtual long SetFilterParameters(const XAUDIO2_FILTER_PARAMETERS *, unsigned int) = 0;
    virtual void GetFilterParameters(XAUDIO2_FILTER_PARAMETERS *) = 0;
    virtual long SetOutputFilterParameters(IXAudio2Voice *, const XAUDIO2_FILTER_PARAMETERS *, unsigned int) = 0;
    virtual void GetOutputFilterParameters(IXAudio2Voice *, XAUDIO2_FILTER_PARAMETERS *) = 0;
    virtual long SetVolume(float, unsigned int) = 0;
    virtual void GetVolume(float *) = 0;
    virtual long SetChannelVolumes(unsigned int, const float *, unsigned int) = 0;
    virtual void GetChannelVolumes(unsigned int, float *) = 0;
    virtual long SetOutputMatrix(IXAudio2Voice *, unsigned int, unsigned int, const float *, unsigned int) = 0;
    virtual void GetOutputMatrix(IXAudio2Voice *, unsigned int, unsigned int, float *) = 0;
    virtual void DestroyVoice() = 0;
};

struct IXAudio2SubmixVoice : public IXAudio2Voice {
    virtual void GetVoiceDetails(XAUDIO2_VOICE_DETAILS *) = 0;
    virtual long SetOutputVoices(const XAUDIO2_VOICE_SENDS *) = 0;
    virtual long SetEffectChain(const XAUDIO2_EFFECT_CHAIN *) = 0;
    virtual long EnableEffect(unsigned int, unsigned int) = 0;
    virtual long DisableEffect(unsigned int, unsigned int) = 0;
    virtual void GetEffectState(unsigned int, int *) = 0;
    virtual long SetEffectParameters(unsigned int, const void *, unsigned int, unsigned int) = 0;
    virtual long GetEffectParameters(unsigned int, void *, unsigned int) = 0;
    virtual long SetFilterParameters(const XAUDIO2_FILTER_PARAMETERS *, unsigned int) = 0;
    virtual void GetFilterParameters(XAUDIO2_FILTER_PARAMETERS *) = 0;
    virtual long SetOutputFilterParameters(IXAudio2Voice *, const XAUDIO2_FILTER_PARAMETERS *, unsigned int) = 0;
    virtual void GetOutputFilterParameters(IXAudio2Voice *, XAUDIO2_FILTER_PARAMETERS *) = 0;
    virtual long SetVolume(float, unsigned int) = 0;
    virtual void GetVolume(float *) = 0;
    virtual long SetChannelVolumes(unsigned int, const float *, unsigned int) = 0;
    virtual void GetChannelVolumes(unsigned int, float *) = 0;
    virtual long SetOutputMatrix(IXAudio2Voice *, unsigned int, unsigned int, const float *, unsigned int) = 0;
    virtual void GetOutputMatrix(IXAudio2Voice *, unsigned int, unsigned int, float *) = 0;
    virtual void DestroyVoice() = 0;
};

struct IXAudio2MasteringVoice : public IXAudio2Voice {
    virtual void GetVoiceDetails(XAUDIO2_VOICE_DETAILS *) = 0;
    virtual long SetOutputVoices(const XAUDIO2_VOICE_SENDS *) = 0;
    virtual long SetEffectChain(const XAUDIO2_EFFECT_CHAIN *) = 0;
    virtual long EnableEffect(unsigned int, unsigned int) = 0;
    virtual long DisableEffect(unsigned int, unsigned int) = 0;
    virtual void GetEffectState(unsigned int, int *) = 0;
    virtual long SetEffectParameters(unsigned int, const void *, unsigned int, unsigned int) = 0;
    virtual long GetEffectParameters(unsigned int, void *, unsigned int) = 0;
    virtual long SetFilterParameters(const XAUDIO2_FILTER_PARAMETERS *, unsigned int) = 0;
    virtual void GetFilterParameters(XAUDIO2_FILTER_PARAMETERS *) = 0;
    virtual long SetOutputFilterParameters(IXAudio2Voice *, const XAUDIO2_FILTER_PARAMETERS *, unsigned int) = 0;
    virtual void GetOutputFilterParameters(IXAudio2Voice *, XAUDIO2_FILTER_PARAMETERS *) = 0;
    virtual long SetVolume(float, unsigned int) = 0;
    virtual void GetVolume(float *) = 0;
    virtual long SetChannelVolumes(unsigned int, const float *, unsigned int) = 0;
    virtual void GetChannelVolumes(unsigned int, float *) = 0;
    virtual long SetOutputMatrix(IXAudio2Voice *, unsigned int, unsigned int, const float *, unsigned int) = 0;
    virtual void GetOutputMatrix(IXAudio2Voice *, unsigned int, unsigned int, float *) = 0;
    virtual void DestroyVoice() = 0;
};

struct IXAudio2EngineCallback {
    virtual void OnProcessingPassStart() = 0;
    virtual void OnProcessingPassEnd() = 0;
    virtual void OnCriticalError(long) = 0;
};

struct IXAudio2VoiceCallback {
    virtual void OnVoiceProcessingPassStart(unsigned int) = 0;
    virtual void OnVoiceProcessingPassEnd() = 0;
    virtual void OnStreamEnd() = 0;
    virtual void OnBufferStart(void *) = 0;
    virtual void OnBufferEnd(void *) = 0;
    virtual void OnLoopEnd(void *) = 0;
    virtual void OnVoiceError(void *, long) = 0;
};

#define XAUDIO2_DEBUG_ENGINE 0x0001

// XAudio2 2.7 is a COM object, which the DirectX runtime of June 2010 installs.
inline HRESULT XAudio2Create(IXAudio2 **ppXAudio2, unsigned int Flags = 0, XAUDIO2_WINDOWS_PROCESSOR_SPECIFIER XAudio2Processor = XAUDIO2_DEFAULT_PROCESSOR) {
    IXAudio2 *pXAudio2;
    HRESULT hr = CoCreateInstance((Flags & XAUDIO2_DEBUG_ENGINE) ? __uuidof(XAudio2_Debug) : __uuidof(XAudio2), NULL, CLSCTX_INPROC_SERVER,
                                  __uuidof(IXAudio2), (void **)&pXAudio2);
    if (SUCCEEDED(hr)) {
        hr = pXAudio2->Initialize(Flags, XAudio2Processor);
        if (SUCCEEDED(hr))
            *ppXAudio2 = pXAudio2;
        else
            pXAudio2->Release();
    }
    return hr;
}

#pragma pack(pop)
