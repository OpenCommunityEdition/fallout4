#pragma once
#include "sdk/directx/include/audiodefs.h"

struct XMA2WAVEFORMATEX {
    tWAVEFORMATEX wfx;  // 0x0
    unsigned short NumStreams;  // 0x12
    unsigned long ChannelMask;  // 0x14
    unsigned long SamplesEncoded;  // 0x18
    unsigned long BytesPerBlock;  // 0x1c
    unsigned long PlayBegin;  // 0x20
    unsigned long PlayLength;  // 0x24
    unsigned long LoopBegin;  // 0x28
    unsigned long LoopLength;  // 0x2c
    unsigned char LoopCount;  // 0x30
    unsigned char EncoderVersion;  // 0x31
    unsigned short BlockCount;  // 0x32
};
