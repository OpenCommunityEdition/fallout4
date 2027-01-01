#include "f4_common.h"
#include <utility>
#include <stdarg.h>
#include <stdio.h>
#include <math.h>
#include <string.h>

// @f4 0x141b00e7c
// CXAPOBase::ProcessThru   xapobase.cpp:855
namespace f4m_141b00e8c {
extern float DAT_142c48d60;

struct PackedU64
{
    uint32_t lo;
    uint32_t hi;
};

struct MixParameters
{
    void* pInputBuffer;
    void* pOutputBuffer;
    float* pMatrixCoefficients;
    uint64_t unknown18;
    uint32_t srcFormatType;
    PackedU64 inFramesTimesChannels;
    PackedU64 inputChannelCount;
    PackedU64 outputChannelCount;
    int mixWithDestination;
    int isScalarMatrix;
};

struct CXAPOBase
{
    void* vftable;
    void* m_pRegistrationProperties;
    void (*m_pfnMatrixMixFunction)(MixParameters*);
    float* m_pfl32MatrixCoefficients;
    uint32_t m_nSrcFormatType;
    int m_fIsScalarMatrix;
    int m_fIsLocked;
    long m_lReferenceCount;
    void CXAPOBase_ProcessThru(void* pInputBuffer, void* pOutputBuffer,
                   unsigned int InputFrameCount, unsigned short InputChannelCount,
                   unsigned short OutputChannelCount, int fMixWithDestination);
};

void CXAPOBase::CXAPOBase_ProcessThru(void* pInputBuffer, void* pOutputBuffer,
                   unsigned int InputFrameCount, unsigned short InputChannelCount,
                   unsigned short OutputChannelCount, int fMixWithDestination)
{
    CXAPOBase& self = *this;
    if (pInputBuffer != pOutputBuffer)
    {
        float fl32Volume = DAT_142c48d60;
        MixParameters MatrixParameters;
        MatrixParameters.pInputBuffer = pInputBuffer;
        MatrixParameters.pOutputBuffer = pOutputBuffer;
        MatrixParameters.pMatrixCoefficients = &fl32Volume;
        if (self.m_pfl32MatrixCoefficients != 0)
            MatrixParameters.pMatrixCoefficients = self.m_pfl32MatrixCoefficients;
        MatrixParameters.unknown18 = 0;
        MatrixParameters.srcFormatType = self.m_nSrcFormatType;
        *(uint64_t*)&MatrixParameters.inFramesTimesChannels =
            (uint64_t)((uint32_t)InputChannelCount * InputFrameCount);
        *(uint64_t*)&MatrixParameters.inputChannelCount = (uint64_t)InputChannelCount;
        *(uint64_t*)&MatrixParameters.outputChannelCount = (uint64_t)OutputChannelCount;
        MatrixParameters.mixWithDestination = fMixWithDestination;
        MatrixParameters.isScalarMatrix = self.m_fIsScalarMatrix;
        self.m_pfnMatrixMixFunction(&MatrixParameters);
    }
}
}   // namespace f4m_141b00e8c

// @f4 0x141b00f08
// CXAPOBase::UnlockForProcess   xapobase.cpp:827
namespace f4m_141b00f18 {
// src: PC_PDB_2019 0x141b00f18 CXAPOBase::UnlockForProcess (library brief, PDB facts drop edec9b8)
// DirectX SDK XAPO code, Visual C++ 2005 SP1 /O1 /MD (kit route). Stand-in CXAPOBase layout (offsets from the verified constructor 0x141b016c4).

extern "C" __declspec(dllimport) void __stdcall CoTaskMemFree(void*);

class CXAPOBase
{
public:
    virtual void UnlockForProcess();
    const void* m_pRegistrationProperties;
    void* m_pfnMatrixMixFunction;
    void* m_pfl8ChannelMatrix;
    uint32_t m_SrcFormatType;
    int m_fIsScalarMatrix;
    int m_fIsLocked;
    long m_lReferenceCount;
};

void CXAPOBase::UnlockForProcess()
{
    m_fIsLocked = 0;
    if (m_pfl8ChannelMatrix) {
        CoTaskMemFree(m_pfl8ChannelMatrix);
        m_pfl8ChannelMatrix = 0;
    }
    m_pfnMatrixMixFunction = 0;
    m_SrcFormatType = 7;
    m_fIsScalarMatrix = 1;
}
}   // namespace f4m_141b00f18

// @f4 0x141b0100c
// BubbleSort   channelmatrix.cpp:95
namespace f4m_141b0101c {
// src: PC_PDB_2019 0x141b0101c BubbleSort (library brief, PDB facts drop edec9b8)
// DirectX SDK XAPO code (xapobase.obj), Visual C++ 2005 SP1 /O1 /MD (kit route). Static in the PDB.

void BubbleSort(float* rgfltInp, int* rgiInMap, int cNum)
{
    bool fSwapped;
    do {
        fSwapped = false;
        for (int i = 0; i < cNum - 1; i++) {
            if (rgfltInp[i] > rgfltInp[i + 1]) {
                std::swap(rgfltInp[i], rgfltInp[i + 1]);
                std::swap(rgiInMap[i], rgiInMap[i + 1]);
                fSwapped = true;
            }
        }
    } while (fSwapped);
}
}   // namespace f4m_141b0101c

// @f4 0x141b0108c
// XAPOBaseWaveHlpNameSpace::IsValidExtensibleWaveFormat   wavehlp.cpp:1175
#pragma push_macro("FALSE")
#pragma push_macro("TRUE")
#pragma push_macro("WAVE_FORMAT_EXTENSIBLE")
namespace f4m_141b0109c {
typedef int BOOL;
typedef unsigned char BYTE;
typedef unsigned short WORD;
typedef unsigned long DWORD;
#define FALSE 0
#define TRUE 1
#define WAVE_FORMAT_EXTENSIBLE 0xFFFE

#pragma pack(push, 1)
typedef struct tWAVEFORMATEX
{
    WORD wFormatTag;
    WORD nChannels;
    DWORD nSamplesPerSec;
    DWORD nAvgBytesPerSec;
    WORD nBlockAlign;
    WORD wBitsPerSample;
    WORD cbSize;
} WAVEFORMATEX;

struct WAVEFORMATEXTENSIBLE
{
    WAVEFORMATEX Format;
    union
    {
        WORD wValidBitsPerSample;
        WORD wSamplesPerBlock;
        WORD wReserved;
    } Samples;
    DWORD dwChannelMask;
    DWORD SubFormatData1;
    WORD SubFormatData2;
    WORD SubFormatData3;
    BYTE SubFormatData4[8];
};
#pragma pack(pop)

namespace XAPOBaseWaveHlpNameSpace
{

// src: reasoned name (sits among the wave format helpers of this namespace)
// A format without a channel mask is accepted; otherwise the mask needs one bit per channel.
BOOL IsValidChannelMask(const WAVEFORMATEX* pFormat)
{
    BOOL isValid = TRUE;
    if (pFormat->cbSize < sizeof(WAVEFORMATEXTENSIBLE) - sizeof(WAVEFORMATEX))
    {
        isValid = FALSE;
    }
    else
    {
        DWORD mask = reinterpret_cast<const WAVEFORMATEXTENSIBLE*>(pFormat)->dwChannelMask;
        if (mask != 0)
        {
        WORD bits = 0;
        while (mask != 0)
        {
            ++bits;
            mask &= mask - 1;
        }
        if (bits != pFormat->nChannels)
            isValid = FALSE;
        }
    }
    return isValid;
}

}
}   // namespace f4m_141b0109c
#pragma pop_macro("FALSE")
#pragma pop_macro("TRUE")
#pragma pop_macro("WAVE_FORMAT_EXTENSIBLE")

// @f4 0x141b010c4
// XAPOBaseWaveHlpNameSpace::IsValidXWMAWaveFormat   wavehlp.cpp:1122
#pragma push_macro("FALSE")
#pragma push_macro("TRUE")
#pragma push_macro("WAVE_FORMAT_EXTENSIBLE")
namespace f4m_141b010d4 {
typedef int BOOL;
typedef unsigned char BYTE;
typedef unsigned short WORD;
typedef unsigned long DWORD;
#define FALSE 0
#define TRUE 1
#define WAVE_FORMAT_EXTENSIBLE 0xFFFE

#pragma pack(push, 1)
typedef struct tWAVEFORMATEX
{
    WORD wFormatTag;
    WORD nChannels;
    DWORD nSamplesPerSec;
    DWORD nAvgBytesPerSec;
    WORD nBlockAlign;
    WORD wBitsPerSample;
    WORD cbSize;
} WAVEFORMATEX;

struct WAVEFORMATEXTENSIBLE
{
    WAVEFORMATEX Format;
    union
    {
        WORD wValidBitsPerSample;
        WORD wSamplesPerBlock;
        WORD wReserved;
    } Samples;
    DWORD dwChannelMask;
    DWORD SubFormatData1;
    WORD SubFormatData2;
    WORD SubFormatData3;
    BYTE SubFormatData4[8];
};
#pragma pack(pop)

namespace XAPOBaseWaveHlpNameSpace
{

// src: reasoned name (sits among the wave format helpers of this namespace)
BOOL IsValidWmaWaveFormat(const WAVEFORMATEX* pFormat)
{
    BOOL isValid = TRUE;
    if (pFormat->wBitsPerSample != 16)
        isValid = FALSE;
    if (pFormat->wFormatTag == WAVE_FORMAT_EXTENSIBLE)
    {
        if (reinterpret_cast<const WAVEFORMATEXTENSIBLE*>(pFormat)->Samples.wValidBitsPerSample != 16)
            isValid = FALSE;
    }
    if (pFormat->nBlockAlign == 0)
        isValid = FALSE;
    if (pFormat->nAvgBytesPerSec == 0)
        isValid = FALSE;
    return isValid;
}

}
}   // namespace f4m_141b010d4
#pragma pop_macro("FALSE")
#pragma pop_macro("TRUE")
#pragma pop_macro("WAVE_FORMAT_EXTENSIBLE")

// @f4 0x141b010fc
// XAPOBaseWaveHlpNameSpace::IsValidXma2WaveFormat   wavehlp.cpp:1021
#pragma push_macro("FALSE")
#pragma push_macro("TRUE")
namespace f4m_141b0110c {
typedef int BOOL;
typedef unsigned char BYTE;
typedef unsigned short WORD;
typedef unsigned long DWORD;
#define FALSE 0
#define TRUE 1

#pragma pack(push, 1)
typedef struct tWAVEFORMATEX
{
    WORD wFormatTag;
    WORD nChannels;
    DWORD nSamplesPerSec;
    DWORD nAvgBytesPerSec;
    WORD nBlockAlign;
    WORD wBitsPerSample;
    WORD cbSize;
} WAVEFORMATEX;

struct XMA2WAVEFORMATEX
{
    WAVEFORMATEX wfx;
    WORD NumStreams;
    DWORD ChannelMask;
    DWORD SamplesEncoded;
    DWORD BytesPerBlock;
    DWORD PlayBegin;
    DWORD PlayLength;
    DWORD LoopBegin;
    DWORD LoopLength;
    BYTE LoopCount;
    BYTE EncoderVersion;
    WORD BlockCount;
};
#pragma pack(pop)

namespace XAPOBaseWaveHlpNameSpace
{

// src: reasoned name (sits next to IsValidXmaWaveFormat and checks the XMA2 fields)
BOOL IsValidXma2WaveFormat(const WAVEFORMATEX* pFormat)
{
    const XMA2WAVEFORMATEX* pXma2 = reinterpret_cast<const XMA2WAVEFORMATEX*>(pFormat);
    BOOL isValid = TRUE;
    if (pFormat->nBlockAlign != pFormat->nChannels * 2)
        isValid = FALSE;
    if (pFormat->wBitsPerSample != 16)
        isValid = FALSE;
    if (pFormat->cbSize != sizeof(XMA2WAVEFORMATEX) - sizeof(WAVEFORMATEX))
    {
        isValid = FALSE;
    }
    else
    {
        if (pXma2->EncoderVersion < 3)
            isValid = FALSE;
        if (pXma2->BlockCount == 0)
            isValid = FALSE;
        if (pXma2->BytesPerBlock == 0 || pXma2->BytesPerBlock > 0x7ff800)
            isValid = FALSE;
        DWORD mask = pXma2->ChannelMask;
        if (mask != 0)
        {
            WORD bits = 0;
            do
            {
                ++bits;
                mask &= mask - 1;
            } while (mask != 0);
            if (bits != pFormat->nChannels)
                isValid = FALSE;
        }
        if (pXma2->NumStreams != (pFormat->nChannels + 1) / 2)
            isValid = FALSE;
        if (pXma2->PlayBegin + pXma2->PlayLength > pXma2->SamplesEncoded)
            isValid = FALSE;
        if (pXma2->LoopBegin + pXma2->LoopLength > pXma2->SamplesEncoded)
            isValid = FALSE;
    }
    return isValid;
}

}
}   // namespace f4m_141b0110c
#pragma pop_macro("FALSE")
#pragma pop_macro("TRUE")

