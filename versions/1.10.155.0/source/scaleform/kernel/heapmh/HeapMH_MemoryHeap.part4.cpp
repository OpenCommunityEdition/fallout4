#include "f4_common.h"
#include <stdint.h>
#include <windows.h>

// @f4 0x1420390d0
// Scaleform::Lock::Locker::Locker   sf_atomic.h:1082
namespace f4m_1420390e0 {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void *);

uint64_t * Lock_Locker_ctor(uint64_t *argument1,uint64_t argument2)
{
  *argument1 = argument2;
  EnterCriticalSection((void *)(argument2));
  return argument1;
}
}   // namespace f4m_1420390e0

// @f4 0x1420390f0
// Scaleform::LockSafe::Locker::Locker   sf_atomic.h:1130
namespace f4m_142039100 {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void *);

uint64_t * LockSafe_Locker_ctor(uint64_t *argument1,uint64_t argument2)
{
  *argument1 = argument2;
  EnterCriticalSection((void *)(argument2));
  return argument1;
}
}   // namespace f4m_142039100

// @f4 0x142039250
// Scaleform::HeapMH::RootMH::`scalar deleting destructor'
namespace f4m_142039260 {
void HeapMH_RootMH_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* HeapMH_RootMH_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    HeapMH_RootMH_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142039260

// @f4 0x142039280
// Scaleform::MemoryHeapMH::AddRef   heapmh_memoryheap.cpp:253
namespace f4m_142039290 {
class hkDefaultImage;

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* section);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* section);

extern char* Scaleform_HeapMH_GlobalRootMH;  // the image manager (its critical section at +0x8)

// src: RTTI (slot 49 of hkDefaultImage's vtable); the function's name is not known. Adds a reference to the image
// (+0x20) under the manager's critical section.
void Scaleform_MemoryHeapMH_AddRef(hkDefaultImage* object)
{
    char* manager = Scaleform_HeapMH_GlobalRootMH;
    EnterCriticalSection(manager + 8);
    ++*reinterpret_cast<int*>(reinterpret_cast<char*>(object) + 0x20);
    LeaveCriticalSection(manager + 8);
}
}   // namespace f4m_142039290

// @f4 0x142039880
// Scaleform::MemoryHeap::CreateRootHeapMH   heapmh_memoryheap.cpp:77
namespace f4m_142039890 {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* cs);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* cs);

struct Pool_142039890 {
    char pad00[8];
    char lock[0x28];            // 0x08 CRITICAL_SECTION
};

struct Params_142039890 {
    uint64_t data[6];           // 0x00
    uint64_t flag;              // 0x30
    uint64_t tail;              // 0x38
};

struct Node_142039890;

extern Pool_142039890* Scaleform_HeapMH_GlobalRootMH;
extern Node_142039890* Scaleform_Memory_pGlobalHeap;
Node_142039890* HeapMH_RootMH_CreateHeap(Pool_142039890* pool, const char* name, void* owner, Params_142039890* params);

Node_142039890* Scaleform_MemoryHeap_CreateRootHeapMH(const Params_142039890& source)
{
    Pool_142039890* pool = Scaleform_HeapMH_GlobalRootMH;
    if (!pool)
        return 0;
    EnterCriticalSection(pool->lock);
    if (Scaleform_Memory_pGlobalHeap) {
        LeaveCriticalSection(pool->lock);
        return 0;
    }
    Params_142039890 params = source;
    params.flag = 1;
    Scaleform_Memory_pGlobalHeap = HeapMH_RootMH_CreateHeap(Scaleform_HeapMH_GlobalRootMH, "Global", 0, &params);
    LeaveCriticalSection(pool->lock);
    return Scaleform_Memory_pGlobalHeap;
}
}   // namespace f4m_142039890

// @f4 0x142039930
// Scaleform::MemoryHeap::CreateRootHeapMH   heapmh_memoryheap.cpp:100
namespace f4m_142039940 {
struct ScaleformHeap;
struct HeapSettings
{
    uint32_t flags;
    uint64_t alignment;
    uint64_t granularity;
    uint64_t reserve;
    uint64_t directAllocationThreshold;
    uint64_t limit;
    uint64_t heapId;
    uint64_t arena;
};

ScaleformHeap* Scaleform_MemoryHeap_CreateRootHeapMH(const HeapSettings& settings);

ScaleformHeap* Scaleform_MemoryHeap_CreateRootHeapMH_2()
{
    HeapSettings settings;
    settings.arena = 0;
    settings.flags = 8;
    settings.alignment = 16;
    settings.granularity = 0x4000;
    settings.reserve = 0x4000;
    settings.directAllocationThreshold = 0x40000;
    settings.limit = 0;
    settings.heapId = 1;
    return Scaleform_MemoryHeap_CreateRootHeapMH(settings);
}
}   // namespace f4m_142039940

