#pragma once
#include "bscore/bstarray.h"
#include "sdk/directx/include/audiodefs.h"
#include "sdk/directx/include/xma2defs.h"

class BSTArrayHeapAllocator;
namespace RiffFile { struct RiffMetaData; union XAudio2CompatibleFormat; }

namespace RiffFile {

union XAudio2CompatibleFormat {
    union {
        WAVEFORMATEXTENSIBLE WavFmt;  // 0x0
        XMA2WAVEFORMATEX XMA2Fmt;  // 0x0
    };
};

struct RiffMetaData {
    enum RiffFlags {
        RF_VALID = 1,
        RF_READ_BASE_RIFF,
        RF_READ_FORMAT = 4,
        RF_FOUND_PCM_LOOP = 8,
        RF_NEEDS_ENDIAN_CONVERSION = 16,
    };
private:
    RiffMetaData(const RiffFile::RiffMetaData & arFormatData);
public:
    RiffMetaData(RiffFile::XAudio2CompatibleFormat & arFormatData) :
        rFormatData(arFormatData),
        uiDataIndex(0),
        uiDataSize(0),
        uiDPDSIndex(0),
        uiDPDSPackets(0),
        uiPCMLoopBegin(0),
        uiPCMLoopEnd(0),
        uiFlags(0) {
    }
    void SetValid(bool abValid) {
        if (abValid)
            uiFlags |= RF_VALID;
        else
            uiFlags &= ~RF_VALID;
    }
    bool QValid() const { return uiFlags & 1; }
    void SetBaseRiffRead() { uiFlags |= 2; }
    bool QBaseRiffRead() const { return (uiFlags >> 1) & 1; }
    void SetFormatRead() { uiFlags |= 4; }
    bool QFormatRead() const { return (uiFlags >> 2) & 1; }
    void SetFoundPCMLoop() { uiFlags |= 8; }
    bool QFoundPCMLoop() const { return (uiFlags >> 3) & 1; }
    bool QIsXMA2() const;
    bool QIsxWMA() const { return 353 == rFormatData.WavFmt.Format.wFormatTag; }
    void SetNeedsEndian(bool);
    bool QNeedsEndian() const;
    bool QAudioDataNeedsEndian() const;
private:
    RiffFile::RiffMetaData & operator=(const RiffFile::RiffMetaData &);
public:
    RiffFile::XAudio2CompatibleFormat & rFormatData;  // 0x0
    BSTArray<unsigned int, BSTArrayHeapAllocator> CuePointsA;  // 0x8
    unsigned int uiDataIndex;  // 0x20
    unsigned int uiDataSize;  // 0x24
    unsigned int uiDPDSIndex;  // 0x28
    unsigned int uiDPDSPackets;  // 0x2c
    unsigned int uiPCMLoopBegin;  // 0x30
    unsigned int uiPCMLoopEnd;  // 0x34
    unsigned int uiFlags;  // 0x38
};

struct WAVView {
    WAVView(const unsigned char * apBuffer, unsigned __int64 auiBufSize);
    unsigned __int64 uiDataOffset;  // 0x0
    unsigned __int64 uiSampleCount;  // 0x8
    unsigned int uiSampleRate;  // 0x10
    unsigned short usBytesPerSample;  // 0x14
    unsigned short usChannels;  // 0x16
    bool bIsValid;  // 0x18
};

}  // namespace RiffFile