// @f4 0x141b011b8
// XAPOBaseWaveHlpNameSpace::IsValidXmaWaveFormat   wavehlp.cpp:915
namespace f4m_141b011c8 {
// src: PC_PDB_2019 0x141b011c8 XAPOBaseWaveHlpNameSpace::IsValidXmaWaveFormat(pFormat)
// DirectX SDK XAPO code, Visual C++ 2005 SP1 /O1 /MD. Stand-in layouts.

#pragma pack(push, 1)
struct tWAVEFORMATEX { uint16_t wFormatTag; uint16_t nChannels; uint32_t nSamplesPerSec; uint32_t nAvgBytesPerSec; uint16_t nBlockAlign; uint16_t wBitsPerSample; uint16_t cbSize; };
struct XMASTREAMFORMAT { uint32_t PseudoBytesPerSec; uint32_t SampleRate; uint32_t LoopStart; uint32_t LoopEnd; uint8_t SubframeData; uint8_t Channels; uint16_t ChannelMask; };
struct XMAWAVEFORMAT { uint16_t FormatTag; uint16_t BitsPerSample; uint16_t EncodeOptions; uint16_t LargestSkip; uint16_t NumStreams; uint8_t LoopCount; uint8_t Version; XMASTREAMFORMAT XmaStreams[1]; };
#pragma pack(pop)

namespace XAPOBaseWaveHlpNameSpace {
int IsValidXmaWaveFormat(const tWAVEFORMATEX* pFormat)
{
    int result;
    if (pFormat->cbSize < 0x20) {
        result = 0;
    } else {
        const XMAWAVEFORMAT* pXma = (const XMAWAVEFORMAT*)pFormat;
        result = 1;
        if (pXma->BitsPerSample != 0x10) result = 0;
        if (pXma->Version != 2) result = 0;
        if (pXma->NumStreams == 0) result = 0;
        uint32_t rate = pXma->XmaStreams[0].SampleRate;
        if (rate == 0) result = 0;
        for (int i = 0; i < pXma->NumStreams; i++) {
            const XMASTREAMFORMAT* s = &pXma->XmaStreams[i];
            if (s->SampleRate != rate) result = 0;
            if ((s->SubframeData & 0xf) > 4) result = 0;
            if ((s->SubframeData & 0xf0) > 0x30) result = 0;
            if (s->Channels != 1 && s->Channels != 2) result = 0;
            uint16_t m = s->ChannelMask;
            if (m != 0) {
                uint16_t n = 0;
                for (; m != 0; m &= m - 1) n++;
                if (n != s->Channels) result = 0;
            }
        }
    }
    return result;
}
}
}   // namespace f4m_141b011c8

// @f4 0x141b01278
// XAPOBaseWaveHlpNameSpace::IsValidAdpcmWaveFormat   wavehlp.cpp:828
#pragma push_macro("FALSE")
#pragma push_macro("TRUE")
namespace f4m_141b01288 {
typedef int BOOL;
typedef unsigned char BYTE;
typedef unsigned short WORD;
typedef unsigned long DWORD;
#define FALSE 0
#define TRUE 1

#pragma pack(push, 1)
typedef struct tWAVEFORMATEX
{
    WORD wFormatTag;
    WORD nChannels;
    DWORD nSamplesPerSec;
    DWORD nAvgBytesPerSec;
    WORD nBlockAlign;
    WORD wBitsPerSample;
    WORD cbSize;
} WAVEFORMATEX;

struct ADPCMCOEFSET
{
    short iCoef1;
    short iCoef2;
};

struct ADPCMWAVEFORMAT
{
    WAVEFORMATEX wfx;
    WORD wSamplesPerBlock;
    WORD wNumCoef;
    ADPCMCOEFSET aCoef[7];
};
#pragma pack(pop)

extern const short DAT_142e0a088[7];
extern const short DAT_142e0a098[7];

namespace XAPOBaseWaveHlpNameSpace
{

// src: reasoned name (sits among the wave format helpers and checks the ADPCM fields)
BOOL IsValidAdpcmWaveFormat(const WAVEFORMATEX* pFormat)
{
    const ADPCMWAVEFORMAT* pAdpcm = reinterpret_cast<const ADPCMWAVEFORMAT*>(pFormat);
    BOOL isValid = TRUE;
    if (pFormat->nChannels != 1 && pFormat->nChannels != 2)
        isValid = FALSE;
    if (pFormat->wBitsPerSample != 4)
        isValid = FALSE;
    if (pFormat->cbSize != 32)
        isValid = FALSE;
    if (isValid)
    {
        if (pAdpcm->wNumCoef != 7)
        {
            isValid = FALSE;
        }
        else
        {
            for (int i = 0; i < 7; ++i)
            {
                if (pAdpcm->aCoef[i].iCoef1 != DAT_142e0a088[i])
                    isValid = FALSE;
                if (pAdpcm->aCoef[i].iCoef2 != DAT_142e0a098[i])
                    isValid = FALSE;
            }
        }
        if (pAdpcm->wSamplesPerBlock != (pFormat->nBlockAlign - 7 * pFormat->nChannels) * 8 / (4 * pFormat->nChannels) + 2)
            isValid = FALSE;
        if (pAdpcm->wSamplesPerBlock == 0)
            isValid = FALSE;
    }
    return isValid;
}

}
}   // namespace f4m_141b01288
#pragma pop_macro("FALSE")
#pragma pop_macro("TRUE")

// @f4 0x141b01334
// XAPOBaseWaveHlpNameSpace::IsValidFloatWaveFormat   wavehlp.cpp:765
#pragma push_macro("FALSE")
#pragma push_macro("TRUE")
#pragma push_macro("WAVE_FORMAT_EXTENSIBLE")
namespace f4m_141b01344 {
typedef int BOOL;
typedef unsigned char BYTE;
typedef unsigned short WORD;
typedef unsigned long DWORD;
#define FALSE 0
#define TRUE 1
#define WAVE_FORMAT_EXTENSIBLE 0xFFFE

#pragma pack(push, 1)
typedef struct tWAVEFORMATEX
{
    WORD wFormatTag;
    WORD nChannels;
    DWORD nSamplesPerSec;
    DWORD nAvgBytesPerSec;
    WORD nBlockAlign;
    WORD wBitsPerSample;
    WORD cbSize;
} WAVEFORMATEX;

struct WAVEFORMATEXTENSIBLE
{
    WAVEFORMATEX Format;
    union
    {
        WORD wValidBitsPerSample;
        WORD wSamplesPerBlock;
        WORD wReserved;
    } Samples;
    DWORD dwChannelMask;
    DWORD SubFormatData1;
    WORD SubFormatData2;
    WORD SubFormatData3;
    BYTE SubFormatData4[8];
};
#pragma pack(pop)

namespace XAPOBaseWaveHlpNameSpace
{

// src: reasoned name (sits among the wave format helpers of this namespace)
BOOL IsValidFloatWaveFormat(const WAVEFORMATEX* pFormat)
{
    BOOL isValid = TRUE;
    if (pFormat->wBitsPerSample != 32)
        isValid = FALSE;
    if (pFormat->wFormatTag == WAVE_FORMAT_EXTENSIBLE)
    {
        const WAVEFORMATEXTENSIBLE* pExtensible = reinterpret_cast<const WAVEFORMATEXTENSIBLE*>(pFormat);
        if (pExtensible->Samples.wValidBitsPerSample != 32 && pExtensible->Samples.wValidBitsPerSample != 0)
            isValid = FALSE;
    }
    if (pFormat->nBlockAlign != pFormat->nChannels * pFormat->wBitsPerSample / 8)
        isValid = FALSE;
    if (pFormat->nAvgBytesPerSec != pFormat->nSamplesPerSec * pFormat->nBlockAlign)
        isValid = FALSE;
    return isValid;
}

}
}   // namespace f4m_141b01344
#pragma pop_macro("FALSE")
#pragma pop_macro("TRUE")
#pragma pop_macro("WAVE_FORMAT_EXTENSIBLE")

// @f4 0x141b01394
// XAPOBaseWaveHlpNameSpace::IsValidPcmWaveFormat   wavehlp.cpp:691
#pragma push_macro("FALSE")
#pragma push_macro("TRUE")
#pragma push_macro("WAVE_FORMAT_EXTENSIBLE")
namespace f4m_141b013a4 {
typedef int BOOL;
typedef unsigned char BYTE;
typedef unsigned short WORD;
typedef unsigned long DWORD;
#define FALSE 0
#define TRUE 1
#define WAVE_FORMAT_EXTENSIBLE 0xFFFE

#pragma pack(push, 1)
typedef struct tWAVEFORMATEX
{
    WORD wFormatTag;
    WORD nChannels;
    DWORD nSamplesPerSec;
    DWORD nAvgBytesPerSec;
    WORD nBlockAlign;
    WORD wBitsPerSample;
    WORD cbSize;
} WAVEFORMATEX;

struct WAVEFORMATEXTENSIBLE
{
    WAVEFORMATEX Format;
    union
    {
        WORD wValidBitsPerSample;
        WORD wSamplesPerBlock;
        WORD wReserved;
    } Samples;
    DWORD dwChannelMask;
    DWORD SubFormatData1;
    WORD SubFormatData2;
    WORD SubFormatData3;
    BYTE SubFormatData4[8];
};
#pragma pack(pop)

namespace XAPOBaseWaveHlpNameSpace
{

// src: reasoned name (sits among the wave format helpers of this namespace)
BOOL IsValidPcmWaveFormat(const WAVEFORMATEX* pFormat)
{
    BOOL isValid = TRUE;
    if (pFormat->wBitsPerSample != 8 && pFormat->wBitsPerSample != 16 && pFormat->wBitsPerSample != 24 &&
        pFormat->wBitsPerSample != 32)
        isValid = FALSE;
    if (pFormat->wFormatTag == WAVE_FORMAT_EXTENSIBLE)
    {
        const WAVEFORMATEXTENSIBLE* pExtensible = reinterpret_cast<const WAVEFORMATEXTENSIBLE*>(pFormat);
        if (pExtensible->Samples.wValidBitsPerSample != 0 && pExtensible->Samples.wValidBitsPerSample != 8 &&
            pExtensible->Samples.wValidBitsPerSample != 16 && pExtensible->Samples.wValidBitsPerSample != 20 &&
            pExtensible->Samples.wValidBitsPerSample != 24 && pExtensible->Samples.wValidBitsPerSample != 32)
            isValid = FALSE;
        if (pExtensible->Samples.wValidBitsPerSample > pFormat->wBitsPerSample)
            isValid = FALSE;
    }
    if (pFormat->nBlockAlign != pFormat->nChannels * pFormat->wBitsPerSample / 8)
        isValid = FALSE;
    if (pFormat->nAvgBytesPerSec != pFormat->nSamplesPerSec * pFormat->nBlockAlign)
        isValid = FALSE;
    return isValid;
}

}
}   // namespace f4m_141b013a4
#pragma pop_macro("FALSE")
#pragma pop_macro("TRUE")
#pragma pop_macro("WAVE_FORMAT_EXTENSIBLE")

// @f4 0x141b01444
// XAPOBaseWaveHlpNameSpace::ChannelMaskFromWaveFormat   wavehlp.cpp:588
namespace f4m_141b01454 {
// DirectX SDK XMA 1 stream and file headers.
struct XmaStreamFormat
{
    uint32_t pseudoBytesPerSecond, sampleRate, loopStart, loopEnd;
    uint8_t subframeData, channels;
    uint16_t channelMask;
};
struct XmaWaveFormat
{
    uint16_t formatTag, bitsPerSample, encodeOptions, largestSkip, numStreams;
    uint8_t loopCount, version;
    XmaStreamFormat streams[1];
};
// The Windows multimedia SDK packs these format headers on byte boundaries.
#pragma pack(push, 1)
struct tWAVEFORMATEX
{
    uint16_t wFormatTag, nChannels;
    uint32_t nSamplesPerSec, nAvgBytesPerSec;
    uint16_t nBlockAlign, wBitsPerSample, cbSize;
};

struct WaveFormatExtensible
{
    tWAVEFORMATEX format;
    uint16_t validBitsPerSample;
    uint32_t channelMask;
    uint8_t subFormatGuid[16];
};

struct Xma2WaveFormat
{
    tWAVEFORMATEX format;
    uint16_t numStreams;
    uint32_t channelMask, samplesEncoded, bytesPerBlock;
    uint32_t playBegin, playLength, loopBegin, loopLength;
    uint8_t loopCount, encoderVersion;
    uint16_t blockCount;
};
#pragma pack(pop)

extern const uint32_t DAT_143843030[8];

namespace XAPOBaseWaveHlpNameSpace
{
    // The Windows SDK xapobase.lib names this helper and its eight-entry speaker-mask table.
    inline unsigned long GetPseudoChannelMask(unsigned long channels)
    {
        unsigned long mask = 0;
        if (channels >= 1 && channels <= 8)
            mask = DAT_143843030[channels - 1];
        return mask;
    }
}

// src: XMA stream masks and the WAVEFORMATEXTENSIBLE speaker layout.
namespace XAPOBaseWaveHlpNameSpace
{
unsigned long ChannelMaskFromWaveFormat(const tWAVEFORMATEX* format, int useDefaultMask)
{
    uint32_t mask = 0;
    if (format->wFormatTag == 0x165) {
        const XmaWaveFormat* xma = reinterpret_cast<const XmaWaveFormat*>(format);
        for (int i = 0; i < xma->numStreams; ++i) {
            uint16_t bits = xma->streams[i].channelMask;
            mask |= (bits & 0xff) | (bits >> 8);
        }
    } else if (format->wFormatTag == 0x166) {
        mask = reinterpret_cast<const Xma2WaveFormat*>(format)->channelMask;
    } else if (format->wFormatTag == 0xfffe) {
        mask = reinterpret_cast<const WaveFormatExtensible*>(format)->channelMask;
    } else if (format->nChannels == 1) {
        mask = 4;
    } else if (format->nChannels == 2) {
        mask = 3;
    } else if (useDefaultMask) {
        mask = XAPOBaseWaveHlpNameSpace::GetPseudoChannelMask(format->nChannels);
    }
    return mask;
}
}
}   // namespace f4m_141b01454

