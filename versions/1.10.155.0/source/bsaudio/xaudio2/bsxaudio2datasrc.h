#pragma once
#include "bsaudio/bsaudiodatasrc.h"
#include "bsaudio/bsaudioenums.h"
#include "bsaudio/xaudio2/rifffileutils.h"
#include "bscore/bstevent.h"
#include "bsresource/bsresourceasyncstream.h"
#include "bssystem/bstsmartpointer.h"

class BSXAudio2DataSrc;
class BSXAudio2StreamState;
struct BSXAudio2StreamEvent;
template <class T> class BSScrapArray;
template <class T> class BSTEventSink;
namespace BSExternalAudioIO { struct ExternalLoad; }
namespace BSResource { struct ID; }

class BSXAudio2DataSrc : public BSAudioDataSrc<BSXAudio2DataSrc> {
public:
    enum AsyncOpenState {
        AOS_NONE,
        AOS_READING_HEAD,
        AOS_READING_TAIL,
        AOS_FINISHED,
        AOS_COUNT,
    };
    struct XAud2SoundBuffer {
        XAud2SoundBuffer() : uiSize(0), pbBuffer(0) {}
        unsigned int uiSize;  // 0x0
        unsigned char * pbBuffer;  // 0x8
    };
    struct StreamPacket : public BSIntrusiveRefCounted {
        StreamPacket() :
            uiPlaybackBufferUtilization(0), uiDataOffset(0), uiFlags(0), uiReleasesQueued(0), uiSubmitOrdinal(0),
            AlignedReadBuffer(pPlaybackBuffer, sizeof(pPlaybackBuffer)) {}
        bool QLastPacket() const { return (uiFlags & 1) != 0; }
        void SetLastPacket(bool abLast) {
            if (abLast)
                uiFlags |= 1;
            else
                uiFlags &= ~0x1;
        }
        bool QInFlight() const { return ((uiFlags >> 1) & 1) != 0; }
        void SetInFlight(bool abFlying) {
            if (abFlying)
                uiFlags |= 2;
            else
                uiFlags &= ~0x2;
        }
        bool QContainsByte(unsigned int auiQueryByte) const {
            return auiQueryByte >= uiDataOffset && auiQueryByte < uiDataOffset + uiPlaybackBufferUtilization;
        }
        void QueueRelease();
        bool PerformRelease() {
            unsigned int uiCount = uiReleasesQueued;
            if (uiCount) {
                for (unsigned int i = 0; i < uiCount; ++i) {
                    DecRef();
                    BSAtomicDecrement(uiReleasesQueued);
                }
                if (QRefCount() == 0) {
                    SetInFlight(false);
                    return true;
                }
            }
            return false;
        }
        static const unsigned int uiMaxWMAPacketCountC;
        static const unsigned int SPF_LAST_PACKET;
        static const unsigned int SPF_IN_FLIGHT;
        unsigned int uiPlaybackBufferUtilization;  // 0x4
        unsigned int uiDataOffset;  // 0x8
        unsigned int uiFlags;  // 0xc
        unsigned int uiReleasesQueued;  // 0x10
        unsigned int uiSubmitOrdinal;  // 0x14
        unsigned int pDPDSPackets[70];  // 0x18
        unsigned char pPlaybackBuffer[65536];  // 0x130
        BSResource::AsyncStream::PacketAlignedBuffer AlignedReadBuffer;  // 0x10130
    };
    static void ReleaseStreamPacket(BSXAudio2DataSrc::StreamPacket * apPacket);
    static BSXAudio2DataSrc::StreamPacket * GetStreamPacket();
    static void KillSDM();
private:
    BSXAudio2DataSrc(const BSXAudio2DataSrc &);
public:
    BSXAudio2DataSrc();
    virtual ~BSXAudio2DataSrc();
    virtual unsigned int GetStorageSize() const;
    virtual unsigned int GetDurationMS() const;
    virtual unsigned int GetDecayMS() const;
    bool DoQueuedSyncOpen(const BSResource::ID & arFileID);
    bool DoStartAsyncOpen(const BSResource::ID & arFileID);
    bool DoTestAsyncOpenReady();
    bool DoFinishAsyncOpen();
    bool InitWithExternalData(BSExternalAudioIO::ExternalLoad * apPayload);
    const RiffFile::XAudio2CompatibleFormat & QFormat() const { return XA2Format; }
    const RiffFile::RiffMetaData & QMetaData() const { return RiffData; }
    const BSXAudio2DataSrc::XAud2SoundBuffer & QBuffer() const { return LeadBuff; }
    unsigned int QSourceChannels() const { return XA2Format.WavFmt.Format.nChannels; }
    unsigned int QDPDSPacketCount() const { return RiffData.uiDPDSPackets; }
    const unsigned int * QDPDSPacketArray() const { return pDPDSArray; }
    void GetLoopPoints(unsigned int & arLoopStart, unsigned int & arLoopEnd) const;
    unsigned int GetTotalSamples() const;
    unsigned int GetPlayBegin() const;
    unsigned int GetDataOffsetForSample(unsigned int auiSampleIndex) const;
    unsigned int GetSampleIndexForDataOffset(unsigned int auiDataOffset) const;
    unsigned int SamplesToMilliseconds(unsigned int auiSamples) const;
    unsigned int MillisecondsToSamples(unsigned int auiMilliseconds) const;
    void AlignForFormat(unsigned int & auirBufferPosition, bool abPad) const;
    bool StartReadFromStream(BSXAudio2DataSrc::StreamPacket & arPacket);
    bool TestReadFromStream();
    bool IsLastStreamPacket(BSXAudio2DataSrc::StreamPacket & arPacket);
private:
    BSXAudio2DataSrc & operator=(const BSXAudio2DataSrc &);
public:
    static const unsigned int uiStreamBufferCountC;
    static const unsigned int uiStreamBufferSizeC;
    static const unsigned int uiStreamSizeC;
    static const BSAudioDataSrc<BSXAudio2DataSrc>::SupportedAudioExtension WavExt;
    static const BSAudioDataSrc<BSXAudio2DataSrc>::SupportedAudioExtension FuzExt;
    static const BSAudioDataSrc<BSXAudio2DataSrc>::SupportedAudioExtension MusExt;
protected:
    RiffFile::XAudio2CompatibleFormat XA2Format;  // 0x20
    RiffFile::RiffMetaData RiffData;  // 0x58
    BSResource::AsyncStream::PacketAlignedBuffer AsyncBuffer;  // 0x98
    unsigned int * pDPDSArray;  // 0xc0
    BSXAudio2DataSrc::XAud2SoundBuffer LeadBuff;  // 0xc8
    BSXAudio2DataSrc::AsyncOpenState eAsyncState;  // 0xd8
};