// @f4 0x142039a70
// Scaleform::MemoryHeapMH::Free   heapmh_memoryheap.cpp:701
namespace f4m_142039a80 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10;
};

struct Object2
{
    uint8_t pad0[0x98];
    unsigned char m98;
    uint8_t pad99[0x27];
    unsigned char mc0;
    uint8_t padc1[0x7];
    void* mc8;
};

struct Object3
{
    uint8_t pad0[0x8];
    unsigned char m8;
};

struct Object4
{
    uint8_t pad0[0x18];
    void* m18;
};

struct Object5
{
    uint8_t pad0[0x98];
    unsigned char m98;
    uint8_t pad99[0x27];
    unsigned char mc0;
    uint8_t padc1[0x7];
    void* mc8;
};

struct Object6
{
    uint8_t pad0[0x30];
    void* m30;
};

extern void* Scaleform_HeapMH_GlobalRootMH;
extern void* imp_LeaveCriticalSection;
extern void* imp_EnterCriticalSection;
Object4* Scaleform_RadixTree_FindGrEq(void*, void*);
Object* HeapMH_RootMH_ResolveAddress(uintptr_t, void*);
void HeapMH_AllocEngineMH_Free(void*, Object4*, void*, bool);
void HeapMH_AllocEngineMH_Free_2(void*, Object*, void*, int);

void Scaleform_MemoryHeapMH_Free(void* apArg1, void* apArg2)
{
    Object* result;
    Object2* value2;
    Object3* value8;
    Object4* result7;
    Object5* sub;
    void* value24;

    if (apArg2 == 0)
        return;

    result = HeapMH_RootMH_ResolveAddress((uintptr_t)Scaleform_HeapMH_GlobalRootMH, apArg2);
    if (result != 0)
    {
        value2 = result->m10;
        if (value2->mc0 != 0)
        {
            ((void (__stdcall*)(void*))imp_EnterCriticalSection)(&value2->m98);
            HeapMH_AllocEngineMH_Free_2(value2->mc8, result, apArg2, 0);
            ((void (__stdcall*)(void*))imp_LeaveCriticalSection)(&value2->m98);
        }
        else
        {
            HeapMH_AllocEngineMH_Free_2(value2->mc8, result, apArg2, 0);
        }
        value24 = value2;
    }
    else
    {
        value8 = (Object3*)Scaleform_HeapMH_GlobalRootMH;
        ((void (__stdcall*)(void*))imp_EnterCriticalSection)(&value8->m8);
        result7 = Scaleform_RadixTree_FindGrEq((uint8_t*)Scaleform_HeapMH_GlobalRootMH + 0x48, apArg2);
        sub = (Object5*)(((uintptr_t)result7->m18) & 0xfffffffffffffffc);
        ((void (__stdcall*)(void*))imp_LeaveCriticalSection)(&value8->m8);

        if (sub->mc0 != 0)
        {
            ((void (__stdcall*)(void*))imp_EnterCriticalSection)(&sub->m98);
            value8 = (Object3*)Scaleform_HeapMH_GlobalRootMH;
            ((void (__stdcall*)(void*))imp_EnterCriticalSection)(&value8->m8);
            HeapMH_AllocEngineMH_Free(sub->mc8, result7, apArg2, true);
            ((void (__stdcall*)(void*))imp_LeaveCriticalSection)(&value8->m8);
            ((void (__stdcall*)(void*))imp_LeaveCriticalSection)(&sub->m98);
        }
        else
        {
            value8 = (Object3*)Scaleform_HeapMH_GlobalRootMH;
            ((void (__stdcall*)(void*))imp_EnterCriticalSection)(&value8->m8);
            HeapMH_AllocEngineMH_Free(sub->mc8, result7, apArg2, true);
            ((void (__stdcall*)(void*))imp_LeaveCriticalSection)(&value8->m8);
        }
        value24 = sub;
    }

    if (apArg2 == ((Object6*)value24)->m30)
    {
        void** vtable = *(void***)value24;
        ((void (__fastcall*)(void*))vtable[8])(value24);
    }
}
}   // namespace f4m_142039a80

