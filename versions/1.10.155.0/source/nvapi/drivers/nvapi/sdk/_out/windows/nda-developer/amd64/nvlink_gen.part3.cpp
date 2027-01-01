#include "f4_common.h"
#include <atomic>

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
