#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <atomic>
#include <intrin.h>
#include <emmintrin.h>
#include "BSTArray_inst.h"
#include "BSIntrusiveRefCounted.h"
#include <string.h>
#include <new>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <type_traits>
#include "BSScrapArray.h"
#include <math.h>
#include <xmmintrin.h>
#include <windows.h>
#include "hkPlanarPrelude.h"

// @f4 0x141af5aa0
// BSXAudio2DataSrc::KillSDM   bsxaudio2datasrc.cpp:79
namespace f4m_141af5ab0 {
extern long DAT_145b0d6d8;
extern long DAT_145b0d6dc;
extern uint8_t DAT_143842d88[];

void BSSpinLock_Lock(long*, int);
void BSTScatterTableBase_KillTable(uint8_t*, uint8_t*, bool);

void BSXAudio2DataSrc_KillSDM()
{
    BSSpinLock_Lock(&DAT_145b0d6d8, 0);
    uint8_t storage[8];
    BSTScatterTableBase_KillTable(DAT_143842d88, storage, true);
    long count = DAT_145b0d6dc;
    long remaining = count - 1;
    if (remaining == 0)
    {
        DAT_145b0d6d8 = remaining;
        _mm_mfence();
        _InterlockedCompareExchange(&DAT_145b0d6dc, remaining, count);
    }
    else
    {
        _InterlockedDecrement(&DAT_145b0d6dc);
    }
}
}   // namespace f4m_141af5ab0

// @f4 0x141af5d90
// BSXAudio2DataSrc::GetStorageSize   bsxaudio2datasrc.cpp:783
namespace f4m_141af5da0 {
struct Obj {
    char m_pad[0xc8];
    int m_value;
};

int BSXAudio2DataSrc_GetStorageSize(Obj* self) { return self->m_value; }
}   // namespace f4m_141af5da0

// @f4 0x141af5da0
// BSXAudio2DataSrc::GetDurationMS   bsxaudio2datasrc.cpp:786
namespace f4m_141af5db0 {
// src: Windows SDK (WAVEFORMATEX followed by the XMA2 fields of XMA2WAVEFORMATEX), reproduced for this file
struct AudioFormat {
    uint16_t formatTag;           // 00
    uint16_t channels;            // 02
    uint32_t samplesPerSec;       // 04
    uint32_t avgBytesPerSec;      // 08
    uint16_t blockAlign;          // 0C
    uint16_t bitsPerSample;       // 0E
    uint16_t extraSize;           // 10
    uint16_t streamCount;         // 12
    uint32_t channelMask;         // 14
    uint32_t samplesEncoded;      // 18
};

// src: RTTI (.?AVBSXAudio2DataSrc@@); fields from this function
class BSXAudio2DataSrc {
public:
    virtual ~BSXAudio2DataSrc();

    void* unk08;
    void* unk10;
    void* unk18;
    AudioFormat format;           // 20
    uint32_t unk3C;
    uint32_t unk40;
    uint32_t unk44;
    uint32_t unk48;
    uint32_t unk4C;
    uint32_t unk50;
    uint32_t unk54;
    uint32_t unk58;
    uint32_t unk5C;
    uint32_t unk60;
    uint32_t unk64;
    uint32_t unk68;
    uint32_t unk6C;
    uint32_t unk70;
    uint32_t unk74;
    uint32_t unk78;
    uint32_t dataSize;            // 7C
    uint32_t unk80;
    uint32_t packetCount;         // 84
    uint32_t unk88;
    uint32_t unk8C;
    uint32_t unk90;
    uint32_t unk94;
    uint32_t unk98;
    uint32_t unk9C;
    uint32_t unkA0;
    uint32_t unkA4;
    uint32_t unkA8;
    uint32_t unkAC;
    uint32_t unkB0;
    uint32_t unkB4;
    uint32_t unkB8;
    uint32_t unkBC;
    uint32_t* packetCumulativeBytes;  // C0
};

// src: RTTI (slot 2 of BSXAudio2DataSrc's vtable) and a reasoned name. The sound's length in milliseconds: its sample
// count (from the PCM data size, the last xWMA packet's cumulative byte count, or the XMA2 header) over the sample rate.
uint32_t GetDurationMS(BSXAudio2DataSrc* source)
{
    uint32_t samples = 0;
    switch (source->format.formatTag) {
    case 0x0001:  // WAVE_FORMAT_PCM
        samples = source->dataSize / source->format.blockAlign;
        break;
    case 0x0161:  // WAVE_FORMAT_WMAUDIO2
        samples = (source->packetCumulativeBytes[source->packetCount - 1] * 8) /
                  (source->format.bitsPerSample * source->format.channels);
        break;
    case 0x0166:  // WAVE_FORMAT_XMA2
        samples = source->format.samplesEncoded;
        break;
    }
    return (uint32_t)(1000.0f / (float)source->format.samplesPerSec * (float)samples);
}
}   // namespace f4m_141af5db0

// @f4 0x141af5e30
// BSXAudio2DataSrc::GetDecayMS   bsxaudio2datasrc.cpp:790
namespace f4m_141af5e40 {
extern "C" unsigned int BSXAudio2DataSrc_GetTotalSamples(void*);
extern const float DAT_142c54438;

struct BSXAudio2DataSrc
{
    char pad00[0x20];
    unsigned short type;
    unsigned short f22;
    int f24;
    char pad28[4];
    unsigned short f2c;
    unsigned short f2e;
    char pad30[8];
    int f38;
    char pad3c[0x0c];
    int f48;
    int f4c;
    char pad50[0x2c];
    int f7c;
    char pad80[4];
    int f84;
    char pad88[4];
    int f8c;
    int flags;
    char pad94[0x2c];
    int* table;
};

extern "C" unsigned int BSXAudio2DataSrc_GetDecayMS(BSXAudio2DataSrc* self)
{
    unsigned short t = self->type;
    int total = 0;
    switch (t)
    {
    case 1:
    {
        unsigned char low = (unsigned char)((unsigned int)self->flags >> 3);
        if ((low & 1) != 0)
            total = self->f8c;
        else
            total = (int)BSXAudio2DataSrc_GetTotalSamples(self);
        break;
    }
    case 0x166:
        total = self->f4c + self->f48;
        break;
    }
    unsigned int result = 0;
    if (total)
    {
        switch (t)
        {
        case 1:
            result = (unsigned int)self->f7c / self->f2c;
            break;
        case 0x161:
        {
            unsigned int idx = (unsigned int)self->f84 - 1;
            unsigned int* arr = (unsigned int*)self->table;
            unsigned int r8 = self->f2e;
            unsigned int v = arr[idx] << 3;
            unsigned int c = self->f22;
            result = v / (r8 * c);
            break;
        }
        case 0x166:
            result = (unsigned int)self->f38;
            break;
        }
        if ((unsigned int)total != result)
        {
            float f = (float)(unsigned __int64)(unsigned int)self->f24;
            float t = (float)(unsigned __int64)(unsigned int)total;
            float k = DAT_142c54438 / f;
            result = (unsigned int)(k * t) + 1;
        }
        else
            result = 0;
    }
    return result;
}
}   // namespace f4m_141af5e40

// @f4 0x141af6b80
// BSXAudio2DataSrc::InitWithExternalData   bsxaudio2datasrc.cpp:740
namespace f4m_141af6b90 {
// src: PC_PDB_2019 0x141af6b90 (the function name, its parameter and its local)

// src: PDB 1.10.155 (class, struct, member, method, parameter and enumeration names, bases, layouts, virtual slots
// and template arguments of the stand-in types in this file)
struct BSTSmartPointerIntrusiveRefCount
{
};

// src: PDB 1.10.155
template <class T, class Policy>
class BSTSmartPointer
{
public:
    T* pPtr;
};

namespace BSResource
{
    // src: PDB 1.10.155
    struct FileID
    {
        unsigned int uiFile;
        unsigned int uiExt;
    };

    // src: PDB 1.10.155
    struct ID : public FileID
    {
        unsigned int uiDir;
    };

    class StreamBase;
    class AsyncStream;
}

namespace BSExternalAudioIO
{
    // src: PDB 1.10.155
    struct ExternalLoad : public BSIntrusiveRefCounted
    {
        unsigned int uiBufferSize;
        unsigned int uiSourceSize;
        unsigned int uiStreamOffset;
        void* pBuffer;
    };
}

namespace BSResource
{
    // src: PDB 1.10.155
    class AsyncStream
    {
    public:
        struct PacketAlignedBuffer
        {
            PacketAlignedBuffer(void* apPacketBuffer, unsigned int auiBufferSize);
            PacketAlignedBuffer();

            unsigned __int64 uiResultOffset;
            unsigned int uiBufferSize;
            void* pPacketBuffer;
            unsigned int uiDataRequestSize;
            unsigned int uiDataSize;
            void* pDataStart;
        };
    };
}

// src: PDB 1.10.155
class BSAudioDataSrcBase : public BSIntrusiveRefCounted
{
public:
    BSAudioDataSrcBase();

    virtual ~BSAudioDataSrcBase();
    virtual unsigned int GetStorageSize() const = 0;
    virtual unsigned int GetDurationMS() const = 0;
    virtual unsigned int GetDecayMS() const = 0;

    void SetAsSample() { uiFlags &= ~0x02000000; uiFlags |= 0x01000000; }
    void SetAsStream();
    void SetHasInteriorLoopData();
    bool QIsSample() const;
    bool QIsStream() const;
    bool QIsReady() const;
    bool QContainsInteriorLoopData() const;

    unsigned int uiFlags;
};

template <class T0, int I1>
class BSTSmallArray;

// src: PDB 1.10.155
template <class T0>
class BSAudioDataSrc : public BSAudioDataSrcBase
{
public:
    BSAudioDataSrc();

    virtual ~BSAudioDataSrc();

    static BSTSmallArray<BSResource::ID, 3> PlatformExtensionsA;

    BSTSmartPointer<BSResource::AsyncStream, BSTSmartPointerIntrusiveRefCount> spAsyncStream;
    BSExternalAudioIO::ExternalLoad* pExtPayload;
};

// src: PDB 1.10.155
struct _GUID
{
    unsigned long Data1;
    unsigned short Data2;
    unsigned short Data3;
    unsigned char Data4[8];
};

// The wave-format structures are byte-packed: the PDB gives tWAVEFORMATEX a size of 0x12 and XMA2WAVEFORMATEX
// its NumStreams at 0x12, which natural alignment cannot give.
#pragma pack(push, 1)

// src: PDB 1.10.155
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

// src: PDB 1.10.155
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

// src: PDB 1.10.155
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

#pragma pack(pop)

namespace RiffFile
{
    // src: PDB 1.10.155
    union XAudio2CompatibleFormat
    {
        WAVEFORMATEXTENSIBLE WavFmt;
        XMA2WAVEFORMATEX XMA2Fmt;
    };

    // src: PDB 1.10.155
    struct RiffMetaData
    {
        RiffMetaData(const RiffMetaData&);
        RiffMetaData(XAudio2CompatibleFormat& arFormatData);
        RiffMetaData& operator=(const RiffMetaData&);

        bool QValid() const { return (uiFlags & 1) != 0; }
        void SetValid(bool abValid);
        void SetBaseRiffRead();
        bool QBaseRiffRead() const;
        void SetFormatRead();
        bool QFormatRead() const;
        void SetFoundPCMLoop();
        bool QFoundPCMLoop() const;
        bool QIsXMA2() const;
        bool QIsxWMA() const;
        void SetNeedsEndian(bool abNeedsEndian);
        bool QNeedsEndian() const;
        bool QAudioDataNeedsEndian() const;

        XAudio2CompatibleFormat& rFormatData;
        BSTArray<unsigned int, BSTArrayHeapAllocator> CuePointsA;
        unsigned int uiDataIndex;
        unsigned int uiDataSize;
        unsigned int uiDPDSIndex;
        unsigned int uiDPDSPackets;
        unsigned int uiPCMLoopBegin;
        unsigned int uiPCMLoopEnd;
        unsigned int uiFlags;
    };

    void ScanRiff(void* apRawBuffer, unsigned int auiBufferSize, unsigned int auiFileOffset, RiffMetaData& arResults, unsigned int& aruiBytesParsed);
}

// src: PDB 1.10.155
class BSXAudio2DataSrc : public BSAudioDataSrc<BSXAudio2DataSrc>
{
public:
    enum AsyncOpenState
    {
        AOS_NONE = 0,
        AOS_READING_HEAD = 1,
        AOS_READING_TAIL = 2,
        AOS_FINISHED = 3,
        AOS_COUNT = 4
    };

    struct XAud2SoundBuffer
    {
        XAud2SoundBuffer();

        unsigned int uiSize;
        unsigned char* pbBuffer;
    };

    BSXAudio2DataSrc(const BSXAudio2DataSrc&);
    BSXAudio2DataSrc();
    BSXAudio2DataSrc& operator=(const BSXAudio2DataSrc&);

    virtual ~BSXAudio2DataSrc();
    virtual unsigned int GetStorageSize() const;
    virtual unsigned int GetDurationMS() const;
    virtual unsigned int GetDecayMS() const;

    static const unsigned int uiStreamBufferCountC;
    static const unsigned int uiStreamBufferSizeC;
    static const unsigned int uiStreamSizeC;

    bool InitWithExternalData(BSExternalAudioIO::ExternalLoad* apPayload);

    RiffFile::XAudio2CompatibleFormat XA2Format;
    RiffFile::RiffMetaData RiffData;
    BSResource::AsyncStream::PacketAlignedBuffer AsyncBuffer;
    unsigned int* pDPDSArray;
    XAud2SoundBuffer LeadBuff;
    AsyncOpenState eAsyncState;
};

// src: PC_PDB_2019 0x141af6b90
bool BSXAudio2DataSrc::InitWithExternalData(BSExternalAudioIO::ExternalLoad* apPayload)
{
    bool bResult = false; // Q14: the result returned at the single exit, kept for the bytes (the PDB lists no such local); the early-return form measured 275 B against 312 B
    pExtPayload = apPayload;

    if (apPayload && apPayload->pBuffer)
    {
        unsigned int uibytesParsed = 0;
        RiffFile::ScanRiff(apPayload->pBuffer, apPayload->uiBufferSize, 0, RiffData, uibytesParsed);
        bResult = RiffData.QValid();
        if (bResult)
        {
            unsigned char* pBuffer = static_cast<unsigned char*>(apPayload->pBuffer); // the payload buffer viewed as bytes, read again after the array allocation and the copy (written at each use it is 310 B against 312 B)

            if (0x161 == XA2Format.WavFmt.Format.wFormatTag) // WAVE_FORMAT_WMAUDIO2 (xWMA)
            {
                bResult = RiffData.uiDPDSPackets && XA2Format.WavFmt.Format.nBlockAlign &&
                    RiffData.uiDataSize / XA2Format.WavFmt.Format.nBlockAlign == RiffData.uiDPDSPackets;
                if (bResult)
                {
                    pDPDSArray = new unsigned int[RiffData.uiDPDSPackets];
                    memcpy_s(pDPDSArray, RiffData.uiDPDSPackets * sizeof(unsigned int),
                        pBuffer + RiffData.uiDPDSIndex, RiffData.uiDPDSPackets * sizeof(unsigned int));
                }
            }

            if (bResult)
            {
                LeadBuff.uiSize = RiffData.uiDataSize;
                LeadBuff.pbBuffer = pBuffer + RiffData.uiDataIndex;
                SetAsSample();
            }
        }
    }

    return bResult;
}
}   // namespace f4m_141af6b90

// @f4 0x141af6cc0
// BSXAudio2DataSrc::GetLoopPoints   bsxaudio2datasrc.cpp:443
namespace f4m_141af6cd0 {
// Reports a start/end range for the object depending on its type (+0x20): type 1 uses its explicit range when flag
// bit 3 (+0x90) is set, otherwise 0 to BSXAudio2DataSrc_GetTotalSamples; type 0x166 uses offset/length at +0x48. Real name unknown.

struct Ranged141af6cd0
{
    void GetRange(uint32_t& start, uint32_t& end);
    uint32_t BSXAudio2DataSrc_GetTotalSamples();

