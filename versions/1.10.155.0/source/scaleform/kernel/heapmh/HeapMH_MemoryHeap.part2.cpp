#include "f4_common.h"
#include <windows.h>

// @f4 0x142039370
// Scaleform::MemoryHeapMH::Alloc   heapmh_memoryheap.cpp:504
namespace f4m_142039380 {
struct CRITICAL_SECTION {
    void* debugInfo;
    long lockCount, recursionCount;
    void* owningThread;
    void* semaphore;
    unsigned __int64 spinCount;
};
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION*);

struct Scratch_142039380 {
    char data[0x20];
};

struct Table_142039380;
void* HeapMH_AllocEngineMH_Alloc(Table_142039380* table, void* key, Scratch_142039380* tmp, uint64_t zero);

class Owner_142039380 {
public:
    void* Scaleform_MemoryHeapMH_Alloc(void* key);

    char pad00[0x98];
    CRITICAL_SECTION lock;          // 0x98
    bool useLock;                   // 0xc0
    char padc1[7];
    Table_142039380* table;         // 0xc8
};

struct Guard_142039380 {
    explicit Guard_142039380(CRITICAL_SECTION* s) throw() : section(s) { EnterCriticalSection(section); }
    ~Guard_142039380() throw() { LeaveCriticalSection(section); }
    CRITICAL_SECTION* section;
};

void* Owner_142039380::Scaleform_MemoryHeapMH_Alloc(void* key)
{
    Scratch_142039380 tmp;
    if (useLock) {
        Guard_142039380 guard(&lock);
        return HeapMH_AllocEngineMH_Alloc(table, key, &tmp, 0);
    }
    return HeapMH_AllocEngineMH_Alloc(table, key, &tmp, 0);
}
}   // namespace f4m_142039380

// @f4 0x142039ea0
// Scaleform::MemoryHeapMH::GetTotalFootprint   heapmh_memoryheap.cpp:191
namespace f4m_142039eb0 {
// src: PC_PDB_2019 0x142039eb0
// Scaleform::MemoryHeapMH::GetTotalFootprint
// ?GetTotalFootprint@MemoryHeapMH@Scaleform@@UEBA_KXZ
namespace Scaleform {
struct AllocEngineMH { char m_pad[0x230]; unsigned __int64 m_debugFootprint; };
template<class T> struct ListNode { T* pPrev; T* pNext; };
class MemoryHeap : public ListNode<MemoryHeap> {
public:
    virtual ~MemoryHeap() {}
    virtual void vf02()=0; virtual void vf03()=0; virtual void vf04()=0;
    virtual void vf05()=0; virtual void vf06()=0; virtual void vf07()=0;
    virtual void vf08()=0; virtual void vf09()=0; virtual void vf10()=0;
    virtual void vf11()=0; virtual void vf12()=0; virtual void vf13()=0;
    virtual void vf14()=0; virtual void vf15()=0; virtual void vf16()=0;
    virtual void vf17()=0; virtual void vf18()=0; virtual void vf19()=0;
    virtual void vf20()=0; virtual void vf21()=0;
    virtual unsigned __int64 GetFootprint() const =0;
    virtual unsigned __int64 GetTotalFootprint() const =0;
    char m_pad0[0x20];
    unsigned int m_flags;
    char m_pad1[0x48];
    ListNode<MemoryHeap> m_root;
    mutable CRITICAL_SECTION m_lock;
    char m_pad2[8];
};
class MemoryHeapMH : public MemoryHeap {
public:
    AllocEngineMH* m_pEngine;
    virtual unsigned __int64 GetTotalFootprint() const;
};

struct LockGuard {
    CRITICAL_SECTION* p;
    LockGuard(CRITICAL_SECTION* q) : p(q) { EnterCriticalSection(p); }
    ~LockGuard() { LeaveCriticalSection(p); }
};
unsigned __int64 MemoryHeapMH::GetTotalFootprint() const {
    LockGuard guard(&m_lock);
    unsigned __int64 total = 0;
    if (!(m_flags & 0x1000)) total = m_pEngine->m_debugFootprint;
    MemoryHeap* child = m_root.pNext;
    ListNode<MemoryHeap>* rp = (ListNode<MemoryHeap>*)&m_root;
    while (child != (MemoryHeap*)rp) { total += child->GetFootprint(); child = child->pNext; }
    return total;
}
} // namespace Scaleform
}   // namespace f4m_142039eb0