// @f4 0x141b014cc
// XAPOBaseWaveHlpNameSpace::GetWaveFormatSize   wavehlp.cpp:116
namespace f4m_141b014dc {
typedef int32_t BOOL;

// Wave format tags.  src: Windows mmreg.h
enum WaveFormatTags {
    WAVE_FORMAT_PCM = 0x0001,
    WAVE_FORMAT_XMA2 = 0x0165,
};

#pragma pack(push, 1)

// A wave format header, byte-packed as the Windows headers declare it.  src: Windows mmreg.h (WAVEFORMATEX)
struct WaveFormatEx {
    uint16_t wFormatTag;
    uint16_t nChannels;
    uint32_t nSamplesPerSec;
    uint32_t nAvgBytesPerSec;
    uint16_t nBlockAlign;
    uint16_t wBitsPerSample;
    uint16_t cbSize;
};

// The PCM wave format that has no extra-size field.  src: Windows mmreg.h (PCMWAVEFORMAT)
struct PcmWaveFormat {
    uint16_t wFormatTag;
    uint16_t nChannels;
    uint32_t nSamplesPerSec;
    uint32_t nAvgBytesPerSec;
    uint16_t nBlockAlign;
    uint16_t wBitsPerSample;
};

#pragma pack(pop)

// Size in bytes of a wave format: XMA2 formats take 0x20 bytes, a PCM format takes the size of the extended header
// when bFlag is set and of the plain PCM header otherwise, and every other format the header plus its extra bytes.
// src: PC_PDB_2019 0x141b014dc
size_t XAPOBaseWaveHlpNameSpace_GetWaveFormatSize(const WaveFormatEx* pWaveFormat, BOOL bFlag)
{
    if (pWaveFormat->wFormatTag == WAVE_FORMAT_XMA2) {
        return 0x20;
    }
    if (pWaveFormat->wFormatTag == WAVE_FORMAT_PCM) {
        return bFlag ? sizeof(WaveFormatEx) : sizeof(PcmWaveFormat);
    }
    return sizeof(WaveFormatEx) + pWaveFormat->cbSize;
}
}   // namespace f4m_141b014dc

// @f4 0x141b014fc
// XAPOBaseWaveHlpNameSpace::CompareMemoryOffset   wavehlp.cpp:86
namespace f4m_141b0150c {
// src: PC_PDB_2019 0x141b0150c XAPOBaseWaveHlpNameSpace::CompareMemoryOffset (library brief, PDB facts drop edec9b8)
// DirectX SDK XAPO code, built with Visual C++ 2005 SP1 /O1 /MD (kit route). The callee is the static CRT's memcmp-style compare.

uint64_t memcmp_f(uint64_t, uint64_t, uint64_t);

namespace XAPOBaseWaveHlpNameSpace {
uint32_t CompareMemoryOffset(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3)
{
    uint64_t r0;
    r0 = memcmp_f((a0 + a3), (a1 + a3), (a2 - a3));
    return (uint32_t)((uint32_t)r0 == 0);
}
}
}   // namespace f4m_141b0150c

// @f4 0x141b01534
// StringVPrintfWorkerA   strsafe.h:8951
namespace f4m_141b01544 {
// src: PC_PDB_2019 0x141b01544 StringVPrintfWorkerA (library brief, PDB facts drop edec9b8); the strsafe.h worker used by the
// DirectX SDK XAPO code, Visual C++ 2005 SP1 /O1 /MD (kit route).
long StringVPrintfWorkerA(char* pszDest, size_t cchDest, size_t* pcchNewDestLength, const char* pszFormat, va_list argList)
{
    long hr = 0;
    size_t cchMax = cchDest - 1;
    size_t cchNewDestLength = 0;
    int iRet = _vsnprintf(pszDest, cchMax, pszFormat, argList);

    if ((iRet < 0) || (((size_t)iRet) > cchMax))
    {
        pszDest[cchMax] = '\0';
        cchNewDestLength = cchMax;
        hr = (long)0x8007007A;
    }
    else if (((size_t)iRet) == cchMax)
    {
        pszDest[cchMax] = '\0';
        cchNewDestLength = cchMax;
    }
    else
    {
        cchNewDestLength = (size_t)iRet;
    }

    if (pcchNewDestLength)
    {
        *pcchNewDestLength = cchNewDestLength;
    }
    return hr;
}
}   // namespace f4m_141b01544

// @f4 0x141b016b4
// CXAPOBase::CXAPOBase   xapobase.cpp:154
namespace f4m_141b016c4 {
// src: PC_PDB_2019 0x141b016c4 CXAPOBase::CXAPOBase (library brief, PDB facts drop edec9b8); written as a free function over
// byte offsets of the object (Q4/Q9 debt). DirectX SDK XAPO code, Visual C++ 2005 SP1 /O1 /MD (kit route).

uint64_t CXAPOBase_ctor(uint8_t* a0, uint64_t a1)
{
    *(uint64_t*)(a0 + 0x8) = a1;
    *(uint32_t*)(a0 + 0x20) = 7;
    *(uint64_t*)(a0 + 0x10) = (uint64_t)0;
    *(uint64_t*)(a0 + 0x18) = (uint64_t)0;
    *(uint32_t*)(a0 + 0x24) = 1;
    *(uint32_t*)(a0 + 0x2c) = 1;
    *(uint32_t*)(a0 + 0x28) = 0;
    return (uint64_t)a0;
}
}   // namespace f4m_141b016c4

// @f4 0x141b016dc
// SetMixFromAngles   channelmatrix.cpp:130
namespace f4m_141b016ec {
extern "C" __declspec(dllimport) void* __stdcall GetProcessHeap();
extern "C" __declspec(dllimport) void* __stdcall HeapAlloc(void* heap, unsigned long flags, size_t bytes);
extern "C" __declspec(dllimport) int __stdcall HeapFree(void* heap, unsigned long flags, void* block);

void BubbleSort_f(float* fltValues, int* pIndices, int cCount);

// src: PC_PDB_2019 0x141b016ec
long SetMixFromAngles(int cSrcChannels, int cDstChannels, float* fltSrcAngles, float* fltDstAngles, float* fltMixMtx)
{
    long hr = 0;
    int* pSrcMap = 0;
    int* pDstMap = 0;
    float* pDstSum = 0;

    pSrcMap = (int*)HeapAlloc(GetProcessHeap(), 0, cSrcChannels * sizeof(int));
    if (!pSrcMap)
    {
        hr = 0x8007000e;
        goto lerror;
    }

    pDstMap = (int*)HeapAlloc(GetProcessHeap(), 0, cDstChannels * sizeof(int));
    if (!pDstMap)
    {
        hr = 0x8007000e;
        goto lerror;
    }

    pDstSum = (float*)HeapAlloc(GetProcessHeap(), 0, cDstChannels * sizeof(float));
    if (!pDstSum)
    {
        hr = 0x8007000e;
        goto lerror;
    }

    for (int i = 0; i < cSrcChannels; ++i)
        pSrcMap[i] = i;
    for (int i = 0; i < cDstChannels; ++i)
        pDstMap[i] = i;

    BubbleSort_f(fltSrcAngles, pSrcMap, cSrcChannels);
    BubbleSort_f(fltDstAngles, pDstMap, cDstChannels);

    int iSrcFirst = cSrcChannels;
    int iDstFirst = cDstChannels;
    for (int i = 0; i < cSrcChannels; ++i)
    {
        if (fltSrcAngles[i] >= 0.0f)
        {
            iSrcFirst = i;
            break;
        }
    }

    for (int i = 0; i < cDstChannels; ++i)
    {
        if (fltDstAngles[i] >= 0.0f)
        {
            iDstFirst = i;
            break;
        }
    }

    int cValidDst = cDstChannels - iDstFirst;

    for (int i = 0; i < cDstChannels; ++i)
    {
        pDstSum[i] = 0.0f;
        for (int j = 0; j < cSrcChannels; ++j)
            fltMixMtx[i * cSrcChannels + j] = 0.0f;
    }

    if (cValidDst > 0)
    {
        for (int iSrc = iSrcFirst; iSrc < cSrcChannels; iSrc++)
        {
            int iDst = iDstFirst;
            for (; iDst < cDstChannels; ++iDst)
            {
                if (fltSrcAngles[iSrc] <= fltDstAngles[iDst])
                    break;
            }

            int iDstNext = iDstFirst + (iDst - iDstFirst) % cValidDst;
            int iDstPrev = iDstFirst + (iDst - iDstFirst + cValidDst - 1) % cValidDst;

            float fltDiff = fltDstAngles[iDstNext] - fltDstAngles[iDstPrev];
            float fltSpan = fltDiff - floorf(fltDiff / 360.0f) * 360.0f;

            float fltDelta = fltSrcAngles[iSrc] - fltDstAngles[iDstPrev];
            float fltOffset = fltDelta - floorf(fltDelta / 360.0f) * 360.0f;

            if (iDstPrev == iDstNext)
            {
                fltMixMtx[pDstMap[iDstPrev] * cSrcChannels + pSrcMap[iSrc]] = 1.0f;
                pDstSum[pDstMap[iDstPrev]] += 1.0f;
            }
            else
            {
                if (fltSpan == 0.0f)
                {
                    hr = 0x80070057;
                    goto lerror;
                }

                double dAngle = (fltOffset / fltSpan) * 3.1415926535 * 0.5;
                float fltPrev = (float)cos(dAngle);
                if (fltPrev < 0.0f)
                    fltPrev = 0.0f;
                float fltNext = (float)sin(dAngle);
                if (fltNext < 0.0f)
                    fltNext = 0.0f;
                if (cDstChannels == 1)
                {
                    fltPrev = fltNext = 1.0f;
                }

                fltMixMtx[pDstMap[iDstPrev] * cSrcChannels + pSrcMap[iSrc]] = fltPrev;
                fltMixMtx[pDstMap[iDstNext] * cSrcChannels + pSrcMap[iSrc]] = fltNext;
                pDstSum[pDstMap[iDstPrev]] += fltPrev;
                pDstSum[pDstMap[iDstNext]] += fltNext;
            }
        }

        float fltMax = 0.0f;
        for (int i = 0; i < cDstChannels; ++i)
        {
            if (pDstSum[i] > fltMax)
                fltMax = pDstSum[i];
        }

        if (fltMax != 0.0f)
        {
            for (int d = 0; d < cDstChannels; ++d)
            {
                for (int s = 0; s < cSrcChannels; ++s)
                {
                    fltMixMtx[d * cSrcChannels + s] = (float)(int)((fltMixMtx[d * cSrcChannels + s] / fltMax) * 1000.0f + 0.5f) / 1000.0f;
                }
            }
        }
    }

lerror:
    HeapFree(GetProcessHeap(), 0, pSrcMap);
    HeapFree(GetProcessHeap(), 0, pDstMap);
    HeapFree(GetProcessHeap(), 0, pDstSum);
    return hr;
}
}   // namespace f4m_141b016ec

// @f4 0x141b01c14
// XAPOBaseWaveHlpNameSpace::GuidFromWaveFormat   wavehlp.cpp:551
namespace f4m_141b01c24 {
// src: PC_PDB_2019 0x141b01c24 XAPOBaseWaveHlpNameSpace::GuidFromWaveFormat (library brief, PDB facts drop edec9b8)
// DirectX SDK XAPO code, Visual C++ 2005 SP1 /O1 /MD (kit route).

#pragma pack(push, 1)
struct tWAVEFORMATEX { uint16_t wFormatTag; uint16_t nChannels; uint32_t nSamplesPerSec; uint32_t nAvgBytesPerSec; uint16_t nBlockAlign; uint16_t wBitsPerSample; uint16_t cbSize; };
struct _GUID { uint32_t Data1; uint16_t Data2; uint16_t Data3; uint64_t Data4; };   // Q14: Data4 held as one 8-byte field (guiddef.h has unsigned char[8]); with the array VS2005 /GS treats the local as a buffer and adds a cookie the game lacks
struct WAVEFORMATEXTENSIBLE { tWAVEFORMATEX Format; uint16_t wValidBitsPerSample; uint32_t dwChannelMask; _GUID SubFormat; };
#pragma pack(pop)
extern _GUID DAT_142e0a078;

namespace XAPOBaseWaveHlpNameSpace {
_GUID GuidFromWaveFormat(const tWAVEFORMATEX* pFormat)
{
    if (pFormat->wFormatTag == 0xfffe)
        return ((const WAVEFORMATEXTENSIBLE*)pFormat)->SubFormat;
    _GUID guid = DAT_142e0a078;
    guid.Data1 = pFormat->wFormatTag;
    return guid;
}
}
}   // namespace f4m_141b01c24

// @f4 0x141b01c4c
// XAPOBaseWaveHlpNameSpace::TagFromWaveFormat   wavehlp.cpp:514
namespace f4m_141b01c5c {
// src: PC_PDB_2019 0x141b01c5c XAPOBaseWaveHlpNameSpace::TagFromWaveFormat(pFormat) (library brief, PDB facts drop edec9b8)
// DirectX SDK XAPO code, Visual C++ 2005 SP1 /O1 /MD (kit route). Stand-in layouts of the wave format records.

#pragma pack(push, 1)
struct tWAVEFORMATEX { uint16_t wFormatTag; uint16_t nChannels; uint32_t nSamplesPerSec; uint32_t nAvgBytesPerSec; uint16_t nBlockAlign; uint16_t wBitsPerSample; uint16_t cbSize; };
struct GUID { uint32_t Data1; uint16_t Data2; uint16_t Data3; uint8_t Data4[8]; };
struct WAVEFORMATEXTENSIBLE { tWAVEFORMATEX Format; uint16_t wValidBitsPerSample; uint32_t dwChannelMask; GUID SubFormat; };
#pragma pack(pop)
extern uint8_t DAT_142e0a07c[];
uint64_t memcmp_f(const void*, const void*, uint32_t);

namespace XAPOBaseWaveHlpNameSpace {
uint16_t TagFromWaveFormat(const tWAVEFORMATEX* pFormat)
{
    uint32_t tag = pFormat->wFormatTag;   // Q14: widened local, compared as 16 bits, keeps the tag in eax for the return
    if ((uint16_t)tag == 0xfffe) {
        const WAVEFORMATEXTENSIBLE* pExt = (const WAVEFORMATEXTENSIBLE*)pFormat;
        if ((uint32_t)memcmp_f(&pExt->SubFormat.Data2, DAT_142e0a07c, 0xc) == 0)
            return (uint16_t)pExt->SubFormat.Data1;
        return 0;
    }
    return (uint16_t)tag;
}
}
}   // namespace f4m_141b01c5c