    bool HasExplicitRange() const { return (flags >> 3) & 1; }

    char unk00[0x20];
    uint16_t type;            // 20
    char unk22[0x48 - 0x22];
    uint32_t offset;          // 48
    uint32_t length;          // 4c
    char unk50[0x88 - 0x50];
    uint32_t rangeStart;      // 88
    uint32_t rangeEnd;        // 8c
    uint32_t flags;           // 90
};

void Ranged141af6cd0::GetRange(uint32_t& start, uint32_t& end)
{
    switch (type) {
    case 1:
        if (HasExplicitRange()) {
            start = rangeStart;
            end = rangeEnd;
        } else {
            start = 0;
            end = BSXAudio2DataSrc_GetTotalSamples();
        }
        break;
    case 0x166:
        start = offset;
        end = length + offset;
        break;
    }
}
}   // namespace f4m_141af6cd0

// @f4 0x141af6d30
// BSXAudio2DataSrc::GetTotalSamples   bsxaudio2datasrc.cpp:479
namespace f4m_141af6d40 {
struct AudioXmaFormat
{
    unsigned short formatTag;
    unsigned short channels;
    unsigned int samplesPerSecond;
    unsigned int averageBytesPerSecond;
    unsigned short blockAlign;
    unsigned short bitsPerSample;
    unsigned short extensionSize;
    unsigned short numStreams;
    unsigned int channelMask;
    unsigned int samplesEncoded;
};

class BSXAudio2DataSrc
{
public:
    unsigned int GetTotalSamples() const;

private:
    unsigned char audioSourceState[0x20];
    AudioXmaFormat format;
    unsigned char streamState[0x40];
    unsigned int audioBytes;
    unsigned int xmaBlockSize;
    unsigned int packetCount;
    unsigned char packetStreamState[0x38];
    const unsigned int* decodedPacketCumulativeBytes;
};

// src: PC_PDB_2019 0x141af6d40
unsigned int BSXAudio2DataSrc::GetTotalSamples() const
{
    unsigned int samples = 0;
    switch (format.formatTag) {
    case 0x166: // XMA2
        samples = format.samplesEncoded;
        break;
    case 0x161: // WMAudio2
        samples = decodedPacketCumulativeBytes[packetCount - 1] * 8 / (format.channels * format.bitsPerSample);
        break;
    case 0x1: // PCM
        samples = audioBytes / format.blockAlign;
        break;
    }
    return samples;
}
}   // namespace f4m_141af6d40

// @f4 0x141af6d90
// BSXAudio2DataSrc::GetPlayBegin   bsxaudio2datasrc.cpp:508
namespace f4m_141af6da0 {
// Reasoned: a typed value (16-bit type at 0x20); the payload at 0x40 for types 1, 0x161 and 0x166, else 0.
struct FUN_141af6da0_Value
{
    uint32_t BSXAudio2DataSrc_GetPlayBegin() const;

    uint8_t  unk00[0x20];
    uint16_t type;  // 0x20
    uint8_t  unk22[0x1e];
    uint32_t value; // 0x40
};

uint32_t FUN_141af6da0_Value::BSXAudio2DataSrc_GetPlayBegin() const
{
    switch (type)
    {
    case 1:
        return 0;
    case 0x161:
        return 0;
    case 0x166:
        return value;
    }
    return 0;
}
}   // namespace f4m_141af6da0

// @f4 0x141af6dc0
// BSXAudio2DataSrc::GetDataOffsetForSample   bsxaudio2datasrc.cpp:532
namespace f4m_141af6dd0 {
struct Object
{
    uint8_t unknown000[0x20];
    uint16_t type;
    uint16_t unknown022;
    uint8_t unknown024[0x8];
    uint16_t unknown02c;
    uint16_t unknown02e;
    uint8_t unknown030[0x54];
    uint32_t count;
    uint8_t unknown088[0x38];
    uint32_t* values;
};

uint32_t BSXAudio2DataSrc_GetDataOffsetForSample(Object* object, uint32_t value)
{
    uint32_t result = 0;
    switch (object->type)
    {
    case 1:
        result = object->unknown02c * value;
        break;
    case 0x161:
        {
            uint32_t scaled = (object->unknown02e * object->unknown022 >> 3) * value;
            uint32_t count = object->count - 1;
            uint32_t index = 0;
            if (count != 0)
            {
                uint32_t* current = object->values;
                do
                {
                    if (*current > scaled)
                        break;
                    ++index;
                    ++current;
                } while (index < count);
            }
            return index * object->unknown02c;
        }
    }
    return result;
}
}   // namespace f4m_141af6dd0

// @f4 0x141af6e30
// BSXAudio2DataSrc::GetSampleIndexForDataOffset   bsxaudio2datasrc.cpp:571
namespace f4m_141af6e40 {
struct XAudio2CompatibleFormat
{
    unsigned short wFormatTag;
    unsigned short nChannels;
    unsigned int nSamplesPerSec;
    unsigned int nAvgBytesPerSec;
    unsigned short nBlockAlign;
    unsigned short wBitsPerSample;
    unsigned short cbSize;
};

class BSXAudio2DataSrc
{
public:
    unsigned int GetSampleIndexForDataOffset(unsigned int auiDataOffset) const;

private:
    unsigned char pad00[0x20];
    XAudio2CompatibleFormat XA2Format;
    unsigned char pad34[0xc0 - 0x20 - 0x14];
    unsigned int* pDPDSArray;
};

// src: PC_PDB_2019 0x141af6e40
unsigned int BSXAudio2DataSrc::GetSampleIndexForDataOffset(unsigned int auiDataOffset) const
{
    unsigned int result = 0;

    switch (XA2Format.wFormatTag)
    {
    case 1:
        result = auiDataOffset / (unsigned int)XA2Format.nBlockAlign;
        break;

    case 0x161:
    {
        int bytesPerBlock = (XA2Format.nChannels * XA2Format.wBitsPerSample) >> 3;
        unsigned int block = auiDataOffset / (unsigned int)XA2Format.nBlockAlign;
        if (block != 0)
            result = pDPDSArray[block - 1];
        result = result / bytesPerBlock;
        break;
    }
    }

    return result;
}
}   // namespace f4m_141af6e40

// @f4 0x141af6ea0
// BSXAudio2DataSrc::SamplesToMilliseconds   bsxaudio2datasrc.cpp:604
namespace f4m_141af6eb0 {
struct Format_141af6eb0 {
    char unk00[0x24];
    unsigned int rate;  // 24
};

// src: reasoned; converts a sample count to milliseconds at the format rate. Name unknown.
unsigned int BSXAudio2DataSrc_SamplesToMilliseconds(void* format, unsigned int samples)
{
    return (unsigned int)(1000.0f / (float)static_cast<Format_141af6eb0*>(format)->rate * (float)samples);
}
}   // namespace f4m_141af6eb0

// @f4 0x141af6ee0
// BSXAudio2DataSrc::MillisecondsToSamples   bsxaudio2datasrc.cpp:615
namespace f4m_141af6ef0 {
extern float fSecondsPerMillisecondC;

// Stand-in for the owning object: the value used as scale is at offset 0x24.
struct ScaleOwner {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0C;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1C;
    uint32_t unk20;
    uint32_t unk24;

    int64_t BSXAudio2DataSrc_MillisecondsToSamples(uint32_t a2);
};

int64_t ScaleOwner::BSXAudio2DataSrc_MillisecondsToSamples(uint32_t a2) {
    return (int64_t)(unk24 * fSecondsPerMillisecondC * a2);
}
}   // namespace f4m_141af6ef0

// @f4 0x141af6f10
// BSXAudio2DataSrc::AlignForFormat   bsxaudio2datasrc.cpp:625
namespace f4m_141af6f20 {
struct Object
{
    uint8_t unknown000[0x20];
    uint16_t unknown020;
};

void BSXAudio2DataSrc_AlignForFormat(Object* object, uint32_t* value, bool roundUp)
{
    uint32_t alignment = 0;
    switch (object->unknown020)
    {
    case 1:
    case 0x161:
        alignment = 0;
        break;
    case 0x166:
        alignment = 0x80;
        break;
    default:
        return;
    }

    if (alignment != 0)
    {
        uint32_t aligned = *value - (*value & (alignment - 1));
        if (roundUp)
        {
            aligned += alignment;
        }
        *value = aligned;
    }
}
}   // namespace f4m_141af6f20

// @f4 0x141af6f50
// BSXAudio2DataSrc::StartReadFromStream   bsxaudio2datasrc.cpp:652
namespace f4m_141af6f60 {
extern "C" unsigned tls_index;
extern __declspec(thread) int etMemContextS;

struct Marker
{
    int saved;
    Marker(int tag) : saved(etMemContextS) { etMemContextS = tag; }
};

namespace BSResource
{
    struct AsyncStream
    {
        struct PacketAlignedBuffer
        {
            unsigned __int64 uiResultOffset;
            unsigned int uiBufferSize;
            void *pPacketBuffer;
            unsigned int uiDataRequestSize;
            unsigned int uiDataSize;
            void *pDataStart;
        };

        virtual ~AsyncStream();
        virtual int DoOpen();
        virtual void DoClose();
        virtual unsigned __int64 DoGetKey();
        virtual int DoGetInfo(void*);
        virtual void DoClone(void*);
        virtual int DoStartRead(void*, unsigned __int64, unsigned __int64);
        virtual int DoStartPacketAlignedBufferedRead(PacketAlignedBuffer* aBuffer, unsigned __int64 aSize, unsigned __int64 aOffset);
        virtual int DoStartWrite(const void*, unsigned __int64, unsigned __int64);
        virtual int DoTruncate(unsigned __int64);
        virtual int DoPrefetchAt(unsigned __int64, unsigned __int64, unsigned int);
        virtual int DoWait(unsigned __int64* aBytesRead, bool abFlag);

        unsigned int uiTotalSize;
        unsigned int uiFlags;
        unsigned int uiMinPacketSize;
    };
}

namespace RiffFile
{
    struct WaveFmt
    {
        unsigned short wFormatTag;
        unsigned short nChannels;
        unsigned int nSamplesPerSec;
        unsigned int nAvgBytesPerSec;
        unsigned short nBlockAlign;
        unsigned short wBitsPerSample;
        unsigned short cbSize;
    };

    union XAudio2CompatibleFormat
    {
        WaveFmt Format;
        unsigned char pad[56];
    };

    struct RiffMetaData
    {
        void* rFormatData;
        void* cuePoints[3];
        unsigned int uiDataIndex;
        unsigned int uiDataSize;
    };
}

class BSXAudio2DataSrc
{
public:
    struct StreamPacket
    {
        unsigned int uiRefCount;
        unsigned int uiPlaybackBufferUtilization;
        unsigned int uiDataOffset;
        unsigned int uiFlags;
        unsigned int uiReleasesQueued;
        unsigned int uiSubmitOrdinal;
        unsigned int pDPDSPackets[70];
        unsigned char pPlaybackBuffer[65536];
        BSResource::AsyncStream::PacketAlignedBuffer AlignedReadBuffer;
    };

    bool StartReadFromStream(StreamPacket& arPacket);

    void* vtable;
    unsigned int uiFlags;
    unsigned int padC;
    BSResource::AsyncStream* spAsyncStream;
    void* pExtPayload;
    RiffFile::XAudio2CompatibleFormat XA2Format;
    RiffFile::RiffMetaData RiffData;
};

// src: PC_PDB_2019 0x141af6f60
bool BSXAudio2DataSrc::StartReadFromStream(StreamPacket& arPacket)
{
    Marker marker(0x30);

    unsigned int v6 = this->RiffData.uiDataIndex + arPacket.uiDataOffset;
    unsigned __int64 v8 = arPacket.AlignedReadBuffer.uiBufferSize - 2 * this->spAsyncStream->uiMinPacketSize;
    v8 -= v8 % this->XA2Format.Format.nBlockAlign;
    unsigned __int64 v7 = this->RiffData.uiDataSize - arPacket.uiDataOffset;
    if (v8 < v7)
    {
        v7 = v8;
    }
    arPacket.uiPlaybackBufferUtilization = (unsigned int)v7;

    unsigned __int64 bytesRead;
    Marker waitMarker(0x30);
    int err = this->spAsyncStream->DoWait(&bytesRead, false);
    etMemContextS = waitMarker.saved;

    if (err == 0)
    {
        BSResource::AsyncStream* pPtr = this->spAsyncStream;
        if ((pPtr->uiFlags & 1) == 0 && pPtr->DoStartPacketAlignedBufferedRead(&arPacket.AlignedReadBuffer, v7, v6) == 0)
        {
            etMemContextS = marker.saved;
            return true;
        }
    }

    etMemContextS = marker.saved;
    return false;
}
}   // namespace f4m_141af6f60

// @f4 0x141af7040
// BSXAudio2DataSrc::TestReadFromStream   bsxaudio2datasrc.cpp:677
namespace f4m_141af7050 {
struct Local8;
struct Object;
class Type2_10;

struct Local8
{
	char pad00[0x8];
};

struct Object
{
	char pad00[0x10];
	Type2_10* p10;
};

class Type2_10
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual unsigned int V11(void*, unsigned int);
};

extern __declspec(thread) unsigned int etMemContextS;

unsigned char BSXAudio2DataSrc_TestReadFromStream(Object* apThis)
{
	Local8 kLocal8;
	unsigned int v0 = etMemContextS;
	etMemContextS = 0x30;
	unsigned int r0 = apThis->p10->V11(&kLocal8, 0);
	etMemContextS = v0;
	return !(unsigned int)r0;
}
}   // namespace f4m_141af7050

// @f4 0x141af70a0
// BSXAudio2DataSrc::IsLastStreamPacket   bsxaudio2datasrc.cpp:689
namespace f4m_141af70b0 {
// src: reasoned; a range (count at +4, start at +8)
struct Range_141af70b0 {
    unsigned int unk00;  // 00
    unsigned int count;  // 04
    unsigned int start;  // 08
};

struct Buffer_141af70b0 {
    char unk00[0x10];
    void* data;          // 10
    char unk18[0x64];
    unsigned int limit;  // 7c
};

// src: reasoned; true when the buffer has data and the range ends at or past the limit. Name unknown.
bool BSXAudio2DataSrc_IsLastStreamPacket(const Buffer_141af70b0* buffer, const Range_141af70b0* range)
{
    return buffer->data && range->start + range->count >= buffer->limit;
}
}   // namespace f4m_141af70b0

// @f4 0x141af70c0
// BSXAudio2StreamState::OnPacketReady   bsxaudio2datasrc.cpp:943
namespace f4m_141af70d0 {
extern "C" void BSTEventSource_Notify(void* self, void* arg);

struct Cls_141af70d0 {
    uint8_t unk00[8];
    uint8_t unk08[0x78];
    uint32_t unk80;
    uint8_t unk84[4];
    uint32_t unk88;
    uint32_t unk8c;
    volatile long refCount;
    uint8_t unk94;
};

struct Cls_141af70d0_arg {
    uint8_t unk00[4];
    uint32_t unk04;
    uint8_t unk08[0xc];
    uint32_t unk14;
};

extern "C" void BSXAudio2StreamState_OnPacketReady(Cls_141af70d0* self, Cls_141af70d0_arg* arg)
{
    _InterlockedIncrement(&self->refCount);
    uint32_t eax = static_cast<uint32_t>(self->refCount);
    arg->unk14 = eax;
    struct Local {
        Cls_141af70d0_arg* ptr;
        uint32_t count;
    } local;
    local.ptr = arg;
    local.count = 1;
    BSTEventSource_Notify(&self->unk08, &local);
    uint32_t edx = self->unk80;
    uint32_t ecx = arg->unk04 + edx;
    if (self->unk94 == 0) {
        uint32_t eax2 = self->unk88;
        if (edx <= eax2 && ecx > eax2) {
            self->unk94 = 1;
        }
    }
    if (self->unk94 == 1) {
        uint32_t eax3 = self->unk8c;
        if (edx < eax3 && ecx >= eax3) {
            self->unk80 = self->unk88;
            return;
        }
    }
    self->unk80 = ecx;
}
}   // namespace f4m_141af70d0

