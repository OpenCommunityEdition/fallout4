#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <new>
#include <pshpack4.h>
#include <poppack.h>
#include <stddef.h>
#include "BSTEventSink.h"

// @f4 0x141afad80
// BSXAudio2GameSound::~BSXAudio2GameSound   bsxaudio2gamesound.cpp:141
namespace f4m_141afad90 {
// src: PC_PDB_2019 0x1400030d0: the engine's global allocation over its memory manager.
inline void* operator new(size_t aSize)
{
    return MemoryManager::Instance().Allocate(aSize, 0, false);
}

// src: PC_PDB_2019 0x1400030d0: the engine's global array allocation over its memory manager.
inline void* operator new[](size_t aSize)
{
    return MemoryManager::Instance().Allocate(aSize, 0, false);
}

// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

// src: PC_PDB_2019 0x141afad90 (function name)
// src: PDB 1.10.155 (class, struct, enumeration, member, method and parameter names, the layouts of the stand-in
// types; untouched ranges are gaps named by their offset)

typedef long HRESULT;

class NiPoint3;
class BSXAudio2Audio;
class BSXAudio2DataSrc;
class BSXAudio2StreamState;
class BSGameSound;
struct BSXAudio2StreamEvent;
struct IXAudio2SourceVoice;
struct X3DAUDIO_LISTENER;

// src: PDB 1.10.155 (enumeration MEM_CONTEXT, the enumerator the code sets)
enum MEM_CONTEXT
{
    MC_AUDIO_SOUND = 0x2f
};

// etMemContextS (src: PDB 1.10.155), the thread's present memory context; a thread-local the shared map does not name
extern __declspec(thread) MEM_CONTEXT etMemContextS;

// src: PDB 1.10.155 (member, the constructor, the destructor, Enter, Leave and their parameters): the thread's memory
// context is set for the scope and the old one put back at its end; the other arguments do not change the code (the
// verified form of 0x141c95bc0 and 0x1400fccb0)
 class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT memContext, bool overridable, const char* apFile, int aiLine)
    {
        Enter(memContext, overridable, apFile, aiLine);
    }
    ~AutoMemContext() { Leave(); }

    void Enter(MEM_CONTEXT memContext, bool, const char*, int)
    {
        iOldMemContext = etMemContextS;
        etMemContextS = memContext;
    }
    void Leave() { etMemContextS = iOldMemContext; }

private:
    MEM_CONTEXT iOldMemContext;
};

// src: PDB 1.10.155 (member, IncRef and DecRef)
struct BSIntrusiveRefCounted
{
    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;
};

// src: PDB 1.10.155 (Acquire and Release with their parameter): the count is the object's reference-counted base
template <class T> struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apPtr)
    {
        if (apPtr) const_cast<BSIntrusiveRefCounted*>(static_cast<const BSIntrusiveRefCounted*>(apPtr))->IncRef();
        return apPtr;
    }

    static void Release(T* apPtr)
    {
        if (apPtr && const_cast<BSIntrusiveRefCounted*>(static_cast<const BSIntrusiveRefCounted*>(apPtr))->DecRef() == 0)
            delete apPtr;
    }
};

// src: PDB 1.10.155 (member, the constructors, the destructor, GetPtr and the assignment of a pointer); src:
// PC_PDB_2019 0x141affab0 (the assignment over BSXAudio2StreamState)
template <class T, template <class> class RefCountPolicy> class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(T* apPtr) : pPtr(apPtr) { RefCountPolicy<T>::Acquire(apPtr); }
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

    T* GetPtr() const { return pPtr; }

    const BSTSmartPointer& operator=(T* apPtr)
    {
        if (apPtr != pPtr)
        {
            T* pOldPtr = pPtr;
            RefCountPolicy<T>::Acquire(apPtr);
            pPtr = apPtr;
            RefCountPolicy<T>::Release(pOldPtr);
        }
        return *this;
    }

    T* operator->() const { return pPtr; }
    bool operator!() const { return pPtr == 0; }

    T* pPtr;
};

// src: PDB 1.10.155 (class, members)
struct tWAVEFORMATEX
{
    unsigned short wFormatTag;
    unsigned short nChannels;
    unsigned long nSamplesPerSec;
    unsigned long nAvgBytesPerSec;
    unsigned short nBlockAlign;
    unsigned short wBitsPerSample;
    unsigned short cbSize;
};

// src: PDB 1.10.155 (struct _GUID: Data1 0x00, Data2 0x04, Data3 0x06 and Data4 0x08, the size 0x10)
struct _GUID
{
    unsigned int Data1;
    unsigned short Data2;
    unsigned short Data3;
    unsigned char Data4[8];
};

// src: PDB 1.10.155 (struct WAVEFORMATEXTENSIBLE: the members at their offsets and the size, 0x28)
struct WAVEFORMATEXTENSIBLE
{
    tWAVEFORMATEX Format;
    union
    {
        unsigned short wValidBitsPerSample;
        unsigned short wSamplesPerBlock;
        unsigned short wReserved;
    } Samples;
    unsigned long dwChannelMask;
    _GUID SubFormat;
};

// src: PDB 1.10.155 (struct XMA2WAVEFORMATEX: the members at their offsets and the size, 0x34)
struct XMA2WAVEFORMATEX
{
    tWAVEFORMATEX wfx;
    unsigned short NumStreams;
    unsigned long ChannelMask;
    unsigned long SamplesEncoded;
    unsigned long BytesPerBlock;
    unsigned long PlayBegin;
    unsigned long PlayLength;
    unsigned long LoopBegin;
    unsigned long LoopLength;
    unsigned char LoopCount;
    unsigned char EncoderVersion;
    unsigned short BlockCount;
};

namespace RiffFile
{
    // src: PDB 1.10.155 (union XAudio2CompatibleFormat: its members and the size, 0x34)
    union XAudio2CompatibleFormat
    {
        WAVEFORMATEXTENSIBLE WavFmt;
        XMA2WAVEFORMATEX XMA2Fmt;
    };

    // src: PDB 1.10.155 (struct RiffMetaData: the members at their offsets and the size, 0x40)
    struct RiffMetaData
    {
        XAudio2CompatibleFormat& rFormatData;
        unsigned char unknown008[0x18];
        unsigned int uiDataIndex;
        unsigned int uiDataSize;
        unsigned int uiDPDSIndex;
        unsigned int uiDPDSPackets;
        unsigned int uiPCMLoopBegin;
        unsigned int uiPCMLoopEnd;
        unsigned int uiFlags;
    };
}

// src: PDB 1.10.155 (enumeration BSEventNotifyControl)
enum BSEventNotifyControl
{
    Continue = 0,
    Stop = 1
};

// src: PDB 1.10.155 (enumeration BSAudioDataSrcBase::SourceFlags)
class BSAudioDataSrcBase : public BSIntrusiveRefCounted
{
public:
    enum SourceFlags
    {
        SAMPLE = 0x1000000,
        STREAM = 0x2000000,
        CONTAINS_INTERIOR_LOOP = 0x4000000
    };

    virtual ~BSAudioDataSrcBase();
    virtual unsigned int GetStorageSize() const = 0;
    virtual unsigned int GetDurationMS() const = 0;
    virtual unsigned int GetDecayMS() const = 0;

    bool QIsStream() const { return (uiFlags & STREAM) != 0; }

    unsigned int uiFlags; // c
};

