#include "f4_common.h"
#include <windows.h>

// @f4 0x142120310
// Scaleform::MemoryHeapPT::AllocAutoHeap   heappt_memoryheap.cpp:747
namespace f4m_142120320 {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* lpCriticalSection);

namespace Scaleform {
struct AllocInfo {
    unsigned StatId;
};
class Lock {
public:
    void DoLock() { EnterCriticalSection(&cs); }
    void Unlock() { LeaveCriticalSection(&cs); }
    class Locker {
    public:
        Locker(Lock* plock) : pLock(plock) { pLock->DoLock(); }
        ~Locker() { pLock->Unlock(); }
        Lock* pLock;
    };
    char cs[0x28];
};
namespace HeapPT {
class AllocEngine {
public:
    void* Alloc(size_t size);
};
}
class MemoryHeapPT;
struct HeapSegment {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    MemoryHeapPT* pHeap;   // 28
};
struct HeapHeader4 { HeapSegment* Segments[256]; };
struct HeapHeader3 { struct Entry { HeapHeader4* pTable; uint64_t Count; } Entries[256]; };
struct HeapHeader2 { struct Entry { HeapHeader3* pTable; uint64_t Count; } Entries[4096]; };
struct HeapHeader1 { struct Entry { HeapHeader2* pTable; uint64_t Count; } Entries[4096]; };
struct PageTable {
    struct Entry { uint64_t Count; HeapHeader1* pTable; } Entries[4096];
    HeapSegment* GetSegment(size_t addr) const {
        return Entries[addr >> 52].pTable->Entries[(addr >> 40) & 0xfff].pTable->Entries[(addr >> 28) & 0xfff].pTable->Entries[(addr >> 20) & 0xff].pTable->Segments[(addr >> 12) & 0xff];
    }
};
class MemoryHeap {
public:
    virtual ~MemoryHeap();
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    Lock HeapLock;           // 98
    bool UseLocks;           // c0
};
class MemoryHeapPT : public MemoryHeap {
public:
    virtual void* AllocAutoHeap(const void* thisPtr, size_t size, const AllocInfo* info);
    HeapPT::AllocEngine* pEngine;   // c8
};
}
extern Scaleform::PageTable* Scaleform_HeapPT_GlobalPageTable;   // Scaleform::GlobalPageTable

// src: PC_PDB_2019 0x142120320
void* Scaleform::MemoryHeapPT::AllocAutoHeap(const void* thisPtr, size_t size, const AllocInfo*) {
    MemoryHeapPT* heap = Scaleform_HeapPT_GlobalPageTable->GetSegment(reinterpret_cast<size_t>(thisPtr))->pHeap;
    if (heap->UseLocks) {
        Lock::Locker lock(&heap->HeapLock);
        return heap->pEngine->Alloc(size);
    }
    return heap->pEngine->Alloc(size);
}
}   // namespace f4m_142120320

// @f4 0x1421207e0
// Scaleform::MemoryHeapPT::GetFootprint   heappt_memoryheap.cpp:224
namespace f4m_1421207f0 {
struct CRITICAL_SECTION
{
    void* DebugInfo;                                        // +0x00
    long LockCount;                                         // +0x08
    long RecursionCount;                                    // +0x0C
    void* OwningThread;                                     // +0x10
    void* LockSemaphore;                                    // +0x18
    unsigned __int64 SpinCount;                             // +0x20
};

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* lpCriticalSection);

class CriticalSectionGuard
{
public:
    explicit CriticalSectionGuard(CRITICAL_SECTION& rLock) : m_pLock(&rLock) { EnterCriticalSection(m_pLock); }
    ~CriticalSectionGuard() { LeaveCriticalSection(m_pLock); }

private:
    CRITICAL_SECTION* m_pLock;
};

namespace Scaleform
{
namespace HeapPT
{
class AllocEngine
{
public:
    unsigned __int64 GetFootprint() const;
};
}

class MemoryHeapPT
{
public:
    virtual unsigned __int64 GetFootprint() const;

    unsigned char m_pad_0008[0x98 - 0x08];                   // +0x008
    mutable CRITICAL_SECTION m_Lock;                        // +0x098
    unsigned char m_pad_00C0[0xC8 - 0xC0];                  // +0x0C0
    HeapPT::AllocEngine* pEngine;                           // +0x0C8
};
}

// src: PC_PDB_2019 0x1421207f0
unsigned __int64 Scaleform::MemoryHeapPT::GetFootprint() const
{
    CriticalSectionGuard kGuard(m_Lock);

    return pEngine->GetFootprint();
}
}   // namespace f4m_1421207f0

// @f4 0x142120c20
// Scaleform::MemoryHeapPT::GetUsedSpace   heappt_memoryheap.cpp:249
namespace f4m_142120c30 {
struct CRITICAL_SECTION
{
    void* DebugInfo;                                        // +0x00
    long LockCount;                                         // +0x08
    long RecursionCount;                                    // +0x0C
    void* OwningThread;                                     // +0x10
    void* LockSemaphore;                                    // +0x18
    unsigned __int64 SpinCount;                             // +0x20
};

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* lpCriticalSection);