struct BSXAudio2StreamEvent {
    enum EventType {
        ET_PACKET_READ_STARTED,
        ET_PACKET_DATA_READY,
        ET_PACKET_RELEASED,
    };
private:
    BSXAudio2StreamEvent(const BSXAudio2StreamEvent &);
public:
    BSXAudio2StreamEvent(BSXAudio2DataSrc::StreamPacket & arPacket, BSXAudio2StreamEvent::EventType aeEventType) :
        rPacket(arPacket),
        eType(aeEventType) {
    }
private:
    BSXAudio2StreamEvent & operator=(const BSXAudio2StreamEvent &);
public:
    BSXAudio2DataSrc::StreamPacket & rPacket;  // 0x0
    BSXAudio2StreamEvent::EventType eType;  // 0x8
};

class BSXAudio2StreamState : public BSIntrusiveRefCounted, public BSTEventSource<BSXAudio2StreamEvent> {
public:
    BSXAudio2StreamState(BSXAudio2DataSrc & arDataSrc, bool abIsLooping);
private:
    BSXAudio2StreamState(const BSXAudio2StreamState &);
    BSXAudio2StreamState & operator=(const BSXAudio2StreamState &);
    bool QSeeking() { return iDesiredDataOffset >= 0; }
    void SetSeekDone() { iDesiredDataOffset = -1; }
    void SetReadDone() { cActivePacketIndex = -1; }
    void OnPacketReady(BSXAudio2DataSrc::StreamPacket & arPacket);
public:
    ~BSXAudio2StreamState();
    bool QReadPending() const { return cActivePacketIndex >= 0; }
    BSXAudio2LoopState QLoopState() const { return LoopState; }
    void SetLoopState(BSXAudio2LoopState aIn) { LoopState = aIn; }
    unsigned int GetActivePacketCount() const;
    void GetActivePackets(BSScrapArray<BSXAudio2DataSrc::StreamPacket *> & arOutArray) const;
    void RegisterForStreamEvents(BSTEventSink<BSXAudio2StreamEvent> * apSink);
    void UnregisterForStreamEvents(BSTEventSink<BSXAudio2StreamEvent> * apSink);
    void Start() { bStopped = false; }
    void Stop() {
        bResetQueued = false;
        bStopped = true;
    }
    void Update();
    void ResetStream();
    void Seek(unsigned int auiDataOffset);
private:
    static const int iNotSeekingC;
    static const char cNoActivePacketC;
    BSXAudio2DataSrc::StreamPacket * pStreamPacketA[3];  // 0x60
    BSXAudio2DataSrc & rDataSrc;  // 0x78
    unsigned int uiCurrentDataOffset;  // 0x80
    int iDesiredDataOffset;  // 0x84
    unsigned int uiLoopStartDataOffset;  // 0x88
    unsigned int uiLoopEndDataOffset;  // 0x8c
    unsigned int uiSubmitOrdinal;  // 0x90
    BSXAudio2LoopState LoopState;  // 0x94
    char cActivePacketIndex;  // 0x95
    bool bResetQueued;  // 0x96
    bool bStopped;  // 0x97
};
