#include "f4_common.h"
#include <atomic>
#include <intrin.h>
#include <stdint.h>
#include <memory>
#include <new>
#include <type_traits>
#include <chrono>
#include <vector>

// @f4 0x1425de030
// ??0FileChunk@bnet@@AEAA@PEAVIDownloader@1@PEAE_K2PEAVSharedMutex@_impl@1@@Z
namespace f4m_1425de040 {
uint64_t bnet_FileChunk_ctor(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4, uint64_t arg5, uint64_t arg6)
{
    *reinterpret_cast<uint64_t*>(arg1) = arg2;
    *reinterpret_cast<uint64_t*>(arg1 + 0x20) = arg5;
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = arg6;
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = arg3;
    *reinterpret_cast<uint64_t*>(arg1 + 0x18) = arg4;
    *reinterpret_cast<uint8_t*>(arg1 + 0x28) = 0;
    reinterpret_cast<std::atomic<uint32_t>*>(arg6 + 0x8)->fetch_add(1);
    return arg1;
}
}   // namespace f4m_1425de040

// @f4 0x1425de060
// ??1FileChunk@bnet@@QEAA@XZ
namespace f4m_1425de070 {
// src: reasoned from disassembly -- a refcounted lock object holding a CRITICAL_SECTION
// at +0x10, and an owner that locks it around a virtual call then releases its ref.
extern "C" {
    void impl_Mutex_lock(void*);       // EnterCriticalSection thunk
    void impl_Mutex_unlock(void*);       // LeaveCriticalSection thunk
    extern void* DAT_1465a34c0;      // global free function pointer
}

struct LockObj {
    void* vftable;              // +0x00
    volatile long refCount;     // +0x08
    long refCountPad;           // +0x0c
    char criticalSection[0x18]; // +0x10
};

struct TargetObj {
    void* pTarget;      // +0x00
    LockObj* pLock;     // +0x08
};

// Scoped lock guard: the destructor unlocks, and MSVC emits the EH funclet for it.
struct AutoLock {
    LockObj* lock;
    AutoLock(LockObj* l) : lock(l) { if (lock) impl_Mutex_lock(&lock->criticalSection); }
    ~AutoLock() { if (lock) impl_Mutex_unlock(&lock->criticalSection); }
};

void bnet_FileChunk_dtor(TargetObj* self)
{
    {
        AutoLock guard(self->pLock);
        void* target = self->pTarget;
        if (target) {
            void** vt = *(void***)target;
            ((void (*)(void*, TargetObj*))vt[1])(target, self);
        }
    }
    LockObj* lock = self->pLock;
    if (_InterlockedDecrement(&lock->refCount) <= 0 && lock) {
        void** vt = *(void***)lock;
        ((void (*)(void*, void*))vt[0])(lock, 0);
        ((void (*)(void*))DAT_1465a34c0)(lock);
    }
}
}   // namespace f4m_1425de070

// @f4 0x1425de0e0
// ?GetNextChunk@FileChunk@bnet@@QEAA?AW4BNetError@2@PEAE_K@Z
namespace f4m_1425de0f0 {
struct Target1425de0f0 {
    virtual uint64_t invoke(void* arg, void* tag) = 0;
};

struct GuardPart1425de0f0 {
    uint64_t unk00;
};

struct Guard1425de0f0 {
    uint64_t unk00;
    uint64_t unk08;
    GuardPart1425de0f0 part;
};

void impl_Mutex_lock(GuardPart1425de0f0* part);
void impl_Mutex_unlock(GuardPart1425de0f0* part);

struct GuardLock1425de0f0 {
    Guard1425de0f0* guard;

    GuardLock1425de0f0(Guard1425de0f0* g) : guard(g) {
        if (guard)
            impl_Mutex_lock(&guard->part);
    }
    ~GuardLock1425de0f0() {
        if (guard)
            impl_Mutex_unlock(&guard->part);
    }
};

struct Context1425de0f0 {
    Target1425de0f0* target;
    Guard1425de0f0* guard;
    uint8_t unk10[0x18];
    uint8_t flag;
};

uint64_t bnet_FileChunk_GetNextChunk(Context1425de0f0* context, void* arg, void* tag)
{
    GuardLock1425de0f0 lock(context->guard);

    if (context->flag)
        return 0x17000000000002ULL;
    if (!context->target)
        return 0x17000000000000ULL;

    context->flag = 1;
    return context->target->invoke(arg, tag);
}
}   // namespace f4m_1425de0f0