class CriticalSectionGuard
{
public:
    explicit CriticalSectionGuard(CRITICAL_SECTION& rLock) : m_pLock(&rLock) { EnterCriticalSection(m_pLock); }
    ~CriticalSectionGuard() { LeaveCriticalSection(m_pLock); }

private:
    CRITICAL_SECTION* m_pLock;
};

namespace Scaleform
{
namespace HeapPT
{
class AllocEngine
{
public:
    unsigned __int64 GetUsedSpace() const;
};
}

class MemoryHeapPT
{
public:
    virtual unsigned __int64 GetUsedSpace() const;

    unsigned char m_pad_0008[0x98 - 0x08];                   // +0x008
    mutable CRITICAL_SECTION m_Lock;                        // +0x098
    unsigned char m_pad_00C0[0xC8 - 0xC0];                  // +0x0C0
    HeapPT::AllocEngine* pEngine;                           // +0x0C8
};
}

// src: PC_PDB_2019 0x142120c30
unsigned __int64 Scaleform::MemoryHeapPT::GetUsedSpace() const
{
    CriticalSectionGuard kGuard(m_Lock);

    return pEngine->GetUsedSpace();
}
}   // namespace f4m_142120c30

// @f4 0x142120da0
// Scaleform::MemoryHeapPT::Release   heappt_memoryheap.cpp:305
namespace f4m_142120db0 {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void*);

struct Lock
{
    uint8_t cs[40];
    void DoLock() { EnterCriticalSection(cs); }
    void Unlock() { LeaveCriticalSection(cs); }
};

struct Locker
{
    Lock* pLock;
    Locker(Lock* lock) : pLock(lock) { pLock->DoLock(); }
    ~Locker() { pLock->Unlock(); }
};

struct HeapRoot
{
    uint8_t pad0[0x888];
    Lock lock;
};

extern HeapRoot* Scaleform_HeapPT_GlobalRoot;
void HeapPT_HeapRoot_DestroyHeap(HeapRoot*, void*) throw();

struct MemoryHeapPT
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32() throw();

    void Scaleform_MemoryHeapPT_Release();

    MemoryHeapPT* pPrev;
    MemoryHeapPT* pNext;
    uint8_t pad18[0x8];
    volatile uint32_t refCount;
    uint8_t pad24[0x54];
    MemoryHeapPT* pOwner;
    uint8_t pad80[0x18];
    Lock lock;
};

void MemoryHeapPT::Scaleform_MemoryHeapPT_Release()
{
    MemoryHeapPT* owner = pOwner;
    if (owner)
    {
        Locker lock1(&owner->lock);
        Locker lock2(&Scaleform_HeapPT_GlobalRoot->lock);
        if (--refCount == 0)
        {
            vf32();
            pPrev->pNext = pNext;
            pNext->pPrev = pPrev;
            HeapPT_HeapRoot_DestroyHeap(Scaleform_HeapPT_GlobalRoot, this);
        }
        else
        {
            owner = 0;
        }
    }
    else
    {
        Locker lock2(&Scaleform_HeapPT_GlobalRoot->lock);
        --refCount;
    }
    if (owner)
    {
        owner->vf8();
    }
}
}   // namespace f4m_142120db0

// @f4 0x142120ea0
// Scaleform::MemoryHeap::ReleaseRootHeapPT   heappt_memoryheap.cpp:142
namespace f4m_142120eb0 {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* cs);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* cs);

namespace Scaleform {

class MemoryHeap
{
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b();
    virtual void v0c(); virtual void v0d(); virtual void v0e(); virtual void v0f();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v1a(); virtual void v1b();
    virtual void v1c();
    virtual void Release();                 // 0xe8
    virtual void v1e(); virtual void v1f();
    virtual bool IsEmpty();                 // 0x100

    static bool ReleaseRootHeapPT();
};

}

namespace Scaleform {
class Lock
{
public:
    char cs[0x28];
    void DoLock() { EnterCriticalSection(cs); }
    void Unlock() { LeaveCriticalSection(cs); }
    struct Locker
    {
        Lock* pLock;
        Locker(Lock* p) : pLock(p) { pLock->DoLock(); }
        ~Locker() { pLock->Unlock(); }
    };
};
}
struct GlobalRootImpl_142120eb0
{
    char pad00[0x888];
    Scaleform::Lock lock;                   // 0x888
};

extern GlobalRootImpl_142120eb0* Scaleform_HeapPT_GlobalRoot;
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