// src: PDB 1.10.155 (class BSAudioMonitor and its nested Request)
class BSAudioMonitor
{
public:
    class Request
    {
    public:
        Request();
        Request(unsigned int, float);

        float fSendLevel;
        unsigned short usMonitorID;
        unsigned short unknown006;
    };
};

// src: PDB 1.10.155 (class template BSTSmallArray over its array base; the size of this instance, 0x28, comes from
// the heap allocator core and the array base the PDB lists for it)
template <class T, unsigned int ItemCount> class BSTSmallArray
{
public:
    BSTSmallArray();
    ~BSTSmallArray();

    unsigned char unknown000[0x28];
};

template <class TEvent> class BSTEventSource;

// src: PDB 1.10.155 (the event sink: the virtual destructor and ProcessEvent)
template <class TEvent> class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(const TEvent& arEvent, BSTEventSource<TEvent>* apSource) = 0;
};

// src: PDB 1.10.155 (class template BSAudioDataSrc over BSAudioDataSrcBase; the size, 0x20)
template <class T> class BSAudioDataSrc : public BSAudioDataSrcBase
{
public:
    unsigned char unknown010[0x10];
};

// src: PDB 1.10.155 (class BSXAudio2DataSrc over BSAudioDataSrc<BSXAudio2DataSrc>; its members at their offsets and
// the size, 0xe0)
class BSXAudio2DataSrc : public BSAudioDataSrc<BSXAudio2DataSrc>
{
public:
    struct StreamPacket : public BSIntrusiveRefCounted
    {
        unsigned int uiPlaybackBufferUtilization; // 04
        unsigned int uiDataOffset;                // 08
        unsigned int uiFlags;                     // 0c
        unsigned int uiReleasesQueued;            // 10
        unsigned int uiSubmitOrdinal;             // 14
        unsigned int pDPDSPackets[70];            // 18
        unsigned char pPlaybackBuffer[65536];     // 130
        unsigned char unknown10130[0x28];         // 10130 (the packet aligned buffer)
    };

    virtual ~BSXAudio2DataSrc();
    virtual unsigned int GetStorageSize() const;
    virtual unsigned int GetDurationMS() const;
    virtual unsigned int GetDecayMS() const;

    const RiffFile::XAudio2CompatibleFormat& QFormat() const { return XA2Format; }
    unsigned int QSourceChannels() const { return XA2Format.WavFmt.Format.nChannels; }

    RiffFile::XAudio2CompatibleFormat XA2Format; // 20
    RiffFile::RiffMetaData RiffData;             // 58
    unsigned char unknown098[0x28];              // 98 (the packet aligned buffer)
    unsigned int* pDPDSArray;                    // c0
    unsigned char unknown0c8[0x10];              // c8 (the lead sound buffer)
    unsigned int eAsyncState;                    // d8
    unsigned int unknown0dc;
};

// src: PDB 1.10.155 (class template BSTEventSource; the size of this instance, 0x58, and its members at their offsets)
template <class TEvent> class BSTEventSource
{
public:
    BSTEventSource();
    ~BSTEventSource();

    unsigned char unknown000[0x58];
};

// src: PDB 1.10.155 (class BSXAudio2StreamState over its intrusive base and the event source; its members at their
// offsets and the size, 0x98)
class BSXAudio2StreamState : public BSIntrusiveRefCounted, public BSTEventSource<BSXAudio2StreamEvent>
{
public:
    // src: PC_PDB_2019 0x141af7180 (the constructor and its parameters)
    BSXAudio2StreamState(BSXAudio2DataSrc& arDataSrc, bool abIsLooping);
    ~BSXAudio2StreamState();

    // BSXAudio2StreamState::RegisterForStreamEvents (src: PDB 1.10.155): the shared map has no name at this address.
    void BSXAudio2StreamState_RegisterForStreamEvents(BSTEventSink<BSXAudio2StreamEvent>* apSink);
    // BSXAudio2StreamState::UnregisterForStreamEvents (src: PDB 1.10.155): the shared map has no name at this address.
    void BSXAudio2StreamState_UnregisterForStreamEvents(BSTEventSink<BSXAudio2StreamEvent>* apSink);

    BSXAudio2DataSrc::StreamPacket* pStreamPacketA[3]; // 60 (declared through the nested type below)
    BSXAudio2DataSrc& rDataSrc;                        // 78
    unsigned int uiCurrentDataOffset;                  // 80
    int iDesiredDataOffset;                            // 84
    unsigned int uiLoopStartDataOffset;                // 88
    unsigned int uiLoopEndDataOffset;                  // 8c
    unsigned int uiSubmitOrdinal;                    // 90
    unsigned char LoopState;                           // 94
    char cActivePacketIndex;                           // 95
    bool bResetQueued;                                 // 96
    bool bStopped;                                     // 97
};

// src: PDB 1.10.155 (struct IXAudio2VoiceCallback: virtual slots 0 to 6; the size, 0x8)
struct IXAudio2VoiceCallback
{
    virtual void OnVoiceProcessingPassStart(unsigned int) = 0;
    virtual void OnVoiceProcessingPassEnd() = 0;
    virtual void OnStreamEnd() = 0;
    virtual void OnBufferStart(void*) = 0;
    virtual void OnBufferEnd(void*) = 0;
    virtual void OnLoopEnd(void*) = 0;
    virtual void OnVoiceError(void*, HRESULT) = 0;
};

// src: PDB 1.10.155 (struct X3DAUDIO_DISTANCE_CURVE_POINT and X3DAUDIO_DISTANCE_CURVE: their members and sizes)
struct X3DAUDIO_DISTANCE_CURVE_POINT
{
    float Distance;
    float DSPSetting;
};

// src: PDB 1.10.155 (struct X3DAUDIO_DISTANCE_CURVE: pPoints 0x00 and PointCount 0x08, the size 0xc, packed to 4)
struct X3DAUDIO_DISTANCE_CURVE
{
    X3DAUDIO_DISTANCE_CURVE_POINT* pPoints;
    unsigned int PointCount;
};

// src: PDB 1.10.155 (struct X3DAUDIO_DSP_SETTINGS: its members at their offsets and the size, 0x38)
struct X3DAUDIO_DSP_SETTINGS
{
    float* pMatrixCoefficients;
    float* pDelayTimes;
    unsigned int SrcChannelCount;
    unsigned int DstChannelCount;
    float LPFDirectCoefficient;
    float LPFReverbCoefficient;
    float ReverbLevel;
    float DopplerFactor;
    float EmitterToListenerAngle;
    float EmitterToListenerDistance;
    float EmitterVelocityComponent;
    float ListenerVelocityComponent;
};

// src: PDB 1.10.155 (struct X3DAUDIO_CONE: its eight floats at 0x00 to 0x1c, the size 0x20)
struct X3DAUDIO_CONE
{
    float InnerAngle;
    float OuterAngle;
    float InnerVolume;
    float OuterVolume;
    float InnerLPF;
    float OuterLPF;
    float InnerReverb;
    float OuterReverb;
};

// src: PDB 1.10.155 (struct _D3DVECTOR: x, y and z at 0x00, 0x04 and 0x08, the size 0xc)
struct _D3DVECTOR
{
    float x;
    float y;
    float z;
};

