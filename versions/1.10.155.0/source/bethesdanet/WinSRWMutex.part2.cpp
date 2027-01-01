#include "f4_common.h"
#include <vector>
#include <string.h>
#include <windows.h>
#include <Windows.h>
#include <memory>
#include <new>
#include <intrin.h>

// @f4 0x142649ac0
// ??0WinSRWMutex@_impl@bnet@@QEAA@XZ
namespace f4m_142649ad0 {
// Reference: saved FNV lock-initialization wrapper. Target IAT proves InitializeSRWLock, distinct from reference critical-section initialization.
struct Lock {SRWLOCK value;Lock* impl_WinSRWMutex_ctor();};
Lock* Lock::impl_WinSRWMutex_ctor(){InitializeSRWLock(&value);return this;}
}   // namespace f4m_142649ad0

// @f4 0x142649ae0
// ?lock@WinSRWMutex@_impl@bnet@@QEAAXXZ
namespace f4m_142649af0 {
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(void* lock);

// src: reasoned tail-call wrapper for AcquireSRWLockExclusive
void __cdecl AcquireSrwLockThunk(void* lock)
{
    AcquireSRWLockExclusive(lock);
}
}   // namespace f4m_142649af0

// @f4 0x142649af0
// ?lock_shared@WinSRWMutex@_impl@bnet@@QEAAXXZ
namespace f4m_142649b00 {
extern void (*imp_AcquireSRWLockShared)(void);

void impl_WinSRWMutex_lock_shared(void)
{
    imp_AcquireSRWLockShared();
    return;
}
}   // namespace f4m_142649b00

// @f4 0x142649b00
// ?try_lock@WinSRWMutex@_impl@bnet@@QEAA_NXZ
namespace f4m_142649b10 {
bool impl_WinSRWMutex_try_lock(void* lock)
{
    return TryAcquireSRWLockExclusive((PSRWLOCK)lock) != 0;
}
}   // namespace f4m_142649b10

// @f4 0x142649b20
// ?try_lock_shared@WinSRWMutex@_impl@bnet@@QEAA_NXZ
namespace f4m_142649b30 {
extern "C" __declspec(dllimport) unsigned char __stdcall TryAcquireSRWLockShared(void* lock); // src: kernel32 import

// Reasoned: tries to take a shared (read) lock.
bool impl_WinSRWMutex_try_lock_shared(void* lock)
{
    return TryAcquireSRWLockShared(lock) != 0;
}
}   // namespace f4m_142649b30

// @f4 0x142649b40
// ?unlock@WinSRWMutex@_impl@bnet@@QEAAXXZ
namespace f4m_142649b50 {
extern void (*imp_ReleaseSRWLockExclusive)(void);

void impl_WinSRWMutex_unlock(void)
{
    imp_ReleaseSRWLockExclusive();
    return;
}
}   // namespace f4m_142649b50

// @f4 0x142649b50
// ?unlock_shared@WinSRWMutex@_impl@bnet@@QEAAXXZ
namespace f4m_142649b60 {
extern void (*imp_ReleaseSRWLockShared)(void);

void impl_WinSRWMutex_unlock_shared(void)
{
    imp_ReleaseSRWLockShared();
    return;
}
}   // namespace f4m_142649b60
