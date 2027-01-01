#pragma once

namespace BSCoreUtils {

struct BSCPUFeatures {
    BSCPUFeatures();
    bool x64;  // 0x0
    bool FPU;  // 0x1
    bool MMX;  // 0x2
    bool MMXEXT;  // 0x3
    bool SSE;  // 0x4
    bool SSE2;  // 0x5
    bool SSE3;  // 0x6
    bool SSSE3;  // 0x7
    bool SSE41;  // 0x8
    bool SSE42;  // 0x9
    bool SSE4a;  // 0xa
    bool AVX;  // 0xb
    bool AVX2;  // 0xc
    bool AVX512;  // 0xd
    bool AVX512DQ;  // 0xe
    bool AVX512PF;  // 0xf
    bool AVX512ER;  // 0x10
    bool AVX512CD;  // 0x11
    bool AVX512BW;  // 0x12
    bool AVX512VL;  // 0x13
    bool AES;  // 0x14
    bool ADX;  // 0x15
    bool SHA;  // 0x16
    bool XOP;  // 0x17
    bool FMA3;  // 0x18
    bool FMA4;  // 0x19
};

}  // namespace BSCoreUtils