// src: PDB 1.10.155 (struct X3DAUDIO_EMITTER: its members at their offsets and the size, 0x80)
struct X3DAUDIO_EMITTER
{
    X3DAUDIO_CONE* pCone;
    _D3DVECTOR OrientFront;
    _D3DVECTOR OrientTop;
    _D3DVECTOR Position;
    _D3DVECTOR Velocity;
    float InnerRadius;
    float InnerRadiusAngle;
    unsigned int ChannelCount;
    float ChannelRadius;
    float* pChannelAzimuths;
    X3DAUDIO_DISTANCE_CURVE* pVolumeCurve;
    X3DAUDIO_DISTANCE_CURVE* pLFECurve;
    X3DAUDIO_DISTANCE_CURVE* pLPFDirectCurve;
    X3DAUDIO_DISTANCE_CURVE* pLPFReverbCurve;
    X3DAUDIO_DISTANCE_CURVE* pReverbCurve;
    float CurveDistanceScaler;
    float DopplerScaler;
};

// src: PDB 1.10.155 (class BSAudio: its members at their offsets and the size, 0x18)
class BSAudio
{
public:
    virtual ~BSAudio();
    virtual bool Init();
    virtual void Shutdown();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual unsigned int unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();

    unsigned char unknown008[0x8];
    unsigned int uiOutputChannels; // 10
    bool bInitialized;             // 14
    unsigned char unknown015[0x3];
};

// src: PDB 1.10.155 (class BSXAudio2Audio over BSAudio; the size, 0x30)
class BSXAudio2Audio : public BSAudio
{
public:
    // src: PC_PDB_2019 0x141af1380 (GetCompatableSourceVoice and its parameters)
    void ReleaseSourceVoice(IXAudio2SourceVoice* apVoice);   // src: PC_PDB_2019 0x141af13c0
    IXAudio2SourceVoice* GetCompatableSourceVoice(const tWAVEFORMATEX* apFormat,
                                                  const BSTSmallArray<BSAudioMonitor::Request, 3>& arMonitorsA,
                                                  IXAudio2VoiceCallback* apCallbackInterface, bool abMusicVoice,
                                                  unsigned char aucDesiredReverb, bool aProtected);

    unsigned char X3DInstance[20]; // 18
};

// BSXAudio2GameSound::pAudioImplementation (src: PDB 1.10.155), a static the shared map does not name, read through
// its address
extern BSXAudio2Audio* BSXAudio2GameSound_pAudioImplementation;

// src: PDB 1.10.155 (class BSGameSound: virtual slots 0 to 28, the flag accessors the code uses, its members at
// their offsets and the size, 0xc8; untouched ranges are gaps named by their offset)
class BSGameSound
{
public:
    virtual void OutputModelChangedImpl();
    virtual ~BSGameSound();
    virtual bool IsSeeking() const = 0;
    virtual unsigned int GetCurrentPlaybackPosition() const = 0;
    virtual bool PriorityTest(BSGameSound* apToCompare) const;
    virtual bool SyncOpen() = 0;
    virtual bool StartAsyncOpen() = 0;
    virtual bool TestAsyncOpenReady() = 0;
    virtual bool FinishAsyncOpen() = 0;
    virtual bool HandleExternalOpen() = 0;
    virtual bool Prepare() = 0;
    virtual void Copy(BSGameSound* apToCopy, bool);
    virtual void UpdateEmitterPosition() = 0;
    virtual bool Update();
    virtual void DoApplyFrequency();
    virtual void Seek(unsigned int) = 0;
    virtual void WaitForSyncedSeek() = 0;
    virtual void SeekForClone(const BSGameSound&) = 0;
    virtual void PlayImpl() = 0;
    virtual void PauseImpl() = 0;
    virtual void StopImpl(bool) = 0;
    virtual void StartSyncedPlaybackImpl(BSGameSound&) = 0;
    virtual void StopSyncedPlaybackImpl(BSGameSound&) = 0;
    virtual void SetVolumeImpl() = 0;
    virtual void RecalcAttenuationCurveImpl() = 0;
    virtual void DoApplyEffectChain() = 0;
    virtual void DoApplyReverbIndex() = 0;
    virtual void SetEmitterPositionImpl(const NiPoint3&) = 0;
    virtual void GetEmitterPositionImpl(NiPoint3&) const = 0;

    bool IsMusic() const { return (uiSoundTypeFlags >> 5) & 1; }
    bool QProtectedOutput() const { return (uiSoundTypeFlags >> 15) & 1; }
    bool IsLoopingSound() const
    {
        return ((uiSoundTypeFlags >> 11) & 1) || ((uiSoundTypeFlags >> 13) & 1) || ((uiSoundTypeFlags >> 12) & 1);
    }
    void SetOwnsStream(bool abIn)
    {
        if (abIn)
            uiStateFlags |= (1u << 18);
        else
            uiStateFlags &= ~(1u << 18);
    }
    unsigned char GetReverbIndex() const { return ucReverbIndex; }

protected:
    // src: PC_PDB_2019 0x141aeeaf0 (OpenResult and its parameter)
    bool OpenResult(bool abResult);

public:
    BSTSmallArray<BSAudioMonitor::Request, 3> MonitorsA; // 08
    unsigned char unknown030[0x38];
    BSTSmartPointer<BSAudioDataSrcBase, BSTSmartPointerIntrusiveRefCount> spSource; // 68
    unsigned char unknown070[0x20];
    unsigned int uiSoundID;              // 90
    unsigned int uiSoundTypeFlags;       // 94
    unsigned int uiStateFlags;           // 98
    unsigned int uiSourceID;             // 9c
    unsigned int uiAlternateID;          // a0
    float fCurrentVolume;                // a4
    float fDistanceToListener;           // a8
    float fInitialFrequencyMult;         // ac
    float fCurrentFreqModifier;          // b0
    unsigned short usStaticAttenuation;  // b4
    unsigned short usSystemAttenuation;  // b6
    unsigned short usDistanceAttenuation;  // b8
    unsigned short usFaderAttenuation;   // ba
    unsigned char ucFreqBase;            // bc
    unsigned char ucFreqVariance;        // bd
    unsigned char ucPriority;            // be
    unsigned char ucMaxDistCoeff;        // bf
    unsigned char ucReverbIndex;         // c0
    unsigned char unknown0c1[0x7];
};

// src: PDB 1.10.155 (class BSXAudio2GameSound over BSGameSound, IXAudio2VoiceCallback and
// BSTEventSink<BSXAudio2StreamEvent>; its members at their offsets and the size, 0x248)
class BSXAudio2GameSound : public BSGameSound, public IXAudio2VoiceCallback, public BSTEventSink<BSXAudio2StreamEvent>
{
public:
    virtual ~BSXAudio2GameSound();
    virtual void OutputModelChangedImpl();
    virtual bool IsSeeking() const;
    virtual unsigned int GetCurrentPlaybackPosition() const;
    virtual bool SyncOpen();
    virtual bool StartAsyncOpen();
    virtual bool TestAsyncOpenReady();
    virtual bool FinishAsyncOpen();
    virtual bool HandleExternalOpen();
    virtual bool Prepare();
    virtual void UpdateEmitterPosition();
    virtual void Seek(unsigned int auiMilliseconds);
    virtual void WaitForSyncedSeek();
    virtual void SeekForClone(const BSGameSound& arSrcSound);
    virtual void PlayImpl();
    virtual void PauseImpl();
    virtual void StopImpl(bool abImmediate);
    virtual void StartSyncedPlaybackImpl(BSGameSound& arBossSound);
    virtual void StopSyncedPlaybackImpl(BSGameSound&);
    virtual void SetVolumeImpl();
    virtual void RecalcAttenuationCurveImpl();
    virtual void DoApplyEffectChain();
    virtual void DoApplyReverbIndex();
    virtual void SetEmitterPositionImpl(const NiPoint3&);
    virtual void GetEmitterPositionImpl(NiPoint3&) const;

