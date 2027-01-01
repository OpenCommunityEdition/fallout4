#include "f4_common.h"
#include <cstdint>
#include <utility>
#include "MemoryManager.h"
#include <xmemory>

// @f4 0x1425ddf90
// ??0Mutex@_impl@bnet@@QEAA@XZ
namespace f4m_1425ddfa0 {
extern "C" __declspec(dllimport) int __stdcall InitializeCriticalSectionAndSpinCount(void* section, unsigned long spinCount);

// Initialises the critical section with a spin count of 100 and returns it.
void* impl_Mutex_ctor(void* section)
{
    InitializeCriticalSectionAndSpinCount(section, 100);
    return section;
}
}   // namespace f4m_1425ddfa0

// @f4 0x1425ddfb0
// ??1Mutex@_impl@bnet@@QEAA@XZ
namespace f4m_1425ddfc0 {
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(void* criticalSection);

// src: reasoned tail-call wrapper for DeleteCriticalSection
void __cdecl DeleteCriticalSectionThunk(void* criticalSection)
{
    DeleteCriticalSection(criticalSection);
}
}   // namespace f4m_1425ddfc0

// @f4 0x1425ddfc0
// ?lock@Mutex@_impl@bnet@@QEAAXXZ
namespace f4m_1425ddfd0 {
extern void (*imp_EnterCriticalSection)(void);

void impl_Mutex_lock(void)
{
    imp_EnterCriticalSection();
    return;
}
}   // namespace f4m_1425ddfd0

// @f4 0x1425ddfd0
// ?unlock@Mutex@_impl@bnet@@QEAAXXZ
namespace f4m_1425ddfe0 {
extern void (*imp_LeaveCriticalSection)(void);

void impl_Mutex_unlock(void)
{
    imp_LeaveCriticalSection();
    return;
}
}   // namespace f4m_1425ddfe0
