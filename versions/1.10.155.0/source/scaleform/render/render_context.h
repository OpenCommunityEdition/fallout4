#pragma once
#include <new>
#include "scaleform/kernel/sf_atomic.h"
#include "scaleform/kernel/sf_list.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/kernel/sf_threads.h"
#include "scaleform/render/render_constants.h"
#include "scaleform/render/render_containers.h"
#include "scaleform/render/render_threadcommandqueue.h"

namespace Scaleform { class Event; class Lock; class MemoryHeap; template <class T, class U> class List2; }
namespace Scaleform { namespace Render { class LinearHeap; class ThreadCommandQueue; class TreeCacheNode; template <class T, int U> class PagedItemBuffer; }}
namespace Scaleform { namespace Render { namespace ContextImpl { class Context; class ContextCaptureNotify; class ContextLock; class Entry; class EntryChange; class EntryData; class RTHandle; class RenderNotify; class Snapshot; struct EntryListAccessor; struct EntryPage; struct EntryPageBase; struct SnapshotPage; template <class T, class U> class ContextData_ImplMixin; template <class T> struct NonlocalCloneArg; }}}

namespace Scaleform {

namespace Render {

namespace ContextImpl {

// Counts of the copies, for statistics.
extern unsigned ConstructCopyCalls;
extern unsigned CopyCalls;
extern unsigned DestroyCalls;

class ContextLock : public Scaleform::RefCountBase<Scaleform::Render::ContextImpl::ContextLock, 69> {
public:
    ContextLock(Context *pcontext) : pContext(pcontext) { }
    Scaleform::Lock LockObject;  // 0x10
    Scaleform::Render::ContextImpl::Context * pContext;  // 0x38
};

class RTHandle {
public:
    enum HandleState {
        State_PreCapture,
        State_Valid,
        State_Dead,
    };
    struct HandleData : public Scaleform::RefCountBase<Scaleform::Render::ContextImpl::RTHandle::HandleData, 69>, public Scaleform::ListNode<Scaleform::Render::ContextImpl::RTHandle::HandleData> {
        HandleData(Scaleform::Render::ContextImpl::Entry *, Scaleform::Render::ContextImpl::Context *);
        virtual ~HandleData();
        Scaleform::Ptr<Scaleform::Render::ContextImpl::ContextLock> pContextLock;  // 0x20
        Scaleform::Render::ContextImpl::RTHandle::HandleState State;  // 0x28
        Scaleform::Render::ContextImpl::Entry * pEntry;  // 0x30
    };
    RTHandle(const Scaleform::Render::ContextImpl::RTHandle & other);
    RTHandle(Scaleform::Render::ContextImpl::Entry * other);
    RTHandle() { pData = 0; }
    ~RTHandle();
    void operator=(const RTHandle &other) { pData = other.pData; }
    bool operator==(const RTHandle &other) const { return pData == other.pData; }
    void Clear() { pData.Clear(); }
    Scaleform::Render::ContextImpl::Context * GetContext_Unsafe() const;
    bool NextCapture(Scaleform::Render::ContextImpl::RenderNotify *);
    Scaleform::Render::ContextImpl::Entry * GetRenderEntry() const;
private:
    Scaleform::Ptr<Scaleform::Render::ContextImpl::RTHandle::HandleData> pData;  // 0x0
};

template <class T>
class DisplayHandle : public Scaleform::Render::ContextImpl::RTHandle {
    public:
        DisplayHandle() { }
    DisplayHandle(T *pentry) : RTHandle(pentry) { }
    DisplayHandle(const RTHandle &src) : RTHandle(src) { }

    void operator=(const DisplayHandle<T> &src) { RTHandle::operator=(src); }
    bool operator==(const DisplayHandle<T> &src) const { return RTHandle::operator==(src); }