    virtual void OnVoiceProcessingPassStart(unsigned int);
    virtual void OnVoiceProcessingPassEnd();
    virtual void OnStreamEnd();
    virtual void OnBufferStart(void*);
    virtual void OnBufferEnd(void*);
    virtual void OnLoopEnd(void*);
    virtual void OnVoiceError(void*, HRESULT);
    virtual BSEventNotifyControl ProcessEvent(const BSXAudio2StreamEvent& arEvent,
                                              BSTEventSource<BSXAudio2StreamEvent>* apSource);

    BSXAudio2DataSrc* QSrc() { return static_cast<BSXAudio2DataSrc*>(spSource.GetPtr()); }
    const BSXAudio2DataSrc* QSrc() const { return static_cast<const BSXAudio2DataSrc*>(spSource.GetPtr()); }
    bool QStreamDriver() const { return QSrc()->QIsStream() && !spStreamState; }

    X3DAUDIO_DISTANCE_CURVE Curve;                  // d8
    X3DAUDIO_DISTANCE_CURVE_POINT pCurvePointsA[12]; // e4
    X3DAUDIO_DSP_SETTINGS DSPSettings;              // 144
    X3DAUDIO_EMITTER Emitter;                       // 17c
    X3DAUDIO_CONE Cone;                             // 1fc
    IXAudio2SourceVoice* pSourceVoice;              // 220
    BSTSmartPointer<BSXAudio2StreamState, BSTSmartPointerIntrusiveRefCount> spStreamState; // 228
    unsigned __int64 uiLastPositionUpdate;          // 230
    int iNetSamplesAtStart;                         // 238
    int iSeekSampleOffset;                          // 23c
    unsigned int uiPacketsSubmitted;                // 240
    unsigned short usPacketsInQueue;                // 244
    unsigned short unknown246;
};


// src: PC_PDB_2019 0x141afad90
BSXAudio2GameSound::~BSXAudio2GameSound()
{
    AutoMemContext memContext(MC_AUDIO_SOUND, false, __FILE__, __LINE__);

    BSXAudio2GameSound_pAudioImplementation->ReleaseSourceVoice(pSourceVoice);
    pSourceVoice = 0;
    operator delete(DSPSettings.pMatrixCoefficients);

    if (spStreamState.GetPtr())
    {
        spStreamState->BSXAudio2StreamState_UnregisterForStreamEvents(this);
        spStreamState = 0;
    }
}
}   // namespace f4m_141afad90

// @f4 0x141afaf30
// BSXAudio2GameSound::SyncOpen   bsxaudio2gamesound.cpp:161
namespace f4m_141afaf40 {
// src: checked FO4 clone template; target reference-counted object creation and assignment. Field defaults, base constructor/copy bindings and TLS category recovered independently.
extern __declspec(thread) unsigned etMemContextS;struct Tag{unsigned old;Tag(unsigned v):old(etMemContextS){etMemContextS=v;}~Tag(){etMemContextS=old;}};extern int DAT_1438cce00;struct Heap{void MemoryManager_UpdateInitState(int*);void* MemoryManager_Allocate(size_t,unsigned,bool);};extern Heap DAT_1438cc980;
struct Ctor_FUN_141af5b10{virtual ~Ctor_FUN_141af5b10();long refs;unsigned fieldC;void* f10;void* f18;void* f20;void* f28;void* f30;void* f38;void* f40;void* f48;void* f50;void* f58;void* f60;void* f68;void* f70;void* f78;void* f80;void* f88;void* f90;void* f98;void* fa0;void* fa8;void* fb0;void* fb8;void* fc0;void* fc8;void* fd0;void* fd8;Ctor_FUN_141af5b10();bool BSXAudio2DataSrc_DoQueuedSyncOpen(void*);};
struct Object{void* f0;void* f8;void* f10;void* f18;void* f20;void* f28;void* f30;void* f38;void* f40;void* f48;void* f50;void* f58;void* f60;Ctor_FUN_141af5b10* item;void* f70;void* f78;void* f80;void* f88;void* f90;unsigned flags;void BSGameSound_OpenResult(unsigned);void BSXAudio2GameSound_SyncOpen();};
void Object::BSXAudio2GameSound_SyncOpen(){Tag tag(0x2f);flags|=1;if(DAT_1438cce00!=2)DAT_1438cc980.MemoryManager_UpdateInitState(&DAT_1438cce00);void* memory=DAT_1438cc980.MemoryManager_Allocate(sizeof(Ctor_FUN_141af5b10),0,false);Ctor_FUN_141af5b10* next=memory?new(memory)Ctor_FUN_141af5b10:0;Ctor_FUN_141af5b10*old=item;if(next!=old){if(next)_InterlockedIncrement(&next->refs);item=next;if(old&&_InterlockedDecrement(&old->refs)==0)delete old;}BSGameSound_OpenResult(item->BSXAudio2DataSrc_DoQueuedSyncOpen(&f48));}
}   // namespace f4m_141afaf40

// @f4 0x141afb010
// BSXAudio2GameSound::StartAsyncOpen   bsxaudio2gamesound.cpp:179
namespace f4m_141afb020 {
extern __declspec(thread) unsigned etMemContextS;

class ScopedAudioMemoryContext {
    unsigned previous;
public:
    ScopedAudioMemoryContext() : previous(etMemContextS) { etMemContextS = 0x2f; }
    ~ScopedAudioMemoryContext() { etMemContextS = previous; }
};

namespace BSResource {
struct ID { unsigned file, extension, directory; };
}

class BSXAudio2DataSrc {
public:
    BSXAudio2DataSrc();
    virtual ~BSXAudio2DataSrc();
    bool DoStartAsyncOpen(const BSResource::ID& id);
    static void* operator new(size_t size) throw() {
        return MemoryManager::Instance().Allocate(size, 0, false);
    }
    static void operator delete(void* memory) { MemoryManager::Instance().Deallocate(memory, false); }
    void AddRef() { _InterlockedIncrement(&refCount); }
    void Release() { if (!_InterlockedDecrement(&refCount)) delete this; }
private:
    long refCount;
    char data[0xe0 - 0xc];
};

class BSGameSound {
public:
    virtual bool StartAsyncOpen();
protected:
    bool OpenResult(bool success);
    char pad08[0x40];
    BSResource::ID resourceID;
    char pad54[0x14];
    BSXAudio2DataSrc* source;
    char pad70[0x28];
    volatile unsigned state;
    enum { Opening = 1, Async = 2 };
};

class BSXAudio2GameSound : public BSGameSound {
public:
    virtual bool StartAsyncOpen();
};

// src: PC_PDB_2019 0x141afb020
bool BSXAudio2GameSound::StartAsyncOpen()
{
    ScopedAudioMemoryContext context;
    BSXAudio2DataSrc* created = new BSXAudio2DataSrc;
    BSXAudio2DataSrc* previous = source;
    if (created != previous) {
        if (created) created->AddRef();
        source = created;
        if (previous) previous->Release();
    }
    if (source && source->DoStartAsyncOpen(resourceID)) {
        // Q14: Update both bits in a snapshot, then publish the state once.
        unsigned next = state;
        next |= Opening;
        next |= Async;
        state = next;
        return true;
    }
    OpenResult(false);
    return false;
}
}   // namespace f4m_141afb020