// @f4 0x141b01c88
// XAPOBaseWaveHlpNameSpace::AllocateWaveFormatCopy   wavehlp.cpp:374
namespace f4m_141b01c98 {
// src: PC_PDB_2019 0x141b01c98 XAPOBaseWaveHlpNameSpace::AllocateWaveFormatCopy (library brief, PDB facts drop edec9b8)
// DirectX SDK XAPO code, Visual C++ 2005 SP1 /O1 /MD (kit route).

#pragma pack(push, 1)
struct tWAVEFORMATEX { uint16_t wFormatTag; uint16_t nChannels; uint32_t nSamplesPerSec; uint32_t nAvgBytesPerSec; uint16_t nBlockAlign; uint16_t wBitsPerSample; uint16_t cbSize; };
#pragma pack(pop)

void* AllocateDefaultAlignedBytes(uint64_t);

namespace XAPOBaseWaveHlpNameSpace {

tWAVEFORMATEX* AllocateWaveFormatCopy(const tWAVEFORMATEX* pFormatSource)
{
    uint64_t nCopySize;
    uint64_t nAllocSize;
    if (pFormatSource->wFormatTag == 0x165) {
        nCopySize = 0x20;
    } else if (pFormatSource->wFormatTag == 1) {
        nCopySize = 0x10;
    } else {
        nCopySize = 0x12 + (uint64_t)pFormatSource->cbSize;
    }
    if (pFormatSource->wFormatTag == 0x165) {
        nAllocSize = 0x20;
    } else if (pFormatSource->wFormatTag == 1) {
        nAllocSize = 0x12;
    } else {
        nAllocSize = 0x12 + (uint64_t)pFormatSource->cbSize;
    }
    tWAVEFORMATEX* p = (tWAVEFORMATEX*)AllocateDefaultAlignedBytes(nAllocSize);
    if (p) {
        memcpy(p, pFormatSource, nCopySize);
        memset((uint8_t*)p + nCopySize, 0, nAllocSize - nCopySize);
    }
    return p;
}
}
}   // namespace f4m_141b01c98

// @f4 0x141b01d28
// XAPOBaseWaveHlpNameSpace::WaveFormatCopy   wavehlp.cpp:335
namespace f4m_141b01d38 {
// src: PC_PDB_2019 0x141b01d38 XAPOBaseWaveHlpNameSpace::WaveFormatCopy (library brief, PDB facts drop edec9b8)
// DirectX SDK XAPO code, Visual C++ 2005 SP1 /O1 /MD (kit route).
#pragma pack(push, 1)
struct tWAVEFORMATEX { uint16_t wFormatTag; uint16_t nChannels; uint32_t nSamplesPerSec; uint32_t nAvgBytesPerSec; uint16_t nBlockAlign; uint16_t wBitsPerSample; uint16_t cbSize; };
#pragma pack(pop)


namespace XAPOBaseWaveHlpNameSpace {
void WaveFormatCopy(const tWAVEFORMATEX* pFormatSource, tWAVEFORMATEX* pFormatDest, unsigned __int64* pnSizeDest)
{
    unsigned __int64 nSizeOld = *pnSizeDest;
    unsigned __int64 nSize;
    if (pFormatSource->wFormatTag == 0x165) {
        nSize = 0x20;
    } else if (pFormatSource->wFormatTag == 1) {
        nSize = 0x12;
    } else {
        nSize = sizeof(tWAVEFORMATEX) + pFormatSource->cbSize;
    }
    *pnSizeDest = nSize;
    if (nSize <= nSizeOld) { // Q14: operand order
        unsigned __int64 nCopy;
        if (pFormatSource->wFormatTag == 0x165) {
            nCopy = 0x20;
        } else if (pFormatSource->wFormatTag == 1) {
            nCopy = 0x10;
        } else {
            nCopy = sizeof(tWAVEFORMATEX) + pFormatSource->cbSize;
        }
        memcpy(pFormatDest, pFormatSource, nCopy);
        memset((uint8_t*)pFormatDest + nCopy, 0, nSizeOld - nCopy);
    }
}
}
}   // namespace f4m_141b01d38

// @f4 0x141b01db8
// XAPOBaseWaveHlpNameSpace::WaveFormatInitialize   wavehlp.cpp:174
namespace f4m_141b01dc8 {
// 0x141b01dc8 (388 B) XAPOBaseWaveHlpNameSpace::WaveFormatInitialize  // src: PDB 1.10.155
// DirectX SDK XAPO helper (xapobase.obj), Visual C++ 2005 SP1.
// src: Windows SDK mmreg.h / guiddef.h (tWAVEFORMATEX, WAVEFORMATEXTENSIBLE, ADPCMWAVEFORMAT, GUID)

typedef unsigned short WORD;
typedef unsigned long DWORD;

struct _GUID
{
    unsigned long Data1;
    unsigned short Data2;
    unsigned short Data3;
    unsigned char Data4[8];
};
typedef _GUID GUID;

#pragma pack(push, 1)
struct tWAVEFORMATEX
{
    WORD wFormatTag;
    WORD nChannels;
    DWORD nSamplesPerSec;
    DWORD nAvgBytesPerSec;
    WORD nBlockAlign;
    WORD wBitsPerSample;
    WORD cbSize;
};
#pragma pack(pop)
typedef tWAVEFORMATEX WAVEFORMATEX;

struct WAVEFORMATEXTENSIBLE
{
    WAVEFORMATEX Format;
    union
    {
        WORD wValidBitsPerSample;
        WORD wSamplesPerBlock;
        WORD wReserved;
    } Samples;
    DWORD dwChannelMask;
    GUID SubFormat;
};

#pragma pack(push, 2)
struct ADPCMCOEFSET
{
    short iCoef1;
    short iCoef2;
};

struct ADPCMWAVEFORMAT
{
    WAVEFORMATEX wfx;
    WORD wSamplesPerBlock;
    WORD wNumCoef;
    ADPCMCOEFSET aCoef[7];
};
#pragma pack(pop)

extern const GUID DAT_142e0a078;          // {00000000-0000-0010-8000-00aa00389b71} wave-format GUID template
extern const short DAT_142e0a088[7];      // standard ADPCM iCoef1 values
extern const short DAT_142e0a098[7];      // standard ADPCM iCoef2 values
extern const DWORD DAT_143843030[8];      // SPEAKER_MONO .. SPEAKER_7POINT1_SURROUND by channel count - 1

namespace XAPOBaseWaveHlpNameSpace
{
    inline GUID GuidFromTag(WORD wFormatTag)
    {
        GUID guid = DAT_142e0a078;
        guid.Data1 = wFormatTag;
        return guid;
    }

    void WaveFormatInitialize(WAVEFORMATEX* pFormat, size_t uFormatSize, WORD wFormatTag, WORD nChannels,
                              DWORD nSamplesPerSec, WORD wBitsPerSample, WORD wValidBitsPerSample,
                              DWORD dwChannelMask, WORD wSamplesPerAdpcmBlock)
    {
        WORD wBits = (wFormatTag == 2) ? 4 : ((wFormatTag == 3) ? 32 : 0);
        if (wBitsPerSample != 0)
            wBits = wBitsPerSample;

        pFormat->cbSize = (WORD)(uFormatSize - sizeof(WAVEFORMATEX));
        pFormat->wBitsPerSample = wBits;
        pFormat->nChannels = nChannels;
        pFormat->nSamplesPerSec = nSamplesPerSec;

        if (wFormatTag != 2)
        {
            pFormat->nBlockAlign = (WORD)(wBits * nChannels / 8);
            pFormat->nAvgBytesPerSec = pFormat->nBlockAlign * nSamplesPerSec;
        }
        else
        {
            ADPCMWAVEFORMAT* pAdpcm = (ADPCMWAVEFORMAT*)pFormat;
            pFormat->nBlockAlign = (WORD)(nChannels * 7 + (wSamplesPerAdpcmBlock - 2) * nChannels * 4 / 8);
            pFormat->nAvgBytesPerSec = pFormat->nBlockAlign * nSamplesPerSec / wSamplesPerAdpcmBlock;
            pAdpcm->wNumCoef = 7;
            pAdpcm->wSamplesPerBlock = wSamplesPerAdpcmBlock;
            for (int i = 0; i < 7; i++)
            {
                pAdpcm->aCoef[i].iCoef1 = DAT_142e0a088[i];
                pAdpcm->aCoef[i].iCoef2 = DAT_142e0a098[i];
            }
        }

        if (uFormatSize != sizeof(WAVEFORMATEXTENSIBLE))
        {
            pFormat->wFormatTag = wFormatTag;
        }
        else
        {
            WAVEFORMATEXTENSIBLE* pFormatEx = (WAVEFORMATEXTENSIBLE*)pFormat;
            pFormat->wFormatTag = 0xfffe;
            if (wValidBitsPerSample != 0)
                wBits = wValidBitsPerSample;
            pFormatEx->SubFormat = GuidFromTag(wFormatTag);
            pFormatEx->Samples.wValidBitsPerSample = wBits;
            if (dwChannelMask == 0xffffffff)
            {
                DWORD dwMask = 0;
                if ((DWORD)(nChannels - 1) <= 7)
                    dwMask = DAT_143843030[(DWORD)(nChannels - 1)];
                pFormatEx->dwChannelMask = dwMask;
            }
            else
            {
                pFormatEx->dwChannelMask = dwChannelMask;
            }
        }
    }
}
}   // namespace f4m_141b01dc8

// @f4 0x141b01f90
// StringCbPrintfA   strsafe.h:4715
namespace f4m_141b01fa0 {
// src: PC_PDB_2019 0x141b01fa0 StringCbPrintfA (library brief, PDB facts drop edec9b8)
// DirectX SDK XAPO code, Visual C++ 2005 SP1 /O1 /MD (kit route).

// strsafe.h helpers (STRSAFEWORKERAPI static __inline); the original inlines both into StringCbPrintfA.
static __inline long StringVPrintfWorkerA(char* pszDest, size_t cchDest, size_t* pcchNewDestLength, const char* pszFormat, va_list argList)
{
    long hr = 0;
    size_t cchMax = cchDest - 1;
    size_t cchNewDestLength = 0;
    int iRet = _vsnprintf(pszDest, cchMax, pszFormat, argList);

    if ((iRet < 0) || (((size_t)iRet) > cchMax))
    {
        pszDest[cchMax] = '\0';
        cchNewDestLength = cchMax;
        hr = (long)0x8007007A;
    }
    else if (((size_t)iRet) == cchMax)
    {
        pszDest[cchMax] = '\0';
        cchNewDestLength = cchMax;
    }
    else
    {
        cchNewDestLength = (size_t)iRet;
    }

    if (pcchNewDestLength)
    {
        *pcchNewDestLength = cchNewDestLength;
    }
    return hr;
}

static __inline long StringValidateDestA(const char* pszDest, size_t cchDest, const size_t cchMax)
{
    long hr = 0;

    if ((cchDest == 0) || (cchDest > cchMax))
    {
        hr = (long)0x80070057;
    }
    return hr;
}

long StringCbPrintfA(char* pszDest, unsigned __int64 cbDest, const char* pszFormat, ...)
{
    size_t cchDest = cbDest / sizeof(char);
    long hr = StringValidateDestA(pszDest, cchDest, 2147483647);

    if (hr >= 0)
    {
        va_list argList;
        va_start(argList, pszFormat);
        hr = StringVPrintfWorkerA(pszDest, cchDest, 0, pszFormat, argList);
        va_end(argList);
    }
    return hr;
}
}   // namespace f4m_141b01fa0

