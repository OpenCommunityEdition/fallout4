#include "f4_common.h"
#include <windows.h>
#include <stddef.h>
#include <string.h>
#include <new>

// @f4 0x14213e2f0
// Scaleform::Render::ContextImpl::RTHandle::RTHandle   render_context.cpp:677
namespace f4m_14213e300 {
// EnterCriticalSection / LeaveCriticalSection import slots
extern "C" void(__stdcall* imp_EnterCriticalSection)(CRITICAL_SECTION*);
extern "C" void(__stdcall* imp_LeaveCriticalSection)(CRITICAL_SECTION*);

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    // stand-in: only the allocation slot (0x50) is reached here
    class MemoryHeap
    {
    public:
        virtual void vf00();
        virtual void vf08();
        virtual void vf10();
        virtual void vf18();
        virtual void vf20();
        virtual void vf28();
        virtual void vf30();
        virtual void vf38();
        virtual void vf40();
        virtual void vf48();
        virtual void* Alloc(UPInt size, const void* pinfo);
    };
}

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform
{
    class RefCountVImpl
    {
    public:
        virtual ~RefCountVImpl();
        void Release();

        int RefCount;
    };

    template <class C>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}

        Ptr<C>& operator=(C& psrc)
        {
            if (pObject)
                pObject->Release();
            pObject = &psrc;
            return *this;
        }

        C* operator->() const { return pObject; }
        C* GetPtr() const { return pObject; }

        C* pObject;
    };

    class Lock
    {
    public:
        class Locker
        {
        public:
            Locker(Lock* plock) : pLock(plock) { pLock->DoLock(); }
            ~Locker() { pLock->Unlock(); }

            Lock* pLock;
        };

        void DoLock() { imp_EnterCriticalSection(&cs); }
        void Unlock() { imp_LeaveCriticalSection(&cs); }

        CRITICAL_SECTION cs;
    };

    template <class T>
    struct ListNode
    {
        T* pPrev;
        T* pNext;
    };

    template <class T, class B = T>
    class List
    {
    public:
        T* GetRoot() const { return (T*)&Root; }

        void PushBack(T* p)
        {
            p->pPrev = Root.pPrev;
            p->pNext = GetRoot();
            Root.pPrev->pNext = p;
            Root.pPrev = p;
        }

        ListNode<B> Root;
    };

    namespace Render
    {
        class TreeCacheNode;

        namespace ContextImpl
        {
            class Context;
            class EntryChange;
            class EntryData;
            class EntryTable;

            class Entry
            {
            public:
                enum
                {
                    NF_HasRTHandle = 1
                };

                struct PropagateNode
                {
                    void* pPrev;
                    void* pNext;
                };

                Context* GetContext() const;

                void SetHasRTHandle() { pNative = (EntryData*)((UPInt)pNative | NF_HasRTHandle); }

                union
                {
                    Entry* pPrev;
                    EntryChange* pChange;
                };
                union
                {
                    Entry* pNext;
                    UPInt RefCount;
                };
                EntryData* pNative;
                TreeCacheNode* pRenderer;
                Entry* pParent;
                PropagateNode PNode;
            };

            class EntryTable
            {
            public:
                void* unk00;
                void* unk08;
                Context* pContext;
            };

            // stand-in for the entry page header: the table sits at +0x18
            struct EntryPage
            {
                void* unk00;
                void* unk08;
                void* unk10;
                EntryTable* pTable;
            };

            inline Context* Entry::GetContext() const
            {
                return ((EntryPage*)((UPInt)this & ~(UPInt)0xFFF))->pTable->pContext;
            }

            class RTHandle
            {
            public:
                class HandleData : public RefCountVImpl, public ListNode<HandleData>
                {
                public:
                    void* operator new(size_t sz) { return Scaleform_Memory_pGlobalHeap->Alloc(sz, 0); }


                    HandleData(Entry* entry, Context* context);

                    Context* pContext;
                    Entry* pEntry;
                    int State;
                };

                RTHandle(Entry* entry);

                Ptr<HandleData> pData;
            };

            // stand-in: the capture lock holder (refcounted, lock at +0x10)
            class ContextLock
            {
            public:
                virtual ~ContextLock();

                int RefCount;
                Lock LockObject;
            };

            class Context
            {
            public:
                void* unk00;
                void* unk08;
                void* unk10;
                void* unk18;
                void* unk20;
                void* unk28;
                void* unk30;
                void* unk38;
                void* unk40;
                void* unk48;
                void* unk50;
                void* unk58;
                void* unk60;
                void* unk68;
                ContextLock* pCaptureLock;
                void* unk78;
                void* unk80;
                void* unk88;
                void* unk90;
                void* unk98;
                void* unkA0;
                void* unkA8;
                void* unkB0;
                List<RTHandle::HandleData> RTHandleList;
            };

            // src: PC_PDB_2019 0x14213e300
            RTHandle::RTHandle(Entry* entry)
            {
                if (!entry)
                    return;

                Context* context = entry->GetContext();
                pData = *new HandleData(entry, context);

                Lock::Locker lock(&context->pCaptureLock->LockObject);
                entry->SetHasRTHandle();
                context->RTHandleList.PushBack(pData.GetPtr());
            }
        }
    }
}
}   // namespace f4m_14213e300