// @f4 0x142039f40
// Scaleform::MemoryHeapMH::GetTotalUsedSpace   heapmh_memoryheap.cpp:216
namespace f4m_142039f50 {
struct CRITICAL_SECTION {
  void *debugInfo;
  long lockCount, recursionCount;
  void *owningThread;
  void *semaphore;
  unsigned __int64 spinCount;
};
extern "C" __declspec(dllimport) void __stdcall
EnterCriticalSection(CRITICAL_SECTION *);
extern "C" __declspec(dllimport) void __stdcall
LeaveCriticalSection(CRITICAL_SECTION *);

struct Guard_142039f50 {
  CRITICAL_SECTION *section;
  explicit Guard_142039f50(CRITICAL_SECTION &s) throw() : section(&s) {
    EnterCriticalSection(section);
  }
  ~Guard_142039f50() throw() { LeaveCriticalSection(section); }
};

struct Owner_142039f50 {
  char pad[0x238];
  unsigned __int64 baseSize;
};

struct Child_142039f50 {
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual void v5();
  virtual void v6();
  virtual void v7();
  virtual void v8();
  virtual void v9();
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
  virtual void v20();
  virtual void v21();
  virtual void v22();
  virtual unsigned __int64 GetSize();
};

struct Node_142039f50 : Child_142039f50 {
  void *link;
  Node_142039f50 *next;
};

struct Link_142039f50 {
  void *pad;
  Node_142039f50 *first;
};

struct Container_142039f50 {
  char pad00[0x38];
  unsigned flags;
  char pad3c[0x88 - 0x3c];
  Link_142039f50 list;
  CRITICAL_SECTION lock;
  char pad_c8[0xc8 - 0x98 - sizeof(CRITICAL_SECTION)];
  Owner_142039f50 *owner;

  unsigned __int64 Scaleform_MemoryHeapMH_GetTotalUsedSpace();
};

unsigned __int64 Container_142039f50::Scaleform_MemoryHeapMH_GetTotalUsedSpace() {
  Guard_142039f50 guard(lock);
  unsigned __int64 total = 0;
  if (!(flags & 0x1000))
    total = owner->baseSize;
  Node_142039f50 *it = list.first;
  Link_142039f50 *l = &list;
  while (it != (l ? (Node_142039f50 *)((char *)l - 8) : 0)) {
    total += it->GetSize();
    it = it->next;
  }
  return total;
}
}   // namespace f4m_142039f50

// @f4 0x142039fe0
// Scaleform::MemoryHeapMH::GetUsableSize   heapmh_memoryheap.cpp:922
namespace f4m_142039ff0 {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* cs);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* cs);

namespace Scaleform {

class MemoryHeapMH;

namespace HeapMH {

struct PageInfoMH
{
    uint64_t Start;
    uint64_t Pad;
    uint64_t UsableSize;
    uint64_t Pad2;
};

struct PageMH
{
    char pad00[0x10];
    MemoryHeapMH* pHeap;            // 0x10
};

struct NodeMH
{
    char pad00[0x18];
    uint64_t ParentAndFlags;        // 0x18
};

class AllocEngineMH
{
public:
    void GetPageInfoWithSize(PageMH* page, const void* ptr, PageInfoMH* info) const;
    void GetPageInfoWithSize(NodeMH* node, const void* ptr, PageInfoMH* info) const;
};

struct TreeNodeAccessor;

}

template <class T, class A>
class RadixTree
{
public:
    const T* FindGrEq(uint64_t key) const;
};

namespace HeapMH {

class RootMH
{
public:
    PageMH* ResolveAddress(uint64_t addr) const;

