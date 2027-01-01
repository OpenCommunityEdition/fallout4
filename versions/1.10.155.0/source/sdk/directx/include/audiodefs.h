#pragma once
#include <windows.h>

struct tWAVEFORMATEX {
    unsigned short wFormatTag;  // 0x0
    unsigned short nChannels;  // 0x2
    unsigned long nSamplesPerSec;  // 0x4
    unsigned long nAvgBytesPerSec;  // 0x8
    unsigned short nBlockAlign;  // 0xc
    unsigned short wBitsPerSample;  // 0xe
    unsigned short cbSize;  // 0x10
};

struct WAVEFORMATEXTENSIBLE {
    tWAVEFORMATEX Format;  // 0x0
    union {
        unsigned short wValidBitsPerSample;
        unsigned short wSamplesPerBlock;
        unsigned short wReserved;
    } Samples;
    unsigned long dwChannelMask;  // 0x14
    _GUID SubFormat;  // 0x18
};