// @f4 0x141afb1e0
// BSXAudio2GameSound::HandleExternalOpen   bsxaudio2gamesound.cpp:233
namespace f4m_141afb1f0 {
extern __declspec(thread) int etMemContextS;
struct Context { int previous;Context(int value):previous(etMemContextS){etMemContextS=value;}~Context(){etMemContextS=previous;} };

extern int DAT_1438cce00;struct Heap{void MemoryManager_UpdateInitState(int*);void* MemoryManager_Allocate(size_t,unsigned,bool);};extern Heap DAT_1438cc980;
struct Entry{virtual void Destroy(unsigned);long count;Entry* BSXAudio2DataSrc_ctor();bool BSXAudio2DataSrc_InitWithExternalData(void*);};
struct Loader{virtual void Slot0();virtual int Load(void*,void**);};struct Manager{char fields[0x1d8];Loader* loader;};Manager* BSAudioManager_QInstance();
struct Object{char fields[0x48];char path[0x20];Entry* entry;void BSGameSound_OpenResult(bool);void BSXAudio2GameSound_HandleExternalOpen();};
void Object::BSXAudio2GameSound_HandleExternalOpen(){Context context(0x2f);bool success=false;void* resource=0;Manager* manager=BSAudioManager_QInstance();if(manager->loader&&manager->loader->Load(path,&resource)==0){if(DAT_1438cce00!=2)DAT_1438cc980.MemoryManager_UpdateInitState(&DAT_1438cce00);Entry* created=0;Entry* memory=(Entry*)DAT_1438cc980.MemoryManager_Allocate(0xe0,0,false);if(memory)created=memory->BSXAudio2DataSrc_ctor();Entry* old=entry;if(created!=old){if(created)_InterlockedIncrement(&created->count);entry=created;if(old&&!_InterlockedDecrement(&old->count))old->Destroy(1);}success=entry->BSXAudio2DataSrc_InitWithExternalData(resource);}BSGameSound_OpenResult(success);}
}   // namespace f4m_141afb1f0

// @f4 0x141afb300
// BSXAudio2GameSound::Prepare   bsxaudio2gamesound.cpp:256
namespace f4m_141afb310 {
extern __declspec(thread) unsigned etMemContextS;
struct MemoryContext {
  unsigned previous;
  MemoryContext(unsigned context) : previous(etMemContextS) { etMemContextS = context; }
  ~MemoryContext() { etMemContextS = previous; }
};

struct IXAudio2SourceVoice;
struct IXAudio2VoiceCallback {
  virtual void OnVoiceProcessingPassStart(unsigned) = 0;
};

struct BSXAudio2StreamEvent;
struct tWAVEFORMATEX {
  unsigned short wFormatTag, nChannels;
};

struct WaveData {
  char header[12];
  unsigned uiFlags;
  char resource[16];
  tWAVEFORMATEX Format;
  bool IsStreaming() const { return (uiFlags >> 25) & 1; }
};

class BSXAudio2StreamState {};

class BSXAudio2DataSrc : public BSXAudio2StreamState {
public:
  // Allocation can return null. Construction runs only on success.
  static void *operator new(size_t bytes) throw() {
    return MemoryManager::Instance().Allocate(bytes, 0, false);
  }
  char streamData[0x98];
  BSXAudio2DataSrc(WaveData *source, bool useLoop);
};
template <class T> struct BSTSmartPointerIntrusiveRefCount;
template <class T, template <class> class Policy> class BSTSmartPointer;
template <> class BSTSmartPointer<BSXAudio2StreamState, BSTSmartPointerIntrusiveRefCount> {
public:
  BSXAudio2StreamState *pPtr;
  const BSTSmartPointer &operator=(BSXAudio2StreamState *);
};

struct MatrixCoefficient {
  float value;
  static void *operator new[](size_t bytes) { return MemoryManager::Instance().Allocate(bytes, 0, false); }
};
#pragma pack(push, 1)
struct X3DAUDIO_DSP_SETTINGS {
  MatrixCoefficient *pMatrixCoefficients;
  float *pDelayTimes;
  unsigned SrcChannelCount, DstChannelCount;
  char settings[32];
};

struct X3DAUDIO_EMITTER {
  char orientation[64];
  unsigned ChannelCount;
  char channelData[60];
};
#pragma pack(pop)
class BSXAudio2Audio {
public:
  char outputState[16];
  unsigned uiChannelCount;
};
extern BSXAudio2Audio *BSXAudio2GameSound_pAudioImplementation;
// The monitor array is passed by address in the third argument.
extern IXAudio2SourceVoice *BSXAudio2Audio_GetCompatableSourceVoice(BSXAudio2Audio *, const tWAVEFORMATEX *, const void *,
                                          IXAudio2VoiceCallback *, bool, unsigned char, bool);
extern void BSXAudio2StreamState_RegisterForStreamEvents(BSXAudio2StreamState *, BSTEventSink<BSXAudio2StreamEvent> *);
class BSGameSound {
public:
  virtual void OutputModelChangedImpl();
  virtual ~BSGameSound();
  virtual bool IsSeeking() const;
  virtual unsigned int GetCurrentPlaybackPosition() const;
  virtual bool PriorityTest(BSGameSound *) const;
  virtual bool SyncOpen();
  virtual bool StartAsyncOpen();
  virtual bool TestAsyncOpenReady();
  virtual bool FinishAsyncOpen();
  virtual bool HandleExternalOpen();
  virtual bool Prepare();
  virtual void Copy(BSGameSound *, bool);
  virtual void UpdateEmitterPosition();
  virtual bool Update();
  virtual void DoApplyFrequency();
  virtual void Seek(unsigned int);
  virtual void WaitForSyncedSeek();
  virtual void SeekForClone(BSGameSound const &);
  virtual void PlayImpl();
  virtual void PauseImpl();
  virtual void StopImpl(bool);
  virtual void StartSyncedPlaybackImpl(BSGameSound &);
  virtual void StopSyncedPlaybackImpl(BSGameSound &);
  virtual void SetVolumeImpl();
  virtual void RecalcAttenuationCurveImpl();
  virtual void DoApplyEffectChain();
  char MonitorsA[0x28];
  char positionData[0x68 - 0x30];
  WaveData *spSource;
  char categoryData[0x94 - 0x70];
  unsigned uiSoundTypeFlags, uiStateFlags;
  char volumeData[0xc0 - 0x9c];
  unsigned char ucReverbIndex;

protected:
  bool OpenResult(bool);
  bool ShouldLoop() const {
    return (uiSoundTypeFlags & (1u << 11)) || (uiSoundTypeFlags & (1u << 13)) ||
           (uiSoundTypeFlags & (1u << 12));
  }
};

class BSXAudio2GameSound : public BSGameSound,
                           public IXAudio2VoiceCallback,
                           public BSTEventSink<BSXAudio2StreamEvent> {
public:
  char Curve[12];
  char pCurvePointsA[96];
  X3DAUDIO_DSP_SETTINGS DSPSettings;
  X3DAUDIO_EMITTER Emitter;
  char Cone[0x220 - 0x1fc];
  IXAudio2SourceVoice *pSourceVoice;
  BSTSmartPointer<BSXAudio2StreamState, BSTSmartPointerIntrusiveRefCount> spStreamState;
  virtual bool Prepare();
};

// src: PC_PDB_2019 0x141afb310
bool BSXAudio2GameSound::Prepare() {
  MemoryContext scope(47);
  DSPSettings.SrcChannelCount = spSource->Format.nChannels;
  DSPSettings.DstChannelCount = BSXAudio2GameSound_pAudioImplementation->uiChannelCount;
  DSPSettings.pMatrixCoefficients =
      new MatrixCoefficient[DSPSettings.SrcChannelCount * DSPSettings.DstChannelCount];
  Emitter.ChannelCount = DSPSettings.SrcChannelCount;

  const tWAVEFORMATEX *format = &spSource->Format;
  const unsigned &soundFlags = uiSoundTypeFlags;
  IXAudio2VoiceCallback *callback = spSource->IsStreaming() ? this : 0;
  pSourceVoice = BSXAudio2Audio_GetCompatableSourceVoice(BSXAudio2GameSound_pAudioImplementation, format, MonitorsA, callback, ((soundFlags >> 5) & 1) != 0,
                               ucReverbIndex, ((soundFlags >> 15) & 1) != 0);
  if (!pSourceVoice) {
    OpenResult(false);
    return false;
  }

  if (spSource->IsStreaming() && !spStreamState.pPtr) {
    spStreamState = new BSXAudio2DataSrc(spSource, ShouldLoop());
    BSXAudio2StreamState_RegisterForStreamEvents(spStreamState.pPtr, this);
    uiStateFlags |= 0x40000;
  }

  OutputModelChangedImpl();
  DoApplyEffectChain();
  uiStateFlags |= 0x10;
  return true;
}
}   // namespace f4m_141afb310