// @f4 0x141b02048
// SetMixFromChannelMask   channelmatrix.cpp:239
namespace f4m_141b02058 {
extern "C" __declspec(dllimport) void* __stdcall GetProcessHeap();
extern "C" __declspec(dllimport) void* __stdcall HeapAlloc(void* heap, unsigned long flags, size_t bytes);
extern "C" __declspec(dllimport) int __stdcall HeapFree(void* heap, unsigned long flags, void* block);

int SetMixFromAngles_f(int cSrcChannels, int cDstChannels, float* fltSrcAngles, float* fltDstAngles, float* fltMixMtx);

static inline int CountChannels(unsigned int mask)
{
    int count = 0;
    while (mask)
    {
        mask &= mask - 1;
        count++;
    }
    return count;
}

// src: PDB 1.10.155
long SetMixFromChannelMask(int cSrcChannels, int cDstChannels, unsigned int srcMask, unsigned int dstMask, float* fltMixMtx)
{
    if (cSrcChannels == 0 || cDstChannels == 0)
        return 0x80070057;

    if (srcMask != 0 && cSrcChannels != CountChannels(srcMask))
        return 0x80070057;
    if (dstMask != 0 && cDstChannels != CountChannels(dstMask))
        return 0x80070057;

    int fCommon = (srcMask == 0x3f || srcMask == 0x60f) && (dstMask == 0x3f || dstMask == 0x60f);
    if (srcMask == 0 || dstMask == 0)
        fCommon = 1;

    if (fCommon)
    {
        memset(fltMixMtx, 0, cSrcChannels * cDstChannels * sizeof(float));
        int count = cSrcChannels;
        if (cDstChannels < cSrcChannels)
            count = cDstChannels;
        for (int i = 0; i < count; ++i)
            fltMixMtx[i * (cSrcChannels + 1)] = 1.0f;
        return 0;
    }

    if (srcMask == 4)
    {
        fltMixMtx[0] = 1.0f;
        if (cDstChannels > 1)
        {
            fltMixMtx[1] = 1.0f;
            for (int i = 2; i < cDstChannels; ++i)
                fltMixMtx[i] = 0.0f;
        }
        return 0;
    }

    float rgfltSpeakerDirection[11] = {
        330.0f, 30.0f, 0.0f, -360.0f, 225.0f, 135.0f, 345.0f, 15.0f, 180.0f, 250.0f, 110.0f
    };

    long hr;
    unsigned int bit = 1;
    int cSrcCount = 0;
    int cDstCount = 0;
    float* pDstAngles = 0;
    float* pSrcAngles = (float*)HeapAlloc(GetProcessHeap(), 0, cSrcChannels * sizeof(float));
    if (!pSrcAngles)
    {
        hr = 0x8007000e;
        goto lerror;
    }
    pDstAngles = (float*)HeapAlloc(GetProcessHeap(), 0, cDstChannels * sizeof(float));
    if (!pDstAngles)
    {
        hr = 0x8007000e;
        goto lerror;
    }

    for (unsigned int i = 0; i < 11; ++i)
    {
        if (srcMask & bit)
        {
            if (cSrcCount == cSrcChannels)
            {
                hr = 0x80070057;
                goto lerror;
            }
            pSrcAngles[cSrcCount++] = rgfltSpeakerDirection[i];
        }
        if (dstMask & bit)
        {
            if (cDstCount == cDstChannels)
            {
                hr = 0x80070057;
                goto lerror;
            }
            pDstAngles[cDstCount++] = rgfltSpeakerDirection[i];
        }
        bit <<= 1;
    }

    for (int i = cSrcCount; i < cSrcChannels; ++i)
        pSrcAngles[i] = -360.0f;
    for (int i = cDstCount; i < cDstChannels; ++i)
        pDstAngles[i] = -360.0f;

    hr = SetMixFromAngles_f(cSrcChannels, cDstChannels, pSrcAngles, pDstAngles, fltMixMtx);
    if (hr < 0)
        goto lerror;

    int iSrc = 0;
    int iDst = 0;
    bit = 1;
    for (unsigned int i = 0; i < 11; ++i)
    {
        if (i < 11 && rgfltSpeakerDirection[i] >= 0.0f)
            goto loopend;

        if ((srcMask & bit) && (dstMask & bit))
            fltMixMtx[iDst * cSrcChannels + iSrc] = 1.0f;

        if (!(srcMask & bit) && (dstMask & bit))
        {
            if (!(bit & 8))
            {
                hr = 0x80004001;
                goto lerror;
            }
        }
        if ((srcMask & bit) && !(dstMask & bit))
        {
            if (bit & 8)
            {
                if (cSrcChannels == 1)
                {
                    for (int d = 0; d < cDstChannels; ++d)
                        fltMixMtx[d] = 1.0f / (float)cDstChannels;
                }
                else
                {
                    float fltLfe = 1.0f / (float)(cSrcChannels - 1);
                    for (int d = 0; d < cDstChannels; ++d)
                    {
                        for (int s = 0; s < cSrcChannels; ++s)
                        {
                            if (s == iSrc)
                                fltMixMtx[d * cSrcChannels + s] = fltLfe / ((float)cDstChannels + fltLfe);
                            else
                                fltMixMtx[d * cSrcChannels + s] = ((float)cDstChannels * fltMixMtx[d * cSrcChannels + s]) / ((float)cDstChannels + fltLfe);
                        }
                    }
                }
            }
            else
            {
                hr = 0x80004001;
                goto lerror;
            }
        }

    loopend:
        if (srcMask & bit)
            ++iSrc;
        if (dstMask & bit)
            ++iDst;
        bit <<= 1;
    }

lerror:
    HeapFree(GetProcessHeap(), 0, pSrcAngles);
    HeapFree(GetProcessHeap(), 0, pDstAngles);
    return hr;
}
}   // namespace f4m_141b02058

// @f4 0x141b02500
// XAPOBaseWaveHlpNameSpace::PrintWaveFormatDetails   wavehlp.cpp:1370
namespace f4m_141b02510 {
// src: PC_PDB_2019 0x141b02510 XAPOBaseWaveHlpNameSpace::PrintWaveFormatDetails (library brief, PDB facts drop edec9b8)
// DirectX SDK XAPO code, Visual C++ 2005 SP1 /O1 /MD (kit route).

#pragma pack(push, 1)
struct tWAVEFORMATEX {
    uint16_t wFormatTag;
    uint16_t nChannels;
    uint32_t nSamplesPerSec;
    uint32_t nAvgBytesPerSec;
    uint16_t nBlockAlign;
    uint16_t wBitsPerSample;
    uint16_t cbSize;
};
#pragma pack(pop)

long StringCbPrintfA(char* pszDest, unsigned __int64 cbDest, const char* pszFormat, ...);

namespace XAPOBaseWaveHlpNameSpace {
unsigned short TagFromWaveFormat(const tWAVEFORMATEX* pFormat);

void PrintWaveFormatDetails(const tWAVEFORMATEX* pFormat, char* pOutputString, unsigned __int64 nOutputStringSize)
{
    unsigned short tag = TagFromWaveFormat(pFormat);
    if (tag == 0x165) {
        StringCbPrintfA(pOutputString, nOutputStringSize, "XMA1");
        return;
    }
    const char* channels;
    if (pFormat->nChannels == 1) channels = "Mono";
    else if (pFormat->nChannels == 2) channels = "Stereo";
    else if (pFormat->nChannels == 3) channels = "2.1";
    else if (pFormat->nChannels == 4) channels = "Quad";
    else if (pFormat->nChannels == 5) channels = "4.1";
    else if (pFormat->nChannels == 6) channels = "5.1";
    else if (pFormat->nChannels == 7) channels = "6.1";
    else channels = (pFormat->nChannels == 8) ? "7.1" : "ManyChannels";
    const char* type;
    if (tag == 3) type = "Float";
    else if (tag == 2) type = "Adpcm";
    else if (tag == 0x166) type = "XMA2";
    else if (tag == 0x161) type = "WMAStd";
    else if (tag == 0x162) type = "WMAPro";
    else if (tag == 0x164) type = "WMASpdif";
    else if (tag == 0x92) type = "AC3Spdif";
    else if (tag != 1) type = "Unknown";
    else if (pFormat->wBitsPerSample == 8) type = "Pcm8Bit";
    else if (pFormat->wBitsPerSample == 16) type = "Pcm16Bit";
    else if (pFormat->wBitsPerSample == 24) type = "Pcm24Bit";
    else type = (pFormat->wBitsPerSample == 32) ? "Pcm32Bit" : "BadBitsPerSample";
    StringCbPrintfA(pOutputString, nOutputStringSize, "%luk%s%s", pFormat->nSamplesPerSec / 1000, type, channels);
}
}
}   // namespace f4m_141b02510

// @f4 0x141b026c4
// XAPOBaseWaveHlpNameSpace::WaveFillSilence   wavehlp.cpp:1333
namespace f4m_141b026d4 {
// src: PC_PDB_2019 0x141b026d4 XAPOBaseWaveHlpNameSpace::WaveFillSilence (library brief, PDB facts drop edec9b8)
// DirectX SDK XAPO code, Visual C++ 2005 SP1 /O1 /MD (kit route).

#pragma pack(push, 1)
struct tWAVEFORMATEX { uint16_t wFormatTag; uint16_t nChannels; uint32_t nSamplesPerSec; uint32_t nAvgBytesPerSec; uint16_t nBlockAlign; uint16_t wBitsPerSample; uint16_t cbSize; };
#pragma pack(pop)

namespace XAPOBaseWaveHlpNameSpace {
uint16_t TagFromWaveFormat(const tWAVEFORMATEX* pFormat);
}

namespace XAPOBaseWaveHlpNameSpace {
void WaveFillSilence(void* pvBuffer, unsigned __int64 nSizeInBytes, const tWAVEFORMATEX* pFormat)
{
    uint32_t fill;
    if (TagFromWaveFormat(pFormat) == 1 || TagFromWaveFormat(pFormat) == 3) {
        fill = (pFormat->wBitsPerSample == 8) ? 0x80 : 0;   // 8-bit PCM silence is 0x80
    } else {
        fill = 0;
    }
    memset(pvBuffer, fill, nSizeInBytes);
}
}
}   // namespace f4m_141b026d4

// @f4 0x141b02728
// XAPOBaseWaveHlpNameSpace::IsValidWaveFormat   wavehlp.cpp:1222
namespace f4m_141b02738 {
// src: PC_PDB_2019 0x141b02738 XAPOBaseWaveHlpNameSpace::IsValidWaveFormat(pFormat)
// DirectX SDK XAPO code, Visual C++ 2005 SP1 /O1 /MD. Stand-in layouts.

#pragma pack(push, 1)
struct tWAVEFORMATEX { uint16_t wFormatTag; uint16_t nChannels; uint32_t nSamplesPerSec; uint32_t nAvgBytesPerSec; uint16_t nBlockAlign; uint16_t wBitsPerSample; uint16_t cbSize; };
#pragma pack(pop)

int XAPOBaseWaveHlpNameSpace_IsValidXma2WaveFormat(const tWAVEFORMATEX*);
int XAPOBaseWaveHlpNameSpace_IsValidXmaWaveFormat(const tWAVEFORMATEX*);
int XAPOBaseWaveHlpNameSpace_IsValidXWMAWaveFormat(const tWAVEFORMATEX*);
int XAPOBaseWaveHlpNameSpace_IsValidFloatWaveFormat(const tWAVEFORMATEX*);
int XAPOBaseWaveHlpNameSpace_IsValidAdpcmWaveFormat(const tWAVEFORMATEX*);
int XAPOBaseWaveHlpNameSpace_IsValidPcmWaveFormat(const tWAVEFORMATEX*);
int XAPOBaseWaveHlpNameSpace_IsValidExtensibleWaveFormat(const tWAVEFORMATEX*);

namespace XAPOBaseWaveHlpNameSpace {
unsigned short TagFromWaveFormat(const tWAVEFORMATEX* pFormat);
void PrintWaveFormatDetails(const tWAVEFORMATEX* pFormat, char* pBuffer, size_t cchBuffer);

int IsValidWaveFormat(const tWAVEFORMATEX* pFormat)
{
    int result = 1;
    char szDetails[0x40];
    if (pFormat->wFormatTag != 0x165) {
        if (pFormat->nChannels == 0) result = 0;
        if (pFormat->nSamplesPerSec == 0) result = 0;
    }
    switch (TagFromWaveFormat(pFormat)) {
    case 1:
        if (!XAPOBaseWaveHlpNameSpace_IsValidPcmWaveFormat(pFormat)) result = 0;
        break;
    case 3:
        if (!XAPOBaseWaveHlpNameSpace_IsValidFloatWaveFormat(pFormat)) result = 0;
        break;
    case 2:
        if (!XAPOBaseWaveHlpNameSpace_IsValidAdpcmWaveFormat(pFormat)) result = 0;
        break;
    case 0x161:
    case 0x162:
        if (!XAPOBaseWaveHlpNameSpace_IsValidXWMAWaveFormat(pFormat)) result = 0;
        break;
    case 0x165:
        if (!XAPOBaseWaveHlpNameSpace_IsValidXmaWaveFormat(pFormat)) result = 0;
        break;
    case 0x166:
        if (!XAPOBaseWaveHlpNameSpace_IsValidXma2WaveFormat(pFormat)) result = 0;
        break;
    }
    if (pFormat->wFormatTag == 0xfffe)
        if (!XAPOBaseWaveHlpNameSpace_IsValidExtensibleWaveFormat(pFormat)) result = 0;
    if (!result && pFormat->wFormatTag != 0x165)
        PrintWaveFormatDetails(pFormat, szDetails, sizeof(szDetails));
    return result;
}
}
}   // namespace f4m_141b02738

// @f4 0x141b0283c
// XAPOBaseWaveHlpNameSpace::WaveFormatExtensibleCopy   wavehlp.cpp:418
namespace f4m_141b0284c {
// src: PC_PDB_2019 0x141b0284c XAPOBaseWaveHlpNameSpace::WaveFormatExtensibleCopy (PDB facts drop edec9b8)
// DirectX SDK XAPO code, Visual C++ 2005 SP1 /O1 /MD (kit route).
#pragma pack(push, 1)
struct tWAVEFORMATEX { uint16_t wFormatTag; uint16_t nChannels; uint32_t nSamplesPerSec; uint32_t nAvgBytesPerSec; uint16_t nBlockAlign; uint16_t wBitsPerSample; uint16_t cbSize; };
struct _GUID { uint32_t Data1; uint16_t Data2; uint16_t Data3; uint8_t Data4[8]; };
struct WAVEFORMATEXTENSIBLE { tWAVEFORMATEX Format; uint16_t wValidBitsPerSample; uint32_t dwChannelMask; _GUID SubFormat; };
#pragma pack(pop)
extern _GUID DAT_142e0a078;
unsigned long XAPOBaseWaveHlpNameSpace_ChannelMaskFromWaveFormat(const tWAVEFORMATEX* pFormat, int bGenerateIfNecessary);   // XAPOBaseWaveHlpNameSpace::ChannelMaskFromWaveFormat (PDB hint, not in the symbol map)

namespace XAPOBaseWaveHlpNameSpace {
void WaveFormatCopy(const tWAVEFORMATEX* pFormatSource, tWAVEFORMATEX* pFormatDest, unsigned __int64* pnSizeDest);
// Q14: the original inlines GuidFromWaveFormat's non-extensible path (it never calls 0x141b01c24) and reuses the tag read
// before WaveFormatCopy; a by-value helper on that tag reproduces the frame (a local _GUID in the body adds a /GS cookie).
static inline _GUID SubFormatFromTag(uint16_t wFormatTag)
{
    _GUID guid = DAT_142e0a078;
    guid.Data1 = wFormatTag;
    return guid;
}

void WaveFormatExtensibleCopy(const tWAVEFORMATEX* pFormatSource, WAVEFORMATEXTENSIBLE* pFormatDest, unsigned __int64* pnSizeDest, int bGenerateIfNecessary)
{
    uint16_t tag = pFormatSource->wFormatTag;   // Q14: read once before the copy, as in the original
    WaveFormatCopy(pFormatSource, &pFormatDest->Format, pnSizeDest);
    if (tag != 0xfffe) {
        pFormatDest->Format.wFormatTag = 0xfffe;
        pFormatDest->Format.cbSize = 22;
        pFormatDest->wValidBitsPerSample = pFormatSource->wBitsPerSample;
        pFormatDest->dwChannelMask = XAPOBaseWaveHlpNameSpace_ChannelMaskFromWaveFormat(pFormatSource, bGenerateIfNecessary);
        pFormatDest->SubFormat = SubFormatFromTag(tag);
        *pnSizeDest = sizeof(WAVEFORMATEXTENSIBLE);
    }
}
}
}   // namespace f4m_141b0284c

