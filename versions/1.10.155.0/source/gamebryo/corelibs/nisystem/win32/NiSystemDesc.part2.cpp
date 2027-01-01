#include "f4_common.h"
#include "MemoryManager.h"
#include <windows.h>
#include <stdint.h>
#include <stddef.h>
#include <string.h>

// @f4 0x141b40110
// NiSystemDesc::InitSystemDesc   nisystemdesc.cpp:24
namespace f4m_141b40120 {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern void* NiSystemDesc_ms_pkSystemDesc;

struct TimingInfo
{
    uint32_t processorCount;   
    float frequency;           
};
void MemoryManager_UpdateInitState(void*, void*);
void* MemoryManager_Allocate(uint64_t* heap, size_t size, int alignment, int flags);

void NiSystemDesc_InitSystemDesc()
{
    if ((*reinterpret_cast<int*>(&DAT_1438cce00)) != 2)
        MemoryManager_UpdateInitState(reinterpret_cast<uint64_t*>(DAT_1438cc980), reinterpret_cast<int*>(&DAT_1438cce00));

    TimingInfo* info = (TimingInfo*)MemoryManager_Allocate(reinterpret_cast<uint64_t*>(DAT_1438cc980), 8, 0, 0);
    if (info)
    {
        SYSTEM_INFO sysInfo;
        GetSystemInfo(&sysInfo);
        info->processorCount = sysInfo.dwNumberOfProcessors;

        LARGE_INTEGER frequency;
        QueryPerformanceFrequency(&frequency);
        info->frequency = (float)frequency.QuadPart;

        NiSystemDesc_ms_pkSystemDesc = info;
    }
    else
    {
        NiSystemDesc_ms_pkSystemDesc = 0;
    }
}
}   // namespace f4m_141b40120

// @f4 0x141b401a0
// NiSystemDesc::ShutdownSystemDesc   nisystemdesc.cpp:30
namespace f4m_141b401b0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void* NiSystemDesc_ms_pkSystemDesc;

void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void NiSystemDesc_ShutdownSystemDesc()
{
    void* value = NiSystemDesc_ms_pkSystemDesc;
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, value, 0);
}
}   // namespace f4m_141b401b0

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