// src: PC_PDB_2019 0x142120eb0
bool Scaleform::MemoryHeap::ReleaseRootHeapPT()
{
    GlobalRootImpl_142120eb0* root = Scaleform_HeapPT_GlobalRoot;
    if (!root)
        return true;
    Scaleform::Lock::Locker locker(&root->lock);
    bool result;
    if (!Scaleform_Memory_pGlobalHeap)
    {
        result = true;
    }
    else
    {
        result = !Scaleform_Memory_pGlobalHeap->IsEmpty();
        Scaleform_Memory_pGlobalHeap->Release();
        Scaleform_Memory_pGlobalHeap = 0;
    }
    return result;
}
}   // namespace f4m_142120eb0

// @f4 0x142121130
// Scaleform::MemoryHeapPT::checkIntegrity   heappt_memoryheap.cpp:989
namespace f4m_142121140 {
struct ListNode { ListNode* prev; ListNode* next; };
struct Item {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void Update();
};
struct ItemBase { void* vt; ListNode node; };
struct Timer { char pad[0x28]; void* arg; char pad2[8]; char clock[8]; void HeapPT_FreeBin_CheckIntegrity(void*); };
inline Item* ToItem(ListNode* n) { return n ? (Item*)((char*)n - 8) : 0; }
struct Locker {
    CRITICAL_SECTION* cs;
    Locker(CRITICAL_SECTION* c) throw() : cs(c) { EnterCriticalSection(cs); }
    ~Locker() throw() { LeaveCriticalSection(cs); }
};
struct Manager {
    char pad[0x88]; ListNode root; CRITICAL_SECTION cs; void* pad3; Timer* timer;
    void Scaleform_MemoryHeapPT_checkIntegrity();
};
void HeapPT_FreeBin_CheckIntegrity(void*, void*);
void Manager::Scaleform_MemoryHeapPT_checkIntegrity() {
    Locker lock(&cs);
    HeapPT_FreeBin_CheckIntegrity(timer->clock, timer->arg);
    for (Item* p = (Item*)root.next; p != ToItem(&root); p = (Item*)((ItemBase*)p)->node.next) p->Update();
}
}   // namespace f4m_142121140

// @f4 0x142121240
// Scaleform::MemoryHeapPT::getUserDebugStats   heappt_memoryheap.cpp:963
namespace f4m_142121250 {
namespace Scaleform
{
namespace MemoryHeap
{
struct RootStats
{
    uint64_t SysMemFootprint;
    uint64_t SysMemUsedSpace;
    uint64_t PageMapFootprint;
    uint64_t PageMapUsedSpace;
    uint64_t BookkeepingFootprint;
    uint64_t BookkeepingUsedSpace;
    uint64_t DebugInfoFootprint;
    uint64_t DebugInfoUsedSpace;
    uint64_t UserDebugFootprint;
    uint64_t UserDebugUsedSpace;
};
}

namespace HeapPT
{
struct AllocEngine
{
};
}

struct CriticalSection
{
    uint64_t opaque[5];
};

extern "C" __declspec(dllimport) void EnterCriticalSection(CriticalSection* section);
extern "C" __declspec(dllimport) void LeaveCriticalSection(CriticalSection* section);

struct ScopedLock
{
    CriticalSection* section;

    ScopedLock(CriticalSection* s) : section(s) { EnterCriticalSection(section); }
    ~ScopedLock() { LeaveCriticalSection(section); }
};

struct DebugNode
{
    void** vfptr;
    uint64_t marker;
    DebugNode* next;
};

uint64_t HeapPT_AllocEngine_GetFootprint(HeapPT::AllocEngine* engine);
uint64_t HeapPT_AllocEngine_GetUsedSpace(HeapPT::AllocEngine* engine);

struct MemoryHeapPT
{
    virtual void getUserDebugStats(MemoryHeap::RootStats* stats) const;

    uint64_t pad08[6];
    uint32_t flags;
    uint32_t pad3c;
    uint64_t pad40[8];
    uint64_t endSentinel;
    uint64_t marker;
    DebugNode* head;
    CriticalSection criticalSection;
    uint64_t padC0;
    HeapPT::AllocEngine* engine;
};
}

void Scaleform::MemoryHeapPT::getUserDebugStats(MemoryHeap::RootStats* stats) const // src: PC_PDB_2019 0x142121250
{
    Scaleform::ScopedLock lock(&const_cast<MemoryHeapPT*>(this)->criticalSection);

    if (this->flags & 0x1000)
    {
        stats->UserDebugFootprint += HeapPT_AllocEngine_GetFootprint(this->engine);
        stats->UserDebugUsedSpace += HeapPT_AllocEngine_GetUsedSpace(this->engine);
    }

    Scaleform::DebugNode* node = this->head;
    uint64_t* endMark = &const_cast<MemoryHeapPT*>(this)->marker;
    while (node != (endMark ? reinterpret_cast<Scaleform::DebugNode*>(endMark - 1) : nullptr))
    {
        typedef void (*AddStatsFn)(Scaleform::DebugNode*, MemoryHeap::RootStats*);
        reinterpret_cast<AddStatsFn>(node->vfptr[34])(node, stats);
        node = node->next;
    }
}
}   // namespace f4m_142121250