// @f4 0x141b028b8
// XAPOBaseWaveHlpNameSpace::AllocateWaveFormatInitialize   wavehlp.cpp:276
namespace f4m_141b028c8 {
// src: PC_PDB_2019 0x141b028c8 XAPOBaseWaveHlpNameSpace::AllocateWaveFormatInitialize
// DirectX SDK XAPO code, Visual C++ 2005 SP1 /O1 /MD (kit route).

#pragma pack(push, 1)
struct tWAVEFORMATEX { uint16_t wFormatTag; uint16_t nChannels; uint32_t nSamplesPerSec; uint32_t nAvgBytesPerSec; uint16_t nBlockAlign; uint16_t wBitsPerSample; uint16_t cbSize; };
#pragma pack(pop)

void* AllocateDefaultAlignedBytes(uint64_t);

namespace XAPOBaseWaveHlpNameSpace {
void WaveFormatInitialize(tWAVEFORMATEX*, uint64_t, uint16_t, uint16_t, unsigned long, uint16_t, uint16_t, unsigned long, uint16_t);

tWAVEFORMATEX* AllocateWaveFormatInitialize(uint64_t nFormatSize, uint16_t wFormatTag, uint16_t nChannels, unsigned long nSamplesPerSec, uint16_t wBitsPerSample, uint16_t wValidBitsPerSample, unsigned long dwChannelMask, uint16_t wSamplesPerAdpcmBlock)
{
    if (wFormatTag == 2) {
        nFormatSize = 0x32;
    } else {
        if (nFormatSize == 0) {
            nFormatSize = 0x12;
        }
        if (nChannels > 2 || dwChannelMask != 0 || (wValidBitsPerSample != 0 && wValidBitsPerSample != wBitsPerSample) || (wFormatTag == 1 && wBitsPerSample > 0x10)) {
            nFormatSize = 0x28;
        }
    }
    tWAVEFORMATEX* p = (tWAVEFORMATEX*)AllocateDefaultAlignedBytes(nFormatSize);
    if (p) {
        WaveFormatInitialize(p, nFormatSize, wFormatTag, nChannels, nSamplesPerSec, wBitsPerSample, wValidBitsPerSample, dwChannelMask, wSamplesPerAdpcmBlock);
    }
    return p;
}
}
}   // namespace f4m_141b028c8

// @f4 0x141b029a0
// CXAPOBase::LockForProcess   xapobase.cpp:615
namespace f4m_141b029b0 {
typedef long HRESULT;
typedef int BOOL;
typedef unsigned short WORD;
typedef unsigned long DWORD;
typedef unsigned int UINT32;

extern "C" __declspec(dllimport) void* __stdcall CoTaskMemAlloc(size_t cb);
extern "C" __declspec(dllimport) void __stdcall CoTaskMemFree(void* pv);

#pragma pack(push, 1)
typedef struct tWAVEFORMATEX
{
    WORD wFormatTag;
    WORD nChannels;
    DWORD nSamplesPerSec;
    DWORD nAvgBytesPerSec;
    WORD nBlockAlign;
    WORD wBitsPerSample;
    WORD cbSize;
} WAVEFORMATEX;

struct GUID
{
    DWORD Data1;
    WORD Data2;
    WORD Data3;
    unsigned char Data4[8];
};

typedef struct
{
    WAVEFORMATEX Format;
    union
    {
        WORD wValidBitsPerSample;
        WORD wSamplesPerBlock;
        WORD wReserved;
    } Samples;
    DWORD dwChannelMask;
    GUID SubFormat;
} WAVEFORMATEXTENSIBLE;
#pragma pack(pop)

#pragma pack(push, 1)
struct XAPO_REGISTRATION_PROPERTIES
{
    GUID clsid;
    wchar_t FriendlyName[256];
    wchar_t CopyrightInfo[256];
    UINT32 MajorVersion;
    UINT32 MinorVersion;
    UINT32 Flags;
    UINT32 MinInputBufferCount;
    UINT32 MaxInputBufferCount;
    UINT32 MinOutputBufferCount;
    UINT32 MaxOutputBufferCount;
};

struct XAPO_LOCKFORPROCESS_BUFFER_PARAMETERS
{
    const WAVEFORMATEX* pFormat;
    UINT32 MaxFrameCount;
};
#pragma pack(pop)

namespace XAPOBaseWaveHlpNameSpace
{
    WORD TagFromWaveFormat(const WAVEFORMATEX* pFormat);
}

extern const float DAT_142deffd0;
extern const UINT32 DAT_143843030[8];

// src: PC_PDB_2019 0x141b02058
HRESULT SetMixFromChannelMask(int InputChannelCount, int OutputChannelCount, UINT32 InputChannelMask, UINT32 OutputChannelMask, float* pMatrixCoefficients);
void* OAPIPELINE_GetOptimalMatrixMixFunction(UINT32 SrcFormatType, size_t InputChannelCount, size_t OutputChannelCount, UINT32 MatrixFlags);

struct IXAPO
{
    virtual long LockForProcess(UINT32 InputLockedParameterCount, const XAPO_LOCKFORPROCESS_BUFFER_PARAMETERS* pInputLockedParameters, UINT32 OutputLockedParameterCount, const XAPO_LOCKFORPROCESS_BUFFER_PARAMETERS* pOutputLockedParameters) = 0;
};

class CXAPOBase : public IXAPO
{
public:
    virtual long LockForProcess(UINT32 InputLockedParameterCount, const XAPO_LOCKFORPROCESS_BUFFER_PARAMETERS* pInputLockedParameters, UINT32 OutputLockedParameterCount, const XAPO_LOCKFORPROCESS_BUFFER_PARAMETERS* pOutputLockedParameters);

    const XAPO_REGISTRATION_PROPERTIES* m_pRegistrationProperties;  // 08
    void* m_pfnMatrixMixFunction;                                   // 10
    float* m_pfl32MatrixCoefficients;                               // 18
    UINT32 m_nSrcFormatType;                                        // 20
    BOOL m_fIsScalarMatrix;                                         // 24
    BOOL m_fIsLocked;                                               // 28
    long m_lReferenceCount;                                         // 2C
};

// src: PC_PDB_2019 0x141b029b0
long CXAPOBase::LockForProcess(UINT32 InputLockedParameterCount, const XAPO_LOCKFORPROCESS_BUFFER_PARAMETERS* pInputLockedParameters, UINT32 OutputLockedParameterCount, const XAPO_LOCKFORPROCESS_BUFFER_PARAMETERS* pOutputLockedParameters)
{
    for (size_t u = 0; u < InputLockedParameterCount; ++u)
    {
        if (m_pRegistrationProperties->Flags & 2)
        {
            XAPOBaseWaveHlpNameSpace::TagFromWaveFormat(pInputLockedParameters[u].pFormat);
            XAPOBaseWaveHlpNameSpace::TagFromWaveFormat(pOutputLockedParameters[u].pFormat);
        }
    }

    HRESULT hr = 0;
    if (2 == (m_pRegistrationProperties->Flags & 2))
    {
        UINT32 nInputChannels = pInputLockedParameters[0].pFormat->nChannels;
        UINT32 nOutputChannels = pOutputLockedParameters[0].pFormat->nChannels;

        m_pfl32MatrixCoefficients = (float*)CoTaskMemAlloc(nInputChannels * nOutputChannels * sizeof(float));
        if (m_pfl32MatrixCoefficients == 0)
        {
            hr = (HRESULT)0x8007000E;
        }
        else
        {
            const WAVEFORMATEX* pInputFormat = pInputLockedParameters[0].pFormat;
            WORD wBitsPerSample = pInputFormat->wBitsPerSample;
            WORD wValidBitsPerSample = wBitsPerSample;
            UINT32 dwInputChannelMask = 0;
            if (pInputFormat->wFormatTag == 0xFFFE)
            {
                dwInputChannelMask = ((const WAVEFORMATEXTENSIBLE*)pInputFormat)->dwChannelMask;
                wValidBitsPerSample = ((const WAVEFORMATEXTENSIBLE*)pInputFormat)->Samples.wValidBitsPerSample;
            }

            const WAVEFORMATEX* pOutputFormat = pOutputLockedParameters[0].pFormat;
            UINT32 dwOutputChannelMask = 0;
            if (pOutputFormat->wFormatTag == 0xFFFE)
                dwOutputChannelMask = ((const WAVEFORMATEXTENSIBLE*)pOutputFormat)->dwChannelMask;

            // Q14: the WORD casts and the unsigned constant are chosen for the bytes (mov eax, ebp / add eax, -1)
            if (dwInputChannelMask == 0 && (unsigned short)nInputChannels - 1U <= 7)
                dwInputChannelMask = DAT_143843030[(unsigned short)nInputChannels - 1U];
            if (dwOutputChannelMask == 0 && (unsigned short)nOutputChannels - 1U <= 7)
                dwOutputChannelMask = DAT_143843030[(unsigned short)nOutputChannels - 1U];

            hr = SetMixFromChannelMask(nInputChannels, nOutputChannels, dwInputChannelMask, dwOutputChannelMask, m_pfl32MatrixCoefficients);
            if (hr >= 0)
            {
                m_fIsScalarMatrix = 0;

                UINT32 uMatrixFlags = 4;
                if (nInputChannels == nOutputChannels)
                {
                    uMatrixFlags = 7;
                    for (size_t uOutput = 0; uOutput < nOutputChannels; ++uOutput)
                    {
                        for (size_t uInput = 0; uInput < nInputChannels; ++uInput)
                        {
                            if (uInput != uOutput)
                            {
                                if (m_pfl32MatrixCoefficients[uOutput * nInputChannels + uInput] != DAT_142deffd0)
                                    uMatrixFlags &= ~3;
                            }
                            else if (m_pfl32MatrixCoefficients[uOutput * nInputChannels + uInput] != m_pfl32MatrixCoefficients[0])
                            {
                                uMatrixFlags &= ~1;
                            }
                        }
                    }
                }

                if (uMatrixFlags & 1)
                {
                    CoTaskMemFree(m_pfl32MatrixCoefficients);
                    m_pfl32MatrixCoefficients = 0;
                    m_fIsScalarMatrix = 1;
                }

                if (XAPOBaseWaveHlpNameSpace::TagFromWaveFormat(pInputLockedParameters[0].pFormat) == 1)
                {
                    if (wBitsPerSample == 32)
                    {
                        if (wValidBitsPerSample == 32)
                        {
                            m_pfnMatrixMixFunction = OAPIPELINE_GetOptimalMatrixMixFunction(6, nInputChannels, nOutputChannels, uMatrixFlags);
                            m_nSrcFormatType = 6;
                        }
                        else if (wValidBitsPerSample == 24)
                        {
                            m_pfnMatrixMixFunction = OAPIPELINE_GetOptimalMatrixMixFunction(5, nInputChannels, nOutputChannels, uMatrixFlags);
                            m_nSrcFormatType = 5;
                        }
                        else
                        {
                            m_pfnMatrixMixFunction = OAPIPELINE_GetOptimalMatrixMixFunction(3, nInputChannels, nOutputChannels, uMatrixFlags);
                            m_nSrcFormatType = 3;
                        }
                    }
                    else if (wBitsPerSample == 24)
                    {
                        if (wValidBitsPerSample == 24)
                        {
                            m_pfnMatrixMixFunction = OAPIPELINE_GetOptimalMatrixMixFunction(4, nInputChannels, nOutputChannels, uMatrixFlags);
                            m_nSrcFormatType = 4;
                        }
                        else
                        {
                            m_pfnMatrixMixFunction = OAPIPELINE_GetOptimalMatrixMixFunction(2, nInputChannels, nOutputChannels, uMatrixFlags);
                            m_nSrcFormatType = 2;
                        }
                    }
                    else if (wBitsPerSample == 16)
                    {
                        m_pfnMatrixMixFunction = OAPIPELINE_GetOptimalMatrixMixFunction(1, nInputChannels, nOutputChannels, uMatrixFlags);
                        m_nSrcFormatType = 1;
                    }
                    else
                    {
                        m_pfnMatrixMixFunction = OAPIPELINE_GetOptimalMatrixMixFunction(0, nInputChannels, nOutputChannels, uMatrixFlags);
                        m_nSrcFormatType = 0;
                    }
                }
                else
                {
                    m_pfnMatrixMixFunction = OAPIPELINE_GetOptimalMatrixMixFunction(7, nInputChannels, nOutputChannels, uMatrixFlags);
                    m_nSrcFormatType = 7;
                }
            }
        }

        if (hr < 0)
        {
            if (m_pfl32MatrixCoefficients != 0)
            {
                CoTaskMemFree(m_pfl32MatrixCoefficients);
                m_pfl32MatrixCoefficients = 0;
            }
            m_pfnMatrixMixFunction = 0;
            m_fIsScalarMatrix = 0;
            m_nSrcFormatType = 7;
        }
    }

    if (hr >= 0)
        m_fIsLocked = 1;
    return hr;
}
}   // namespace f4m_141b029b0