// @f4 0x14213e590
// Scaleform::Render::ContextImpl::Context::~Context   render_context.cpp:891
namespace f4m_14213e5a0 {
struct _RTL_CRITICAL_SECTION
{
    void* DebugInfo;
    long LockCount;
    long RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    unsigned __int64 SpinCount;
};

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION* lpCriticalSection);

namespace Scaleform {

typedef unsigned __int64 UPInt;

class MemoryHeap;

class RefCountVImpl
{
public:
    virtual ~RefCountVImpl();

    void Release();

    volatile int RefCount;
};

class Lock
{
public:
    void DoLock() { EnterCriticalSection(&cs); }
    void Unlock() { LeaveCriticalSection(&cs); }

    class Locker
    {
    public:
        Locker(Lock* plock) : pLock(plock) { pLock->DoLock(); }
        ~Locker() { pLock->Unlock(); }

        Lock* pLock;
    };

    _RTL_CRITICAL_SECTION cs;
};

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }

    C* operator->() const { return pObject; }

    C* pObject;
};

template <class T>
struct ListNode
{
    void RemoveNode()
    {
        pPrev->pNext = pNext;
        pNext->pPrev = pPrev;
        pPrev = (T*)(UPInt)-1;
        pNext = (T*)(UPInt)-1;
    }

    T* pPrev;
    T* pNext;
};

template <class T, class B = T>
class List
{
public:
    typedef T ValueType;

    const ValueType* GetFirst() const { return Root.pNext; }
    ValueType* GetFirst() { return Root.pNext; }

    bool IsEmpty() const { return Root.pNext == (const ValueType*)&Root; }
    bool IsNull(const ValueType* p) const { return p == (const ValueType*)&Root; }

    static ValueType* GetNext(ValueType* p) { return p->pNext; }

    void PushBack(ValueType* p)
    {
        p->pPrev = Root.pPrev;
        p->pNext = (ValueType*)&Root;
        Root.pPrev->pNext = p;
        Root.pPrev = p;
    }

    ListNode<B> Root;
};

namespace Render {
namespace ContextImpl {

class Context;

class ContextLock : public RefCountVImpl
{
public:
    Lock LockObject;
};

class ContextCaptureNotify : public ListNode<ContextCaptureNotify>
{
public:
    virtual ~ContextCaptureNotify();

    Context* pOwnedContext;
};

struct SnapshotPage : public ListNode<SnapshotPage>
{
};

struct EntryPage : public ListNode<EntryPage>
{
    UPInt UseCount;
    void* pFreeEntries;
    SnapshotPage* pSnapshotPage;
};

class Snapshot
{
public:
    MemoryHeap* pHeap;
    Context* pContext;
    UPInt FrameId;
    List<SnapshotPage> SnapshotPages;
};

class EntryTable
{
public:
    Context* pContext;
    MemoryHeap* pHeap;
    List<EntryPage> EntryPages;
    List<EntryPage> FreePages;
    UPInt EntryPageCount;
    UPInt FreeEntryCount;
    void* pFreeEntries;
    void* pFreeEntriesTail;
    UPInt SnapshotPageCount;
    UPInt Reserved;
};

class RenderNotify
{
public:
    struct ContextNode : public ListNode<ContextNode>
    {
        Context* pContext;
    };
};

struct HandleData : public ListNode<HandleData>
{
};

class Event;

enum SnapshotType
{
    SS_Active,
    SS_Captured,
    SS_Displaying,
    SS_Finalized,
    SS_Count
};

class Context
{
public:
    ~Context();