// @f4 0x141af7170
// BSXAudio2StreamState::BSXAudio2StreamState   bsxaudio2datasrc.cpp:820
namespace f4m_141af7180 {
struct SoundBuffer;
extern SoundBuffer *BSXAudio2DataSrc_GetStreamPacket();
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator *);
extern void BSTArrayBase_ctor(BSTArrayBase *);

struct AudioQueue {
  BSTArrayHeapAllocator allocator;
  BSTArrayBase entries;
  AudioQueue() {
    BSTArrayHeapAllocator_ctor(&allocator);
    BSTArrayBase_ctor(&entries);
  }
};

enum WaveEncoding { Pcm = 1, Wma = 0x161, Xma2 = 0x166 };

struct WaveData {
  char resource[0x20];
  unsigned short format, channels;
  unsigned sampleRate, bytesPerSecond;
  unsigned short blockAlign, bitsPerSample;
  char extendedFormat[0x18];
  unsigned xmaLoopBegin, xmaLoopLength;
  char sampleInfo[0x2c];
  unsigned dataSize;
  unsigned packetPosition, packets;
  unsigned loopBegin, loopEnd, flags;
  char streamInfo[0x2c];
  const unsigned *packetEnds;

  bool hasLoop() const { return ((flags >> 3) & 1) != 0; }
  void loop(unsigned &begin, unsigned &end) const {
    end = begin = 0;
    switch (format) {
    case Pcm:
      if (hasLoop()) {
        begin = loopBegin;
        end = loopEnd;
      } else {
        begin = 0;
        end = dataSize / blockAlign;
      }
      break;
    case Xma2:
      begin = xmaLoopBegin;
      end = begin + xmaLoopLength;
      break;
    }
  }

  unsigned byteOffset(unsigned sample) const {
    unsigned result = 0;
    switch (format) {
    case Pcm:
      result = sample * blockAlign;
      break;
    case Wma: {
      const unsigned offset = sample * ((bitsPerSample * channels) >> 3);
      unsigned i = 0;
      while (i < packets - 1 && packetEnds[i] <= offset)
        ++i;
      result = i * blockAlign;
      break;
    }
    }
    return result;
  }
};

struct StreamEvents {
  struct LockState {
    volatile BSSpinLock lock;
    LockState() {
      lock.owningThread = 0;
      lock.lockCount = 0;
    }
  };
  LockState state;
  AudioQueue listeners, pendingAdds, pendingRemovals;
  bool notifying;
  StreamEvents() : notifying(false) {}
};

// src: the XAudio2 game sound constructs and retains this stream data source.
struct BSXAudio2DataSrc {
  unsigned refs;
  StreamEvents events;
  SoundBuffer *buffers[3];
  WaveData *wave;
  unsigned streamOffset, packetIndex, loopStart, loopEnd, bytesRead;
  unsigned char current, previous, finished, enabled;

  BSXAudio2DataSrc(WaveData *source, bool useLoop);
};

BSXAudio2DataSrc::BSXAudio2DataSrc(WaveData *source, bool useLoop)
    : refs(0), wave(source), streamOffset(0), packetIndex(-1), loopStart(-1),
      loopEnd(-1), bytesRead(0), current(0), previous(255), finished(0),
      enabled(1) {
  for (unsigned i = 0; i < 3; ++i)
    buffers[i] = BSXAudio2DataSrc_GetStreamPacket();
  if (useLoop) {
    unsigned begin, end;
    wave->loop(begin, end);
    loopStart = wave->byteOffset(begin);
    loopEnd = wave->byteOffset(end);
  }
}
}   // namespace f4m_141af7180

// @f4 0x141af7380
// BSXAudio2StreamState::~BSXAudio2StreamState   bsxaudio2datasrc.cpp:835
namespace f4m_141af7390 {
extern __declspec(thread) uint32_t etMemContextS;

struct ContextSave {
    explicit ContextSave(uint32_t context) : old(etMemContextS) { etMemContextS = context; }
    void Restore() { etMemContextS = old; }
    uint32_t old;
};

class Provider {
public:
    virtual void Unused00();
    virtual void Unused01();
    virtual void Unused02();
    virtual void Unused03();
    virtual void Unused04();
    virtual void Unused05();
    virtual void Unused06();
    virtual void Unused07();
    virtual void Unused08();
    virtual void Unused09();
    virtual void Unused0A();
    virtual int Fetch(void* out, int flags);
};

struct ProviderHolder {
    uint64_t unk00;
    uint64_t unk08;
    Provider* provider;
};

struct Counter {
    long refs;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t flags;
    uint32_t count;
};

void BSXAudio2DataSrc_ReleaseStreamPacket(Counter* counter);

class BaseState {
public:
    void BSTEventSource_dtor();
    uint64_t unk00;
};

class StateOwner {
public:
    void BSXAudio2StreamState_dtor();

    uint64_t unk00;
    BaseState base;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    Counter* counters[3];
    ProviderHolder* holder;
    uint64_t unk80;
    uint64_t unk88;
    uint32_t unk90;
    uint8_t unk94;
    int8_t slot;
};

void StateOwner::BSXAudio2StreamState_dtor()
{
    if (slot >= 0) {
        ProviderHolder* source = holder;
        ContextSave context(0x30);
        uint32_t scratch;
        int result = source->provider->Fetch(&scratch, 0);
        context.Restore();
        if (result == 0) {
            _InterlockedDecrement(&counters[slot]->refs);
            slot = -1;
        }
    }
    Counter** it = counters;
    Counter** end = it + 3;
    while (it != end) {
        Counter* counter = *it;
        uint32_t count = counter->count;
        if (count) {
            uint64_t n = count;
            do {
                _InterlockedDecrement(&counter->refs);
                _InterlockedDecrement((long*)&counter->count);
                --n;
            } while (n);
            if (counter->refs == 0)
                counter->flags &= 0xfffffffd;
        }
        BSXAudio2DataSrc_ReleaseStreamPacket(counter);
        ++it;
    }
    base.BSTEventSource_dtor();
}
}   // namespace f4m_141af7390

// @f4 0x141af7450
// BSXAudio2StreamState::GetActivePacketCount   bsxaudio2datasrc.cpp:1011
namespace f4m_141af7460 {
struct Cls_141af7460 {
    uint8_t unk00[0x60];
    uint8_t unk60[0x18];
};

struct Elem_141af7460 {
    uint8_t unk00[0xc];
    uint32_t flags;
};

extern "C" uint32_t BSXAudio2StreamState_GetActivePacketCount(Cls_141af7460* self)
{
    uint8_t* begin = self->unk60;
    uint8_t* end = begin + 0x18;
    uint32_t count = 0;
    if (begin != end) {
        do {
            Elem_141af7460* elem = *reinterpret_cast<Elem_141af7460**>(begin);
            uint32_t v = elem->flags;
            v = v >> 1;
            if (static_cast<uint8_t>(v) & 1) {
                ++count;
            }
            begin += 8;
        } while (begin != end);
    }
    return count;
}
}   // namespace f4m_141af7460

// @f4 0x141af7610
// BSXAudio2StreamState::RegisterForStreamEvents   bsxaudio2datasrc.cpp:997
namespace f4m_141af7620 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTEventSource_RegisterSink(void*);

void BSXAudio2StreamState_RegisterForStreamEvents(Object* apArg1)
{
    BSTEventSource_RegisterSink(&apArg1->m8);
}
}   // namespace f4m_141af7620

// @f4 0x141af7620
// BSXAudio2StreamState::UnregisterForStreamEvents   bsxaudio2datasrc.cpp:1004
namespace f4m_141af7630 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTEventSource_UnregisterSink(void*);

void BSXAudio2StreamState_UnregisterForStreamEvents(Object* apArg1)
{
    BSTEventSource_UnregisterSink(&apArg1->m8);
}
}   // namespace f4m_141af7630

// @f4 0x141af7630
// BSXAudio2StreamState::Update   bsxaudio2datasrc.cpp:852
namespace f4m_141af7640 {
struct AudioBuffer {
  long users;
  unsigned length, offset, flags;
  long completed;
  char bufferState[0x11c];
  unsigned char data[0x10000];
  char ioState[0x20];
  unsigned char *samples;
};
struct BufferEvent {
  AudioBuffer *buffer;
  unsigned kind;
};
struct EventQueue {
  char queueState[0x58];
};
void BSTEventSource_Notify(EventQueue *, const BufferEvent &);
struct StreamIO {
  struct Methods {
    void *base[11];
    int (*poll)(StreamIO *, unsigned *, bool);
  } *methods;
};
struct AudioStream {
  void *streamState[2];
  StreamIO *io;
  char format[0x14];
  unsigned short blockAlign;
  char waveState[0x4e];
  unsigned length;
  char sampleInfo[0x48];
  unsigned memoryLength;
  const unsigned char *memory;
};
extern __declspec(thread) unsigned etMemContextS;
struct BufferPump {
  void *engine;
  EventQueue events;
  AudioBuffer *buffers[3];
  AudioStream *stream;
  unsigned position;
  int seekPosition;
  unsigned loopStart, loopEnd, sequence;
  bool loop;
  signed char active;
  bool refillFromMemory, stopping;
};
void BSXAudio2StreamState_OnPacketReady(BufferPump *, AudioBuffer *);
bool BSXAudio2DataSrc_StartReadFromStream(AudioStream *, AudioBuffer *);
// src: the three streaming buffers, completion callbacks and queued audio reads
void UpdateAudioStreamBuffers(BufferPump *pump) {
  if (pump->active >= 0) {
    AudioStream *stream = pump->stream;
    unsigned saved = etMemContextS;
    etMemContextS = 0x30;
    unsigned read;
    int status = stream->io->methods->poll(stream->io, &read, false);
    etMemContextS = saved;
    if (status == 0) {
      AudioBuffer *b = pump->buffers[pump->active];
      if (!pump->stopping && !pump->refillFromMemory && pump->seekPosition < 0)
        BSXAudio2StreamState_OnPacketReady(pump, b);
      _InterlockedDecrement(&b->users);
      pump->active = -1;
    }
  }
  for (AudioBuffer *b : pump->buffers) {
    unsigned completed = b->completed;
    if (completed) {
      size_t left = completed;
      do {
        _InterlockedDecrement(&b->users);
        _InterlockedDecrement(&b->completed);
      } while (--left);
      if (!b->users) {
        b->flags &= ~2u;
        BufferEvent event = {b, 2};
        BSTEventSource_Notify(&pump->events, event);
      }
    }
  }
  if (pump->refillFromMemory) {
    if (pump->active >= 0)
      return;
    pump->position = 0;
    pump->refillFromMemory = false;
    const unsigned char *source = pump->stream->memory;
    unsigned length = pump->stream->memoryLength;
    unsigned chunk = 0x10000 - 0x10000u % pump->stream->blockAlign;
    for (AudioBuffer *b : pump->buffers) {
      if (!b->users && pump->position < length) {
        unsigned available = length - pump->position;
        unsigned count = chunk < available ? chunk : available;
        b->length = count;
        memcpy_s(b->data, sizeof(b->data), source + pump->position, count);
        b->samples = b->data;
        b->offset = pump->position;
        BSXAudio2StreamState_OnPacketReady(pump, b);
      }
    }
  } else if (!pump->stopping) {
    for (unsigned i = 0; pump->active < 0 && i < 3; ++i) {
      AudioBuffer *b = pump->buffers[i];
      unsigned offset = pump->seekPosition < 0
                            ? pump->position
                            : static_cast<unsigned>(pump->seekPosition);
      if (!b->users && offset < pump->stream->length) {
        b->offset = offset;
        if (BSXAudio2DataSrc_StartReadFromStream(pump->stream, b)) {
          BufferEvent event = {b, 0};
          BSTEventSource_Notify(&pump->events, event);
          if (pump->seekPosition >= 0) {
            pump->position = offset;
            pump->seekPosition = -1;
          }
          pump->active = static_cast<signed char>(i);
          _InterlockedIncrement(&b->users);
        }
      }
    }
  }
}
}   // namespace f4m_141af7640

// @f4 0x141af78e0
// BSXAudio2StreamState::ResetStream   bsxaudio2datasrc.cpp:969
namespace f4m_141af78f0 {
// src: reasoned layout from this function
struct Voice_141af78f0 {
    char unk00[0x84];
    int index;        // 84
    char unk88[0xe];
    bool pending;     // 96
};

// src: reasoned; marks the voice pending with no index. Name unknown.
void BSXAudio2StreamState_ResetStream(Voice_141af78f0* voice)
{
    voice->pending = true;
    voice->index = -1;
}
}   // namespace f4m_141af78f0

// @f4 0x141af7900
// BSXAudio2StreamState::Seek   bsxaudio2datasrc.cpp:977
namespace f4m_141af7910 {
struct Item
{
    uint8_t unknown000[0xc];
    uint32_t flags;
};

struct Source
{
    uint8_t unknown000[0x7c];
    uint32_t count;
};

class Container
{
public:
    void BSXAudio2StreamState_Seek(uint32_t index);

    uint8_t unknown000[0x60];
    Item* items[3];
    Source* source;
    uint8_t unknown080[0x4];
    uint32_t selectedIndex;
    uint8_t unknown088[0xe];
    uint8_t unknown096;
};

void Container::BSXAudio2StreamState_Seek(uint32_t index)
{
    if (index >= source->count)
        return;
    Item** begin = items;
    selectedIndex = index;
    unknown096 = 0;
    Item** end = begin + 3;
    for (; begin != end; ++begin)
        (*begin)->flags &= ~1u;
}
}   // namespace f4m_141af7910

// @f4 0x141af7950
// `anonymous namespace'::TrackInstance   bsxaudio2datasrc.cpp:49
namespace f4m_141af7960 {
// Does nothing (an empty override or callback).
void TrackInstance_f()
{
}
}   // namespace f4m_141af7960

// @f4 0x141af7960
// <lambda_7e3a8f9ce4d72acc75b6f236fac9b3b1>::operator()   bsxaudio2datasrc.cpp:82
namespace f4m_141af7970 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(void* manager, int* state);

inline void Free_141af7970(void* memory)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    ((MemoryManager*)&DAT_1438cc980)->Deallocate(memory, false);
}

struct Block_141af7970
{
    char pad00[0x10];
    void* data;     // 0x10
};

void lambda_7e3a8f9c_op_call(void* a, void* b, Block_141af7970* block)
{
    void* data = block->data;
    Free_141af7970(data);
    Free_141af7970(block);
}
}   // namespace f4m_141af7970

// @f4 0x141af7a40
// BSCRC32::CRC<BSXAudio2DataSrc const *>   bscrc32.h:107
namespace f4m_141af7a50 {
extern "C" {
void BSCRC32_GenerateCRC(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *value, seed);
    return hash;
}
}   // namespace f4m_141af7a50

// @f4 0x141af7a60
// BSCRC32::CRC<BSXAudio2DataSrc const *>   bscrc32.h:96
namespace f4m_141af7a70 {
void BSCRC32_GenerateCRC(uint32_t*,const void*,uint32_t);

// Scales the value the source points at and returns the result.
uint32_t BSCRC32_CRC_2(uint64_t* source, uint32_t scale, uint32_t count)
{
    uint32_t value;
    BSCRC32_GenerateCRC(&value, (const void*)(*source), scale);
    return value;
}
}   // namespace f4m_141af7a70