// @f4 0x142039bf0
// Scaleform::MemoryHeapMH::FreeSysDirect   heapmh_memoryheap.cpp:945
namespace f4m_142039c00 {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* cs);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* cs);
extern "C" void* Scaleform_HeapMH_GlobalRootMH;

struct Cls_142039c00 {
    void* vtable;
    uint8_t unk08[0x18];
};

extern "C" void Scaleform_MemoryHeapMH_FreeSysDirect(void* a, void* b, void* c)
{
    void* rbx = Scaleform_HeapMH_GlobalRootMH;
    EnterCriticalSection(reinterpret_cast<uint8_t*>(rbx) + 8);
    void* rax = Scaleform_HeapMH_GlobalRootMH;
    void* rcx = *reinterpret_cast<void**>(rax);
    void* fn = *reinterpret_cast<void**>(rcx);
    reinterpret_cast<void(__fastcall*)(void*, void*, void*, int)>(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(fn) + 0x20))(rcx, b, c, 8);
    LeaveCriticalSection(reinterpret_cast<uint8_t*>(rbx) + 8);
}
}   // namespace f4m_142039c00

// @f4 0x142039d00
// Scaleform::MemoryHeapMH::GetFootprint   heapmh_memoryheap.cpp:184
namespace f4m_142039d10 {
class CriticalSectionGuard {
    CRITICAL_SECTION* lock_;
public:
    explicit CriticalSectionGuard(CRITICAL_SECTION* lock) : lock_(lock) { EnterCriticalSection(lock_); }
    ~CriticalSectionGuard() { LeaveCriticalSection(lock_); }
};

uint64_t Scaleform_MemoryHeapMH_GetFootprint(uint64_t arg1)
{
    CriticalSectionGuard lockGuard(reinterpret_cast<CRITICAL_SECTION*>(arg1 + 0x98));
    const uint64_t value291 = *reinterpret_cast<const uint64_t*>(arg1 + 0xc8);
    const uint64_t value391 = *reinterpret_cast<const uint64_t*>(value291 + 0x230);
    return value391;
}
}   // namespace f4m_142039d10

// @f4 0x142039d90
// Scaleform::MemoryHeapMH::GetRootStats   heapmh_memoryheap.cpp:1036
namespace f4m_142039da0 {
// Layout of the root memory statistics block  // src: PDB 1.10.155
struct RootStats
{
    unsigned __int64 SysMemFootprint;
    unsigned __int64 SysMemUsedSpace;
    unsigned __int64 PageMapFootprint;
    unsigned __int64 PageMapUsedSpace;
    unsigned __int64 BookkeepingFootprint;
    unsigned __int64 BookkeepingUsedSpace;
    unsigned __int64 DebugInfoFootprint;
    unsigned __int64 DebugInfoUsedSpace;
    unsigned __int64 UserDebugFootprint;
    unsigned __int64 UserDebugUsedSpace;
};

// Virtual table of the Scaleform memory heap  // src: PDB 1.10.155
struct MemoryHeapMH
{
    virtual void dtr_MemoryHeap() = 0;
    virtual void CreateArena() = 0;
    virtual void DestroyArena() = 0;
    virtual void ArenaIsEmpty() = 0;
    virtual void CreateHeap() = 0;
    virtual void SetLimitHandler() = 0;
    virtual void SetLimit() = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void Alloc() = 0;
    virtual void Alloc_2() = 0;
    virtual void Realloc() = 0;
    virtual void Free() = 0;
    virtual void AllocAutoHeap() = 0;
    virtual void AllocAutoHeap_2() = 0;
    virtual void GetAllocHeap() = 0;
    virtual void GetUsableSize() = 0;
    virtual void AllocSysDirect() = 0;
    virtual void FreeSysDirect() = 0;
    virtual void GetStats() = 0;
    virtual unsigned __int64 GetFootprint() = 0;
    virtual unsigned __int64 GetTotalFootprint() = 0;
    virtual unsigned __int64 GetUsedSpace() = 0;
    virtual unsigned __int64 GetTotalUsedSpace() = 0;
    virtual void GetRootStats(RootStats *) = 0;
    virtual void VisitMem() = 0;
    virtual void VisitRootSegments() = 0;
    virtual void VisitHeapSegments() = 0;
    virtual void SetTracer() = 0;
    virtual void destroyItself() = 0;
    virtual void ultimateCheck() = 0;
    virtual void releaseCachedMem() = 0;
    virtual void dumpMemoryLeaks() = 0;
    virtual void checkIntegrity() = 0;
    virtual void getUserDebugStats(RootStats *) = 0;
};

// Scaleform_MemoryHeapMH_GetRootStats  // src: PDB 1.10.155 Scaleform::MemoryHeapMH::GetRootStats
void Scaleform_MemoryHeapMH_GetRootStats(MemoryHeapMH *apHeap, RootStats *apStats)
{
    apStats->UserDebugFootprint = 0;
    apStats->UserDebugUsedSpace = 0;
    apHeap->getUserDebugStats(apStats);
    apStats->DebugInfoFootprint = 0;
    apStats->DebugInfoUsedSpace = 0;
    apStats->SysMemFootprint = apHeap->GetTotalFootprint() + apStats->DebugInfoFootprint + apStats->UserDebugFootprint;

    apStats->SysMemUsedSpace = apHeap->GetTotalUsedSpace() + apStats->DebugInfoFootprint + apStats->UserDebugFootprint;
    apStats->PageMapFootprint = 0;
    apStats->PageMapUsedSpace = 0;
    apStats->BookkeepingFootprint = 0;
    apStats->BookkeepingUsedSpace = 0;
}
}   // namespace f4m_142039da0