    void Shutdown(bool waitFor);

private:
    void destroySnapshot(Snapshot* p);

public:
    MemoryHeap* pHeap;
    void* CreateThreadId;
    EntryTable Table;
    Ptr<ContextLock> pCaptureLock;
    List<ContextCaptureNotify> CaptureNotifyList;
    RenderNotify* pRenderer;
    bool MultiThreadedUse;
    bool NextCaptureCalledInFrame;
    volatile bool CaptureCalled;
    volatile bool DIChangesRequired;
    volatile bool ShutdownRequested;
    Event* pShutdownEvent;
    RenderNotify::ContextNode RenderNode;
    List<HandleData> RTHandleList;
    Snapshot* pSnapshots[SS_Count];
    UPInt SnapshotFrameIds[SS_Count];
    UPInt FinalizedFrameId;
};

// src: PC_PDB_2019 0x14213e5a0
Context::~Context()
{
    Shutdown(true);

    destroySnapshot(pSnapshots[SS_Finalized]);
    destroySnapshot(pSnapshots[SS_Displaying]);
    destroySnapshot(pSnapshots[SS_Captured]);

    if (Snapshot* activeSnapshot = pSnapshots[SS_Active])
    {
        // Hand every page's snapshot data back to the active snapshot so it is freed with it.
        List<SnapshotPage>& snapshotPages = activeSnapshot->SnapshotPages;
        EntryPage* page = Table.EntryPages.GetFirst();
        while (!Table.EntryPages.IsNull(page))
        {
            snapshotPages.PushBack(page->pSnapshotPage);
            page = page->pNext;
        }
        destroySnapshot(pSnapshots[SS_Active]);
    }

    // Detach every capture listener still registered with this context.
    while (!CaptureNotifyList.IsEmpty())
    {
        ContextCaptureNotify* notify = CaptureNotifyList.GetFirst();
        Lock::Locker lock(&pCaptureLock->LockObject);
        if (notify->pOwnedContext == this)
        {
            notify->RemoveNode();
            notify->pOwnedContext = 0;
        }
    }
}

}
}
}
}   // namespace f4m_14213e5a0

// @f4 0x142140520
// Scaleform::Render::ContextImpl::Context::PropagateChangesUp   render_context.cpp:1536
namespace f4m_142140530 {
namespace Scaleform {
class MemoryHeap {
  struct Operations {
    void *beforeAlloc[10];
    void *(*Alloc)(MemoryHeap *, size_t, const void *);
    void *Realloc;
    void (*Free)(MemoryHeap *, void *);
  } *operations;

public:
  void *Alloc(size_t size) { return operations->Alloc(this, size, 0); }
  void Free(void *data) { operations->Free(this, data); }
};
extern MemoryHeap *Scaleform_Memory_pGlobalHeap;
namespace Render {
template <class T> class DepthUpdateArrayPOD {
  T *pArray;

public:
  unsigned Size, Capacity;
  MemoryHeap *pHeap;
  T NullValue, StaticArray[32];
  DepthUpdateArrayPOD(MemoryHeap *heap, T empty)
      : pArray(StaticArray), Size(0), Capacity(32), pHeap(heap),
        NullValue(empty) {
    for (unsigned i = 0; i < 32; ++i)
      StaticArray[i] = NullValue;
  }
  ~DepthUpdateArrayPOD() {
    if (pArray != StaticArray)
      Scaleform_Memory_pGlobalHeap->Free(pArray);
  }
  T operator[](unsigned i) const { return pArray[i]; }
  __forceinline void Link(unsigned depth, T *pnext, T value) {
    if (depth >= Capacity) {
      unsigned size = depth + 1, capacity = (size + 31) & ~31u;
      T *array = static_cast<T *>(pHeap->Alloc(sizeof(T) * capacity));
      if (!array)
        return;
      memcpy(array, pArray, sizeof(T) * Size);
      unsigned count = capacity - Size;
      for (unsigned i = 0; i < count; ++i)
        array[Size + i] = NullValue;
      if (pArray != StaticArray)
        Scaleform_Memory_pGlobalHeap->Free(pArray);
      pArray = array;
      Capacity = size;
    }
    *pnext = pArray[depth];
    pArray[depth] = value;
    Size = Size < depth + 1 ? depth + 1 : Size;
  }
};
namespace ContextImpl {
class Entry;
class EntryData {
  struct Operations {
    void *beforePropagateUp[5];
    bool (*PropagateUp)(const EntryData *, Entry *);
  } *operations;

public:
  bool PropagateUp(Entry *entry) const {
    return operations->PropagateUp(this, entry);
  }
};
class Entry {
public:
  void *pChange;
  size_t RefCount;
  EntryData *pNative;
  void *pRenderer;
  Entry *pParent;
  struct PropagateNode {
    PropagateNode *pPrev, *pNext;
    Entry *entry() {
      return reinterpret_cast<Entry *>(reinterpret_cast<char *>(this) -
                                       offsetof(Entry, PNode));
    }
  } PNode;
  EntryData *data() {
    struct SnapshotPage {
      void *state[5];
      EntryData *data[72];
    };
    struct EntryPage {
      void *state[4];
      SnapshotPage *pSnapshot;
      void *links[2];
      Entry Entries[72];
    };
    EntryPage *page =
        reinterpret_cast<EntryPage *>(size_t(this) & ~size_t(4095));
    unsigned index = unsigned(this - page->Entries);
    return page->pSnapshot->data[index];
  }
};
template <class T> struct List {
  T Root;
  T *GetFirst() const { return Root.pNext; }
  bool IsNull(const T *node) const { return node == &Root; }
  void Clear() {
    Root.pPrev = &Root;
    Root.pNext = &Root;
  }
};
class Snapshot {
public:
  char changes[64];
  List<Entry::PropagateNode> PropagateEntrys;
};
class Context {
  MemoryHeap *pHeap;
  char entryTableAndCaptureState[192];
  Snapshot *pSnapshots[4];

public:
  void PropagateChangesUp();
};
// src: PC_PDB_2019 0x142140530
void Context::PropagateChangesUp() {
  Snapshot *snapshot = pSnapshots[0];
  typedef Entry::PropagateNode Node;
  DepthUpdateArrayPOD<Node *> DepthUpdates(pHeap, 0);

  for (Node *p = snapshot->PropagateEntrys.GetFirst();
       !snapshot->PropagateEntrys.IsNull(p);) {
    Node *next = p->pNext;
    unsigned depth = 0;
    for (Entry *parent = p->entry()->pParent; parent; parent = parent->pParent)
      ++depth;
    DepthUpdates.Link(depth, &p->pNext, p);
    p->pPrev = reinterpret_cast<Node *>(1);
    p = next;
  }
  snapshot->PropagateEntrys.Clear();
  for (unsigned depth = DepthUpdates.Size - 1; depth + 1 > 0; --depth) {
    for (Node *p = DepthUpdates[depth]; p;) {
      Entry *entry = p->entry();
      if (entry->data()->PropagateUp(entry)) {
        Entry *parent = entry->pParent;
        if (parent && !parent->PNode.pNext)
          DepthUpdates.Link(depth - 1, &parent->PNode.pNext, &parent->PNode);
      }
      p = p->pNext;
      entry->PNode.pNext = 0;
      entry->PNode.pPrev = 0;
    }
  }
}
} // namespace ContextImpl
} // namespace Render
} // namespace Scaleform
}   // namespace f4m_142140530