// @f4 0x141af7aa0
// BSTScatterTableKernel<BSTScatterTableTraits<BSXAudio2DataSrc const *,BSResource::AsyncStream::PacketAlignedBuffer *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSXAudio2DataSrc co   bstscattertable.h:606
namespace f4m_141af7ab0 {
// Bucket of a scatter table keyed by an 8-byte value.
struct ScatterTableEntry64 {
    uint64_t key;
    uint64_t value;
    ScatterTableEntry64* next;
};

// Scatter table header; the entry storage is passed separately.
struct ScatterTable64 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    ScatterTableEntry64* sentinel;
};

// src: reasoned name; BSTScatterTable-style remove: unlinks the entry with the key from its chain.
bool ScatterTable64_Remove_141af7ab0(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t hash, const uint64_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry64* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry64* prev = 0;
            do {
                if (entry->key == *key) {
                    ScatterTableEntry64* next = entry->next;
                    removed = true;
                    if (next == table->sentinel) {
                        if (prev) {
                            prev->next = table->sentinel;
                        }
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(ScatterTableEntry64), next, sizeof(ScatterTableEntry64));
                        next->next = 0;
                    }
                    ++table->freeCount;
                } else {
                    prev = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_141af7ab0

// @f4 0x141af7c60
// Find<BSTEventSink<BSXAudio2StreamEvent> *,ArrayEqualFunctor<BSTEventSink<BSXAudio2StreamEvent> *,BSTEventSink<BSXAudio2StreamEvent> *>,BSTArrayHeapAllocator,BSTEventSink<BSXAudio2StreamEvent> *>   bstarrayalg.h:197
namespace f4m_141af7c70 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_f(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_141af7c70

// @f4 0x141af7cb0
// Find<BSTEventSink<BSXAudio2StreamEvent> *,BSTArrayHeapAllocator,BSTEventSink<BSXAudio2StreamEvent> *>   bstarrayalg.h:220
namespace f4m_141af7cc0 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_2(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_141af7cc0

// @f4 0x141af7d00
// FindFirstGreaterEqualSorted<BSXAudio2DataSrc::StreamPacket *,<lambda_a15649cd3bd64d96caa58509ada9ff45>,BSScrapArrayAllocator,BSXAudio2DataSrc::StreamPacket *>   bstarrayalg.inl:262
namespace f4m_141af7d10 {
struct SortedRecord {
    std::aligned_storage<0x14, 4>::type recordState;
    uint32_t key;
};

struct SortedRecords {
    void* allocator;
    SortedRecord** entries;
    uint32_t capacity;
    uint32_t allocatorState;
    int32_t count;
    int32_t FindFirstGreaterEqualSorted_f(SortedRecord* const& target) const;
};

int32_t SortedRecords::FindFirstGreaterEqualSorted_f(SortedRecord* const& target) const
{
    int32_t found = -1;
    int32_t lower = 0;
    if (count) {
        int32_t upper = count - 1;
        while (lower <= upper) {
            if (found != -1)
                return found;
            int32_t middle = lower + ((upper - lower) >> 1);
            int32_t order = static_cast<int32_t>(target->key - entries[static_cast<uint32_t>(middle)]->key);
            if (order > 0)
                lower = middle + 1;
            else if (order < 0)
                upper = middle - 1;
            else
                found = middle;
        }
        if (found != -1)
            return found;
    }
    return lower;
}
}   // namespace f4m_141af7d10

// @f4 0x141af7d90
// FindFirstGreaterEqualSorted<BSXAudio2DataSrc::StreamPacket *,<lambda_a15649cd3bd64d96caa58509ada9ff45>,BSScrapArrayAllocator,BSXAudio2DataSrc::StreamPacket *>   bstarrayalg.inl:210
namespace f4m_141af7da0 {
// src: PC_PDB_2019 0x141af7da0
struct BSIntrusiveRefCounted
{
    unsigned int uiRefCount; // src: reasoned name for the intrusive reference count
};

// src: PC_PDB_2019 0x141af7da0
class BSXAudio2DataSrc
{
public:
    struct StreamPacket : BSIntrusiveRefCounted
    {
        unsigned int uiPlaybackBufferUtilization;
        unsigned int uiDataOffset;
        unsigned int uiFlags;
        unsigned int uiReleasesQueued;
        unsigned int uiSubmitOrdinal;
    };
};

// src: PC_PDB_2019 0x141af7da0
struct lambda_a15649cd3bd64d96caa58509ada9ff45
{
    int operator()(const BSXAudio2DataSrc::StreamPacket* packet,
                   const BSXAudio2DataSrc::StreamPacket* value) const
    {
        return static_cast<int>(value->uiSubmitOrdinal - packet->uiSubmitOrdinal);
    }
};

template <class T, class Compare, class Allocator, class Value>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray,
                                         const Value& arValue,
                                         const Compare& arFunctor,
                                         bool& arbFoundExact);

// src: PC_PDB_2019 0x141af7da0
template <>
unsigned int FindFirstGreaterEqualSorted(
    const BSTArray<BSXAudio2DataSrc::StreamPacket*, BSScrapArrayAllocator>& arArray,
    BSXAudio2DataSrc::StreamPacket* const& arValue,
    const lambda_a15649cd3bd64d96caa58509ada9ff45& arFunctor,
    bool& arbFoundExact)
{
    arbFoundExact = false;
    const auto count = arArray.size;
    const int noMatch = -1;
    int found = noMatch;
    unsigned int insertionPoint;
    if (count != 0) {
        int upper = static_cast<int>(count - 1);
        if (upper >= 0) {
            int lower = 0;
            do {
                if (found != noMatch) {
                    return static_cast<unsigned int>(found);
                }
                const auto items = static_cast<BSXAudio2DataSrc::StreamPacket* const*>(arArray.data);
                const unsigned int middle = lower + ((upper - lower) >> 1);
                const int order = arFunctor(items[middle], arValue);
                if (order > 0) {
                    lower = middle + 1;
                } else if (order < 0) {
                    upper = middle - 1;
                } else {
                    found = middle;
                    arbFoundExact = true;
                }
            } while (lower <= upper);
            if (found != noMatch) {
                return static_cast<unsigned int>(found);
            }
            insertionPoint = static_cast<unsigned int>(lower);
        } else {
            insertionPoint = 0;
        }
    } else {
        insertionPoint = 0;
    }
    return insertionPoint;
}
}   // namespace f4m_141af7da0

// @f4 0x141af7e30
// BSTArray<BSResource::ID,BSTSmallArrayHeapAllocator<36> >::ForEach<BSAudioDataSrc<BSXAudio2DataSrc>::AsyncStreamFinder>   bstarray.h:688
namespace f4m_141af7e40 {
namespace BSContainer {
    enum ForEachResult {
        Stop,
        Continue
    };
}

// src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* apCurrent) : pCurrent(apCurrent) {}

    bool operator!=(const BSTArrayIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    T& operator*() const { return *pCurrent; }
    BSTArrayIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

private:
    T* pCurrent;
};

// A heap block with room for N bytes in place: the top bit of the capacity word says the data is the local buffer.
// src: PC_PDB_2019 (class name)
template <unsigned int N>
class BSTSmallArrayHeapAllocator {
public:
    enum {
        kLocal = 0x80000000
    };

    void* GetData() const { return (uiCapacity & kLocal) ? const_cast<char*>(kLocalData) : pHeapData; }

    unsigned int uiCapacity;
    union {
        void* pHeapData;
        char kLocalData[N];
    };
};

// src: PC_PDB_2019 (class and member names)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayIterator<const T> begin() const
    {
        return BSTArrayIterator<const T>(size == 0 ? 0 : static_cast<const T*>(this->GetData()));
    }
    BSTArrayIterator<const T> end() const
    {
        return BSTArrayIterator<const T>(size == 0 ? 0 : static_cast<const T*>(this->GetData()) + size);
    }

    template <class F>
    BSContainer::ForEachResult ForEach(F& functor) const;
};

namespace BSResource {
    enum ErrorCode {
        RE_NONE = 0
    };

    // src: PC_PDB_2019 (class and member names).  Reasoned fields: file name and extension hashes.
    struct FileID {
        FileID(unsigned int auiFile, unsigned int auiExt);

        unsigned int uiFile;
        unsigned int uiExt;
    };

    // src: PC_PDB_2019 (class and member names)
    struct ID : public FileID {
        ID(unsigned int auiFile, unsigned int auiExt, unsigned int auiDir) : FileID(auiFile, auiExt), uiDir(auiDir) {}

        unsigned int uiDir;
    };

    class AsyncStream;
}

// src: PC_PDB_2019 (class names)
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager>
class BSTSmartPointer {
public:
    T* pPtr;
};

namespace BSResource {
    ErrorCode GetAsyncStream(const ID& arID, BSTSmartPointer<AsyncStream, BSTSmartPointerIntrusiveRefCount>& arspStream);
}

class BSXAudio2DataSrc;

// src: PC_PDB_2019 (class names)
template <class T>
class BSAudioDataSrc {
public:
    // Opens the first of a sound's candidate files that exists.  src: PC_PDB_2019 (class name).  Reasoned fields.
    class AsyncStreamFinder {
    public:
        BSContainer::ForEachResult operator()(const BSResource::ID& arID)
        {
            BSContainer::ForEachResult result = BSContainer::Continue;
            const BSResource::ID kCandidate(pBaseID->uiFile, arID.uiExt, pBaseID->uiDir);
            eResult = BSResource::GetAsyncStream(kCandidate, rspStream);
            if (eResult == BSResource::RE_NONE && rspStream.pPtr) {
                uiFoundExt = arID.uiExt;
                result = BSContainer::Stop;
            }
            return result;
        }

        BSResource::ErrorCode eResult;
        const BSResource::ID* pBaseID;
        BSTSmartPointer<BSResource::AsyncStream, BSTSmartPointerIntrusiveRefCount>& rspStream;
        unsigned int uiFoundExt;
    };
};

// src: PC_PDB_2019 0x141af7e40
template <class T, class Allocator>
template <class F>
BSContainer::ForEachResult BSTArray<T, Allocator>::ForEach(F& functor) const
{
    BSContainer::ForEachResult result = BSContainer::Continue;
    auto current = begin();
    const auto last = end();
    while (current != last) {
        result = functor(*current);
        if (result != BSContainer::Continue) {
            break;
        }
        ++current;
    }
    return result;
}

template BSContainer::ForEachResult BSTArray<BSResource::ID, BSTSmallArrayHeapAllocator<36> >::ForEach(
    BSAudioDataSrc<BSXAudio2DataSrc>::AsyncStreamFinder&) const;
}   // namespace f4m_141af7e40

// @f4 0x141af7f30
// BSTArray<BSResource::ID,BSTSmallArrayHeapAllocator<36> >::ForEach<BSAudioDataSrc<BSXAudio2DataSrc>::SyncStreamFinder>   bstarray.h:688
namespace f4m_141af7f40 {
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefCountPolicy> class BSTSmartPointer {
public:
    operator bool() const { return pointer != nullptr; }

private:
    T* pointer;
};

namespace BSResource {
class Stream;
enum ErrorCode { kSuccess = 0 };

class FileID {
public:
    FileID(unsigned file, unsigned extension);

    unsigned file;
    unsigned extension;
};

struct ID : FileID {
    ID(unsigned file, unsigned extension, unsigned directory) : FileID(file, extension), directory(directory) {}

    unsigned directory;
};

typedef BSTSmartPointer<Stream, BSTSmartPointerIntrusiveRefCount> StreamPtr;
ErrorCode GetStream(const ID& id, StreamPtr& stream);
}

namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}

class BSXAudio2DataSrc;
template <class T> class BSAudioDataSrc {
public:
    class SyncStreamFinder {
    public:
        BSContainer::ForEachResult operator()(const BSResource::ID& alternative)
        {
            BSContainer::ForEachResult result = BSContainer::kContinue;
            BSResource::ID id(source.file, alternative.extension, source.directory);
            error = BSResource::GetStream(id, stream);
            if (error == BSResource::kSuccess && stream) {
                result = BSContainer::kStop;
                extension = alternative.extension;
            }
            return result;
        }

    private:
        BSResource::ErrorCode error;
        const BSResource::ID& source;
        BSResource::StreamPtr& stream;
        unsigned extension;
    };
};

template <unsigned Bytes> class BSTSmallArrayHeapAllocator {
protected:
    const void* GetData() const { return capacityAndLocalFlag & 0x80000000 ? local : heap; }
private:
    unsigned capacityAndLocalFlag;
    union {
        const void* heap;
        unsigned char local[Bytes];
    };
};

template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
    const T* begin() const
    {
        if (size == 0)
            return nullptr;
        return static_cast<const T*>(this->GetData());
    }
    const T* end() const
    {
        if (size == 0)
            return nullptr;
        return static_cast<const T*>(this->GetData()) + size;
    }

public:
    template <class Visitor> BSContainer::ForEachResult ForEach(Visitor& visitor) const;
};

typedef BSAudioDataSrc<BSXAudio2DataSrc>::SyncStreamFinder SyncStreamFinder;

// src: PC_PDB_2019 0x141af7f40
template <>
template <>
BSContainer::ForEachResult BSTArray<BSResource::ID, BSTSmallArrayHeapAllocator<36>>::ForEach<SyncStreamFinder>(
    SyncStreamFinder& visitor) const
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (const BSResource::ID* entry = begin(), *last = end(); entry != last; ++entry) {
        result = visitor(*entry);
        if (result != BSContainer::kContinue)
            break;
    }
    return result;
}
}   // namespace f4m_141af7f40

// @f4 0x141af8050
// BSTScatterTableKernel<BSTScatterTableTraits<BSXAudio2DataSrc const *,BSResource::AsyncStream::PacketAlignedBuffer *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSXAudio2DataSrc co   bstscattertable.h:342
namespace f4m_141af8060 {
struct BucketNode {
    unsigned long long key;                   // +0x00
    unsigned long long value;                 // +0x08
    BucketNode* next;                         // +0x10
};

struct HashMapCtl {
    unsigned int f0;                          // +0x00
    unsigned int bucketCount;                 // +0x04
    unsigned int pad0;                        // +0x08
    unsigned int pad1;                        // +0x0c
    BucketNode* end;                          // +0x10
};

bool BSTScatterTableKernel_GetAt(HashMapCtl* map, BucketNode** table, unsigned int want,
                   const unsigned long long* keyp, unsigned long long* outValue)
{
    BucketNode* hit = NULL;
    if (table != NULL) {
        unsigned int m = map->bucketCount - 1;
        unsigned long long idx = (unsigned long long)(m & want);
        BucketNode* nd = (BucketNode*)((unsigned char*)table + idx * 3ULL * 8ULL);
        if (nd != NULL && nd->next != NULL) {
            unsigned long long key = *keyp;
            do {
                if (nd->key == key) {
                    hit = nd;
                    break;
                }
                nd = nd->next;
            } while (nd != NULL && nd != map->end);
        }
    }
    bool found = (hit != NULL);
    if (found) {
        *outValue = hit->value;
    }
    return found;
}
}   // namespace f4m_141af8060