// @f4 0x141b02c74
// CXAPOBase::ValidateFormatPair   xapobase.cpp:359
namespace f4m_141b02c84 {
// src: PC_PDB_2019 0x141b02c84 CXAPOBase::ValidateFormatPair (library brief, PDB facts drop edec9b8)
// DirectX SDK XAPO code, Visual C++ 2005 SP1 /O1 /MD (kit route). Stand-in types.

#pragma pack(push, 1)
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
struct tWAVEFORMATEXTENSIBLE
{
    tWAVEFORMATEX Format;
    uint16_t wValidBitsPerSample;
};
#pragma pack(pop)

struct XAPO_REGISTRATION_PROPERTIES
{
    uint8_t clsid[16];
    wchar_t FriendlyName[256];
    wchar_t CopyrightInfo[256];
    uint32_t MajorVersion;
    uint32_t MinorVersion;
    uint32_t Flags;   // +0x418: 1 channels, 2 frame rate, 4 bits per sample must match
};

class CXAPOBase
{
public:
    virtual void UnlockForProcess();
    const XAPO_REGISTRATION_PROPERTIES* m_pRegistrationProperties;
protected:
    long ValidateFormatPair(const tWAVEFORMATEX* pSupportedFormat, tWAVEFORMATEX* pRequestedFormat, int fOverwrite);
};

long CXAPOBase::ValidateFormatPair(const tWAVEFORMATEX* pSupportedFormat, tWAVEFORMATEX* pRequestedFormat, int fOverwrite)
{
    long hr = 0;
    if (m_pRegistrationProperties->Flags & 1) {
        if (pRequestedFormat->nChannels != pSupportedFormat->nChannels) {
            hr = (long)0x88970001;
            if (fOverwrite)
                pRequestedFormat->nChannels = pSupportedFormat->nChannels;
        }
    }
    if (m_pRegistrationProperties->Flags & 2) {
        if (pRequestedFormat->nSamplesPerSec != pSupportedFormat->nSamplesPerSec) {
            hr = (long)0x88970001;
            if (fOverwrite)
                pRequestedFormat->nSamplesPerSec = pSupportedFormat->nSamplesPerSec;
        }
    }
    if (m_pRegistrationProperties->Flags & 4) {
        if (pRequestedFormat->wBitsPerSample != pSupportedFormat->wBitsPerSample) {
            hr = (long)0x88970001;
            if (fOverwrite)
                pRequestedFormat->wBitsPerSample = pSupportedFormat->wBitsPerSample;
        }
        const tWAVEFORMATEXTENSIBLE* pS = (const tWAVEFORMATEXTENSIBLE*)pSupportedFormat;
        tWAVEFORMATEXTENSIBLE* pR = (tWAVEFORMATEXTENSIBLE*)pRequestedFormat;
        if (pSupportedFormat->wFormatTag == 0xfffe) {
            if (pRequestedFormat->wFormatTag == 0xfffe) {
                if (pR->wValidBitsPerSample != pS->wValidBitsPerSample) {
                    hr = (long)0x88970001;
                    if (fOverwrite)
                        pR->wValidBitsPerSample = pS->wValidBitsPerSample;
                }
            } else if (pRequestedFormat->wBitsPerSample != pS->wValidBitsPerSample) {
                hr = (long)0x88970001;
            }
        } else if (pRequestedFormat->wFormatTag == 0xfffe) {
            if (pR->wValidBitsPerSample != pSupportedFormat->wBitsPerSample) {
                hr = (long)0x88970001;
                if (fOverwrite)
                    pR->wValidBitsPerSample = pSupportedFormat->wBitsPerSample;
            }
        }
    }
    return hr;
}
}   // namespace f4m_141b02c84

// @f4 0x141b02d2c
// CXAPOBase::ValidateFormatDefault   xapobase.cpp:259
namespace f4m_141b02d3c {
// src: PC_PDB_2019 0x141b02d3c CXAPOBase::ValidateFormatDefault (PDB facts drop edec9b8)
// DirectX SDK XAPO code, Visual C++ 2005 SP1 /O1 /MD (kit route). Stand-in types.
#pragma pack(push, 1)
struct tWAVEFORMATEX { uint16_t wFormatTag; uint16_t nChannels; uint32_t nSamplesPerSec; uint32_t nAvgBytesPerSec; uint16_t nBlockAlign; uint16_t wBitsPerSample; uint16_t cbSize; };
struct _GUID { uint32_t Data1; uint16_t Data2; uint16_t Data3; uint8_t Data4[8]; };
struct WAVEFORMATEXTENSIBLE { tWAVEFORMATEX Format; uint16_t wValidBitsPerSample; uint32_t dwChannelMask; _GUID SubFormat; };
#pragma pack(pop)
extern _GUID DAT_142e0a078;

namespace XAPOBaseWaveHlpNameSpace {
int IsValidWaveFormat(const tWAVEFORMATEX* pFormat);
uint16_t TagFromWaveFormat(const tWAVEFORMATEX* pFormat);
}

// Q14: the original builds the IEEE-float SubFormat from the base wave-format GUID with Data1 = tag; a by-value
// helper reproduces it without a body-local GUID (which would add a /GS cookie). Same helper as WaveFormatExtensibleCopy.
static inline _GUID SubFormatFromTag(uint16_t wFormatTag)
{
    _GUID guid = DAT_142e0a078;
    guid.Data1 = wFormatTag;
    return guid;
}

class CXAPOBase
{
protected:
    virtual long ValidateFormatDefault(tWAVEFORMATEX* pFormat, int fOverwrite);
};

long CXAPOBase::ValidateFormatDefault(tWAVEFORMATEX* pFormat, int fOverwrite)
{
    long hr = 0;
    if (!XAPOBaseWaveHlpNameSpace::IsValidWaveFormat(pFormat)) {
        hr = (long)0x80070057;
    } else {
        if (XAPOBaseWaveHlpNameSpace::TagFromWaveFormat(pFormat) != 3) {
            hr = (long)0x88970001;
            if (fOverwrite) {
                if (pFormat->wFormatTag == 0xfffe)
                    ((WAVEFORMATEXTENSIBLE*)pFormat)->SubFormat = SubFormatFromTag(3);
                else
                    pFormat->wFormatTag = 3;
            }
        }
        if (pFormat->nChannels < 1) {
            hr = (long)0x88970001;
            if (fOverwrite)
                pFormat->nChannels = 1;
        } else if (pFormat->nChannels > 0x40) {
            hr = (long)0x88970001;
            if (fOverwrite)
                pFormat->nChannels = 0x40;
        }
        if (pFormat->nSamplesPerSec < 1000) {
            hr = (long)0x88970001;
            if (fOverwrite)
                pFormat->nSamplesPerSec = 1000;
        } else if (pFormat->nSamplesPerSec > 200000) {
            hr = (long)0x88970001;
            if (fOverwrite)
                pFormat->nSamplesPerSec = 200000;
        }
        if (pFormat->wBitsPerSample != 0x20) {
            hr = (long)0x88970001;
            if (fOverwrite)
                pFormat->wBitsPerSample = 0x20;
        }
        if (pFormat->wFormatTag == 0xfffe) {
            if (((WAVEFORMATEXTENSIBLE*)pFormat)->wValidBitsPerSample != 0x20) {
                hr = (long)0x88970001;
                if (fOverwrite)
                    ((WAVEFORMATEXTENSIBLE*)pFormat)->wValidBitsPerSample = 0x20;
            }
        }
    }
    return hr;
}
}   // namespace f4m_141b02d3c

// @f4 0x141b02e24
// XAPOAllocateWaveFormatExtensibleCopy   xapobase.cpp:98
namespace f4m_141b02e34 {
// src: PC_PDB_2019 0x141b02e34 XAPOAllocateWaveFormatExtensibleCopy (PDB facts drop edec9b8)
// DirectX SDK XAPO code, Visual C++ 2005 SP1 /O1 /MD (kit route).
#pragma pack(push, 1)
struct tWAVEFORMATEX { uint16_t wFormatTag; uint16_t nChannels; uint32_t nSamplesPerSec; uint32_t nAvgBytesPerSec; uint16_t nBlockAlign; uint16_t wBitsPerSample; uint16_t cbSize; };
struct _GUID { uint32_t Data1; uint16_t Data2; uint16_t Data3; uint8_t Data4[8]; };
struct WAVEFORMATEXTENSIBLE { tWAVEFORMATEX Format; uint16_t wValidBitsPerSample; uint32_t dwChannelMask; _GUID SubFormat; };
#pragma pack(pop)
extern _GUID DAT_142e0a078;
unsigned long XAPOBaseWaveHlpNameSpace_ChannelMaskFromWaveFormat(const tWAVEFORMATEX* pFormat, int bGenerateIfNecessary);
extern "C" __declspec(dllimport) void* __stdcall CoTaskMemAlloc(size_t);

// Q14: by-value helper for the SubFormat (base wave-format GUID with Data1 = tag); a body-local GUID adds a /GS cookie.
static inline _GUID SubFormatFromTag(uint16_t wFormatTag)
{
    _GUID guid = DAT_142e0a078;
    guid.Data1 = wFormatTag;
    return guid;
}

tWAVEFORMATEX* XAPOAllocateWaveFormatExtensibleCopy(const tWAVEFORMATEX* pSourceFormat)
{
    size_t nDestSize;
    if (pSourceFormat->wFormatTag == 0x165) {
        nDestSize = 0x20;
    } else if (pSourceFormat->wFormatTag == 1) {
        nDestSize = 0x12;
    } else {
        nDestSize = 0x12 + (size_t)pSourceFormat->cbSize;
    }
    if (nDestSize < 0x28) { // Q14: a separate clamp to sizeof(WAVEFORMATEXTENSIBLE) after the chain, as the original branches
        nDestSize = 0x28;
    }
    WAVEFORMATEXTENSIBLE* p = (WAVEFORMATEXTENSIBLE*)CoTaskMemAlloc(nDestSize);
    if (p) {
        size_t nCopy;
        if (pSourceFormat->wFormatTag == 0x165) {
            nCopy = 0x20;
        } else if (pSourceFormat->wFormatTag == 1) {
            nCopy = 0x10;
        } else {
            nCopy = 0x12 + (size_t)pSourceFormat->cbSize;
        }
        memcpy(p, pSourceFormat, nCopy);
        memset((uint8_t*)p + nCopy, 0, nDestSize - nCopy);
        if (pSourceFormat->wFormatTag != 0xfffe) {
            p->wValidBitsPerSample = pSourceFormat->wBitsPerSample;
            p->dwChannelMask = XAPOBaseWaveHlpNameSpace_ChannelMaskFromWaveFormat(pSourceFormat, 1);
            p->Format.cbSize = 22;
            p->Format.wFormatTag = 0xfffe;
            p->SubFormat = SubFormatFromTag(pSourceFormat->wFormatTag);
        }
    }
    return (tWAVEFORMATEX*)p;
}
}   // namespace f4m_141b02e34

// @f4 0x141b02f18
// XAPOBaseWaveHlpNameSpace::AllocateWaveFormatExtensibleCopy   wavehlp.cpp:475
namespace f4m_141b02f28 {
// src: PC_PDB_2019 0x141b02f28 XAPOBaseWaveHlpNameSpace::AllocateWaveFormatExtensibleCopy (library brief, PDB facts drop edec9b8)
// DirectX SDK XAPO code, Visual C++ 2005 SP1 /O1 /MD (kit route).

#pragma pack(push, 1)
struct tWAVEFORMATEX { uint16_t wFormatTag; uint16_t nChannels; uint32_t nSamplesPerSec; uint32_t nAvgBytesPerSec; uint16_t nBlockAlign; uint16_t wBitsPerSample; uint16_t cbSize; };
struct GUID { uint32_t Data1; uint16_t Data2; uint16_t Data3; uint8_t Data4[8]; };
struct WAVEFORMATEXTENSIBLE { tWAVEFORMATEX Format; uint16_t wValidBitsPerSample; uint32_t dwChannelMask; GUID SubFormat; };
#pragma pack(pop)

void* AllocateDefaultAlignedBytes(uint64_t);

namespace XAPOBaseWaveHlpNameSpace {
void WaveFormatExtensibleCopy(const tWAVEFORMATEX*, WAVEFORMATEXTENSIBLE*, uint64_t*, int);

WAVEFORMATEXTENSIBLE* AllocateWaveFormatExtensibleCopy(const tWAVEFORMATEX* pFormatSource, int bGenerateIfNecessary)
{
    uint64_t nDestSize;
    uint64_t nSize; // Q14: temporary for the pre-clamp size
    if (pFormatSource->wFormatTag == 0x165) {
        nSize = 0x20;
    } else if (pFormatSource->wFormatTag == 1) {
        nSize = 0x12;
    } else {
        nSize = 0x12 + (uint64_t)pFormatSource->cbSize;
    }
    nDestSize = (nSize < 0x28) ? 0x28 : nSize; // Q14
    WAVEFORMATEXTENSIBLE* p = (WAVEFORMATEXTENSIBLE*)AllocateDefaultAlignedBytes(nDestSize);
    if (p) {
        WaveFormatExtensibleCopy(pFormatSource, p, &nDestSize, bGenerateIfNecessary);
    }
    return p;
}
}
}   // namespace f4m_141b02f28

