#pragma once

namespace `anonymous-namespace' {

struct SamplerChunk {
    unsigned int uiManufacturer;  // 0x0
    unsigned int uiProduct;  // 0x4
    unsigned int uiSamplePeriod;  // 0x8
    unsigned int uiMIDIUnityNote;  // 0xc
    unsigned int uiMIDIPitchFraction;  // 0x10
    unsigned int uiSMPTEFormat;  // 0x14
    unsigned int uiSMPTEOffset;  // 0x18
    unsigned int uiNumSampleLoops;  // 0x1c
    unsigned int uiSamplerData;  // 0x20
};

struct SamplerLoop {
    unsigned int uiCuePointID;  // 0x0
    unsigned int uiType;  // 0x4
    unsigned int uiStart;  // 0x8
    unsigned int uiEnd;  // 0xc
    unsigned int uiFraction;  // 0x10
    unsigned int uiPlayCount;  // 0x14
};

struct CueChunk {
    unsigned int uiPointCount;  // 0x0
};

struct CuePoint {
    unsigned int uiPointID;  // 0x0
    unsigned int uiOrderPosition;  // 0x4
    unsigned int uiDataChunkID;  // 0x8
    unsigned int uiChuckOffsetBytes;  // 0xc
    unsigned int uiBlockOffsetBytes;  // 0x10
    unsigned int uiSampleOffsetBytes;  // 0x14
};

struct RiffChunkHeader {
    unsigned int fccChunkId;  // 0x0
    unsigned long dwDataSize;  // 0x4
};

struct BaseRiffChunkHeader {
    `anonymous-namespace'::RiffChunkHeader Hdr;  // 0x0
    unsigned int RiffType;  // 0x8
};

}  // namespace `anonymous-namespace'