// @f4 0x141afd0a0
// BSXAudio2GameSound::OutputModelChangedImpl   bsxaudio2gamesound.cpp:715
namespace f4m_141afd0b0 {
struct IXAudio2MasteringVoice;
struct IXAudio2Voice;

struct IXAudio2SourceVoice
{
    virtual void GetVoiceDetails(void* apDetails);
    virtual long SetOutputVoices(const void* apSendList);
    virtual long SetEffectChain(const void* apEffectChain);
    virtual long EnableEffect(uint32_t auiEffectIndex, uint32_t auiOperationSet);
    virtual long DisableEffect(uint32_t auiEffectIndex, uint32_t auiOperationSet);
    virtual void GetEffectState(uint32_t auiEffectIndex, int* apEnabled);
    virtual long SetEffectParameters(uint32_t auiEffectIndex, const void* apParameters, uint32_t auiParametersByteSize, uint32_t auiOperationSet);
    virtual long GetEffectParameters(uint32_t auiEffectIndex, void* apParameters, uint32_t auiParametersByteSize);
    virtual long SetFilterParameters(const void* apParameters, uint32_t auiOperationSet);
    virtual void GetFilterParameters(void* apParameters);
    virtual long SetOutputFilterParameters(IXAudio2Voice* apDestinationVoice, const void* apParameters, uint32_t auiOperationSet);
    virtual void GetOutputFilterParameters(IXAudio2Voice* apDestinationVoice, void* apParameters);
    virtual long SetVolume(float afVolume, uint32_t auiOperationSet);
    virtual void GetVolume(float* apVolume);
    virtual long SetChannelVolumes(uint32_t auiChannels, const float* apVolumes, uint32_t auiOperationSet);
    virtual void GetChannelVolumes(uint32_t auiChannels, float* apVolumes);
    virtual long SetOutputMatrix(IXAudio2MasteringVoice* apDestinationVoice, uint32_t auiSourceChannels, uint32_t auiDestinationChannels, const float* apLevelMatrix, uint32_t auiOperationSet);
};

class BSXAudio2Audio
{
public:
    IXAudio2MasteringVoice* QMasteringVoice(bool abNoFilter) const;
    uint32_t QChannelMask() const;
    void BSXAudio2Audio_SetReverbSendOnVoice(IXAudio2SourceVoice* apVoice, uint16_t auiChannels, float afLevel, uint8_t aucReverb, bool abNoFilter);
    void SetMonitorSendOnVoice(IXAudio2SourceVoice* apVoice, uint32_t auiChannels, uint32_t auiMonitor, float afLevel, bool abNoFilter);
};

extern BSXAudio2Audio* BSXAudio2GameSound_pAudioImplementation;
extern float* DAT_145b0d710;
extern float* DAT_145b0d718;

struct BSSpeakerPosition
{
    float fData[8];
};

void MixToSpeakerConfig(const BSSpeakerPosition& arPosition, uint32_t auiChannelMask, float* apLevels);

class BSISoundOutputModel
{
public:
    virtual ~BSISoundOutputModel();
    virtual bool ReservedSlot01();
    virtual bool QUsesSpatialization() const;
    virtual void GetSpeakerPosition(uint32_t auiChannels, uint32_t auiChannel, BSSpeakerPosition& arPosition) const;
    virtual void ReservedSlot04();
    virtual void ReservedSlot05();
    virtual void ReservedSlot06();
    virtual void ReservedSlot07();
    virtual void ReservedSlot08();
    virtual void ReservedSlot09();
    virtual float QReverbLevel() const;
    virtual bool QHasMonitor(uint32_t auiMonitor) const;
};

namespace BSAudioMonitor
{
    struct Request
    {
        float fLevel;
        uint16_t usID;
        uint16_t usPad;
    };
}

template <class T, int N>
class BSTSmallArray
{
public:
    uint32_t uiCapacity;
    uint32_t uiPad04;
    union
    {
        T* pHeap;
        T Local[N];
    };
    uint32_t uiSize;

    T* GetData() { return (uiCapacity & 0x80000000) ? Local : pHeap; }
    T* begin() { return !uiSize ? 0 : GetData(); }
    T* end() { return !uiSize ? 0 : GetData() + uiSize; }
};

struct tWAVEFORMATEX
{
    uint16_t wFormatTag;
    uint16_t nChannels;
    uint32_t nSamplesPerSec;
    uint32_t nAvgBytesPerSec;
    uint16_t nBlockAlign;
    uint16_t wBitsPerSample;
    uint16_t cbSize;
};

struct WaveData
{
    void* pVTable;
    uint32_t uiRefCount;
    uint32_t uiStateFlags;
    uint8_t pad10[0x10];
    tWAVEFORMATEX Format;
};

class BSGameSound
{
public:
    virtual ~BSGameSound();

    void SetVolume(float afVolume);
    bool QNoFilter() const { return ((uiSoundTypeFlags >> 15) & 1) != 0; }