// @f4 0x141af80c0
// IsInArray<BSTEventSink<BSXAudio2StreamEvent> *,ArrayEqualFunctor<BSTEventSink<BSXAudio2StreamEvent> *,BSTEventSink<BSXAudio2StreamEvent> *>,BSTArrayHeapAllocator,BSTEventSink<BSXAudio2StreamEvent> *>   bstarrayalg.h:305
namespace f4m_141af80d0 {
struct BSTEventSinkBSXAudio2StreamEvent;  // BSTEventSink<BSXAudio2StreamEvent>

// BSTArray<BSTEventSink<BSXAudio2StreamEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSXAudio2StreamEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BSXAudio2StreamEvent>*, BSTEventSink<BSXAudio2StreamEvent>*>: tells whether two items are the same.
struct BSTEventSinkBSXAudio2StreamEventEqualFunctor {
    bool operator()(const BSTEventSinkBSXAudio2StreamEvent* a, const BSTEventSinkBSXAudio2StreamEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkBSXAudio2StreamEventPtrArray& array, BSTEventSinkBSXAudio2StreamEvent*& key, BSTEventSinkBSXAudio2StreamEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkBSXAudio2StreamEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_141af80d0

// @f4 0x141af8120
// IsInArray<BSTEventSink<BSXAudio2StreamEvent> *,BSTArrayHeapAllocator,BSTEventSink<BSXAudio2StreamEvent> *>   bstarrayalg.h:310
namespace f4m_141af8130 {
struct BSTEventSinkBSXAudio2StreamEvent;  // BSTEventSink<BSXAudio2StreamEvent>

// BSTArray<BSTEventSink<BSXAudio2StreamEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSXAudio2StreamEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkBSXAudio2StreamEventPtrArray& array, BSTEventSinkBSXAudio2StreamEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBSXAudio2StreamEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_141af8130

// @f4 0x141af8180
// BSTScatterTableBase<BSTScatterTableTraits<BSXAudio2DataSrc const *,BSResource::AsyncStream::PacketAlignedBuffer *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSXAudio2DataSrc cons   bstscattertable.h:962
namespace f4m_141af8190 {
struct PoolEntry {
    char field_00[8];
    char payload[8];
    void* handle;
};

struct PoolOwner {
    char field_00[4];
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0C;
    char field_10[0x10];
    PoolEntry* entries;
};

struct PoolAllocator;

extern int DAT_1438cce00;
extern PoolAllocator DAT_1438cc980;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_2(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                release(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (freeEntries) {
            PoolEntry* block = owner->entries;
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace f4m_141af8190

// @f4 0x141af8240
// BSTScatterTableBase<BSTScatterTableTraits<BSXAudio2DataSrc const *,BSResource::AsyncStream::PacketAlignedBuffer *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSXAudio2DataSrc cons   bstscattertable.h:962
namespace f4m_141af8250 {
struct OwnedObject;
void MemoryManager_Deallocate(uint64_t*,OwnedObject*,int);
void MemoryManager_UpdateInitState(uint64_t*, int*);

extern uint64_t DAT_1438cc980;
extern int DAT_1438cce00;

struct PairObject_141af8250 {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

struct PairEntry_141af8250 {
    void* key;
    PairObject_141af8250* object;
    int64_t unk10;
};

struct PairTable_141af8250 {
    uint32_t unk00;
    uint32_t count;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10;
    uint64_t unk18;
    PairEntry_141af8250* entries;
};

int BSTScatterTableBase_KillTable(PairTable_141af8250* self, void* unused, bool freeAll)
{
    PairEntry_141af8250* entry = self->entries;
    if (entry != nullptr)
    {
        uint32_t remaining = self->count;
        while (remaining--)
        {
            if (entry->unk10 != 0)
            {
                PairObject_141af8250* object = entry->object;
                void* inner = object->unk10;
                if (DAT_1438cce00 != 2)
                {
                    MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                }
                MemoryManager_Deallocate(&DAT_1438cc980, (OwnedObject*)inner, 0);
                if (DAT_1438cce00 != 2)
                {
                    MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                }
                MemoryManager_Deallocate(&DAT_1438cc980, (OwnedObject*)object, 0);
                entry->unk10 = 0;
            }
            ++entry;
        }
        if (freeAll)
        {
            PairEntry_141af8250* released = self->entries;
            if (DAT_1438cce00 != 2)
            {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, (OwnedObject*)released, 0);
            self->count = 0;
            self->entries = nullptr;
        }
    }
    else
    {
        self->count = 0;
    }
    self->unk08 = self->count;
    self->unk0c = self->count;
    return self->count;
}
}   // namespace f4m_141af8250

// @f4 0x141af8370
// BSTScatterTableKernel<BSTScatterTableTraits<BSXAudio2DataSrc const *,BSResource::AsyncStream::PacketAlignedBuffer *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSXAudio2DataSrc co   bstscattertable.h:438
namespace f4m_141af8380 {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
struct ScatterTableEntry {
    uint64_t           key;
    uint64_t           value;
    ScatterTableEntry* next;

    void Set(const uint64_t& newKey, const uint64_t& newValue, ScatterTableEntry* nextEntry) {
        key   = newKey;
        value = newValue;
        next  = nextEntry;
    }
};

struct BSTScatterTable;

extern "C" ScatterTableEntry* BSTScatterTableKernel_GetNewEntry(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::BSTScatterTableKernel_SetAt(
    ScatterTableEntry* entries,
    uint32_t           hash,
    const uint64_t*    key,
    const uint64_t*    value) {
    bool result = false;
    if (entries) {
        ScatterTableEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterTableEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result     = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterTableEntry* freeEntry = BSTScatterTableKernel_GetNewEntry(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key, 0);
                    ScatterTableEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(
                            freeEntry,
                            sizeof(ScatterTableEntry),
                            entry,
                            sizeof(ScatterTableEntry));
                        home->next = freeEntry;
                        entry->Set(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_141af8380

// @f4 0x141af84e0
// BSTScatterTableBase<BSTScatterTableTraits<BSXAudio2DataSrc const *,BSResource::AsyncStream::PacketAlignedBuffer *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSXAudio2DataSrc cons   bstscattertable.h:1058
namespace f4m_141af84f0 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash(ScatterTable* table);
void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash(table);
    }
}
}   // namespace f4m_141af84f0

// @f4 0x141af8570
// SortedInsert<BSXAudio2DataSrc::StreamPacket *,<lambda_a15649cd3bd64d96caa58509ada9ff45>,BSScrapArrayAllocator>   bstarrayalg.inl:336
namespace f4m_141af8580 {
int FindFirstGreaterEqualSorted_f(void* object, void* value);
void BSTArray_Insert(void* object, int index, void* value);

int SortedInsert_f(void* object, void* value)
{
    int index = FindFirstGreaterEqualSorted_f(object, value);
    if (index != -1)
        BSTArray_Insert(object, index, value);
    return index;
}
}   // namespace f4m_141af8580

// @f4 0x141af85d0
// BSTArray<BSXAudio2DataSrc::StreamPacket *,BSTSmallArrayHeapAllocator<32> >::BSTArray<BSXAudio2DataSrc::StreamPacket *,BSTSmallArrayHeapAllocator<32> >   bstarray.inl:43
namespace f4m_141af85e0 {
void BSTArrayBase_ctor(void*);

void* BSTArray_ctor(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(apArg1) + 0x28);
    return apArg1;
}
}   // namespace f4m_141af85e0

// @f4 0x141af8600
// BSTArray<BSTEventSink<BSXAudio2StreamEvent> *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<BSXAudio2StreamEvent> *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_141af8610 {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_2: construct the array allocator and base, then return it.
void* BSTArray_ctor_2(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace f4m_141af8610

// @f4 0x141af8620
// BSTArray<BSResource::ID,BSTSmallArrayHeapAllocator<36> >::BSTArray<BSResource::ID,BSTSmallArrayHeapAllocator<36> >   bstarray.inl:43
namespace f4m_141af8630 {
extern "C" {
    void BSTArrayBase_ctor(void* param);
}

struct TargetObject {
    int32_t unk_field_0;
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint32_t unk_field_6;
};

TargetObject* BSTArray_ctor_3(TargetObject* self) {
    self->unk_field_0 = static_cast<int32_t>(0x80000000);
    BSTArrayBase_ctor((uint8_t*)self + 0x30);
    return self;
}
}   // namespace f4m_141af8630

// @f4 0x141af86c0
// BSTEventSource<BSXAudio2StreamEvent>::BSTEventSource<BSXAudio2StreamEvent>   bstevent.h:126
namespace f4m_141af86d0 {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists141AF86D0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists141AF86D0();
};

// Starts unlocked with empty lists.
LockedLists141AF86D0::LockedLists141AF86D0() : flag(false)
{
}
}   // namespace f4m_141af86d0

// @f4 0x141af8830
// BSTSmallArray<BSXAudio2DataSrc::StreamPacket *,4>::BSTSmallArray<BSXAudio2DataSrc::StreamPacket *,4>   bstsmallarray.inl:129
namespace f4m_141af8840 {
void BSTArrayBase_ctor(void*);

void* BSTSmallArray_ctor(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(apArg1) + 0x28);
    return apArg1;
}
}   // namespace f4m_141af8840

// @f4 0x141af8860
// BSTSmallArray<BSResource::ID,3>::BSTSmallArray<BSResource::ID,3>   bstsmallarray.inl:129
namespace f4m_141af8870 {
extern "C" {
    void BSTArrayBase_ctor(void* param);
}

struct TargetObject {
    int32_t unk_field_0;
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint32_t unk_field_6;
};

TargetObject* BSTSmallArray_ctor_2(TargetObject* self) {
    self->unk_field_0 = static_cast<int32_t>(0x80000000);
    BSTArrayBase_ctor((uint8_t*)self + 0x30);
    return self;
}
}   // namespace f4m_141af8870

// @f4 0x141af89a0
// RiffFile::RiffMetaData::RiffMetaData   rifffileutils.h:45
namespace f4m_141af89b0 {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

namespace RiffFile {
struct XAudio2CompatibleFormat;
}

namespace RiffFile {
// The chunks read from the header of a RIFF sound file.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class RiffMetaData {
public:
    RiffMetaData(XAudio2CompatibleFormat& format);

    XAudio2CompatibleFormat* format;
    BSTArray cuePoints;
    void* data;
    uint64_t dataSize;
    void* loopData;
    uint32_t loopCount;
};

// src: modding community (Buffout 4 PDB)
RiffMetaData::RiffMetaData(XAudio2CompatibleFormat& format) : format(&format), data(0), dataSize(0), loopData(0), loopCount(0)
{
}
}
}   // namespace f4m_141af89b0

// @f4 0x141af8a30
// BSAudioDataSrc<BSXAudio2DataSrc>::SupportedAudioExtension::SupportedAudioExtension   bsaudiodatasrc.h:189
namespace f4m_141af8a40 {
namespace BSResource {
class ID
{
public:
	ID(const char* a_name);
	uint32_t file;
	uint32_t extension;
	uint32_t directory;
};
}

template <uint32_t N>
class BSTSmallArrayHeapAllocator
{
public:
	uint32_t capacity : 31;
	uint32_t local : 1;
	union {
		void* heap;
		char buffer[N];
	};
	BSTSmallArrayHeapAllocator() : capacity(0), local(1) {}
	void* GetData() { return local ? (void*)buffer : heap; }
};

struct IdArray
{
	BSTSmallArrayHeapAllocator<36> allocator;
	BSTArrayBase base;
};

extern IdArray BSAudioDataSrc_PlatformExtensionsA;

// src: reasoned name (constructor at 0x141af8a40): a resource id that records itself in the global id list when it is made.
class RegisteredId : public BSResource::ID
{
public:
	RegisteredId(const char* a_name);
};

RegisteredId::RegisteredId(const char* a_name) : BSResource::ID(a_name)
{
	BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<36> > functor(&BSAudioDataSrc_PlatformExtensionsA.allocator);
	uint32_t index = BSAudioDataSrc_PlatformExtensionsA.base.AddUninitialized(functor, BSAudioDataSrc_PlatformExtensionsA.allocator.capacity, sizeof(BSResource::ID));
	if (index != 0xffffffff) {
		BSResource::ID* slot = (BSResource::ID*)BSAudioDataSrc_PlatformExtensionsA.allocator.GetData() + index;
		if (slot)
			*slot = *this;
	}
}
}   // namespace f4m_141af8a40

// @f4 0x141af8b60
// BSTArray<BSXAudio2DataSrc::StreamPacket *,BSTSmallArrayHeapAllocator<32> >::~BSTArray<BSXAudio2DataSrc::StreamPacket *,BSTSmallArrayHeapAllocator<32> >   bstarray.inl:155
namespace f4m_141af8b70 {
// The storage of a small array: inline while the top capacity bit is set, otherwise on the heap.
struct SmallArrayAllocator141af8b70 {
    uint32_t capacity;
    union {
        void* heapData;
        uint8_t localData[0x20];
    };

    void* GetData() { return (capacity & 0x80000000) ? localData : heapData; }
};

struct SmallArray141af8b70 {
    SmallArrayAllocator141af8b70 allocator;
    BSTArrayBase count;
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(SmallArrayAllocator141af8b70* allocator);
void BSTArrayBase_dtor(BSTArrayBase* array);

// src: reasoned name (destroys a small array of trivially destructible items)
void BSTArray_dtor(SmallArray141af8b70* array)
{
    if (array->allocator.GetData()) {
        BSTSmallArrayHeapAllocatorCore_Deallocate(&array->allocator);
        array->count.size = 0;
    }
    BSTArrayBase_dtor(&array->count);
}
}   // namespace f4m_141af8b70

// @f4 0x141af8ba0
// BSTArray<BSTEventSink<BSXAudio2StreamEvent> *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<BSXAudio2StreamEvent> *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_141af8bb0 {
struct BSTEventSinkBSXAudio2StreamEvent;  // BSTEventSink<BSXAudio2StreamEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSXAudio2StreamEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSXAudio2StreamEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_2();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSXAudio2StreamEventPtrArray::BSTArray_dtor_2()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_141af8bb0

// @f4 0x141af8be0
// BSTArray<BSResource::ID,BSTSmallArrayHeapAllocator<36> >::~BSTArray<BSResource::ID,BSTSmallArrayHeapAllocator<36> >   bstarray.inl:155
namespace f4m_141af8bf0 {
// BSTArray_dtor_3: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (BSTArrayBase_dtor).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_141af8bf0 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
    uint64_t buffer28;  // 28
};

void BSTArrayBase_dtor(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray_141af8bf0 {
    void BSTArray_dtor_3();

    SmallArrayAllocator_141af8bf0 allocator;  // 00
    BSTArrayBase              base;       // 30
};

void SmallArray_141af8bf0::BSTArray_dtor_3()
{
    if (allocator.Data()) {
        allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace f4m_141af8bf0

// @f4 0x141af8c70
// BSTEventSource<BSXAudio2StreamEvent>::~BSTEventSource<BSXAudio2StreamEvent>
namespace f4m_141af8c80 {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace f4m_141af8c80

// @f4 0x141af8d40
// BSTScatterTableBase<BSTScatterTableTraits<BSXAudio2DataSrc const *,BSResource::AsyncStream::PacketAlignedBuffer *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSXAudio2DataSrc cons   bstscattertable.h:1024
namespace f4m_141af8d50 {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace f4m_141af8d50

// @f4 0x141af8e40
// BSTSmallArray<BSXAudio2DataSrc::StreamPacket *,4>::~BSTSmallArray<BSXAudio2DataSrc::StreamPacket *,4>
namespace f4m_141af8e50 {
// BSTSmallArray_dtor: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (BSTArrayBase_dtor).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_141af8e50 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
};

void BSTArrayBase_dtor(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray_141af8e50 {
    void BSTSmallArray_dtor();

    SmallArrayAllocator_141af8e50 allocator;  // 00
    BSTArrayBase              base;       // 28
};

void SmallArray_141af8e50::BSTSmallArray_dtor()
{
    if (allocator.Data()) {
        allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace f4m_141af8e50

// @f4 0x141af8e80
// BSTSmallArray<BSResource::ID,3>::~BSTSmallArray<BSResource::ID,3>
namespace f4m_141af8e90 {
// BSTSmallArray_dtor_2: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (BSTArrayBase_dtor).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_141af8e90 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
    uint64_t buffer28;  // 28
};

void BSTArrayBase_dtor(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray_141af8e90 {
    void BSTSmallArray_dtor_2();

    SmallArrayAllocator_141af8e90 allocator;  // 00
    BSTArrayBase              base;       // 30
};

void SmallArray_141af8e90::BSTSmallArray_dtor_2()
{
    if (allocator.Data()) {
        allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace f4m_141af8e90

// @f4 0x141af8ed0
// RiffFile::RiffMetaData::~RiffMetaData
namespace f4m_141af8ee0 {
struct Array
{
	BSTArrayHeapAllocator kAlloc;
	BSTArrayBase kBase;
};

void BSTArrayBase_dtor(BSTArrayBase* apThis);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* apThis);

void RiffFile_RiffMetaData_dtor(char* apThis)
{
	Array* pArray = reinterpret_cast<Array*>(apThis + 8);
	if (pArray->kAlloc.data)
	{
		pArray->kAlloc.Deallocate();
		pArray->kBase.size = 0;
	}
	BSTArrayBase_dtor(&pArray->kBase);
	BSTArrayHeapAllocator_dtor(&pArray->kAlloc);
}
}   // namespace f4m_141af8ee0

// @f4 0x141af8f20
// BSTSmartPointer<BSResource::AsyncStream,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:175
namespace f4m_141af8f30 {
// BSResource::StreamBase layout and vftable.  // src: PDB 1.10.155
struct StreamVftable
{
    void (__fastcall *dtr)(void *pThis, int deleteFlag);
};

struct AsyncStream
{
    StreamVftable *vftable; // +0x0
    long           uiTotalSize; // +0x8
    long           uiFlags;     // +0xc
};

struct SmartPtr
{
    AsyncStream *pPtr; // +0x0
};

// BSTSmartPointer<BSResource::AsyncStream,BSTSmartPointerIntrusiveRefCount>::operator=  // src: PDB 1.10.155
SmartPtr *BSTSmartPointer_op_assign(SmartPtr *pThis, AsyncStream *apRhs)
{
    AsyncStream *pOld = pThis->pPtr;
    if (apRhs != pOld)
    {
        if (apRhs != nullptr)
        {
            long uiFlags = apRhs->uiFlags;
            long prevFlags;
            do
            {
                prevFlags = uiFlags;
                uiFlags = _InterlockedCompareExchange(&apRhs->uiFlags, uiFlags + 0x1000, uiFlags);
            } while (uiFlags != prevFlags);
        }
        pThis->pPtr = apRhs;
        if (pOld != nullptr)
        {
            long uiFlags = pOld->uiFlags;
            long prevFlags;
            long newFlags;
            do
            {
                prevFlags = uiFlags;
                newFlags = uiFlags - 0x1000;
                uiFlags = _InterlockedCompareExchange(&pOld->uiFlags, newFlags, uiFlags);
            } while (uiFlags != prevFlags);
            if ((newFlags & 0xfffff000) == 0)
            {
                pOld->vftable->dtr(pOld, 1);
            }
        }
    }
    return pThis;
}
}   // namespace f4m_141af8f30

// @f4 0x141af90b0
// BSAudioDataSrc<BSXAudio2DataSrc>::StreamFinder<BSAudioDataSrc<BSXAudio2DataSrc>::AsyncStreamFinder,BSTSmartPointer<BSResource::AsyncStream,BSTSmartPointerIntrusiveRefCount> >::operator()   bsaudiodatasrc.h:109
namespace f4m_141af90c0 {
extern "C" void BSResource_FileID_ctor(void* self, uint32_t a, uint32_t b);
extern "C" int32_t BSResource_GetAsyncStream(void* self, void* ptr);

struct Obj_141af90c0 {
    uint32_t unk00;
    uint32_t unk04;
    uint64_t unk08;
    void* unk10;
    uint32_t unk18;
};

struct Arg_141af90c0 {
    uint32_t unk00;
    uint32_t unk04;
};

extern "C" int32_t BSAudioDataSrc_StreamFinder_op_call(Obj_141af90c0* self, Arg_141af90c0* arg)
{
    uint64_t* p = reinterpret_cast<uint64_t*>(self->unk08);
    uint32_t a = *reinterpret_cast<uint32_t*>(p);
    uint32_t b = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(p) + 8);
    uint32_t c = arg->unk04;

    uint8_t local[16];
    BSResource_FileID_ctor(local, a, c);
    *reinterpret_cast<uint32_t*>(local + 8) = b;
    int32_t result = BSResource_GetAsyncStream(local, self->unk10);
    self->unk00 = result;

    if (result == 0) {
        uint64_t* q = reinterpret_cast<uint64_t*>(self->unk10);
        if (*q != 0) {
            self->unk18 = arg->unk04;
            return 0;
        }
    }
    return 1;
}
}   // namespace f4m_141af90c0

// @f4 0x141af9130
// BSAudioDataSrc<BSXAudio2DataSrc>::StreamFinder<BSAudioDataSrc<BSXAudio2DataSrc>::SyncStreamFinder,BSTSmartPointer<BSResource::Stream,BSTSmartPointerIntrusiveRefCount> >::operator()   bsaudiodatasrc.h:109
namespace f4m_141af9140 {
extern "C" void BSResource_FileID_ctor(void* self, uint32_t a, uint32_t b);
extern "C" int32_t BSResource_GetStream(void* self, void* ptr);

struct Obj_141af90c0 {
    uint32_t unk00;
    uint32_t unk04;
    uint64_t unk08;
    void* unk10;
    uint32_t unk18;
};

struct Arg_141af90c0 {
    uint32_t unk00;
    uint32_t unk04;
};

extern "C" int32_t BSAudioDataSrc_StreamFinder_op_call_2(Obj_141af90c0* self, Arg_141af90c0* arg)
{
    uint64_t* p = reinterpret_cast<uint64_t*>(self->unk08);
    uint32_t a = *reinterpret_cast<uint32_t*>(p);
    uint32_t b = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(p) + 8);
    uint32_t c = arg->unk04;

    uint8_t local[16];
    BSResource_FileID_ctor(local, a, c);
    *reinterpret_cast<uint32_t*>(local + 8) = b;
    int32_t result = BSResource_GetStream(local, self->unk10);
    self->unk00 = result;

    if (result == 0) {
        uint64_t* q = reinterpret_cast<uint64_t*>(self->unk10);
        if (*q != 0) {
            self->unk18 = arg->unk04;
            return 0;
        }
    }
    return 1;
}
}   // namespace f4m_141af9140

// @f4 0x141af9270
// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<36> >::`scalar deleting destructor'
namespace f4m_141af9280 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142c496c8[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* BSTArrayAllocatorFunctor_scalar_deleting_destructor(void** self, uint32_t flags) {
    *self = DAT_142c496c8;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_141af9280

// @f4 0x141af92c0
// BSTScatterTableEntry<BSXAudio2DataSrc const *,BSResource::AsyncStream::PacketAlignedBuffer *,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_141af92d0 {
extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

struct OwnedObject
{
    uint64_t unk00;
    uint64_t unk08;
    void* payload;             // 0x10
};

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, OwnedObject* object, int mode);

void* BSTScatterTableEntry_scalar_deleting_destructor(OwnedObject* object, uint32_t flags)
{
    object->payload = 0;

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_141af92d0

// @f4 0x141af9310
// BSAudioDataSrcBase::`scalar deleting destructor'
namespace f4m_141af9320 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AVBSAudioDataSrcBase@@)
class BSAudioDataSrcBase : public BSIntrusiveRefCounted {
public:
    virtual ~BSAudioDataSrcBase() {}
};

// src: RTTI (slot 0 of BSAudioDataSrcBase's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSAudioDataSrcBase* object, unsigned int flags)
{
    object->BSAudioDataSrcBase::~BSAudioDataSrcBase();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141af9320

// @f4 0x141af9360
// BSXAudio2DataSrc::`scalar deleting destructor'
namespace f4m_141af9370 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class BSXAudio2DataSrc;

void BSXAudio2DataSrc_dtor(BSXAudio2DataSrc* object);  // BSXAudio2DataSrc's destructor

// src: RTTI (slot 0 of BSXAudio2DataSrc's vtable, .?AVBSXAudio2DataSrc@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSXAudio2DataSrc* object, unsigned int flags)
{
    BSXAudio2DataSrc_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141af9370

// @f4 0x141af93c0
// BSXAudio2DataSrc::StreamPacket::`scalar deleting destructor'
namespace f4m_141af93d0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSXAudio2DataSrc_StreamPacket_scalar_deleting_destructor(void* apArg1, unsigned char apArg2)
{
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141af93d0

// @f4 0x141af9440
// BSTArray<BSXAudio2DataSrc::StreamPacket *,BSTSmallArrayHeapAllocator<32> >::Add   bstarray.inl:584
namespace f4m_141af9450 {
// The allocator of a small array: the capacity in the top bit of the first word, then either the inline
// storage or the heap block the entries were moved to.
// src: RTTI (BSTSmallArrayHeapAllocator class template)
template <int InlineBytes>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t capacityAndStorage;  // 0x00, bit 31 set while the entries are still inline
    union
    {
        void* inlineEntries[InlineBytes / sizeof(void*)];  // 0x08
        void** heapEntries;                                // 0x08
    };
};

typedef BSTSmallArrayHeapAllocator<32> SmallPointerStorage_141af9450;
typedef BSTArrayAllocatorFunctor<SmallPointerStorage_141af9450> SmallPointerAllocator_141af9450;

// An array of up to four pointers held inline, growing to a heap block as needed.
class SmallPointerArray_141af9450 : public SmallPointerStorage_141af9450
{
public:
    BSTArrayBase base;  // 0x28
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t BSTArray_Add(SmallPointerArray_141af9450* array, void* const& entry)
{
    const uint32_t capacity = array->capacityAndStorage & 0x7fffffff;
    SmallPointerAllocator_141af9450 allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, capacity, sizeof(void*));
    if (index != uint32_t(-1))
    {
        void** entries = array->capacityAndStorage & 0x80000000 ? array->inlineEntries : array->heapEntries;
        new (entries + index) void*(entry);
    }
    return index;
}
}   // namespace f4m_141af9450

// @f4 0x141af94c0
// BSTArray<BSTEventSink<BSXAudio2StreamEvent> *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_141af94d0 {
struct BSTEventSinkBSXAudio2StreamEvent;  // BSTEventSink<BSXAudio2StreamEvent>

// BSTArray<BSTEventSink<BSXAudio2StreamEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSXAudio2StreamEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkBSXAudio2StreamEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkBSXAudio2StreamEventPtrArray::Add(BSTEventSinkBSXAudio2StreamEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkBSXAudio2StreamEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkBSXAudio2StreamEvent**>(data)[index]) BSTEventSinkBSXAudio2StreamEvent*(item);
    }
    return index;
}
}   // namespace f4m_141af94d0

// @f4 0x141af9520
// BSTArray<BSResource::ID,BSTSmallArrayHeapAllocator<36> >::Add   bstarray.inl:584
namespace f4m_141af9530 {
extern void* DAT_142e09e08;
uint32_t BSTArrayBase_AddUninitialized(void* base, void* functor, uint32_t capacity, uint32_t elemSize);

struct Functor_141af9530 {
    void* vftable;
    void* allocator;
};

struct Elem_141af9530 {
    uint32_t a;
    uint32_t b;
    uint32_t c;
};

struct Array_141af9530 {
    uint32_t m_o0;
    uint32_t m_o4;
    union {
        Elem_141af9530 m_o8_inline[1];
        Elem_141af9530* m_o8_heap;
    };
};

uint32_t BSTArray_Add_2(Array_141af9530* self, const Elem_141af9530* item) {
    Functor_141af9530 functor;
    functor.vftable = &DAT_142e09e08;
    functor.allocator = self;

    uint32_t idx = BSTArrayBase_AddUninitialized((char*)self + 0x30, &functor, self->m_o0 & 0x7FFFFFFF, 0xC);
    if (idx != 0xFFFFFFFF) {
        Elem_141af9530* data = (self->m_o0 & 0x80000000) ? self->m_o8_inline : self->m_o8_heap;
        Elem_141af9530* elem = &data[idx];
        if (elem) {
            elem->a = item->a;
            elem->b = item->b;
            elem->c = item->c;
        }
    }
    return idx;
}
}   // namespace f4m_141af9530

// @f4 0x141af95b0
// BSTArray<BSXAudio2DataSrc::StreamPacket *,BSTSmallArrayHeapAllocator<32> >::AddUninitialized   bstarray.inl:731
namespace f4m_141af95c0 {
// The block of a BSTSmallArray: a few items inline, the top bit of the capacity says which storage is live.
// src: RTTI (class key and template argument); layout: modding community
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t unknown004;
    char storage[N];
};

// src: modding community (BSTSmallArray layout)
class Array : public BSTSmallArrayHeapAllocator<0x20>, public BSTArrayBase {
public:
    uint32_t BSTArray_AddUninitialized();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_AddUninitialized()
{
    uint32_t oldCapacity = capacity & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x20> > functor(this);
    return AddUninitialized(functor, oldCapacity, 8);
}
}   // namespace f4m_141af95c0

// @f4 0x141af95f0
// BSTArray<BSTEventSink<BSXAudio2StreamEvent> *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_141af9600 {
struct BSTEventSinkBSXAudio2StreamEvent;  // BSTEventSink<BSXAudio2StreamEvent>

// BSTArray<BSTEventSink<BSXAudio2StreamEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSXAudio2StreamEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBSXAudio2StreamEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBSXAudio2StreamEvent*));
}
}   // namespace f4m_141af9600

// @f4 0x141af9630
// BSTArray<BSResource::ID,BSTSmallArrayHeapAllocator<36> >::AddUninitialized   bstarray.inl:731
namespace f4m_141af9640 {
extern const void* const DAT_142e09e08[];

// src: REASONED grows the array using the allocator identified by RTTI and returns the new entry index.
uint32_t AppendInlineEntryOfSizeC_141af9640(uint8_t* fields) {
    uint32_t capacity = *reinterpret_cast<uint32_t*>(fields) & 0x7fffffff;
    const void* callback[] = {DAT_142e09e08, fields};
    return reinterpret_cast<BSTArrayBase*>(fields + 0x30)->AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(callback), capacity, 0xc);
}
}   // namespace f4m_141af9640

// @f4 0x141af9670
// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<36> >::Allocate   bstarray.h:838
namespace f4m_141af9680 {
struct Obj {
    char m_pad_0x0[0x8];
    void* m_value;
};

extern "C" void BSTSmallArrayHeapAllocatorCore_Allocate(void*, int, int, int);
void BSTArrayAllocatorFunctor_Allocate(Obj* self, int b, int c) { BSTSmallArrayHeapAllocatorCore_Allocate(self->m_value, b, c, 36); }
}   // namespace f4m_141af9680

// @f4 0x141af9680
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSXAudio2DataSrc const *,BSResource::AsyncStream::PacketAlignedBuffer *,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_141af9690 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_141af9690

// @f4 0x141af96e0
// BSTArray<BSXAudio2DataSrc::StreamPacket *,BSTSmallArrayHeapAllocator<32> >::Clear   bstarray.inl:1188
namespace f4m_141af96f0 {
// BSTArray_Clear: empties a small array that has a block: frees the block when asked, and zeroes the count.
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_141af96f0 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
};

struct SmallArray_141af96f0 {
    void BSTArray_Clear(bool a_freeMemory);

    SmallArrayAllocator_141af96f0 allocator;  // 00
    BSTArrayBase              base;       // 28
};

void SmallArray_141af96f0::BSTArray_Clear(bool a_freeMemory)
{
    if (allocator.Data()) {
        if (a_freeMemory) {
            allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        }
        base.size = 0;
    }
}
}   // namespace f4m_141af96f0

// @f4 0x141af9720
// BSTArray<BSXAudio2DataSrc::StreamPacket *,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_141af9730 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear_2(bool enable);
};

void NiCamera::BSTArray_Clear_2(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_141af9730

// @f4 0x141af9750
// BSTArray<BSTEventSink<BSXAudio2StreamEvent> *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_141af9760 {
struct BSTEventSinkBSXAudio2StreamEvent;  // BSTEventSink<BSXAudio2StreamEvent>

// BSTArray<BSTEventSink<BSXAudio2StreamEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSXAudio2StreamEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSXAudio2StreamEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_141af9760

// @f4 0x141af9780
// BSTArray<BSResource::ID,BSTSmallArrayHeapAllocator<36> >::Clear   bstarray.inl:1188
namespace f4m_141af9790 {
// BSTArray_Clear_3: empties a small array that has a block: frees the block when asked, and zeroes the count.
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_141af9790 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
    uint64_t buffer28;  // 28
};

struct SmallArray_141af9790 {
    void BSTArray_Clear_3(bool a_freeMemory);

    SmallArrayAllocator_141af9790 allocator;  // 00
    BSTArrayBase              base;       // 30
};

void SmallArray_141af9790::BSTArray_Clear_3(bool a_freeMemory)
{
    if (allocator.Data()) {
        if (a_freeMemory) {
            allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        }
        base.size = 0;
    }
}
}   // namespace f4m_141af9790

// @f4 0x141af97f0
// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<36> >::Deallocate   bstarray.h:847
namespace f4m_141af9800 {
class PinnedArrayAllocator;
void BSTSmallArrayHeapAllocatorCore_Deallocate(PinnedArrayAllocator* allocator);

class PinnedArrayAllocatorFunctor
{
public:
    void BSTArrayAllocatorFunctor_Deallocate();

private:
    const void* vtable;
    PinnedArrayAllocator* allocator;
};

void PinnedArrayAllocatorFunctor::BSTArrayAllocatorFunctor_Deallocate()
{
    BSTSmallArrayHeapAllocatorCore_Deallocate(allocator);
}
}   // namespace f4m_141af9800

// @f4 0x141af9800
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSXAudio2DataSrc const *,BSResource::AsyncStream::PacketAlignedBuffer *,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_141af9810 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_141af9810

// @f4 0x141af9860
// BSTArray<BSXAudio2DataSrc::StreamPacket *,BSTSmallArrayHeapAllocator<32> >::DestructItems   bstarray.inl:1452
namespace f4m_141af9870 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems()
{
}
}   // namespace f4m_141af9870

// @f4 0x141af9870
// BSTArray<BSXAudio2DataSrc::StreamPacket *,BSScrapArrayAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_141af9880 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_2()
{
}
}   // namespace f4m_141af9880

// @f4 0x141af9880
// BSTArray<BSTEventSink<BSXAudio2StreamEvent> *,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_141af9890 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_3()
{
}
}   // namespace f4m_141af9890

// @f4 0x141af9890
// BSTArray<BSResource::ID,BSTSmallArrayHeapAllocator<36> >::DestructItems   bstarray.inl:1452
namespace f4m_141af98a0 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_4()
{
}
}   // namespace f4m_141af98a0

// @f4 0x141af98a0
// BSTHashMapBase<BSTHashMapTraits<BSXAudio2DataSrc const *,BSResource::AsyncStream::PacketAlignedBuffer *,BSTDefaultScatterTable<BSXAudio2DataSrc const *,BSResource::AsyncStream::PacketAlignedBuffer *>    bsthashmap.h:211
namespace f4m_141af98b0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_GetAtImpl(void*);

void BSTHashMapBase_GetAt(Object* apArg1)
{
    BSTScatterTableBase_GetAtImpl(&apArg1->m8);
}
}   // namespace f4m_141af98b0

// @f4 0x141af98b0
// BSTScatterTableKernel<BSTScatterTableTraits<BSXAudio2DataSrc const *,BSResource::AsyncStream::PacketAlignedBuffer *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSXAudio2DataSrc co   bstscattertable.h:301
namespace f4m_141af98c0 {
struct RegistryEntry
{
    const void* key;
    void* value;
    RegistryEntry* next;
};

struct RegistryBuckets
{
    uint32_t freeCount;
    uint32_t capacity;
    uint32_t probeHint;
    RegistryEntry* sentinel;
};

RegistryEntry* BSTScatterTableKernel_GetAt_2(const RegistryBuckets* table, RegistryEntry* entries,
                             uint32_t hash, const void* const& key)
{
    RegistryEntry* match = 0;
    if (entries)
    {
        size_t mask = table->capacity - 1;
        RegistryEntry* entry = entries + (mask & static_cast<size_t>(hash));
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == key)
                {
                    match = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return match;
}
}   // namespace f4m_141af98c0

// @f4 0x141af9910
// BSTScatterTableBase<BSTScatterTableTraits<BSXAudio2DataSrc const *,BSResource::AsyncStream::PacketAlignedBuffer *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSXAudio2DataSrc cons   bstscattertable.h:1133
namespace f4m_141af9920 {
void BSCRC32_GenerateCRC(uint32_t *hash, const void *key, uint32_t unk);

// One chained entry of the map: the key, the value and the next entry.
struct HashEntry {
    const void *key;    // +0x00
    uint64_t value;     // +0x08
    HashEntry *next;    // +0x10
};

// The map: a bucket array of chained entries plus the end marker it stops at.
struct HashTable {
    uint32_t unk000;      // +0x00
    uint32_t mask;        // +0x04
    uint32_t unk008;      // +0x08
    uint32_t unk00c;      // +0x0c
    HashEntry *end;       // +0x10
    uint64_t unk018;      // +0x18
    HashEntry *buckets;   // +0x20
};

bool BSTScatterTableBase_GetAtImpl(HashTable *table, const void **key, uint64_t *out)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);

    HashEntry *found = 0;
    HashEntry *buckets = table->buckets;
    if (buckets) {
        uint64_t index = (table->mask - 1) & (uint64_t)hash;
        HashEntry *entry = &buckets[index];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry)
                    break;
            } while (entry != table->end);
        }
    }

    bool result = found != 0;
    if (result)
        *out = found->value;

    return result;
}
}   // namespace f4m_141af9920

// @f4 0x141af99d0
// BSTScatterTableKernel<BSTScatterTableTraits<BSXAudio2DataSrc const *,BSResource::AsyncStream::PacketAlignedBuffer *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSXAudio2DataSrc co   bstscattertable.h:236
namespace f4m_141af99e0 {
// BSTScatterTableEntry<BSXAudio2DataSrc*, BSResource::AsyncStream::PacketAlignedBuffer*>: one slot of the hash table.
struct BSXAudio2DataSrcBSResource_AsyncStream_PacketAlignedBufferEntry {
    void* key;
    void* value;
    BSXAudio2DataSrcBSResource_AsyncStream_PacketAlignedBufferEntry* next;
};

// BSTScatterTableKernel for keys BSXAudio2DataSrc* and values BSResource::AsyncStream::PacketAlignedBuffer*: the counts of a hash table.
struct BSXAudio2DataSrcBSResource_AsyncStream_PacketAlignedBufferEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSXAudio2DataSrcBSResource_AsyncStream_PacketAlignedBufferEntry* GetNewEntry(BSXAudio2DataSrcBSResource_AsyncStream_PacketAlignedBufferEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSXAudio2DataSrcBSResource_AsyncStream_PacketAlignedBufferEntry* BSXAudio2DataSrcBSResource_AsyncStream_PacketAlignedBufferEntryKernel::GetNewEntry(BSXAudio2DataSrcBSResource_AsyncStream_PacketAlignedBufferEntry* entries)
{
    BSXAudio2DataSrcBSResource_AsyncStream_PacketAlignedBufferEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_141af99e0

// @f4 0x141af9a50
// BSTScatterTableDefaultHashPolicy<BSXAudio2DataSrc const *>::Hash   bstscattertable.h:1634
namespace f4m_141af9a60 {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t BSTScatterTableDefaultHashPolicy_Hash(Context* context, Key** key)
{
    Handle handle;
    BSCRC32_GenerateCRC(&handle, *key, 0);
    return handle.value;
}
}   // namespace f4m_141af9a60

// @f4 0x141af9ae0
// BSTArray<BSXAudio2DataSrc::StreamPacket *,BSScrapArrayAllocator>::Insert   bstarray.inl:745
namespace f4m_141af9af0 {
class BSScrapArrayAllocator {
public:
    void* heap;
    void** data;
    uint32_t capacity;
};

struct ScrapPointerArray : BSScrapArrayAllocator, BSTArrayBase {
    bool InsertPointer(uint32_t index, void* const& value);
};

bool BSTArrayBase_InsertUninitialized(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                   void* data, uint32_t capacity, uint32_t index, uint32_t itemSize);

// src: RTTI BSScrapArrayAllocator; REASONED inserts a pointer into the scrap-allocated array.
bool ScrapPointerArray::InsertPointer(uint32_t index, void* const& value) {
    const uint32_t currentCapacity = capacity;
    void** entries = data;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    const bool inserted = BSTArrayBase_InsertUninitialized(this, allocator, entries, currentCapacity, index, sizeof(void*));
    if (inserted) {
        void** destination = data + index;
        if (destination) {
            *destination = value;
        }
    }
    return inserted;
}
}   // namespace f4m_141af9af0

// @f4 0x141af9b60
// BSTArray<BSXAudio2DataSrc::StreamPacket *,BSScrapArrayAllocator>::InsertUninitialized   bstarray.inl:1024
namespace f4m_141af9b70 {
uint64_t BSTArrayBase_InsertUninitialized(uint64_t, uint64_t, uint64_t, uint32_t, uint32_t, uint32_t);

extern unsigned char DAT_142c49db8[];

uint64_t BSTArray_InsertUninitialized(uint64_t arg1, uint64_t arg2)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x10);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    localState1.value2 = arg1;
    localState1.value1 = reinterpret_cast<uintptr_t>(DAT_142c49db8);
    const uint64_t callResult1 = BSTArrayBase_InsertUninitialized((arg1 + 0x18), reinterpret_cast<uintptr_t>(&localState1), value2, value1, static_cast<uint32_t>(arg2), 8);
    return callResult1;
}
}   // namespace f4m_141af9b70

// @f4 0x141af9ba0
// BSTArray<BSTEventSink<BSXAudio2StreamEvent> *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_141af9bb0 {
struct BSTEventSinkBSXAudio2StreamEvent;  // BSTEventSink<BSXAudio2StreamEvent>

// BSTArray<BSTEventSink<BSXAudio2StreamEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSXAudio2StreamEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBSXAudio2StreamEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkBSXAudio2StreamEvent*));
}
}   // namespace f4m_141af9bb0

// @f4 0x141af9bd0
// BSTScatterTableKernel<BSTScatterTableTraits<BSXAudio2DataSrc const *,BSResource::AsyncStream::PacketAlignedBuffer *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSXAudio2DataSrc co   bstscattertable.h:148
namespace f4m_141af9be0 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor()
{
}
}   // namespace f4m_141af9be0

// @f4 0x141af9be0
// BSTEventSource<BSXAudio2StreamEvent>::Notify   bstevent.h:207
namespace f4m_141af9bf0 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown141af9bf0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown141af9bf0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent141af9bf0;
class Unknown141af9bf0;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink141af9bf0 {
public:
    virtual ~UnknownSink141af9bf0();
    virtual int ProcessEvent(const UnknownEvent141af9bf0* event, Unknown141af9bf0* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown141af9bf0 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink141af9bf0*> sinks;
    BSTArray<UnknownSink141af9bf0*> pendingRegisters;
    BSTArray<UnknownSink141af9bf0*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify(const UnknownEvent141af9bf0* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown141af9bf0::BSTEventSource_Notify(const UnknownEvent141af9bf0* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_141af9bf0

// @f4 0x141afa1b0
// BSTSmallArrayHeapAllocator<36>::Reallocate   bstsmallarray.inl:50
namespace f4m_141afa1c0 {
// The part of a small-buffer array block that does not depend on the buffer size.  src: modding community (Buffout 4 PDB)
class BSTSmallArrayHeapAllocatorCore {
public:
    // BSTSmallArrayHeapAllocatorCore::Reallocate  // src: modding community (Buffout 4 PDB)
    bool BSTSmallArrayHeapAllocatorCore_Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize, uint32_t localSize);
};

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore {
public:
    bool Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);
};

// Moves the items into a block with room for minCount (local or on the heap).  src: modding community (Buffout 4 PDB)
template <>
bool BSTSmallArrayHeapAllocator<36>::Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize)
{
    return BSTSmallArrayHeapAllocatorCore_Reallocate(minCount, frontCount, shiftCount, backCount, itemSize, 36);
}
}   // namespace f4m_141afa1c0

// @f4 0x141afa1e0
// BSTEventSource<BSXAudio2StreamEvent>::RegisterSink   bstevent.h:131
namespace f4m_141afa1f0 {
struct PointerArray
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t Find(void* item) const
	{
		uint32_t index = 0xFFFFFFFF;
		for (uint32_t i = 0; i < base.size && index == 0xFFFFFFFF; ++i)
		{
			if (static_cast<void**>(allocator.data)[i] == item)
				index = i;
		}
		return index;
	}