    T *GetRenderEntry() const { return (T *)RTHandle::GetRenderEntry(); }
};

class Entry {
    friend struct EntryListAccessor;

public:
    struct PropagateNode : public Scaleform::ListNode<Scaleform::Render::ContextImpl::Entry::PropagateNode> {
        Scaleform::Render::ContextImpl::Entry * GetEntry();
        bool IsAdded() const { return pPrev != 0; }
        void Clear() {
            pNext = 0;
            pPrev = 0;
        }
    };
protected:
    void destroyHelper();
    void addToPropagateImpl();
    EntryPage *getEntryPage() const { return (EntryPage *)((UPInt)this & ~(UPInt)(4096 - 1)); }
    Scaleform::Render::ContextImpl::Snapshot * getSnapshot() const;
    Scaleform::Render::ContextImpl::Context * getContext() const;
    void setHasRTHandle() { pNative = (EntryData *)((UPInt)pNative | 1); }
    void clearHasRTHandle() { pNative = (EntryData *)((UPInt)pNative & ~(UPInt)1); }
    bool hasRTHandle() const { return ((UPInt)pNative & 1) != 0; }
    static TreeCacheNode *badRenderData() { return (TreeCacheNode *)0xBAD; }
    Scaleform::Render::ContextImpl::EntryData * getWritableData(unsigned int);
public:
    const EntryData *GetReadOnlyDataBase() const;
    const EntryData *GetDisplayDataBase() const;
    void Init(EntryData *pdata, EntryChange *pchange) {
        RefCount = 1;
        pNative = pdata;
        pRenderer = 0;
        pParent = 0;
        pChange = pchange;
        PNode.Clear();
    }
    EntryChange *GetChange() const { return pChange; }
    void SetChange(EntryChange *pchange) { pChange = pchange; }
    EntryData *GetNative() const { return (EntryData *)((UPInt)pNative & ~(UPInt)1); }
    void ClearNative() { pNative = 0; }
    Scaleform::Render::TreeCacheNode * GetRenderData() const { return pRenderer; }
    void SetRenderData(Scaleform::Render::TreeCacheNode *apTreeCacheNode) { pRenderer = apTreeCacheNode; }
    TreeCacheNode *GetRenderDataClean() const { return pRenderer == badRenderData() ? 0 : pRenderer; }
    void SetRenderDataAsBAD() { pRenderer = badRenderData(); }
    unsigned CalcDepth() const {
        unsigned depth = 0;
        for (Entry *p = pParent; p; p = p->pParent)
            depth++;
        return depth;
    }
    void AddToPropagate() {
        if (!PNode.IsAdded())
            addToPropagateImpl();
    }
    Scaleform::Render::ContextImpl::Entry * GetParent() const { return pParent; }
    void SetParent(Scaleform::Render::ContextImpl::Entry *apEntry) { pParent = apEntry; }
    void AddRef() { ++RefCount; }
    void Release() {
        if (--RefCount == 0)
            destroyHelper();
    }
    Scaleform::Render::ContextImpl::Context * GetContext() const;
protected:
    union {
        Scaleform::Render::ContextImpl::Entry * pPrev;  // 0x0
        Scaleform::Render::ContextImpl::EntryChange * pChange;  // 0x0
    };
    union {
        Scaleform::Render::ContextImpl::Entry * pNext;  // 0x8
        unsigned __int64 RefCount;  // 0x8
    };
    Scaleform::Render::ContextImpl::EntryData * pNative;  // 0x10
    Scaleform::Render::TreeCacheNode * pRenderer;  // 0x18
    Scaleform::Render::ContextImpl::Entry * pParent;  // 0x20
    Scaleform::Render::ContextImpl::Entry::PropagateNode PNode;  // 0x28
};

struct EntryListAccessor {
    static void SetPrev(Entry *self, Entry *what) { self->pPrev = what; }
    static void SetNext(Entry *self, Entry *what) { self->pNext = what; }
    static const Entry *GetPrev(const Entry *self) { return self->pPrev; }
    static const Entry *GetNext(const Entry *self) { return self->pNext; }
    static Entry *GetPrev(Entry *self) { return self->pPrev; }
    static Entry *GetNext(Entry *self) { return self->pNext; }
};

// Stands for a node of another context while it is cloned.
template <class T>
struct NonlocalCloneArg {
    NonlocalCloneArg(const T &src) : pC(&src) { }
    NonlocalCloneArg(const NonlocalCloneArg<T> &src) : pC(src.pC) { }
    const T *operator->() const { return pC; }