// @f4 0x142140e00
// Scaleform::Render::ContextImpl::RenderNotify::ServiceQueues   render_context.cpp:817
namespace f4m_142140e10 {
struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION*);

namespace Scaleform {
class Event;

template<class T> struct ListNode {
    T* pPrev;
    T* pNext;
};

template<class T, class B = T> struct List {
    ListNode<B> Root;
    T* GetFirst() const { return Root.pNext; }
    static T* GetNext(T* node) { return node->pNext; }
    bool IsNull(T* node) const { return node == &Root; } // Q14: compare the node to the sentinel.
};

class Lock {
    uint64_t cs[5];
public:
    class Locker {
        Lock* pLock;
    public:
        explicit Locker(Lock* lock) : pLock(lock) { EnterCriticalSection(reinterpret_cast<_RTL_CRITICAL_SECTION*>(pLock->cs)); }
        ~Locker() { LeaveCriticalSection(reinterpret_cast<_RTL_CRITICAL_SECTION*>(pLock->cs)); }
    };
};

namespace Render { namespace ContextImpl {
class RenderNotify;
class ContextLock {
    virtual ~ContextLock();
    int RefCount;
public:
    Lock LockObject;
};

class Context {
    char heapAndEntryTable[0x70];
    ContextLock* pCaptureLock;
    char captureListAndFlags[0x20];
    Event* volatile pShutdownEvent; // Render_ContextImpl_Context.h:38
    void shutdownRendering_NoLock();
public:
    bool HasShutdownEvent() const { return pShutdownEvent != 0; }
    void ShutdownRendering(RenderNotify*) {
        Lock::Locker lock(&pCaptureLock->LockObject);
        shutdownRendering_NoLock();
    }
};

class RenderNotify {
    struct ContextNode : ListNode<ContextNode> { Context* pContext; };
    List<ContextNode> ActiveContextSet;
public:
    virtual void ServiceQueues();
};

// src: PC_PDB_2019 0x142140e10
void RenderNotify::ServiceQueues() {
    ContextNode* node = ActiveContextSet.GetFirst();
    while (!ActiveContextSet.IsNull(node)) {
        ContextNode* current = node;
        node = ActiveContextSet.GetNext(node);
        if (current->pContext->HasShutdownEvent())
            current->pContext->ShutdownRendering(this);
    }
}
}}}
}   // namespace f4m_142140e10