// @f4 0x14203a0a0
// Scaleform::MemoryHeapMH::GetUsedSpace   heapmh_memoryheap.cpp:209
namespace f4m_14203a0b0 {
struct CriticalSection
{
    void* debugInfo;
    long lockCount;
    long recursionCount;
    void* owningThread;
    void* lockSemaphore;
    uintptr_t spinCount;
};

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CriticalSection* lock);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CriticalSection* lock);

struct LockScope
{
    CriticalSection* lock;

    void Enter(CriticalSection* section)
    {
        lock = section;
        EnterCriticalSection(lock);
    }

    void Leave()
    {
        LeaveCriticalSection(lock);
    }
};

struct SharedObject;

struct SharedState
{
    unsigned char stateBeforeObject[0x238];
    SharedObject* object;
};

struct LockedState
{
    unsigned char stateBeforeLock[0x98];
    CriticalSection lock;
    uint64_t stateAfterLock;
    SharedState* sharedState;

    SharedObject* Scaleform_MemoryHeapMH_GetUsedSpace();
};

SharedObject* LockedState::Scaleform_MemoryHeapMH_GetUsedSpace()
{
    LockScope scope;
    scope.Enter(&lock);
    SharedObject* object = sharedState->object;
    scope.Leave();
    return object;
}
}   // namespace f4m_14203a0b0