    BSTSmallArray<BSAudioMonitor::Request, 3> MonitorsA;
    float vBeamEnd[3];
    float BackupPosition[3];
    uint32_t File[4];
    void* QueuedMessages[2];
    WaveData* pSource;
    const void* pCategory;
    BSISoundOutputModel* pOutputModel;
    const void* pEffectChain;
    uint64_t uiLastPositionSetTime;
    uint32_t uiSoundID;
    uint32_t uiSoundTypeFlags;
    uint32_t uiStateFlags;
    uint32_t uiSourceID;
    uint32_t uiAlternateID;
    float fCurrentVolume;
    float fDistanceToListener;
    float fInitialFrequencyMult;
    float fCurrentFreqModifier;
    uint16_t usStaticAttenuation;
    uint16_t usSystemAttenuation;
    uint16_t usDistanceAttenuation;
    uint16_t usFaderAttenuation;
    uint8_t ucFreqBase;
    uint8_t ucFreqVariance;
    uint8_t ucPriority;
    uint8_t ucMaxDistCoeff;
    uint8_t ucReverbIndex;
};

struct IXAudio2VoiceCallback
{
    void* pVTable;
};

struct BSXAudio2StreamEvent;

template <class T>
struct BSTEventSink
{
    void* pVTable;
};

struct X3DAUDIO_DISTANCE_CURVE_POINT
{
    float Distance;
    float DSPSetting;
};

#pragma pack(push, 1)
struct X3DAUDIO_DSP_SETTINGS
{
    float* pMatrixCoefficients;
    float* pDelayTimes;
    uint32_t SrcChannelCount;
    uint32_t DstChannelCount;
    float LPFDirectCoefficient;
    float LPFReverbCoefficient;
    float ReverbLevel;
    float DopplerFactor;
    float EmitterToListenerAngle;
    float EmitterToListenerDistance;
    float EmitterVelocityComponent;
    float ListenerVelocityComponent;
};
#pragma pack(pop)

class BSXAudio2GameSound : public BSGameSound, public IXAudio2VoiceCallback, public BSTEventSink<BSXAudio2StreamEvent>
{
private:
    virtual void OutputModelChangedImpl();

public:
    uint32_t Curve[3];
    X3DAUDIO_DISTANCE_CURVE_POINT pCurvePointsA[12];
    X3DAUDIO_DSP_SETTINGS DSPSettings;
    uint8_t Emitter[0x80];
    uint8_t Cone[0x24];
    IXAudio2SourceVoice* pSourceVoice;
    void* spStreamState;
};

// src: PC_PDB_2019 0x141afd0b0
void BSXAudio2GameSound::OutputModelChangedImpl()
{
    if (!pSourceVoice)
        return;

    if (pOutputModel && pOutputModel->QUsesSpatialization())
    {
        MemoryManager::AutoScrapBuffer buffer(DSPSettings.DstChannelCount * sizeof(float), 8);
        float* pLevels = (float*)buffer.pPtr;
        for (uint32_t i = 0; i < DSPSettings.SrcChannelCount; ++i)
        {
            BSSpeakerPosition position;
            pOutputModel->GetSpeakerPosition(DSPSettings.SrcChannelCount, i, position);
            MixToSpeakerConfig(position, BSXAudio2GameSound_pAudioImplementation->QChannelMask(), pLevels);
            for (uint32_t j = 0; j < DSPSettings.DstChannelCount; ++j)
                DSPSettings.pMatrixCoefficients[DSPSettings.SrcChannelCount * j + i] = pLevels[j];
        }
        pSourceVoice->SetOutputMatrix(BSXAudio2GameSound_pAudioImplementation->QMasteringVoice(QNoFilter()), DSPSettings.SrcChannelCount,
            DSPSettings.DstChannelCount, DSPSettings.pMatrixCoefficients, 0);
    }
    else
    {
        pSourceVoice->SetOutputMatrix(BSXAudio2GameSound_pAudioImplementation->QMasteringVoice(QNoFilter()), DSPSettings.SrcChannelCount,
            DSPSettings.DstChannelCount, DSPSettings.SrcChannelCount == 2 ? DAT_145b0d718 : DAT_145b0d710, 0);
    }

    if (pOutputModel)
    {
        float levelA = pOutputModel->QReverbLevel();
        BSXAudio2GameSound_pAudioImplementation->BSXAudio2Audio_SetReverbSendOnVoice(pSourceVoice, pSource->Format.nChannels, levelA, ucReverbIndex, QNoFilter());
        for (BSAudioMonitor::Request* it = MonitorsA.begin(), *e = MonitorsA.end(); it != e; ++it)
        {
            uint32_t uiID = it->usID;
            BSXAudio2GameSound_pAudioImplementation->SetMonitorSendOnVoice(pSourceVoice, DSPSettings.SrcChannelCount, uiID,
                pOutputModel->QHasMonitor(uiID) ? it->fLevel : 0.0f, QNoFilter());
        }
    }

    SetVolume(fCurrentVolume);
}
}   // namespace f4m_141afd0b0

// @f4 0x141afd380
// BSXAudio2GameSound::RecalcAttenuationCurveImpl   bsxaudio2gamesound.cpp:973
namespace f4m_141afd390 {
class ScrapHeap;

class BSTObjectArenaScrapAllocBase {
public:
    BSTObjectArenaScrapAllocBase();

private:
    ScrapHeap* heap;
};

struct BSTObjectArenaScrapAlloc : BSTObjectArenaScrapAllocBase {};

template <class T, class Allocator, unsigned PageSize>
class BSTObjectArena : public Allocator {
    struct Page {
        T items[PageSize];
        Page* next;
    };

public:
    struct Iterator {
        T* item;
        Page* page;

        Iterator(T* item, Page* page) : item(item), page(page) {}

        void operator++()
        {
            ++item;
            if (item >= page->items + PageSize) {
                page = page->next;
                if (page) {
                    item = page->items;
                }
            }
        }

        bool operator!=(const Iterator& rhs) const { return item != rhs.item; }
        const T& operator*() const { return *item; }
    };

    BSTObjectArena() : head(nullptr), insertLink(&head), tail(nullptr), spare(nullptr),
                       writeCursor(nullptr), readCursor(nullptr), count(0)
    {}
    ~BSTObjectArena();

    Iterator end() const
    {
        T* item = writeCursor;
        if (tail && item >= tail->items + PageSize && tail->next) {
            item = tail->next->items;
        }
        return Iterator(item, nullptr);
    }

    Iterator begin() const
    {
        return readCursor == writeCursor ? end() : Iterator(head ? readCursor : nullptr, head);
    }

    uint32_t size() const { return count; }

private:
    Page* head;
    Page** insertLink;
    Page* tail;
    Page* spare;
    T* writeCursor;
    T* readCursor;
    uint32_t count;
};

class BSISoundOutputModel {
public:
    struct BSAttenuationCurvePoint {
        float distance;
        float gain;
    };

    typedef BSTObjectArena<BSAttenuationCurvePoint, BSTObjectArenaScrapAlloc, 32> AttenuationCurve;

    struct BSIAttenuationCharacteristics {
        virtual ~BSIAttenuationCharacteristics();
        virtual float GetMaxDistance() const = 0;
        virtual void GetAttenuationCurve(AttenuationCurve& curve) const = 0;
    };