// @f4 0x142141340
// Scaleform::Render::ContextImpl::Entry::destroyHelper   render_context.cpp:222
namespace f4m_142141350 {
namespace Scaleform {
namespace Render {
namespace ContextImpl {
class Context;
class Entry;
class EntryTable;
}
}
}
namespace Scaleform {
namespace Render {
namespace ContextImpl {
class Context {
    friend class Scaleform::Render::ContextImpl::Entry;
private:
    void clearRTHandle(Scaleform::Render::ContextImpl::Entry *);
};
class Entry {
protected:
    void destroyHelper();
};
class EntryTable {
public:
    void FreeEntry(Scaleform::Render::ContextImpl::Entry *);
};
}
}
}

extern int64_t * Scaleform_Memory_pGlobalHeap;

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(uint8_t *);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(uint8_t *);

inline bool bit_31(uint32_t f) { return (f >> 31) & 1; }

struct CriticalSectionGuard {
    uint8_t *section;
    CriticalSectionGuard(uint8_t *aSection) : section(aSection) { EnterCriticalSection(section); }
    ~CriticalSectionGuard() { LeaveCriticalSection(section); }
};

// src: PC_PDB_2019 0x142141350
void Scaleform::Render::ContextImpl::Entry::destroyHelper()
{
    uint8_t *self = (uint8_t *)this;
    uint64_t *v1;
    int64_t v2;
    uint64_t *v3;
    int64_t v4;
    int64_t *v5;
    uint64_t v6;

    v3 = *(uint64_t **)self;
    v6 = (uint64_t)self & 0xfffffffffffff000;
    v4 = *(int64_t *)(v6 + 0x18);
    v2 = ((int64_t)(self + (-0x38 - v6)) / 0x38 & 0xffffffffU) * 8 + 0x28;
    v5 = *(int64_t **)(v2 + *(int64_t *)(v6 + 0x20));
    (*(void (**)(int64_t *))(*v5 + 0x18))(v5);
    if (*(int64_t *)(self + 0x28) != 0) {
        *(uint64_t *)(*(int64_t *)(self + 0x28) + 8) = *(uint64_t *)(self + 0x30);
        **(uint64_t **)(self + 0x30) = *(uint64_t *)(self + 0x28);
        *(uint64_t *)(self + 0x30) = 0;
        *(uint64_t *)(self + 0x28) = 0;
    }
    if (v3 != (uint64_t *)0x0) {
        (*(void (**)(int64_t *))(*v5 + 0x20))(v5);
        if (bit_31(*(uint32_t *)(v3 + 1))) {
            if (((uint8_t)self[0x10] & 1) != 0) {
                CriticalSectionGuard guard((uint8_t *)(*(int64_t *)(*(int64_t *)(v4 + 0x10) + 0x70) + 0x10));
                ((Scaleform::Render::ContextImpl::Context *)(*(uint8_t **)(v4 + 0x10)))->clearRTHandle((Scaleform::Render::ContextImpl::Entry *)(self));
            }
            (*(void (**)(int64_t *, int64_t *))(*Scaleform_Memory_pGlobalHeap + 0x60))(Scaleform_Memory_pGlobalHeap,v5);
            ((Scaleform::Render::ContextImpl::EntryTable *)((uint8_t *)(*(int64_t *)(v4 + 0x10) + 0x10)))->FreeEntry((Scaleform::Render::ContextImpl::Entry *)(self));
        }
        else {
            v5 = (int64_t *)(v4 + 0x50);
            v1 = (uint64_t *)(v2 + *(int64_t *)(v6 + 0x20));
            *v1 = *v1 | 1;
            v2 = *v5;
            *(int64_t **)(self + 8) = v5;
            *(int64_t *)self = v2;
            *(uint8_t **)(*v5 + 8) = self;
            *v5 = (int64_t)self;
        }
        *v3 = 0;
        v3[1] = *(uint64_t *)(v4 + 0x38);
        *(uint64_t **)(v4 + 0x38) = v3;
    }
    else {
        v5 = (int64_t *)(v4 + 0x50);
        v1 = (uint64_t *)(v2 + *(int64_t *)(v6 + 0x20));
        *v1 = *v1 | 1;
        v2 = *v5;
        *(int64_t **)(self + 8) = v5;
        *(int64_t *)self = v2;
        *(uint8_t **)(*v5 + 8) = self;
        *v5 = (int64_t)self;
    }
    return;
}
}   // namespace f4m_142141350