    const T * pC;
};

class EntryData {
public:
    enum EntryType {
        ET_Base,
        ET_Root,
        ET_Container,
        ET_Shape,
        ET_Mesh,
        ET_Text,
    };
    virtual ~EntryData() { }
    virtual Scaleform::Render::ContextImpl::EntryData * ConstructCopy(Scaleform::Render::LinearHeap &) const = 0;
    virtual void CopyTo(void *) const = 0;
    virtual void ReleaseNodes() const {}
    virtual void Destroy() = 0;
    virtual bool PropagateUp(Scaleform::Render::ContextImpl::Entry *) const { return false; }
    EntryData(NonlocalCloneArg<EntryData> src) : Type(src->Type), Flags(src->Flags & ~(NF_HasMask | NF_MaskNode)) { }
    EntryData(const Scaleform::Render::ContextImpl::EntryData &arEntryData) : Type(arEntryData.Type), Flags(arEntryData.Flags) {}
    EntryData(Scaleform::Render::ContextImpl::EntryData::EntryType aeEntryType, unsigned short ausValue) :
        Type(static_cast<unsigned short>(aeEntryType)),
        Flags(ausValue) {
    }
    EntryType GetType() const { return (EntryType)Type; }
protected:
    unsigned short Type;  // 0x8
public:
    unsigned short Flags;  // 0xa
};

class EntryChange {
public:
    bool IsNewNode() const { return ChangeBits >> 31 != 0; }
    Scaleform::Render::ContextImpl::Entry * pNode;  // 0x0
    union {
        unsigned int ChangeBits;  // 0x8
        Scaleform::Render::ContextImpl::EntryChange * pNextFreeNode;  // 0x8
    };
};

class RenderNotify {
public:
    struct ContextNode : public Scaleform::ListNode<Scaleform::Render::ContextImpl::RenderNotify::ContextNode> {
        ContextNode(Context *pcontext) : pContext(pcontext) { }
        Scaleform::Render::ContextImpl::Context * pContext;  // 0x10
    };
    class ServiceCommand : public Scaleform::Render::ThreadCommand {
    public:
        ServiceCommand(RenderNotify *pnotify) : pNotify(pnotify) { }
        virtual void Execute() { pNotify->ServiceQueues(); }
    private:
        Scaleform::Render::ContextImpl::RenderNotify * pNotify;  // 0x10
    };
    virtual ~RenderNotify();
    virtual void NewCapture(Scaleform::Render::ContextImpl::Context *, bool);
    virtual void ContextReleased(Scaleform::Render::ContextImpl::Context *);
    virtual void ServiceQueues();
    virtual void EntryChanges(Scaleform::Render::ContextImpl::Context &, Scaleform::Render::PagedItemBuffer<Scaleform::Render::ContextImpl::EntryChange, 63> &, bool) {
    }
    virtual void EntryDestroy(Scaleform::Render::ContextImpl::Entry *) {}
    virtual void EntryFlush(Scaleform::Render::ContextImpl::Entry *) {}
    RenderNotify(ThreadCommandQueue *prtCommandQueue) : pRTCommandQueue(prtCommandQueue), ServiceCommandInstance(getThis()) { }
    Scaleform::Render::ContextImpl::RenderNotify * getThis() { return this; }
    void ReleaseAllContextData();
    void EndFrameContextNotify();
    void PushRTServiceQueuesCommand() {
        if (pRTCommandQueue)
            pRTCommandQueue->PushThreadCommand(&ServiceCommandInstance);
    }
    Scaleform::List<Scaleform::Render::ContextImpl::RenderNotify::ContextNode, Scaleform::Render::ContextImpl::RenderNotify::ContextNode> ActiveContextSet;  // 0x8
    Scaleform::Render::ThreadCommandQueue * pRTCommandQueue;  // 0x18
    Scaleform::Render::ContextImpl::RenderNotify::ServiceCommand ServiceCommandInstance;  // 0x20
};

class ContextCaptureNotify : public Scaleform::ListNode<Scaleform::Render::ContextImpl::ContextCaptureNotify> {
public:
    virtual ~ContextCaptureNotify();
    virtual void OnCapture() {}
    virtual void OnNextCapture(Scaleform::Render::ContextImpl::RenderNotify *) {}
    virtual void OnShutdown(bool) {}
    ContextCaptureNotify() : pOwnedContext(0) {}
private:
    Scaleform::Render::ContextImpl::Context * pOwnedContext;  // 0x18
};

// The place of an entry: its page, and the index there.
class EntryRef {
public:
    EntryRef(const Entry *pentry);
    Scaleform::Render::ContextImpl::EntryPage * GetEntryPage() const { return pPage; }
    unsigned int GetIndex() const { return Index; }
    Snapshot *GetSnapshot() const;
    SnapshotPage *GetSnapshotPage() const;
    SnapshotPage *GetDisplaySnapshotPage() const;
    EntryData *GetData() const;
    EntryData *GetCleanData() const;
    void SetData_KeepDestroyedBit(EntryData *pdata);
    EntryData *GetDisplayData() const;
    EntryData *&GetDataRef() const;
    bool IsDestroyed() const;
private:
    Scaleform::Render::ContextImpl::EntryPage * pPage;  // 0x0
    unsigned int Index;  // 0x8
};

struct EntryPageBase : public Scaleform::ListNode<Scaleform::Render::ContextImpl::EntryPageBase> {
    unsigned int UseCount;  // 0x10
    Scaleform::Render::ContextImpl::Snapshot * pSnapshot;  // 0x18
    Scaleform::Render::ContextImpl::SnapshotPage * pSnapshotPage;  // 0x20
    Scaleform::Render::ContextImpl::SnapshotPage * pDisplaySnapshotPage;  // 0x28
    Scaleform::Render::ContextImpl::SnapshotPage * pTempPage;  // 0x30
};

struct EntryPage : public Scaleform::Render::ContextImpl::EntryPageBase {
    void AddEntriesToList(Scaleform::List2<Scaleform::Render::ContextImpl::Entry, Scaleform::Render::ContextImpl::EntryListAccessor> *);
    void RemoveEntriesFromList(Scaleform::List2<Scaleform::Render::ContextImpl::Entry, Scaleform::Render::ContextImpl::EntryListAccessor> *);
    Scaleform::Render::ContextImpl::Entry Entries[72];  // 0x38
};

struct SnapshotPage : public Scaleform::ListNode<Scaleform::Render::ContextImpl::SnapshotPage> {
    // Bit 0 of a pointer in pData is set when the entry was destroyed.
    void MarkAsDestroyed(unsigned index) { *(UPInt *)&pData[index] |= 1; }
    bool IsDestroyed(unsigned index) const { return ((UPInt)pData[index] & 1) != 0; }
    void SetData_KeepDestroyedBit(unsigned index, EntryData *pdata) {
        *(UPInt *)&pData[index] &= 1;
        *(UPInt *)&pData[index] |= (UPInt)pdata;
    }
    EntryData *GetCleanData(unsigned index) { return (EntryData *)((UPInt)pData[index] & ~(UPInt)1); }
    static Scaleform::Render::ContextImpl::SnapshotPage * Alloc(Scaleform::MemoryHeap *, Scaleform::Render::ContextImpl::EntryPage *);
    static Scaleform::Render::ContextImpl::SnapshotPage * Clone(Scaleform::MemoryHeap *, Scaleform::Render::ContextImpl::SnapshotPage *);
    void Free();
    void ClearEntryPagePointers();
    Scaleform::Render::ContextImpl::EntryPage * pEntryPage;  // 0x10
    Scaleform::Render::ContextImpl::SnapshotPage * pOlderSnapshotPage;  // 0x18
    Scaleform::Render::ContextImpl::SnapshotPage * pNewerSnapshotPage;  // 0x20
    Scaleform::Render::ContextImpl::EntryData * pData[72];  // 0x28
};

inline EntryRef::EntryRef(const Entry *pentry) {
    pPage = (EntryPage *)((UPInt)pentry & ~(UPInt)(4096 - 1));
    Index = (unsigned)(pentry - pPage->Entries);
}
inline Snapshot *EntryRef::GetSnapshot() const { return pPage->pSnapshot; }
inline SnapshotPage *EntryRef::GetSnapshotPage() const { return pPage->pSnapshotPage; }
inline SnapshotPage *EntryRef::GetDisplaySnapshotPage() const { return pPage->pDisplaySnapshotPage; }
inline EntryData *EntryRef::GetData() const { return pPage->pSnapshotPage->pData[Index]; }
inline EntryData *EntryRef::GetCleanData() const { return pPage->pSnapshotPage->GetCleanData(Index); }
inline void EntryRef::SetData_KeepDestroyedBit(EntryData *pdata) { pPage->pSnapshotPage->SetData_KeepDestroyedBit(Index, pdata); }
inline EntryData *EntryRef::GetDisplayData() const { return pPage->pDisplaySnapshotPage->GetCleanData(Index); }
inline EntryData *&EntryRef::GetDataRef() const { return pPage->pSnapshotPage->pData[Index]; }

inline Snapshot *Entry::getSnapshot() const { return getEntryPage()->pSnapshot; }

inline const EntryData *Entry::GetReadOnlyDataBase() const {
    EntryRef ref(this);
    return ref.GetData();
}
inline const EntryData *Entry::GetDisplayDataBase() const {
    EntryRef ref(this);
    return ref.GetDisplayData();
}

// The access of a class derived from Entry to its NodeData.
#define SF_RENDER_CONTEXT_ENTRY_INLINES(C) \
    C *GetWritableData(unsigned changeBits) { return (C *)getWritableData(changeBits); } \
    const C *GetReadOnlyData() const { return (const C *)GetReadOnlyDataBase(); } \
    const C *GetDisplayData() const { return (const C *)GetDisplayDataBase(); }

class EntryTable {
    bool AllocEntryPage();
    void FreeEntryPage(Scaleform::Render::ContextImpl::EntryPage *);
public:
    EntryTable(Context *pcontext, MemoryHeap *pheap) : pContext(pcontext), pHeap(pheap), pActiveSnapshot(0) { }
    void SetActiveSnapshot(Scaleform::Render::ContextImpl::Snapshot *apSnapshot) { pActiveSnapshot = apSnapshot; }
    Scaleform::Render::ContextImpl::Entry * AllocEntry(Scaleform::Render::ContextImpl::EntryData *);
    void FreeEntry(Scaleform::Render::ContextImpl::Entry *);
    void GetActiveSnapshotPages(Scaleform::List<Scaleform::Render::ContextImpl::SnapshotPage, Scaleform::Render::ContextImpl::SnapshotPage> *);
    void NextSnapshot(Scaleform::Render::ContextImpl::Snapshot *);
private:
    Scaleform::Render::ContextImpl::Context * pContext;  // 0x0
    Scaleform::MemoryHeap * pHeap;  // 0x8
    Scaleform::List<Scaleform::Render::ContextImpl::EntryPage, Scaleform::Render::ContextImpl::EntryPageBase> EntryPages;  // 0x10
    Scaleform::List2<Scaleform::Render::ContextImpl::Entry, Scaleform::Render::ContextImpl::EntryListAccessor> FreeNodes;  // 0x20
    Scaleform::Render::ContextImpl::Snapshot * pActiveSnapshot;  // 0x58
};

enum SnapshotState {
    SS_Active,
    SS_Captured,
    SS_Displaying,
    SS_Finalizing,
    SS_Total_States,
};

class Context {
public:
    enum CaptureMode {
        Capture_Immediate,
        Capture_OnceAFrame,
    };
    typedef Scaleform::Render::PagedItemBuffer<Scaleform::Render::ContextImpl::EntryChange, 63> ChangeBuffer;
    Context(Scaleform::MemoryHeap *);
    ~Context();
    bool HasCapture() const;
    bool HasChanges() const;
    void SetDIChangesRequired() { DIChangesRequired = true; }
    bool Capture();
    void Shutdown(bool);
    bool IsShutdownComplete() const;
    void PropagateChangesUp();
    unsigned __int64 GetFrameId() const { return SnapshotFrameIds[0]; }
    unsigned __int64 GetFinalizedFrameId() const { return FinalizedFrameId; }
    void ForceUpdateImages();
    void SetCaptureThreadId(void *);
    void AddCaptureNotify(Scaleform::Render::ContextImpl::ContextCaptureNotify *);
    void RemoveCaptureNotify(Scaleform::Render::ContextImpl::ContextCaptureNotify *);
    Scaleform::MemoryHeap * GetHeap() const { return pHeap; }
    bool NextCapture(Scaleform::Render::ContextImpl::RenderNotify *, Scaleform::Render::ContextImpl::Context::CaptureMode);
    void ShutdownRendering(Scaleform::Render::ContextImpl::RenderNotify *);

