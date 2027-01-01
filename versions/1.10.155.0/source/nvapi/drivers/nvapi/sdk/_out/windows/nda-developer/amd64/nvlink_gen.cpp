#include "f4_common.h"
#include <atomic>

// @f4 0x142938050
// InitCriticalSection   nvlink_gen.cpp:851
namespace f4m_142938060 {
extern unsigned char criticalSectionInitialized;
extern unsigned char g_Lock;

extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(void* section);

void InitCriticalSection()
{
    int guard = criticalSectionInitialized;
    if (guard == 0) {
        InitializeCriticalSection(&g_Lock);
        criticalSectionInitialized = static_cast<unsigned char>(guard | 1);
    }
}
}   // namespace f4m_142938060

// @f4 0x142938080
// DeInitCriticalSection   nvlink_gen.cpp:860
namespace f4m_142938090 {
struct Tag {};

extern unsigned char criticalSectionInitialized[];
extern unsigned char g_Lock[];

extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(void*);

void DeInitCriticalSection(Tag)
{
    criticalSectionInitialized[0] = 0;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    DeleteCriticalSection(g_Lock);
}
}   // namespace f4m_142938090