// @f4 0x141b02f98
// CXAPOBase::IsOutputFormatSupported   xapobase.cpp:550
namespace f4m_141b02fa8 {
// src: PC_PDB_2019 0x141b02fa8 CXAPOBase::IsOutputFormatSupported (PDB name)
// DirectX SDK XAPO code, Visual C++ 2005 SP1 /O1 /MD. Stand-in types.

#pragma pack(push, 1)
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
#pragma pack(pop)

extern "C" __declspec(dllimport) void __stdcall CoTaskMemFree(void*);

namespace XAPOBaseWaveHlpNameSpace
{
    int IsValidWaveFormat(const tWAVEFORMATEX* pFormat);
}
tWAVEFORMATEX* XAPOAllocateWaveFormatExtensibleCopy(const tWAVEFORMATEX* pFormat);

// IXAPO order (IUnknown, then GetRegistrationProperties ... CalcOutputFrames); ValidateFormatDefault is slot 13 (+0x68).
class CXAPOBase
{
public:
    virtual long QueryInterface(const void* riid, void** ppvObject);
    virtual unsigned long AddRef();
    virtual unsigned long Release();
    virtual long GetRegistrationProperties(void** ppRegProps);
    virtual long IsInputFormatSupported(const tWAVEFORMATEX* pOutputFormat, const tWAVEFORMATEX* pRequestedInputFormat, tWAVEFORMATEX** ppSupportedInputFormat);
    virtual long IsOutputFormatSupported(const tWAVEFORMATEX* pInputFormat, const tWAVEFORMATEX* pRequestedOutputFormat, tWAVEFORMATEX** ppSupportedOutputFormat);
    virtual long Initialize(const void* pData, unsigned int cbDataSize);
    virtual void Reset();
    virtual long LockForProcess(unsigned int InputLockedParameterCount, const void* pInputLockedParameters, unsigned int OutputLockedParameterCount, const void* pOutputLockedParameters);
    virtual void UnlockForProcess();
    virtual void Process(unsigned int InputProcessParameterCount, const void* pInputProcessParameters, unsigned int OutputProcessParameterCount, void* pOutputProcessParameters, int IsEnabled);
    virtual unsigned int CalcInputFrames(unsigned int OutputFrameCount);
    virtual unsigned int CalcOutputFrames(unsigned int InputFrameCount);
protected:
    virtual long ValidateFormatDefault(tWAVEFORMATEX* pFormat, int fOverwrite);
    long ValidateFormatPair(const tWAVEFORMATEX* pSupportedFormat, tWAVEFORMATEX* pRequestedFormat, int fOverwrite);
};

long CXAPOBase::IsOutputFormatSupported(const tWAVEFORMATEX* pInputFormat, const tWAVEFORMATEX* pRequestedOutputFormat, tWAVEFORMATEX** ppSupportedOutputFormat)
{
    int fAllocated = 0;
    tWAVEFORMATEX* pSupported = (tWAVEFORMATEX*)pRequestedOutputFormat;
    long hr = ValidateFormatDefault((tWAVEFORMATEX*)pInputFormat, 0);
    if (hr < 0) {
        hr = (long)0x80070057;
    } else {
        if (!XAPOBaseWaveHlpNameSpace::IsValidWaveFormat(pRequestedOutputFormat))
            hr = (long)0x80070057;
        if (hr >= 0) {
            if (ppSupportedOutputFormat) {
                pSupported = XAPOAllocateWaveFormatExtensibleCopy(pRequestedOutputFormat);
                fAllocated = 1;
                hr = pSupported ? 0 : (long)0x8007000e;
            }
        }
        if (hr >= 0) {
            hr = ValidateFormatDefault(pSupported, fAllocated);
            if (hr >= 0)
                hr = ValidateFormatPair(pInputFormat, pSupported, fAllocated);
        }
        if (hr >= 0) {
            if (fAllocated)
                CoTaskMemFree(pSupported);
        } else if (fAllocated && pSupported) {
            if (hr == (long)0x88970001)
                *ppSupportedOutputFormat = pSupported;
            else
                CoTaskMemFree(pSupported);
        }
    }
    return hr;
}
}   // namespace f4m_141b02fa8

// @f4 0x141b03094
// CXAPOBase::IsInputFormatSupported   xapobase.cpp:472
namespace f4m_141b030a4 {
// src: PC_PDB_2019 0x141b030a4 CXAPOBase::IsInputFormatSupported (PDB name)
// DirectX SDK XAPO code, Visual C++ 2005 SP1 /O1 /MD. Stand-in types.

#pragma pack(push, 1)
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
#pragma pack(pop)

extern "C" __declspec(dllimport) void __stdcall CoTaskMemFree(void*);

namespace XAPOBaseWaveHlpNameSpace
{
    int IsValidWaveFormat(const tWAVEFORMATEX* pFormat);
}
tWAVEFORMATEX* XAPOAllocateWaveFormatExtensibleCopy(const tWAVEFORMATEX* pFormat);

// IXAPO order (IUnknown, then GetRegistrationProperties ... CalcOutputFrames); ValidateFormatDefault is slot 13 (+0x68).
class CXAPOBase
{
public:
    virtual long QueryInterface(const void* riid, void** ppvObject);
    virtual unsigned long AddRef();
    virtual unsigned long Release();
    virtual long GetRegistrationProperties(void** ppRegProps);
    virtual long IsInputFormatSupported(const tWAVEFORMATEX* pOutputFormat, const tWAVEFORMATEX* pRequestedInputFormat, tWAVEFORMATEX** ppSupportedInputFormat);
    virtual long IsOutputFormatSupported(const tWAVEFORMATEX* pInputFormat, const tWAVEFORMATEX* pRequestedOutputFormat, tWAVEFORMATEX** ppSupportedOutputFormat);
    virtual long Initialize(const void* pData, unsigned int cbDataSize);
    virtual void Reset();
    virtual long LockForProcess(unsigned int InputLockedParameterCount, const void* pInputLockedParameters, unsigned int OutputLockedParameterCount, const void* pOutputLockedParameters);
    virtual void UnlockForProcess();
    virtual void Process(unsigned int InputProcessParameterCount, const void* pInputProcessParameters, unsigned int OutputProcessParameterCount, void* pOutputProcessParameters, int IsEnabled);
    virtual unsigned int CalcInputFrames(unsigned int OutputFrameCount);
    virtual unsigned int CalcOutputFrames(unsigned int InputFrameCount);
protected:
    virtual long ValidateFormatDefault(tWAVEFORMATEX* pFormat, int fOverwrite);
    long ValidateFormatPair(const tWAVEFORMATEX* pSupportedFormat, tWAVEFORMATEX* pRequestedFormat, int fOverwrite);
};

long CXAPOBase::IsInputFormatSupported(const tWAVEFORMATEX* pOutputFormat, const tWAVEFORMATEX* pRequestedInputFormat, tWAVEFORMATEX** ppSupportedInputFormat)
{
    int fAllocated = 0;
    tWAVEFORMATEX* pSupported = (tWAVEFORMATEX*)pRequestedInputFormat;
    long hr = ValidateFormatDefault((tWAVEFORMATEX*)pOutputFormat, 0);
    if (hr < 0) {
        hr = (long)0x80070057;
    } else {
        if (!XAPOBaseWaveHlpNameSpace::IsValidWaveFormat(pRequestedInputFormat))
            hr = (long)0x80070057;
        if (hr >= 0) {
            if (ppSupportedInputFormat) {
                pSupported = XAPOAllocateWaveFormatExtensibleCopy(pRequestedInputFormat);
                fAllocated = 1;
                hr = pSupported ? 0 : (long)0x8007000e;
            }
        }
        if (hr >= 0) {
            hr = ValidateFormatDefault(pSupported, fAllocated);
            if (hr >= 0)
                hr = ValidateFormatPair(pOutputFormat, pSupported, fAllocated);
        }
        if (hr >= 0) {
            if (fAllocated)
                CoTaskMemFree(pSupported);
        } else if (fAllocated && pSupported) {
            if (hr == (long)0x88970001)
                *ppSupportedInputFormat = pSupported;
            else
                CoTaskMemFree(pSupported);
        }
    }
    return hr;
}
}   // namespace f4m_141b030a4

// @f4 0x141b00cb4
// SwapValues<int>, SwapValues<float>   channelmatrix.cpp
template <typename T>
void SwapValues(T *pA, T *pB) {
    T Temp = *pA;
    *pA = *pB;
    *pB = Temp;
}

template void SwapValues<int>(int *, int *);
template void SwapValues<float>(float *, float *);

// @f4 0x141b01078
// CountBits   channelmatrix.cpp
int CountBits(unsigned int uValue) {
    int nBits;
    for (nBits = 0; uValue; nBits++)
        uValue &= uValue - 1;
    return nBits;
}

struct _GUID {
    unsigned long Data1;
    unsigned short Data2;
    unsigned short Data3;
    unsigned char Data4[8];
};

namespace XAPOBaseWaveHlpNameSpace {
// @f4 0x141b00cd0
// ChannelsSpecifiedInMask<unsigned long>, ChannelsSpecifiedInMask<unsigned short>   wavehlp.h
template <typename T>
unsigned short ChannelsSpecifiedInMask(T ChannelMask) {
    unsigned short nChannels = 0;
    while (ChannelMask) {
        nChannels++;
        ChannelMask &= ChannelMask - 1;
    }
    return nChannels;
}

template unsigned short ChannelsSpecifiedInMask<unsigned long>(unsigned long);
template unsigned short ChannelsSpecifiedInMask<unsigned short>(unsigned short);

// @f4 0x141b01428
// GetPseudoChannelMask   wavehlp.cpp
unsigned long GetPseudoChannelMask(unsigned long nChannels) {
    // mono, stereo, 2.1, quad, 4.1, 5.1, 6.1, 7.1
    static const unsigned long ChannelMasks[] = { 0x4, 0x3, 0xb, 0x33, 0x3b, 0x3f, 0x70f, 0x63f };
    unsigned long ChannelMask = 0;
    if (nChannels > 0 && nChannels <= 8)
        ChannelMask = ChannelMasks[nChannels - 1];
    return ChannelMask;
}

// @f4 0x141b0151c
// GuidFromWaveFormatTag   wavehlp.cpp
extern const _GUID g_guidWaveFormatExtensibleBase;

_GUID GuidFromWaveFormatTag(unsigned short wFormatTag) {
    _GUID guid = g_guidWaveFormatExtensibleBase;
    guid.Data1 = wFormatTag;
    return guid;
}
}

// @f4 0x141b015a8
// StringLengthWorkerW, StringLengthWorkerA, StringCchLengthW, StringValidateDestA   strsafe.h
#define STRSAFE_INVALID_PARAMETER ((long)0x80070057L)
#define STRSAFE_MAX 2147483647

inline long StringLengthWorkerW(const unsigned short *psz, size_t cchMax, size_t *pcchLength) {
    long hr = 0;
    size_t cchOriginalMax = cchMax;
    while (cchMax && (*psz != '\0')) {
        psz++;
        cchMax--;
    }
    if (cchMax == 0)
        hr = STRSAFE_INVALID_PARAMETER;
    if (pcchLength) {
        if (hr >= 0)
            *pcchLength = cchOriginalMax - cchMax;
        else
            *pcchLength = 0;
    }
    return hr;
}

inline long StringLengthWorkerA(const char *psz, size_t cchMax, size_t *pcchLength) {
    long hr = 0;
    size_t cchOriginalMax = cchMax;
    while (cchMax && (*psz != '\0')) {
        psz++;
        cchMax--;
    }
    if (cchMax == 0)
        hr = STRSAFE_INVALID_PARAMETER;
    if (pcchLength) {
        if (hr >= 0)
            *pcchLength = cchOriginalMax - cchMax;
        else
            *pcchLength = 0;
    }
    return hr;
}

// The original calls them in places where they are not inlined, so its object has them, too.
long (*pStringLengthWorkerW)(const unsigned short *, size_t, size_t *) = StringLengthWorkerW;
long (*pStringLengthWorkerA)(const char *, size_t, size_t *) = StringLengthWorkerA;

long __stdcall StringCchLengthW(const unsigned short *psz, size_t cchMax, size_t *pcchLength) {
    long hr;
    if ((psz == NULL) || (cchMax > STRSAFE_MAX))
        hr = STRSAFE_INVALID_PARAMETER;
    else
        hr = StringLengthWorkerW(psz, cchMax, pcchLength);
    if ((hr < 0) && pcchLength)
        *pcchLength = 0;
    return hr;
}

long StringValidateDestA(const char *pszDest, size_t cchDest, size_t *pcchDestLength, const size_t cchMax) {
    long hr = 0;
    if ((cchDest == 0) || (cchDest > cchMax))
        hr = STRSAFE_INVALID_PARAMETER;
    if (pcchDestLength) {
        if (hr >= 0)
            hr = StringLengthWorkerA(pszDest, cchDest, pcchDestLength);
        else
            *pcchDestLength = 0;
    }
    return hr;
}

// @f4 0x141b00fd0
// IUnknown::IUnknown, IXAPO::IXAPO, IXAPOParameters::IXAPOParameters   xapo.h
struct __declspec(novtable) IUnknown {
    IUnknown();
    virtual long __stdcall QueryInterface(const _GUID &riid, void **ppvObject) = 0;
    virtual unsigned long __stdcall AddRef() = 0;
    virtual unsigned long __stdcall Release() = 0;
};

struct __declspec(novtable) IXAPO : public IUnknown {
    IXAPO();
};

struct __declspec(novtable) IXAPOParameters : public IUnknown {
    IXAPOParameters();
};

IUnknown::IUnknown() {
}

IXAPO::IXAPO() {
}

IXAPOParameters::IXAPOParameters() {
}