// @f4 0x14203a2f0
// Scaleform::MemoryHeapMH::Release   heapmh_memoryheap.cpp:262
namespace f4m_14203a300 {
// Scaleform::MemoryHeapMH::Release()
// src: PC_PDB_2019 0x14203a300 (Scaleform/Kernel/HeapMH/HeapMH_MemoryHeap.cpp)
// Drops a reference under the parent's heap lock and the root lock; the last one destroys the heap, unlinks it
// from the parent's child list and hands it back to the root, then releases the parent.

struct RTL_CRITICAL_SECTION
{
    void* DebugInfo;
    long LockCount;
    long RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    unsigned __int64 SpinCount;
};

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(RTL_CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(RTL_CRITICAL_SECTION* lpCriticalSection);

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    // src: Scaleform SDK (Lock over a critical section, with a scoped Locker)
    class Lock
    {
    public:
        void DoLock() { EnterCriticalSection(&cs); }
        void Unlock() { LeaveCriticalSection(&cs); }

        class Locker
        {
        public:
            Locker(Lock* lock) : pLock(lock) { pLock->DoLock(); }
            ~Locker() { pLock->Unlock(); }

            Lock* pLock;
        };

        RTL_CRITICAL_SECTION cs;
    };

    // src: Scaleform SDK (MemoryHeap)
    class MemoryHeap
    {
    public:
        // src: Scaleform SDK (MemoryHeap::HeapDesc)
        struct HeapDesc
        {
            unsigned Flags;      // 38
            UPInt MinAlign;      // 40
            UPInt Granularity;   // 48
            UPInt Reserve;       // 50
            UPInt Threshold;     // 58
            UPInt Limit;         // 60
            UPInt HeapId;        // 68
            UPInt Arena;         // 70
        };

        // src: Scaleform SDK (MemoryHeap::HeapInfo)
        struct HeapInfo
        {
            HeapDesc Desc;          // 38
            MemoryHeap* pParent;    // 78
            char* pName;            // 80
        };

        virtual ~MemoryHeap() throw();
        virtual void CreateArena() throw();
        virtual void DestroyArena() throw();
        virtual bool ArenaIsEmpty() throw();
        virtual MemoryHeap* CreateHeap() throw();
        virtual void SetLimitHandler() throw();
        virtual void SetLimit() throw();
        virtual void AddRef() throw();
        virtual void Release() throw();
        virtual void* Alloc(UPInt size, const void* info) throw();
        virtual void* Alloc(UPInt size, UPInt align, const void* info) throw();
        virtual void* Realloc(void* oldPtr, UPInt newSize) throw();
        virtual void Free(void* ptr) throw();
        virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const void* info) throw();
        virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, UPInt align, const void* info) throw();
        virtual MemoryHeap* GetAllocHeap(const void* thisPtr) throw();
        virtual UPInt GetUsableSize(const void* ptr) throw();
        virtual void* AllocSysDirect(UPInt size) throw();
        virtual void FreeSysDirect(void* ptr, UPInt size) throw();
        virtual bool GetStats(void* bag) throw();
        virtual UPInt GetFootprint() const throw();
        virtual UPInt GetTotalFootprint() const throw();
        virtual UPInt GetUsedSpace() const throw();
        virtual UPInt GetTotalUsedSpace() const throw();
        virtual void GetRootStats(void* stats) throw();
        virtual void VisitMem(void* visitor, unsigned flags) throw();
        virtual void VisitRootSegments(void* visitor) throw();
        virtual void VisitHeapSegments(void* visitor) const throw();
        virtual void SetTracer(void* tracer) throw();
        virtual void ultimateCheck() throw();
        virtual void releaseCachedMem() throw();
        virtual bool dumpMemoryLeaks() throw();
        virtual void destroyItself() throw();

        // ListNode<MemoryHeap>
        void RemoveNode()
        {
            pPrev->pNext = pNext;
            pNext->pPrev = pPrev;
        }

        MemoryHeap* pPrev;          // 08
        MemoryHeap* pNext;          // 10
        UPInt SelfSize;             // 18
        volatile unsigned RefCount; // 20
        UPInt OwnerThreadId;        // 28
        void* pAutoRelease;         // 30
        HeapInfo Info;              // 38
        MemoryHeap* pChildPrev;     // 88 ChildHeaps root
        MemoryHeap* pChildNext;     // 90
        Lock HeapLock;              // 98
    };

    class MemoryHeapMH;

namespace HeapMH
{
    // src: Scaleform SDK (RootMH, reduced)
    class RootMH
    {
    public:
        Lock* GetLock() { return &RootLock; }
        void DestroyHeap(MemoryHeapMH* heap) throw();

        void* pSysAlloc;    // 00
        Lock RootLock;      // 08
    };
}

    // src: PC_PDB_2019 (MemoryHeapMH)
    class MemoryHeapMH : public MemoryHeap
    {
    public:
        virtual void Release() throw();

        void* pEngine;        // c8
        void* pDebugStorage;  // d0
    };
}

extern Scaleform::HeapMH::RootMH* Scaleform_HeapMH_GlobalRootMH;   // Scaleform::HeapMH::GlobalRootMH

namespace Scaleform
{
    void MemoryHeapMH::Release()
    {
        MemoryHeap* parent = Info.pParent;
        if (parent)
        {
            {
                Lock::Locker parentLock(&parent->HeapLock);
                Lock::Locker rootLock(Scaleform_HeapMH_GlobalRootMH->GetLock());
                if (--RefCount == 0)
                {
                    destroyItself();
                    RemoveNode();
                    Scaleform_HeapMH_GlobalRootMH->DestroyHeap(this);
                }
                else
                {
                    parent = 0;
                }
            }
            if (parent)
                parent->Release();
        }
        else
        {
            Lock::Locker rootLock(Scaleform_HeapMH_GlobalRootMH->GetLock());
            --RefCount;
        }
    }
}
}   // namespace f4m_14203a300