    char pad00[8];
    char Lock[0x28];                                // 0x08 CRITICAL_SECTION
    char pad30[0x48 - 0x30];
    RadixTree<NodeMH, TreeNodeAccessor> NodeTree;   // 0x48
};

}

class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    char pad08[0xc8 - 8];
};

class MemoryHeapMH : public MemoryHeap
{
public:
    virtual uint64_t GetUsableSize(const void* ptr);
    HeapMH::AllocEngineMH* pEngine;     // 0xc8
};

}

extern Scaleform::HeapMH::RootMH* Scaleform_HeapMH_GlobalRootMH;

struct LockerMH
{
    LockerMH(Scaleform::HeapMH::RootMH* r) throw() : pLock(r->Lock) { EnterCriticalSection(pLock); }
    ~LockerMH() throw() { LeaveCriticalSection(pLock); }
    char* pLock;
};

// src: PC_PDB_2019 0x142039ff0
uint64_t Scaleform::MemoryHeapMH::GetUsableSize(const void* ptr)
{
    using namespace Scaleform::HeapMH;
    PageInfoMH pageInfo;
    RootMH* root = Scaleform_HeapMH_GlobalRootMH;
    PageMH* page = root->ResolveAddress((uint64_t)ptr);
    if (page)
    {
        page->pHeap->pEngine->GetPageInfoWithSize(page, ptr, &pageInfo);
        return pageInfo.UsableSize;
    }
    LockerMH locker(Scaleform_HeapMH_GlobalRootMH);
    NodeMH* node = (NodeMH*)Scaleform_HeapMH_GlobalRootMH->NodeTree.FindGrEq((uint64_t)ptr);
    ((MemoryHeapMH*)(node->ParentAndFlags & ~(uint64_t)3))->pEngine->GetPageInfoWithSize(node, ptr, &pageInfo);
    return pageInfo.UsableSize;
}
}   // namespace f4m_142039ff0

// @f4 0x14203a3e0
// Scaleform::MemoryHeap::ReleaseRootHeapMH   heapmh_memoryheap.cpp:114
namespace f4m_14203a3f0 {
namespace Scaleform
{
    class Lock
    {
    public:
        CRITICAL_SECTION cs;

        void DoLock() { EnterCriticalSection(&cs); }
        void Unlock() { LeaveCriticalSection(&cs); }

        class Locker
        {
        public:
            Lock* pLock;
            Locker(Lock* lock) : pLock(lock) { pLock->DoLock(); }
            ~Locker() { pLock->Unlock(); }
        };
    };

    class RootMH
    {
    public:
        void* pSysAlloc;
        Lock  RootLock;

        Lock* GetLock() { return &RootLock; }
    };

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
        virtual void Release();          // slot 0xe8
        virtual void v1e(); virtual void v1f();
        virtual bool DumpMemoryLeaks();  // slot 0x100

        static bool ReleaseRootHeapMH();
    };
}

extern Scaleform::RootMH* Scaleform_HeapMH_GlobalRootMH;
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

// src: PC_PDB_2019 0x14203a3f0
bool Scaleform::MemoryHeap::ReleaseRootHeapMH()
{
    if (!Scaleform_HeapMH_GlobalRootMH)
        return true;
    {
        bool cleanShutdown;
        Lock::Locker lock(&Scaleform_HeapMH_GlobalRootMH->RootLock);
        if (!Scaleform_Memory_pGlobalHeap)
            cleanShutdown = true;
        else
        {
            cleanShutdown = !Scaleform_Memory_pGlobalHeap->DumpMemoryLeaks();
            Scaleform_Memory_pGlobalHeap->Release();
            Scaleform_Memory_pGlobalHeap = 0;
        }
        return cleanShutdown;
    }
}
}   // namespace f4m_14203a3f0

