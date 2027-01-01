#include "f4_common.h"
#include "MemoryManager.h"
#include <windows.h>
#include <stdint.h>
#include <stddef.h>
#include <string.h>

// @f4 0x141b401f0
// NiSystemDesc::NiSystemDesc   nisystemdesc.cpp:35
namespace f4m_141b40200 {
extern "C" __declspec(dllimport) void __stdcall GetSystemInfo(void* info);
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceFrequency(long long* frequency);

// src: reasoned; the SYSTEM_INFO block (processor count at +0x20)
struct SystemInfo_141b40200 {
    char unk00[0x20];
    unsigned int processors;  // 20
    char rest[0xc];
};

struct Platform_141b40200 {
    unsigned int processors;  // 00
    float frequency;          // 04
};

// src: Windows import (GetSystemInfo, QueryPerformanceFrequency); records the processor count and timer frequency. Name unknown.
Platform_141b40200* NiSystemDesc_ctor(Platform_141b40200* platform)
{
    SystemInfo_141b40200 info;
    GetSystemInfo(&info);
    platform->processors = info.processors;
    long long frequency;
    QueryPerformanceFrequency(&frequency);
    platform->frequency = (float)frequency;
    return platform;
}
}   // namespace f4m_141b40200