// @f4 0x14203a490
// Scaleform::MemoryHeapMH::SetLimit   heapmh_memoryheap.cpp:241
namespace f4m_14203a4a0 {
// src: Scaleform GFx 4.3.28, Src/Kernel/HeapMH/HeapMH_MemoryHeap.cpp, MemoryHeapMH::SetLimit
// src: PC_PDB_2019 0x14203a4a0
namespace Scaleform {

typedef unsigned __int64 UPInt;

struct CRITICAL_SECTION {
    void* DebugInfo;
    long LockCount;
    long RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    unsigned __int64 SpinCount;
};
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION*);

class Lock {
public:
    CRITICAL_SECTION cs;
    void DoLock() { EnterCriticalSection(&cs); }
    void Unlock() { LeaveCriticalSection(&cs); }
    class Locker {
    public:
        Lock* pLock;
        inline Locker(Lock* plock) { pLock = plock; pLock->DoLock(); }
        inline ~Locker() { pLock->Unlock(); }
    };
};

namespace HeapMH {

class AllocEngineMH
{
public:
    UPInt SetLimit(UPInt lim)  { return Limit = lim; }
    UPInt GetFootprint() const { return Footprint; }
private:
    char  pad0[0x230];
    UPInt Footprint;
    char  pad1[8];
    UPInt Limit;
};

}

class MemoryHeap
{
public:
    virtual ~MemoryHeap() {}
};

class MemoryHeapMH : public MemoryHeap
{
public:
    virtual void SetLimit(UPInt newLimit);
private:
    char                        pad0[0x58];
    struct { struct { UPInt Limit; } Desc; } Info;
    char                        pad1[0x30];
    Lock                        HeapLock;
    char                        pad2[8];
    HeapMH::AllocEngineMH*      pEngine;
};

void MemoryHeapMH::SetLimit(UPInt newLimit)
{
    Lock::Locker locker(&HeapLock);
    if (newLimit < Info.Desc.Limit)
    {
        if (newLimit < pEngine->GetFootprint())
            newLimit = pEngine->GetFootprint();
    }
    Info.Desc.Limit = pEngine->SetLimit(newLimit);
}

}
}   // namespace f4m_14203a4a0

// @f4 0x14203a690
// Scaleform::MemoryHeapMH::destroyItself   heapmh_memoryheap.cpp:332
namespace f4m_14203a6a0 {
class ListNode;

struct ListLink {
    ListNode* prev;
    ListNode* next;
};

class NodeBase {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v0a();
    virtual void v0b();
    virtual void v0c();
    virtual void v0d();
    virtual void v0e();
    virtual void v0f();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v1a();
    virtual void v1b();
    virtual void v1c();
    virtual void Release();
};

class ListNode : public NodeBase, public ListLink {
};

struct NodeManager;
extern NodeManager* Scaleform_HeapMH_GlobalRootMH;
struct NodeOwner;
void HeapMH_RootMH_DestroyHeap(NodeManager* manager, NodeOwner* owner);

struct NodeOwner {
    void Scaleform_MemoryHeapMH_destroyItself();

    uint8_t unk00[0x88];
    ListLink nodes;
};

// Releases every node, then unregisters.
void NodeOwner::Scaleform_MemoryHeapMH_destroyItself() {
    ListNode* node = nodes.next;
    ListLink* sentinel = &nodes;
    while (node != static_cast<ListNode*>(sentinel)) {
        ListNode* next = node->next;
        node->Release();
        node = next;
    }
    HeapMH_RootMH_DestroyHeap(Scaleform_HeapMH_GlobalRootMH, this);
}
}   // namespace f4m_14203a6a0

// @f4 0x14203a880
// Scaleform::SysAlloc::initHeapEngine   heapmh_memoryheap.cpp:1086
namespace f4m_14203a890 {
extern unsigned char HeapRootMemMH[];
extern void* Scaleform_HeapMH_GlobalRootMH;
void* Scaleform_MemoryHeap_CreateRootHeapMH(void*);
void HeapMH_RootMH_ctor(void*, void*);

bool Scaleform_SysAlloc_initHeapEngine(void* apArg1, void* apArg2)
{
    if (Scaleform_HeapMH_GlobalRootMH == 0)
    {
        HeapMH_RootMH_ctor(HeapRootMemMH, apArg1);
    }
    return (Scaleform_MemoryHeap_CreateRootHeapMH(apArg2) != 0);
}
}   // namespace f4m_14203a890