    virtual ~BSISoundOutputModel();
    virtual bool DoGetAttenuatesWithDistance() const = 0;
    virtual bool DoGetAttenuatesInMenu() const = 0;
    virtual bool DoGetUsesSubmix() const = 0;
    virtual bool HasAttenuation() const = 0;
    virtual bool DoGetUsesReverb() const = 0;
    virtual bool DoGetUsesSpeakerBias() const = 0;
    virtual bool DoGetAudibility(float distance) const = 0;
    virtual bool DoGetUsesHRTF() const = 0;
    virtual const BSIAttenuationCharacteristics* GetAttenuationCharacteristics() const = 0;
};

class BSGameSound {
public:
    virtual void OutputModelChangedImpl();
    virtual ~BSGameSound();
    virtual void UpdateSourceData();
    virtual bool IsReady() const;
    virtual void Unload();
    virtual void Init();
    virtual bool StartAsyncOpen();
    virtual bool IsLoading() const;
    virtual bool FinishAsyncOpen();
    virtual bool HandleExternalOpen();
    virtual bool Prepare();
    virtual void Copy(BSGameSound* sound, bool copyPlayback);
    virtual void UpdateEmitterPosition();

protected:
    unsigned char soundData[0x70];
    const BSISoundOutputModel* outputModel;
    unsigned char channelData[0x58];
    BSISoundOutputModel::BSAttenuationCurvePoint* attenuationCurve;
    uint32_t attenuationPointCount;
};

class BSXAudio2GameSound : public BSGameSound {
private:
    virtual void RecalcAttenuationCurveImpl();
    unsigned char emitterData[0x10c];
    float maxAttenuationDistance;
};

// src: PC_PDB_2019 0x141afd390
void BSXAudio2GameSound::RecalcAttenuationCurveImpl()
{
    if (outputModel && outputModel->HasAttenuation()) {
        const BSISoundOutputModel::BSIAttenuationCharacteristics* attenuation =
            outputModel->GetAttenuationCharacteristics();
        BSISoundOutputModel::AttenuationCurve points;
        attenuation->GetAttenuationCurve(points);
        const float maxDistance = attenuation->GetMaxDistance();
        maxAttenuationDistance = maxDistance;
        attenuationPointCount = points.size();

        uint32_t index = 0;
        for (const auto& point : points) {
            float distance = point.distance * (1.0f / maxDistance);
            if (distance > 0.0f) {
                if (distance >= 1.0f) {
                    distance = 1.0f;
                }
            } else {
                distance = 0.0f;
            }
            attenuationCurve[index].distance = distance;
            attenuationCurve[index].gain = point.gain;
            ++index;
        }

        UpdateEmitterPosition();
    }
}
}   // namespace f4m_141afd390

// @f4 0x141afd540
// BSXAudio2GameSound::DoApplyEffectChain   bsxaudio2gamesound.cpp:1006
namespace f4m_141afd550 {
struct IUnknown {
  virtual long QueryInterface(const void *, void **) = 0;
  virtual unsigned long AddRef() = 0;
  virtual unsigned long Release() = 0;
};
struct XAUDIO2_EFFECT_DESCRIPTOR {
  IUnknown *pEffect;
  int InitialState;
  unsigned OutputChannels;
};
struct XAUDIO2_EFFECT_CHAIN {
  unsigned EffectCount;
  unsigned char pEffectDescriptors[sizeof(XAUDIO2_EFFECT_DESCRIPTOR *)];
  XAUDIO2_EFFECT_CHAIN(unsigned count, XAUDIO2_EFFECT_DESCRIPTOR *effects)
      : EffectCount(count) {
    memcpy(pEffectDescriptors, &effects, sizeof(effects));
  }
};
static_assert(sizeof(XAUDIO2_EFFECT_CHAIN) == 12, "XAudio2 chain layout");
struct IXAudio2SourceVoice {
  virtual void GetVoiceDetails(void *) = 0;
  virtual long SetOutputVoices(const void *) = 0;
  virtual long __stdcall SetEffectChain(const XAUDIO2_EFFECT_CHAIN *) = 0;
};

struct QueueAllocator {
  void *heap;
  void BSTObjectArenaScrapAllocBase_ctor();
  QueueAllocator() { BSTObjectArenaScrapAllocBase_ctor(); }
};
template <class T> struct ChunkQueue {
  struct Chunk {
    T entries[32];
    Chunk *next;
  };
  struct Iterator {
    T *entry;
    Chunk *block;
    Iterator(const Iterator &other) : entry(other.entry), block(other.block) {}
    Iterator(T *p, Chunk *c) : entry(p), block(c) {}
    T &operator*() const { return *entry; }
    bool operator!=(const Iterator &other) const {
      return entry != other.entry;
    }
    Iterator &operator++() {
      if (++entry >= block->entries + 32) {
        block = block->next;
        if (block)
          entry = block->entries;
      }
      return *this;
    }
  };
  QueueAllocator allocator;
  Chunk *head, **tailLink, *tail, *freeBlocks;
  T *write, *read;
  unsigned count;
  ChunkQueue()
      : head(0), tailLink(&head), tail(0), freeBlocks(0), write(0), read(0),
        count(0) {}
  Iterator end() const {
    T *limit = write;
    if (tail && limit >= tail->entries + 32 && tail->next)
      limit = tail->next->entries;
    return Iterator(limit, 0);
  }
  Iterator begin() const {
    return read == write ? end() : Iterator(head ? read : 0, head);
  }
};
struct EffectQueue : ChunkQueue<IUnknown *> {
  void BSTObjectArena_dtor();
  ~EffectQueue() { BSTObjectArena_dtor(); }
};
struct BSIAudioEffect;
struct EffectCollector {
  EffectQueue &queue;
};
struct EffectVisitor {
  struct Methods {
    bool (*visit)(EffectVisitor *, const BSIAudioEffect &);
  };
  const Methods *methods;
  const EffectCollector *const &collector;
};
extern const EffectVisitor::Methods DAT_142e0a068;
struct BSIAudioEffectChain {
  virtual void destroy() = 0;
  virtual void queryType() = 0;
  virtual void countEffects() = 0;
  virtual void visitEffects(EffectVisitor &) const = 0;
};
struct ScrapBuffer {
  XAUDIO2_EFFECT_DESCRIPTOR *data;
  void MemoryManager_AutoScrapBuffer_ctor(size_t, unsigned);
  void MemoryManager_AutoScrapBuffer_dtor();
  ScrapBuffer(size_t bytes, unsigned align) { MemoryManager_AutoScrapBuffer_ctor(bytes, align); }
  ~ScrapBuffer() { MemoryManager_AutoScrapBuffer_dtor(); }
};
struct BSAudioDataSrcBase {
  char metadata[0x22];
  unsigned short channels;
};
struct BSGameSound {
  virtual void DoApplyEffectChain() = 0;
  char soundData[0x60];
  BSAudioDataSrcBase *spSource;
  void *pCategory, *pOutputModel;
  const BSIAudioEffectChain *pEffectChain;
};
class BSXAudio2GameSound : public BSGameSound {
  char mixerState[0x220 - sizeof(BSGameSound)];
  IXAudio2SourceVoice *pSourceVoice;
  virtual void DoApplyEffectChain();
};
// src: PC_PDB_2019 0x141afd550
void BSXAudio2GameSound::DoApplyEffectChain() {
  if (!pSourceVoice)
    return;
  if (!pEffectChain) {
    pSourceVoice->SetEffectChain(0);
  } else {
    EffectQueue effectA;
    {
      EffectCollector collect = {effectA};
      const EffectCollector *reference = &collect;
      EffectVisitor visitor = {&DAT_142e0a068, reference};
      pEffectChain->visitEffects(visitor);
    }
    if (effectA.count) {
      unsigned channels = spSource->channels;
      ScrapBuffer buf(effectA.count * sizeof(XAUDIO2_EFFECT_DESCRIPTOR), 8);
      XAUDIO2_EFFECT_DESCRIPTOR *effects = buf.data;
      unsigned count = 0;
      for (IUnknown *effect : effectA) {
        effects[count].pEffect = effect;
        effects[count].InitialState = true;
        effects[count].OutputChannels = channels;
        ++count;
      }
      XAUDIO2_EFFECT_CHAIN xa2EffectChain(count, effects);
      pSourceVoice->SetEffectChain(&xa2EffectChain);
      for (IUnknown *effect : effectA)
        effect->Release();
    }
  }
}
}   // namespace f4m_141afd550