	__forceinline void PushBack(void* item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
		if (index != 0xFFFFFFFF)
			new (&static_cast<void**>(allocator.data)[index]) void*(item);
	}

	__forceinline void AddUnique(void* item)
	{
		if (Find(item) == 0xFFFFFFFF)
			PushBack(item);
	}

	__forceinline void RemoveAt(uint32_t index)
	{
		uint32_t size = base.size;
		uint32_t after = size - index - 1;
		uint32_t count = after < 1 ? after : 1;
		base.MoveItems(allocator.data, index, size - count, count, sizeof(void*));
		--base.size;
	}
};

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

struct RegistrationLists
{
	BSSpinLock lock;
	PointerArray inactive;
	PointerArray active;
	PointerArray pending;
	uint8_t useActive;
};

// Registers item in the active or inactive list (once) and drops it from the pending list.
void BSTEventSource_RegisterSink(RegistrationLists* lists, void* item)
{
	if (!item)
		return;
	BSSpinLock_Lock(&lists->lock, 0);
	if (lists->useActive > 0)
		lists->active.AddUnique(item);
	else
		lists->inactive.AddUnique(item);
	uint32_t index = lists->pending.Find(item);
	if (index != 0xFFFFFFFF)
		lists->pending.RemoveAt(index);
	lists->lock.Unlock();
}
}   // namespace f4m_141afa1f0

// @f4 0x141afa390
// BSTScatterTableBase<BSTScatterTableTraits<BSXAudio2DataSrc const *,BSResource::AsyncStream::PacketAlignedBuffer *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSXAudio2DataSrc cons   bstscattertable.h:916
namespace f4m_141afa3a0 {
struct MemoryManager
{
	uint8_t unk00[0x10];
};

struct ScatterEntry
{
	void* key;
	void* value;
	ScatterEntry* next;
};

struct ScatterTable
{
	uint32_t unk00;
	uint32_t capacity;
	uint32_t freeCount;
	uint32_t freeOffset;
	ScatterEntry* sentinel;
	void* unk18;
	ScatterEntry* entries;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
void BSTScatterTableKernel_SetAt_2(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void BSTScatterTableBase_Rehash(ScatterTable* table)
{
	uint32_t oldCapacity = table->capacity;
	ScatterEntry* oldEntries = table->entries;
	uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;
	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	ScatterEntry* entries = static_cast<ScatterEntry*>(
		MemoryManager_Allocate(&DAT_1438cc980, newCapacity * sizeof(ScatterEntry), 0, false));
	table->capacity = newCapacity;
	table->freeCount = newCapacity;
	table->entries = entries;
	table->freeOffset = newCapacity;
	if (entries)
	{
		ScatterEntry* slot = entries;
		for (uint32_t n = newCapacity; n != 0; --n)
		{
			slot->next = NULL;
			++slot;
		}
	}
	if (!oldEntries)
		return;
	ScatterEntry* entry = oldEntries;
	uint32_t remaining = oldCapacity;
	while (remaining)
	{
		--remaining;
		if (entry->next)
		{
			uint32_t hash;
			BSCRC32_GenerateCRC(&hash, entry->key, 0);
			BSTScatterTableKernel_SetAt_2(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	MemoryManager_Deallocate(&DAT_1438cc980, oldEntries, false);
}
}   // namespace f4m_141afa3a0

// @f4 0x141afa4a0
// BSTHashMapBase<BSTHashMapTraits<BSXAudio2DataSrc const *,BSResource::AsyncStream::PacketAlignedBuffer *,BSTDefaultScatterTable<BSXAudio2DataSrc const *,BSResource::AsyncStream::PacketAlignedBuffer *>    bsthashmap.h:238
namespace f4m_141afa4b0 {
struct UnkTable_141afa4b0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner_141afa4b0
{
    uint64_t unk00;
    UnkTable_141afa4b0 table;
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_ConditionalRemoveAt(UnkTable_141afa4b0* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove(UnkOwner_141afa4b0* owner, uint64_t* key)
{
    UnkTable_141afa4b0* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    BSTScatterTableKernel_ConditionalRemoveAt(table, table->unk20, hash, key, &result);
}
}   // namespace f4m_141afa4b0

// @f4 0x141afa4f0
// BSTScatterTableKernel<BSTScatterTableTraits<BSXAudio2DataSrc const *,BSResource::AsyncStream::PacketAlignedBuffer *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSXAudio2DataSrc co   bstscattertable.h:691
namespace f4m_141afa500 {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return BSTScatterTableKernel_ConditionalRemoveAt(self, a, b, c, scratch);
}
}   // namespace f4m_141afa500

// @f4 0x141afa510
// BSTArray<BSTEventSink<BSXAudio2StreamEvent> *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_141afa520 {
void BSTArray_RemoveFast(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_141afa520

// @f4 0x141afa570
// BSTScatterTableBase<BSTScatterTableTraits<BSXAudio2DataSrc const *,BSResource::AsyncStream::PacketAlignedBuffer *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSXAudio2DataSrc cons   bstscattertable.h:1159
namespace f4m_141afa580 {
struct HashMap_141afa580
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	void* entries;   // 20
};

void BSCRC32_GenerateCRC(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt(HashMap_141afa580* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool BSTScatterTableBase_RemoveImpl(HashMap_141afa580* a_map, void** a_key)
{
	uint32_t hash;
	bool result;
	BSCRC32_GenerateCRC(&hash, *a_key, 0);
	return BSTScatterTableKernel_ConditionalRemoveAt(a_map, a_map->entries, hash, a_key, &result);
}
}   // namespace f4m_141afa580

// @f4 0x141afa5d0
// BSTArray<BSXAudio2DataSrc::StreamPacket *,BSScrapArrayAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_141afa5e0 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void BSTArray_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_SetAllocSize(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 8);
}
}   // namespace f4m_141afa5e0

// @f4 0x141afa640
// BSTScatterTableKernel<BSTScatterTableTraits<BSXAudio2DataSrc const *,BSResource::AsyncStream::PacketAlignedBuffer *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSXAudio2DataSrc co   bstscattertable.h:370
namespace f4m_141afa650 {
struct ScatterEntry
{
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_2(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_141afa650

// @f4 0x141afa790
// BSTScatterTableBase<BSTScatterTableTraits<BSXAudio2DataSrc const *,BSResource::AsyncStream::PacketAlignedBuffer *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSXAudio2DataSrc cons   bstscattertable.h:1077
namespace f4m_141afa7a0 {
struct HashMap_141afa7a0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_141afa7a0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash(HashMap_141afa7a0* map);

void BSTScatterTableBase_SetAtImpl_2(HashMap_141afa7a0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash(map);
}
}   // namespace f4m_141afa7a0

// @f4 0x141afa8c0
// BSTEventSource<BSXAudio2StreamEvent>::UnregisterSink   bstevent.h:166
namespace f4m_141afa8d0 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

void BSTArray_RemoveFast(SinkArray* list, uint32_t index, uint32_t count);

// Removes a sink (or queues the removal while an event is being sent) and drops it from the pending additions.
void BSTEventSource_UnregisterSink(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingUnregisters;
        if (source->pendingUnregisters.Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        uint32_t found = list->Find(sink);
        if (found != 0xFFFFFFFF)
            BSTArray_RemoveFast(list, found, 1);
    }
    uint32_t index = source->pendingRegisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingRegisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace f4m_141afa8d0

// @f4 0x142aebf30
// `dynamic initializer for 'BSXAudio2DataSrc::FuzExt''   bsxaudio2datasrc.cpp:72
namespace f4m_142aebf40 {
namespace BSResource { struct ID { unsigned file; unsigned ext; unsigned dir; ID(const char* name) throw(); }; }
template <unsigned N> class BSTSmallArrayHeapAllocator
{
public:
    unsigned capacity;
    union { void* pData; char local[N]; } data;
};
extern BSResource::ID BSXAudio2DataSrc_FuzExt;
extern BSTSmallArrayHeapAllocator<36> BSAudioDataSrc_PlatformExtensionsA;
extern BSTArrayBase DAT_143842d38;
// src: PC_PDB_2019 0x142aebf40
void init_FuzExt()
{
    new (&BSXAudio2DataSrc_FuzExt) BSResource::ID(".fuz");
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<36> > f(&BSAudioDataSrc_PlatformExtensionsA);
    unsigned idx = DAT_143842d38.AddUninitialized(f, BSAudioDataSrc_PlatformExtensionsA.capacity & 0x7fffffff, 12);
    if (idx != 0xffffffff)
    {
        char* base = BSAudioDataSrc_PlatformExtensionsA.data.local;
        if (!(BSAudioDataSrc_PlatformExtensionsA.capacity & 0x80000000))
            base = (char*)BSAudioDataSrc_PlatformExtensionsA.data.pData;
        BSResource::ID* e = (BSResource::ID*)(base + (unsigned __int64)idx * 12);
        if (e)
            *e = BSXAudio2DataSrc_FuzExt;
    }
}
}   // namespace f4m_142aebf40

// @f4 0x142aebfe0
// `dynamic initializer for 'BSXAudio2DataSrc::MusExt''   bsxaudio2datasrc.cpp:73
namespace f4m_142aebff0 {
extern const char DAT_142d064d8[];
extern uint32_t BSAudioDataSrc_PlatformExtensionsA;
extern uint64_t DAT_143842d10;
extern uint8_t DAT_143842d38[];
extern uint32_t BSXAudio2DataSrc_MusExt;
extern uint32_t DAT_145b0d704;
extern uint32_t DAT_145b0d708;
extern const void* const DAT_142e09e08;

extern "C" void* BSResource_ID_ctor(void* id, const char* name);
extern "C" uint32_t BSTArrayBase_AddUninitialized(void* array, void* functor, uint32_t capacity, uint32_t itemSize);

struct MusExtAllocatorFunctor
{
    const void* vtable;
    void* allocator;
};

// src: PC_PDB_2019 0x142aebff0
void init_MusExt()
{
    BSResource_ID_ctor(&BSXAudio2DataSrc_MusExt, DAT_142d064d8);

    uint32_t capacity = BSAudioDataSrc_PlatformExtensionsA;
    MusExtAllocatorFunctor allocator;
    allocator.vtable = &DAT_142e09e08;
    allocator.allocator = &BSAudioDataSrc_PlatformExtensionsA;

    uint32_t index = BSTArrayBase_AddUninitialized(DAT_143842d38, &allocator, capacity & 0x7FFFFFFFu, 0xCu);
    if (index == 0xFFFFFFFFu)
        return;

    uint64_t* bufferPtr = &DAT_143842d10;
    uint64_t buffer = (uint64_t)bufferPtr;
    if ((BSAudioDataSrc_PlatformExtensionsA & 0x80000000u) == 0)
        buffer = DAT_143842d10;

    uint8_t* slot = (uint8_t*)buffer + (uint64_t)index * 12u;
    if (slot == nullptr)
        return;

    *(uint32_t*)slot = BSXAudio2DataSrc_MusExt;
    *(uint32_t*)(slot + 4) = DAT_145b0d704;
    *(uint32_t*)(slot + 8) = DAT_145b0d708;
}
}   // namespace f4m_142aebff0

// @f4 0x142aec090
// `dynamic initializer for 'BSAudioDataSrc<BSXAudio2DataSrc>::PlatformExtensionsA''   bsxaudio2datasrc.cpp:67
namespace f4m_142aec0a0 {
struct GlobalObject;
extern GlobalObject DAT_143842d38;
void BSTArrayBase_ctor(GlobalObject* object);
void destroy_PlatformExtensionsA();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int init_PlatformExtensionsA()
{
    BSTArrayBase_ctor(&DAT_143842d38);
    return atexit_f(destroy_PlatformExtensionsA);
}
}   // namespace f4m_142aec0a0

// @f4 0x142aec0b0
// `dynamic initializer for 'BSXAudio2DataSrc::WavExt''   bsxaudio2datasrc.cpp:71
namespace f4m_142aec0c0 {
extern "C" {
extern const char DAT_142c5f908[];           // ".wav"
extern const unsigned char DAT_142e09e08[];  // allocator functor vftable
extern unsigned BSAudioDataSrc_PlatformExtensionsA;
extern unsigned __int64 DAT_143842d10;
extern unsigned char DAT_143842d38[];
extern unsigned BSXAudio2DataSrc_WavExt;
extern unsigned DAT_145b0d6e4;
extern unsigned DAT_145b0d6e8;
void BSResource_ID_ctor(void* id, const char* extension);  // BSResource::ID::ID
unsigned int BSTArrayBase_AddUninitialized(void* array, void* functor, unsigned int capacity, unsigned int itemSize);  // BSTArrayBase::AddUninitialized
}

// The 31-bit allocation size and the internal-buffer flag.  // src: PDB 1.10.155
struct SmallArrayCore {
    unsigned uiAllocSize : 31;
    unsigned uiUsingInternalBuffer : 1;
};

// The allocator callback passed to AddUninitialized.  // src: PDB 1.10.155
struct AllocatorFunctor {
    const unsigned char* vftable;
    void* allocator;

    explicit AllocatorFunctor(void* a) : vftable(DAT_142e09e08), allocator(a) {}
};

// A resource ID is three 32-bit values.  // src: PDB 1.10.155
struct ResourceId {
    unsigned uiFile;
    unsigned uiExt;
    unsigned uiDir;
};

// dynamic initializer for 'BSXAudio2DataSrc::WavExt'  // src: PC_PDB_2019 0x142aec0c0
void init_WavExt()
{
    BSResource_ID_ctor(&BSXAudio2DataSrc_WavExt, DAT_142c5f908);

    const SmallArrayCore& core = *(const SmallArrayCore*)&BSAudioDataSrc_PlatformExtensionsA;
    AllocatorFunctor functor(&BSAudioDataSrc_PlatformExtensionsA);
    unsigned int index = BSTArrayBase_AddUninitialized(
        (void*)DAT_143842d38, &functor, core.uiAllocSize, sizeof(ResourceId));

    if (index != 0xFFFFFFFFu) {
        void* buffer = (void*)&DAT_143842d10;
        if (!core.uiUsingInternalBuffer)
            buffer = *(void**)&DAT_143842d10;
        unsigned int* entry = (unsigned int*)buffer + (unsigned __int64)index * 3;
        if (entry != nullptr) {
            entry[0] = BSXAudio2DataSrc_WavExt;
            entry[1] = DAT_145b0d6e4;
            entry[2] = DAT_145b0d6e8;
        }
    }
}
}   // namespace f4m_142aec0c0

// @f4 0x142aec160
// `anonymous namespace'::`dynamic initializer for 'PacketLock''   bsxaudio2datasrc.cpp:29
namespace f4m_142aec170 {
extern uint32_t DAT_145b0d6d4;

void init_PacketLock()
{
    DAT_145b0d6d4 = 0;
}
}   // namespace f4m_142aec170

// @f4 0x142aec170
// `anonymous namespace'::`dynamic initializer for 'PacketPool''   bsxaudio2datasrc.cpp:31
namespace f4m_142aec180 {
struct GlobalObject;
extern GlobalObject DAT_143842d78;
void BSTArrayBase_ctor(GlobalObject* object);
void destroy_PacketPool();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int init_PacketPool()
{
    BSTArrayBase_ctor(&DAT_143842d78);
    return atexit_f(destroy_PacketPool);
}
}   // namespace f4m_142aec180

// @f4 0x142aec190
// `anonymous namespace'::`dynamic initializer for 'TailReadMap''   bsxaudio2datasrc.cpp:33
namespace f4m_142aec1a0 {
void destroy_TailReadMap();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_TailReadMap()
{
    atexit_f(destroy_TailReadMap);
}
}   // namespace f4m_142aec1a0

// @f4 0x142aec1a0
// `anonymous namespace'::`dynamic initializer for 'TailReadMapLock''   bsxaudio2datasrc.cpp:32
namespace f4m_142aec1b0 {
extern uint32_t DAT_145b0d6dc;

void init_TailReadMapLock()
{
    DAT_145b0d6dc = 0;
}
}   // namespace f4m_142aec1b0

// @f4 0x142bfcf00
// `dynamic atexit destructor for 'BSAudioDataSrc<BSXAudio2DataSrc>::PlatformExtensionsA''
namespace f4m_142bfcf10 {
extern uint32_t BSAudioDataSrc_PlatformExtensionsA;
extern uint64_t DAT_143842d10;
extern uint32_t DAT_143842d38;

void BSTArray_DestructItems_4(uint32_t* object, uint32_t mode, uint32_t value);
void BSTSmallArrayHeapAllocatorCore_Deallocate(uint32_t* object);
void BSTArrayBase_dtor(uint32_t* state);

void destroy_PlatformExtensionsA()
{
    if ((BSAudioDataSrc_PlatformExtensionsA & 0x80000000u) != 0 || DAT_143842d10 != 0)
    {
        BSTArray_DestructItems_4(&BSAudioDataSrc_PlatformExtensionsA, 0, DAT_143842d38);
        BSTSmallArrayHeapAllocatorCore_Deallocate(&BSAudioDataSrc_PlatformExtensionsA);
        DAT_143842d38 = 0;
    }
    BSTArrayBase_dtor(&DAT_143842d38);
}
}   // namespace f4m_142bfcf10

// @f4 0x142bfcf60
// `anonymous namespace'::`dynamic atexit destructor for 'PacketPool''
namespace f4m_142bfcf70 {
extern uint32_t DAT_143842d50;
extern uint64_t DAT_143842d58;
extern uint32_t DAT_143842d78;

void BSTArray_DestructItems(uint32_t* object, uint32_t mode, uint32_t value);
void BSTSmallArrayHeapAllocatorCore_Deallocate(uint32_t* object);
void BSTArrayBase_dtor(uint32_t* state);

void destroy_PacketPool()
{
    if ((DAT_143842d50 & 0x80000000u) != 0 || DAT_143842d58 != 0)
    {
        BSTArray_DestructItems(&DAT_143842d50, 0, DAT_143842d78);
        BSTSmallArrayHeapAllocatorCore_Deallocate(&DAT_143842d50);
        DAT_143842d78 = 0;
    }
    BSTArrayBase_dtor(&DAT_143842d78);
}
}   // namespace f4m_142bfcf70

// @f4 0x142bfcfc0
// `anonymous namespace'::`dynamic atexit destructor for 'TailReadMap''
namespace f4m_142bfcfd0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_143842d88;
void BSTScatterTableBase_dtor(void *object);

void destroy_TailReadMap() { BSTScatterTableBase_dtor(&DAT_143842d88); }
}   // namespace f4m_142bfcfd0