        template <class C>
        C *CreateEntry() {
            return (C *)createEntryHelper(new (pHeap->Alloc(sizeof(typename C::NodeData))) typename C::NodeData());
        }
        template <class C, class D>
        C *CreateEntry(const D &src) {
            return (C *)createEntryHelper(new (pHeap->Alloc(sizeof(typename C::NodeData))) typename C::NodeData(src));
        }

private:
    Scaleform::Render::ContextImpl::Context * getThis() { return this; }
    Scaleform::Lock * getLock() const { return &pCaptureLock->LockObject; }
    void endFrame() { NextCaptureCalledInFrame = false; }
    bool needRenderShutdown() const { return pShutdownEvent != 0; }
    Scaleform::Render::ContextImpl::Entry * createEntryHelper(Scaleform::Render::ContextImpl::EntryData *);
    bool nextCapture_LockScope(Scaleform::Render::ContextImpl::Snapshot **, Scaleform::Render::ContextImpl::RenderNotify *, Scaleform::Render::ContextImpl::Context::CaptureMode);
    void nextCapture_NotifyChanges(Scaleform::Render::ContextImpl::Snapshot *, Scaleform::Render::ContextImpl::RenderNotify *);
    void handleFinalizingSnaphot();
    void shutdownRendering_NoLock();
    void destroySnapshot(Scaleform::Render::ContextImpl::Snapshot *);
    void destroyNativeNodes(Scaleform::List2<Scaleform::Render::ContextImpl::Entry, Scaleform::Render::ContextImpl::EntryListAccessor> &);
    void clearRTHandle(Scaleform::Render::ContextImpl::Entry *);
    void clearRTHandleList();
    Scaleform::MemoryHeap * pHeap;  // 0x0
    void * CreateThreadId;  // 0x8
    Scaleform::Render::ContextImpl::EntryTable Table;  // 0x10
    Scaleform::Ptr<Scaleform::Render::ContextImpl::ContextLock> pCaptureLock;  // 0x70
    Scaleform::List<Scaleform::Render::ContextImpl::ContextCaptureNotify, Scaleform::Render::ContextImpl::ContextCaptureNotify> CaptureNotifyList;  // 0x78
    Scaleform::Render::ContextImpl::RenderNotify * pRenderer;  // 0x88
    bool MultiThreadedUse;  // 0x90
    bool NextCaptureCalledInFrame;  // 0x91
    volatile bool CaptureCalled;  // 0x92
    volatile bool DIChangesRequired;  // 0x93
    volatile bool ShutdownRequested;  // 0x94
    Scaleform::Event * volatile pShutdownEvent;  // 0x98
    Scaleform::Render::ContextImpl::RenderNotify::ContextNode RenderNode;  // 0xa0
    Scaleform::List<Scaleform::Render::ContextImpl::RTHandle::HandleData, Scaleform::Render::ContextImpl::RTHandle::HandleData> RTHandleList;  // 0xb8
    Scaleform::Render::ContextImpl::Snapshot * pSnapshots[4];  // 0xc8
    unsigned __int64 SnapshotFrameIds[4];  // 0xe8
    unsigned __int64 FinalizedFrameId;  // 0x108
};

// Implements the copying of EntryData for the class T, which is derived from U.
template <class T, class U>
class ContextData_ImplMixin : public U {
public:
    ContextData_ImplMixin(EntryData::EntryType type) : U(type) { }
    ContextData_ImplMixin(NonlocalCloneArg<ContextData_ImplMixin<T, U> > src) : U(NonlocalCloneArg<U>(*src.pC)) { }

    virtual EntryData *ConstructCopy(LinearHeap &heap) const {
        ConstructCopyCalls++;
        return new (heap.Alloc(sizeof(T))) T(*(const T *)this);
    }
    virtual void CopyTo(void *pdest) const {
        *(T *)pdest = *(const T *)this;
        CopyCalls++;
    }
    virtual void Destroy() {
        DestroyCalls++;
        ((T *)this)->~T();
    }
};

}  // namespace ContextImpl

}  // namespace Render

}  // namespace Scaleform
