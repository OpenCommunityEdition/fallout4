#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include <new>
#include "NiObject.h"
#include "NiRefObject.h"
#include "BSSimpleList.h"
#include <stdint.h>
#include "Setting.h"
#include "BSPointerHandle.h"
#include "TESForm.h"

// @f4 0x140d24b40
// `anonymous namespace'::DDQueueCollection::Add   deferreddeleter.cpp:614
namespace f4m_140d24b50 {
class NiAVObject;
class NiLight;
class BGSProjectile;
class TESObjectWEAP;
class TESObjectREFR;

template <class T>
class NiPointer {
public:
    T* m_pObject;
};

template <class T, class Handle>
class BSPointerHandle {
public:
    uint32_t m_handle;
};

template <unsigned int N, unsigned int M>
class BSUntypedPointerHandle {};

class MuzzleFlash {
public:
    ~MuzzleFlash();

    bool bEnabled;
    bool bMPSEnabled;
    bool bUpdateLight;
    float fEnableTimer;
    float fDurationTimer;
    NiPointer<NiAVObject> spAVObject;
    NiPointer<NiAVObject> spFireNode;
    NiPointer<NiLight> spLight;
    BGSProjectile* pProjectile;
    TESObjectWEAP* pWeaponSource;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hParentReference;
};

template <class T, unsigned int N>
class QueueWithOverflow {
public:
    void Push(const T& arItem);
    uint64_t queueState[4];
};

extern "C" __declspec(thread) uint32_t etMemContextS;

struct AutoMemContext {
    uint32_t savedContext;
    AutoMemContext(uint32_t aNewContext) : savedContext(etMemContextS) {
        etMemContextS = aNewContext;
    }
    ~AutoMemContext() {
        etMemContextS = savedContext;
    }
};

struct MuzzleFlashCleanupQueue {
    uint64_t cleanupState[16];
    QueueWithOverflow<MuzzleFlash const*, 32> queue;
};

extern MuzzleFlashCleanupQueue* DAT_145a73d60;

struct PositionPlayerEvent;

template <class T>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
};

class IDDQueueCollection {
public:
    virtual bool ShouldQueue();
};

namespace {
class DDQueueCollection : public BSTEventSink<PositionPlayerEvent>, public IDDQueueCollection {
public:
    void Add(MuzzleFlash const* apFlash);
};

// src: PC_PDB_2019 0x140d24b50
void DDQueueCollection::Add(MuzzleFlash const* apFlash) {
    if (!apFlash) {
        return;
    }
    MuzzleFlashCleanupQueue* pQueue = DAT_145a73d60;
    MuzzleFlash* pFlash = const_cast<MuzzleFlash*>(apFlash);
    if (ShouldQueue()) {
        AutoMemContext memCtx(0x56);
        pQueue->queue.Push(apFlash);
    } else {
        AutoMemContext memCtx(0x56);
        pFlash->~MuzzleFlash();
        MemoryManager::Instance().Deallocate(pFlash, false);
    }
}
}
}   // namespace f4m_140d24b50

// @f4 0x140d24e70
// `anonymous namespace'::DDQueueCollection::SendQueueUpdates   deferreddeleter.cpp:645
namespace f4m_140d24e80 {
class BSFixedString
{
public:
	BSFixedString(const char* apString);
	BSFixedString(const BSFixedString& arString);
	~BSFixedString();

	void* pData;
};

namespace DeferredDeleter
{
	class QueueStatusEvent
	{
	public:
		QueueStatusEvent(const BSFixedString& arName, uint32_t auiA, uint32_t auiB) : Name(arName), uiA(auiA), uiB(auiB) {}

		BSFixedString Name;
		uint32_t uiA;
		uint32_t uiB;
	};
}

template <class Event> class BSTEventSource
{
public:
	void Notify(const Event& arEvent);
	bool HasSinks() const { return Sinks.size > 0; }

	uint32_t Lock[2];
	struct Array : BSTArrayHeapAllocator, BSTArrayBase {} Sinks;
};

class IDeferredQueue
{
public:
	virtual ~IDeferredQueue();
	virtual void F08();
	virtual const char* GetName() const;
	virtual void F18();
	virtual uint32_t GetB() const;
	virtual uint32_t GetA() const;
};

struct QueueIter
{
	IDeferredQueue** p;
	QueueIter(IDeferredQueue** ap) : p(ap) {}
	bool operator!=(const QueueIter& r) const { return p != r.p; }
	void operator++() { ++p; }
	IDeferredQueue* operator*() const { return *p; }
};

struct QueueArray : BSTArrayHeapAllocator, BSTArrayBase
{
	QueueIter begin() const { return !size ? 0 : (IDeferredQueue**)data; }
	QueueIter end() const { return !size ? 0 : (IDeferredQueue**)data + size; }
};

class DDQueueCollection
{
public:
	void DDQueueCollection_SendQueueUpdates();

	uint8_t pad00[0x10];
	QueueArray Queues;
	uint8_t pad28[0x8];
	BSTEventSource<DeferredDeleter::QueueStatusEvent> StatusSource;
};

// src: PC_PDB_2019 0x140d24e80
void DDQueueCollection::DDQueueCollection_SendQueueUpdates()
{
	if (StatusSource.HasSinks())
	{
		for (QueueIter it = Queues.begin(), e = Queues.end(); it != e; ++it)
		{
			IDeferredQueue* q = *it;
			StatusSource.Notify(DeferredDeleter::QueueStatusEvent(BSFixedString(q->GetName()), q->GetA(), q->GetB()));
		}
	}
}
}   // namespace f4m_140d24e80

// @f4 0x140d25470
// IDDQueueCollection::AddToQueue<BSTSmartPointer<BSAnimationGraphManager,BSTSmartPointerIntrusiveRefCount>,CleanupQueue<`anonymous namespace'::AnimationQueuePolicy,DoNothingCleanupPolicy,DoNothingProces   ideferreddeleter.h:479
namespace f4m_140d25480 {
// The thread's memory context (see Setting.h).
extern __declspec(thread) uint32_t etMemContextS;

// An object that counts its references and deletes itself on the last release.
class BSIntrusiveRefCounted {
public:
    uint32_t IncRefCount() { return _InterlockedIncrement(&uiRefCount); }
    uint32_t DecRefCount() { return _InterlockedDecrement(&uiRefCount); }

    volatile long uiRefCount;
};

class BSAnimationGraphManager : public BSIntrusiveRefCounted {
public:
    virtual ~BSAnimationGraphManager();
};

struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Acquire(T* apPtr) {
        apPtr->IncRefCount();
    }
    template <class T>
    static void Release(T* apPtr) {
        if (apPtr->DecRefCount() == 0) {
            delete apPtr;
        }
    }
};

template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer(const BSTSmartPointer& aRhs) : pPtr(aRhs.pPtr) {
        if (pPtr) {
            RefCountPolicy::Acquire(pPtr);
        }
    }
    ~BSTSmartPointer() {
        if (pPtr) {
            RefCountPolicy::Release(pPtr);
        }
    }

    T* pPtr;
};

template <class T, int SIZE>
class QueueWithOverflow {
public:
    void Push(const T& aItem);
};

class IGCQueue {
public:
    virtual ~IGCQueue();
};

template <class Policy>
struct DoNothingCleanupPolicy {};
template <class Policy>
struct DoNothingProcessPolicy {};
template <class Policy>
struct DoNothingPostCleanupPolicy {};

namespace {
struct AnimationQueuePolicy {
    typedef BSTSmartPointer<BSAnimationGraphManager> ItemType;
};
}  // namespace

template <class Policy, template <class> class CleanupPolicy, template <class> class ProcessPolicy, template <class> class PostCleanupPolicy>
class CleanupQueue : public IGCQueue {
public:
    uint8_t pad08[0x80 - 0x08];
    QueueWithOverflow<typename Policy::ItemType, 64> ItemQueue;   // +0x80
};

class IDDQueueCollection {
public:
    virtual bool ShouldQueue() = 0;

    template <class T, class Q>
    void AddToQueue(const T& aObject, Q& aQueue);
};

// Files the thread's allocations under one memory context while it lives.
class ScopedMemoryContext {
public:
    explicit ScopedMemoryContext(uint32_t auiContext) : uiPreviousContext(etMemContextS) { etMemContextS = auiContext; }
    ~ScopedMemoryContext() { etMemContextS = uiPreviousContext; }

    uint32_t uiPreviousContext;
};

// Hands the object to its cleanup queue while queueing is on; otherwise lets it go right away.
// src: PC_PDB_2019 0x140d25480
template <class T, class Q>
void IDDQueueCollection::AddToQueue(const T& aObject, Q& aQueue) {
    if (ShouldQueue()) {
        ScopedMemoryContext context(0x73);
        aQueue.ItemQueue.Push(aObject);
    } else {
        ScopedMemoryContext context(0x73);
        T item(aObject);
    }
}
template void IDDQueueCollection::AddToQueue<BSTSmartPointer<BSAnimationGraphManager>,
                                             CleanupQueue<AnimationQueuePolicy, DoNothingCleanupPolicy, DoNothingProcessPolicy, DoNothingPostCleanupPolicy> >(
    const BSTSmartPointer<BSAnimationGraphManager>& aObject,
    CleanupQueue<AnimationQueuePolicy, DoNothingCleanupPolicy, DoNothingProcessPolicy, DoNothingPostCleanupPolicy>& aQueue);
}   // namespace f4m_140d25480

// @f4 0x140d255a0
// IDDQueueCollection::AddToQueue<NiPointer<BSCloneReserver>,CleanupQueue<`anonymous namespace'::CloneReserverQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy> >   ideferreddeleter.h:479
namespace f4m_140d255b0 {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

struct ScopedMemoryContext_140d255b0
{
    explicit ScopedMemoryContext_140d255b0(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext_140d255b0() throw() { etMemContextS = saved; }

    uint32_t saved;
};

class RefObject_140d255b0
{
public:
    virtual void Slot0();
    virtual void DeleteThis();
    volatile long refCount;     // 0x08
};

struct Target_140d255b0
{
    char pad00[0x80];
    char field80[0x10];
};

void QueueWithOverflow_Push(void* self, RefObject_140d255b0** p) throw();

class Owner_140d255b0
{
public:
    virtual bool Check();
    void IDDQueueCollection_AddToQueue(RefObject_140d255b0** p, Target_140d255b0* target);
};

void Owner_140d255b0::IDDQueueCollection_AddToQueue(RefObject_140d255b0** p, Target_140d255b0* target)
{
    if (Check())
    {
        ScopedMemoryContext_140d255b0 scope(0x56);
        QueueWithOverflow_Push(target->field80, p);
    }
    else
    {
        ScopedMemoryContext_140d255b0 scope(0x56);
        RefObject_140d255b0* o = *p;
        if (o)
        {
            _InterlockedIncrement(&o->refCount);
            if (AtomicDecrement(&o->refCount) == 0)
                o->DeleteThis();
        }
    }
}
}   // namespace f4m_140d255b0

// @f4 0x140d256d0
// IDDQueueCollection::AddToQueue<NiPointer<NiAVObject>,CleanupQueue<`anonymous namespace'::Actor3DQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy> >   ideferreddeleter.h:479
namespace f4m_140d256e0 {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

struct ScopedMemoryContext_140d256e0
{
    explicit ScopedMemoryContext_140d256e0(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext_140d256e0() throw() { etMemContextS = saved; }

    uint32_t saved;
};

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
};

class NiAVObject : public NiRefObject
{
};

inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

template <class T>
class NiPointer
{
public:
    NiPointer(const NiPointer& other) throw() : m_pObject(other.m_pObject)
    {
        if (m_pObject)
            _InterlockedIncrement(&m_pObject->m_uiRefCount);
    }
    ~NiPointer() throw()
    {
        T* p = m_pObject;
        if (p && AtomicDecrement(&p->m_uiRefCount) == 0)
            p->DeleteThis();
    }
    T* m_pObject;
};

template <class T, int N>
class QueueWithOverflow
{
public:
    void Push(const T& aItem);
    char data[0xf00];
};

class IGCQueue
{
public:
    virtual bool IsUsingPool() const;
};

struct Actor3DQueue : public IGCQueue
{
    char pad[0x78];
    QueueWithOverflow<NiPointer<NiAVObject>, 64> ItemQueue;    // 0x80
};

class IDDQueueCollection
{
public:
    virtual bool v0();
    template <class Q> void AddToQueue(const NiPointer<NiAVObject>& aObject, Q& aQueue);
};

// src: PC_PDB_2019 0x140d256e0
template <>
void IDDQueueCollection::AddToQueue<Actor3DQueue>(const NiPointer<NiAVObject>& aObject, Actor3DQueue& aQueue)
{
    if (v0())
    {
        ScopedMemoryContext_140d256e0 scope(0x56);
        aQueue.ItemQueue.Push(aObject);
    }
    else
    {
        ScopedMemoryContext_140d256e0 scope(0x56);
        NiPointer<NiAVObject> tmp(aObject);
    }
}
}   // namespace f4m_140d256e0

// @f4 0x140d25770
// IDDQueueCollection::AddToQueue<NiPointer<QueuedFile>,CleanupQueue<`anonymous namespace'::QueuedFileQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy> >   ideferreddeleter.h:479
namespace f4m_140d25780 {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

struct ScopedMemoryContext_140d25780
{
    explicit ScopedMemoryContext_140d25780(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext_140d25780() throw() { etMemContextS = saved; }

    uint32_t saved;
};

class RefObject_140d25780
{
public:
    virtual void Destroy(uint32_t flags);
    char pad08[0x30 - 0x8];
    volatile long refCount;     // 0x30
};

struct Target_140d25780
{
    char pad00[0x80];
    char field80[0x10];
};

void QueueWithOverflow_Push_2(void* self, RefObject_140d25780** p) throw();

class Owner_140d25780
{
public:
    virtual bool Check();
    void IDDQueueCollection_AddToQueue_2(RefObject_140d25780** p, Target_140d25780* target);
};

void Owner_140d25780::IDDQueueCollection_AddToQueue_2(RefObject_140d25780** p, Target_140d25780* target)
{
    if (Check())
    {
        ScopedMemoryContext_140d25780 scope(0x56);
        QueueWithOverflow_Push_2(target->field80, p);
    }
    else
    {
        ScopedMemoryContext_140d25780 scope(0x56);
        RefObject_140d25780* o = *p;
        if (o)
        {
            _InterlockedIncrement(&o->refCount);
            if (AtomicDecrement(&o->refCount) == 0)
                o->Destroy(1);
        }
    }
}
}   // namespace f4m_140d25780

// @f4 0x140d29cd0
// CleanupQueue<`anonymous namespace'::AnimationQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::~CleanupQueue<`anonymous namespace'::AnimationQueuePolicy,DoNothingC   ideferreddeleter.h:524
namespace f4m_140d29ce0 {
class BSAnimationGraphManager {
public:
    // Slot 0: destroys the manager and frees its memory when the low flag bit is set.
    virtual void* DeleteThis(unsigned int auiFlags);

    long DecRef() {
        return _InterlockedDecrement(&m_uiRefCount);
    }

    long m_uiRefCount;
};

struct BSTSmartPointerIntrusiveRefCount {
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* m_pObject;

    BSTSmartPointer() : m_pObject(0) {}

    ~BSTSmartPointer() {
        T* pObject = m_pObject;
        if (pObject && pObject->DecRef() == 0) {
            pObject->DeleteThis(1);
        }
    }

    void reset() {
        if (m_pObject && m_pObject->DecRef() == 0) {
            m_pObject->DeleteThis(1);
        }
        m_pObject = 0;
    }
};

extern void BSTObjectArena_dtor(void* apArena);

template <class T, int PageSize>
class BSTObjectArena {
public:
    uint64_t m_ullHead;

    ~BSTObjectArena() {
        BSTObjectArena_dtor(this);
    }
};

template <class T, int Size>
class QueueWithOverflow {
public:
    bool Pop(T& arItem);

    T m_aQueue[Size];
    uint64_t m_aQueueMeta[385];
    BSTObjectArena<T, 256> m_Overflow;
};

extern const void* const DAT_142d3b5e8[];
extern const void* const DAT_142d3b428[];

class IGCQueue {
public:
    const void* const* m_pVtable;

    ~IGCQueue() {
        m_pVtable = DAT_142d3b428;
    }
};

class IDDQueueCollection {
public:
    void UnregisterQueue(IGCQueue& arQueue);
};

extern IDDQueueCollection* DAT_145a73d10;
extern void* DAT_145a73d20;

template <class T>
class BSTSingletonSDM {
public:
    ~BSTSingletonSDM() {
        DAT_145a73d20 = 0;
    }
};

struct AnimationQueuePolicy {
    typedef BSTSmartPointer<BSAnimationGraphManager> ItemType;
};

class DoNothingCleanupPolicy {};
class DoNothingProcessPolicy {};
class DoNothingPostCleanupPolicy {};

template <class QueuePolicy, class CleanupPolicy, class ProcessPolicy, class PostCleanupPolicy>
class CleanupQueue : public IGCQueue, public BSTSingletonSDM<CleanupQueue<QueuePolicy, CleanupPolicy, ProcessPolicy, PostCleanupPolicy> > {
public:
    uint64_t m_aHeader[15];
    QueueWithOverflow<typename QueuePolicy::ItemType, 64> ItemQueue;

    ~CleanupQueue();
};

// src: PC_PDB_2019 0x140d29ce0
template <>
CleanupQueue<AnimationQueuePolicy, DoNothingCleanupPolicy, DoNothingProcessPolicy, DoNothingPostCleanupPolicy>::~CleanupQueue() {
    m_pVtable = DAT_142d3b5e8;
    // Drain the queue, releasing each animation graph manager that was still waiting.
    bool bPopped;
    do {
        AnimationQueuePolicy::ItemType kItem;
        bPopped = ItemQueue.Pop(kItem);
        kItem.reset();
    } while (bPopped);

    if (DAT_145a73d10) {
        DAT_145a73d10->UnregisterQueue(*this);
    }
}
}   // namespace f4m_140d29ce0

// @f4 0x140d29db0
// CleanupQueue<`anonymous namespace'::BaseObjectQueuePolicy,A0x7edbdb15::FormPointerCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::~CleanupQueue<`anonymous namespace'::BaseObjectQueue   ideferreddeleter.h:524
namespace f4m_140d29dc0 {
// CleanupQueue<BaseObjectQueuePolicy, FormPointerCleanupPolicy, DoNothingProcessPolicy,
// DoNothingPostCleanupPolicy>::~CleanupQueue() -- Game/Misc/DeferredDeleter.cpp

class IGCQueue;

class TESForm
{
public:
    virtual ~TESForm();
};

class TESBoundObject : public TESForm
{
};

class TESDataHandler
{
public:
    void ReleaseForm(TESForm* form);
};

extern TESDataHandler* DAT_1458cf080;             // TESDataHandler pinstanceS
extern void* DAT_145a73d28;                       // BSTSingletonSDM<CleanupQueue<BaseObject...>>::pinstanceS

class IDDQueueCollection
{
public:
    void UnregisterQueue(IGCQueue& queue);
};

extern IDDQueueCollection* DAT_145a73d10;         // IDDQueueCollection::pInstanceS

template <class T, int SIZE>
class QueueWithOverflow;

namespace BSTLocklessQueue
{
    template <class T, int SIZE, int FLAGS>
    class PtrMultiProdCons;

    template <class Q, class T, int SIZE, int FLAGS>
    class __declspec(align(128)) ObjQueueBase
    {
    private:
        ObjQueueBase();
        friend class QueueWithOverflow<T, SIZE>;

        uint8_t storage[0xe00];
    };
}

struct BSTObjectArenaHeapAlloc
{
};

template <class T, class ALLOCATOR, int PAGE_SIZE>
class BSTObjectArena
{
public:
    BSTObjectArena() :
        pHead(0),
        pTail(this),
        unk10(0),
        unk18(0),
        unk20(0),
        unk28(0),
        unk30(0)
    {
    }

    ~BSTObjectArena();

    void* pHead;
    void* pTail;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    uint32_t unk30;
};

struct QueueCounts
{
    QueueCounts()
    {
        uiProcessed = 0;
        uiQueued = 0;
        uint64_t snapshot = uiCounts;
        (void)snapshot;
    }

    union
    {
        struct
        {
            volatile uint32_t uiProcessed;
            volatile uint32_t uiQueued;
        };
        volatile uint64_t uiCounts;
    };
};

template <class T, int SIZE>
class QueueWithOverflow :
    public BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<T, SIZE * 2, 0>, T, SIZE, 0>
{
public:
    QueueWithOverflow() {}

    bool Pop(T& item);

    QueueCounts kCounts;
    BSTObjectArena<T, BSTObjectArenaHeapAlloc, 256> kOverflow;
};

class IGCQueue
{
public:
    IGCQueue() {}
    virtual ~IGCQueue() {}

    virtual void ProcessQueue() = 0;
};

template <class T>
struct BSTSingletonSDMOpStaticBuffer
{
};

template <class T, template <class> class OP>
struct BSTSingletonSDM
{
    BSTSingletonSDM() { DAT_145a73d28 = static_cast<T*>(this); }
    ~BSTSingletonSDM() { DAT_145a73d28 = 0; }
};

namespace
{
    struct BaseObjectQueuePolicy
    {
        typedef TESBoundObject* ItemType;
    };

    template <class POLICY>
    class FormPointerCleanupPolicy
    {
    public:
        void CleanupItem(typename POLICY::ItemType item)
        {
            DAT_1458cf080->ReleaseForm(item);
            delete item;
        }
    };
}

template <class POLICY>
class DoNothingProcessPolicy
{
};

template <class POLICY>
class DoNothingPostCleanupPolicy
{
};

template <class POLICY, template <class> class CLEANUP, template <class> class PROCESS,
          template <class> class POSTCLEANUP>
class CleanupQueue :
    public IGCQueue,
    public BSTSingletonSDM<CleanupQueue<POLICY, CLEANUP, PROCESS, POSTCLEANUP>, BSTSingletonSDMOpStaticBuffer>
{
public:
    CleanupQueue();
    virtual ~CleanupQueue();

    virtual void ProcessQueue();

    QueueWithOverflow<typename POLICY::ItemType, 64> ItemQueue;
    CLEANUP<POLICY> ItemCleanupPolicy;
    PROCESS<POLICY> ItemProcessPolicy;
    POSTCLEANUP<POLICY> ItemPostCleanupPolicy;
};

// src: PC_PDB_2019 0x140d29dc0
template <>
CleanupQueue<BaseObjectQueuePolicy, FormPointerCleanupPolicy, DoNothingProcessPolicy,
             DoNothingPostCleanupPolicy>::~CleanupQueue()
{
    BaseObjectQueuePolicy::ItemType item;
    bool popped;
    do
    {
        popped = ItemQueue.Pop(item);
        if (popped)
            ItemCleanupPolicy.CleanupItem(item);
    } while (popped);

    if (DAT_145a73d10)
        DAT_145a73d10->UnregisterQueue(*this);
}
}   // namespace f4m_140d29dc0

// @f4 0x140d2a010
// CleanupQueue<`anonymous namespace'::MovieResourceQueuePolicy,A0x7edbdb15::MovieResourceCleanupPolicy,DoNothingProcessPolicy,A0x7edbdb15::QueuePostCleanupPolicy>::~CleanupQueue<`anonymous namespace'::M   ideferreddeleter.h:524
namespace f4m_140d2a020 {
// CleanupQueue<MovieResourceQueuePolicy, MovieResourceCleanupPolicy, DoNothingProcessPolicy,
// QueuePostCleanupPolicy>::~CleanupQueue() -- Game/Misc/DeferredDeleter.cpp

class IGCQueue;
struct BINKTEXTURESET;

class Movie
{
public:
    static void HandleDelete(BINKTEXTURESET* textureSet);
};

struct MovieResource
{
    MovieResource() : pTextureSet(0), uiFrame(0) {}

    BINKTEXTURESET* pTextureSet;
    uint32_t uiFrame;     // frame the movie was released on
};

extern uint32_t Main_iFrameCounter;                    // current render frame
extern void* DAT_145a73d68;                       // BSTSingletonSDM<CleanupQueue<MovieResource...>>::pinstanceS

class IDDQueueCollection
{
public:
    void UnregisterQueue(IGCQueue& queue);
};

extern IDDQueueCollection* DAT_145a73d10;         // IDDQueueCollection::pInstanceS

template <class T, int SIZE>
class QueueWithOverflow;

namespace BSTLocklessQueue
{
    template <class T, int SIZE, int FLAGS>
    class __declspec(align(128)) PtrMultiProdCons
    {
    public:
        T* Next();
        void Add(T* item);

    private:
        uint8_t storage[0x280];
    };

    template <class Q, class T, int SIZE, int FLAGS>
    class __declspec(align(128)) ObjQueueBase
    {
    public:
        bool AllocAndProduce(const T& item)
        {
            T* slot = kFree.Next();
            if (!slot)
                return false;
            *slot = item;
            kUsed.Add(slot);
            return true;
        }

    private:
        ObjQueueBase();
        friend class QueueWithOverflow<T, SIZE>;

        T items[SIZE];
        Q kUsed;
        Q kFree;
    };
}

struct BSTObjectArenaHeapAlloc
{
};

template <class T, class ALLOCATOR, int PAGE_SIZE>
class BSTObjectArena
{
public:
    ~BSTObjectArena();

private:
    void* Reserve();
    template <class U, int N> friend class QueueWithOverflow;

    void* pHead;
    void* pTail;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    uint32_t unk30;
};

template <class T, int SIZE>
class QueueWithOverflow :
    public BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<T, SIZE * 2, 0>, T, SIZE, 0>
{
public:
    bool Pop(T& item);

    void Push(const T& item)
    {
        if (!this->AllocAndProduce(item))
        {
            BSAutoLock<BSSpinLock> locker(kLock);
            void* slot = kOverflow.Reserve();
            if (slot)
                new (slot) T(item);
        }
    }

    BSSpinLock kLock;
    BSTObjectArena<T, BSTObjectArenaHeapAlloc, 256> kOverflow;
};

class IGCQueue
{
public:
    IGCQueue() {}
    virtual ~IGCQueue() {}

    virtual void ProcessQueue() = 0;
};

template <class T>
struct BSTSingletonSDMOpStaticBuffer
{
};

template <class T, template <class> class OP>
struct BSTSingletonSDM
{
    BSTSingletonSDM() { DAT_145a73d68 = static_cast<T*>(this); }
    ~BSTSingletonSDM() { DAT_145a73d68 = 0; }
};

namespace
{
    struct MovieResourceQueuePolicy
    {
        typedef MovieResource ItemType;
    };

    // A movie's textures stay alive for two frames after release; younger ones are postponed.
    template <class POLICY>
    class MovieResourceCleanupPolicy
    {
    public:
        bool CleanupItem(typename POLICY::ItemType& item)
        {
            if (Main_iFrameCounter - item.uiFrame < 2)
                return false;
            Movie::HandleDelete(item.pTextureSet);
            return true;
        }
    };

    template <class POLICY>
    class QueuePostCleanupPolicy
    {
    public:
        void PostponeItem(const typename POLICY::ItemType& item) { PendingQueue.Push(item); }

        QueueWithOverflow<typename POLICY::ItemType, 4> PendingQueue;
    };
}

template <class POLICY>
class DoNothingProcessPolicy
{
};

template <class POLICY, template <class> class CLEANUP, template <class> class PROCESS,
          template <class> class POSTCLEANUP>
class CleanupQueue :
    public IGCQueue,
    public BSTSingletonSDM<CleanupQueue<POLICY, CLEANUP, PROCESS, POSTCLEANUP>, BSTSingletonSDMOpStaticBuffer>
{
public:
    CleanupQueue();
    virtual ~CleanupQueue();

    virtual void ProcessQueue();

    QueueWithOverflow<typename POLICY::ItemType, 4> ItemQueue;
    CLEANUP<POLICY> ItemCleanupPolicy;
    PROCESS<POLICY> ItemProcessPolicy;
    POSTCLEANUP<POLICY> ItemPostCleanupPolicy;
};

// src: PC_PDB_2019 0x140d2a020
template <>
CleanupQueue<MovieResourceQueuePolicy, MovieResourceCleanupPolicy, DoNothingProcessPolicy,
             QueuePostCleanupPolicy>::~CleanupQueue()
{
    bool popped;
    do
    {
        MovieResourceQueuePolicy::ItemType item;
        popped = ItemQueue.Pop(item);
        if (popped && !ItemCleanupPolicy.CleanupItem(item))
            ItemPostCleanupPolicy.PostponeItem(item);
    } while (popped);

    if (DAT_145a73d10)
        DAT_145a73d10->UnregisterQueue(*this);
}
}   // namespace f4m_140d2a020

// @f4 0x140d2a160
// CleanupQueue<`anonymous namespace'::MuzzleFlashQueuePolicy,A0x7edbdb15::PointerCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::~CleanupQueue<`anonymous namespace'::MuzzleFlashQueuePo   ideferreddeleter.h:524
namespace f4m_140d2a170 {

// CleanupQueue<MuzzleFlashQueuePolicy, PointerCleanupPolicy, DoNothingProcessPolicy,
// DoNothingPostCleanupPolicy>::~CleanupQueue() -- Game/Misc/DeferredDeleter.cpp

class IGCQueue;

extern char DAT_1438cc980[];                      // MemoryManager singleton buffer (cbuffer)
extern uint32_t DAT_1438cce00;                    // MemoryManager singleton init fence
extern void* DAT_145a73d60;                       // BSTSingletonSDM<CleanupQueue<MuzzleFlash...>>::pinstanceS

void MemoryManager_UpdateInitState(char* buffer, uint32_t* initFence);   // MemoryManager::UpdateInitState

class IDDQueueCollection
{
public:
    void UnregisterQueue(IGCQueue& queue);
};

extern IDDQueueCollection* DAT_145a73d10;         // IDDQueueCollection::pInstanceS

class MuzzleFlash
{
public:
    ~MuzzleFlash();

    void operator delete(void* memory)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        reinterpret_cast<MemoryManager*>(DAT_1438cc980)->Deallocate(memory, false);
    }
};

template <class T, int SIZE>
class QueueWithOverflow;

namespace BSTLocklessQueue
{
    template <class T, int SIZE, int FLAGS>
    class PtrMultiProdCons;

    template <class Q, class T, int SIZE, int FLAGS>
    class __declspec(align(128)) ObjQueueBase
    {
    private:
        ObjQueueBase();
        friend class QueueWithOverflow<T, SIZE>;

        uint8_t storage[0x900];
    };
}

struct BSTObjectArenaHeapAlloc
{
};

template <class T, class ALLOCATOR, int PAGE_SIZE>
class BSTObjectArena
{
public:
    BSTObjectArena() :
        pHead(0),
        pTail(this),
        unk10(0),
        unk18(0),
        unk20(0),
        unk28(0),
        unk30(0)
    {
    }

    ~BSTObjectArena();

    void* pHead;
    void* pTail;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    uint32_t unk30;
};

struct QueueCounts
{
    QueueCounts()
    {
        uiProcessed = 0;
        uiQueued = 0;
        uint64_t snapshot = uiCounts;
        (void)snapshot;
    }

    union
    {
        struct
        {
            volatile uint32_t uiProcessed;
            volatile uint32_t uiQueued;
        };
        volatile uint64_t uiCounts;
    };
};

template <class T, int SIZE>
class QueueWithOverflow :
    public BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<T, SIZE * 2, 0>, T, SIZE, 0>
{
public:
    QueueWithOverflow() {}

    bool Pop(T& item);

    QueueCounts kCounts;
    BSTObjectArena<T, BSTObjectArenaHeapAlloc, 256> kOverflow;
};

class IGCQueue
{
public:
    IGCQueue() {}
    virtual ~IGCQueue() {}

    virtual void ProcessQueue() = 0;
};

template <class T>
struct BSTSingletonSDMOpStaticBuffer
{
};

template <class T, template <class> class OP>
struct BSTSingletonSDM
{
    BSTSingletonSDM() { DAT_145a73d60 = static_cast<T*>(this); }
    ~BSTSingletonSDM() { DAT_145a73d60 = 0; }
};

namespace
{
    struct MuzzleFlashQueuePolicy
    {
        typedef const MuzzleFlash* ItemType;
    };

    template <class POLICY>
    class PointerCleanupPolicy
    {
    public:
        void CleanupItem(typename POLICY::ItemType item) { delete item; }
    };
}

template <class POLICY>
class DoNothingProcessPolicy
{
};

template <class POLICY>
class DoNothingPostCleanupPolicy
{
};

template <class POLICY, template <class> class CLEANUP, template <class> class PROCESS,
          template <class> class POSTCLEANUP>
class CleanupQueue :
    public IGCQueue,
    public BSTSingletonSDM<CleanupQueue<POLICY, CLEANUP, PROCESS, POSTCLEANUP>, BSTSingletonSDMOpStaticBuffer>
{
public:
    CleanupQueue();
    virtual ~CleanupQueue();

    virtual void ProcessQueue();

    QueueWithOverflow<typename POLICY::ItemType, 32> ItemQueue;
    CLEANUP<POLICY> ItemCleanupPolicy;
    PROCESS<POLICY> ItemProcessPolicy;
    POSTCLEANUP<POLICY> ItemPostCleanupPolicy;
};

// src: PC_PDB_2019 0x140d2a170
template <>
CleanupQueue<MuzzleFlashQueuePolicy, PointerCleanupPolicy, DoNothingProcessPolicy,
             DoNothingPostCleanupPolicy>::~CleanupQueue()
{
    MuzzleFlashQueuePolicy::ItemType item;
    bool popped;
    do
    {
        popped = ItemQueue.Pop(item);
        if (popped)
            ItemCleanupPolicy.CleanupItem(item);
    } while (popped);
    if (DAT_145a73d10)
        DAT_145a73d10->UnregisterQueue(*this);
}
}   // namespace f4m_140d2a170

// @f4 0x140d2a4c0
// CleanupQueue<`anonymous namespace'::TempEffectQueuePolicy,DoNothingCleanupPolicy,A0x7edbdb15::TempEffectProcessPolicy,DoNothingPostCleanupPolicy>::~CleanupQueue<`anonymous namespace'::TempEffectQueueP   ideferreddeleter.h:524
namespace f4m_140d2a4d0 {
// src: PDB 1.10.155 0x140d2a4d0 (function name; the shared map does not name this address)
// src: PDB 1.10.155 (class, struct, member, method, parameter and local names, layouts and template arguments of the stand-in types)

// src: PDB 1.10.155 (bases)
class NiObjectNET : public NiObject
{
};

class NiAVObject : public NiObjectNET
{
};

// src: PDB 1.10.155 (member, the constructors, the destructor, the conversion, the assignments, Acquire, Release and
// their parameters)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(T* apObject) : m_pObject(Acquire(apObject)) {}
    NiPointer(const NiPointer& arPtr) : m_pObject(Acquire(arPtr.m_pObject)) {}
    ~NiPointer() { Release(m_pObject); }

    operator T*() const { return m_pObject; }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOldObject = m_pObject;
            m_pObject = Acquire(apObject);
            Release(pOldObject);
        }
        return *this;
    }

    NiPointer& operator=(const NiPointer& arPtr)
    {
        if (m_pObject != arPtr.m_pObject)
        {
            T* pOldObject = m_pObject;
            m_pObject = Acquire(arPtr.m_pObject);
            Release(pOldObject);
        }
        return *this;
    }

    T* Acquire(T* apObject)
    {
        if (apObject)
            apObject->IncRefCount();
        return apObject;
    }

    void Release(T* apObject)
    {
        if (apObject)
            apObject->DecRefCount();
    }

    T* m_pObject;
};


// src: PDB 1.10.155 (base)
class BSTempEffect : public NiObject
{
};

namespace BSTLocklessQueue
{
// src: PDB 1.10.155 (members, Add, Next); a private stand-in until include/ has it. The four counts are volatile
// as the PDB declares them, and each sits on its own 128-byte boundary, as the PDB's layouts show (offsets and sizes
// of every type that holds the queue)
template <class T, unsigned int Capacity, unsigned int Flags>
class PtrMultiProdCons
{
public:
    void Add(T* apItem);
    T* Next();

    T* QueueA[Capacity];
    __declspec(align(128)) volatile unsigned int uiQueueStart;
    __declspec(align(128)) volatile unsigned int uiQueueFetched;
    __declspec(align(128)) volatile unsigned int uiQueueEnd;
    __declspec(align(128)) volatile unsigned int uiQueueAlloced;
};

// src: PDB 1.10.155 (members, Consume, FreeObject); a private stand-in until include/ has it
template <class Queue, class T, unsigned int Capacity, unsigned int Flags>
class ObjQueueBase
{
public:
    T* Consume() { return Queued.Next(); }
    void FreeObject(T* apObject) { Free.Add(apObject); }

    T ObjectA[Capacity];
    Queue Queued;
    Queue Free;
};

// src: PDB 1.10.155 (base)
template <class T, unsigned int Capacity, unsigned int Flags>
class ObjMultiProdCons : public ObjQueueBase<PtrMultiProdCons<T, Capacity * 2, Flags>, T, Capacity, Flags>
{
};
}

// src: PDB 1.10.155 (Deallocate); a private stand-in until include/ has it
struct BSTObjectArenaHeapAlloc
{
    void Deallocate(void* apMemory) const;
};

// src: PDB 1.10.155 (base, members, Page with its members, PageEnd, RemoveHeadPage, QEmpty, QFront, ClearFront and
// their parameters, the destructor); a private stand-in until include/ has it
template <class T, class Allocation, unsigned int PageCapacity>
class BSTObjectArena : protected Allocation
{
public:
    struct Page
    {
        char cBuffer[sizeof(T) * PageCapacity];
        Page* pNext;
    };

    ~BSTObjectArena();

    static const char* PageEnd(const Page* apPage) { return reinterpret_cast<const char*>(&apPage->pNext); }

    void RemoveHeadPage(bool abFree)
    {
        Page* pOldHead = pHead;
        Page* pNewHead = pHead->pNext;
        if (pOldHead == pCurr)
        {
            pCurrAddPos = 0;
            pCurrHeadPos = 0;
            ppTail = &pHead;
            pCurr = 0;
        }
        else
        {
            pCurrHeadPos = pNewHead->cBuffer;
        }

        if (abFree)
        {
            this->Deallocate(pOldHead);
            pHead = pNewHead;
        }
        else
        {
            pOldHead->pNext = pAvail;
            pAvail = pHead;
            pHead = pNewHead;
        }
    }

    unsigned int QSize() const { return Size; }
    bool QEmpty() const { return Size == 0; }
    T& QFront() { return *reinterpret_cast<T*>(pCurrHeadPos); }

    void ClearFront(bool abFree)
    {
        reinterpret_cast<T*>(pCurrHeadPos)->~T();
        pCurrHeadPos += sizeof(T);
        if (pCurrHeadPos >= PageEnd(pHead))
            RemoveHeadPage(abFree);
        --Size;
    }

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;
};

// src: PDB 1.10.155 (members, Pop and its parameter); a private stand-in until include/ has it
template <class T, int Capacity>
class QueueWithOverflow
{
public:
    bool Pop(T& arItem);

    BSTLocklessQueue::ObjMultiProdCons<T, Capacity, 0> ItemQueue;
    BSSpinLock OverflowLock;
    BSTObjectArena<T, BSTObjectArenaHeapAlloc, 256> OverflowA;
};

// src: PDB 1.10.155 (the queue interface's virtual functions)
class IGCQueue
{
public:
    virtual ~IGCQueue() {}
    virtual bool PumpQueue() = 0;
    virtual const char* GetName() const = 0;
    virtual bool HasItems() const = 0;
    virtual unsigned int ItemCount() const = 0;
    virtual unsigned int QueueSize() const = 0;
    virtual void PostCleanup() = 0;
};

class IDDQueueCollection;

// QinstancePtr's function-local static pinstanceS (src: PDB 1.10.155): the queue collection; the shared map does not
// name it
extern IDDQueueCollection* DAT_145a73d10;

// src: PDB 1.10.155 (QinstancePtr, QInstance, QInitialized)
template <class T>
struct BSTSingletonExplicit
{
    // The function-local static of QinstancePtr, read through its placeholder because the checker binds only
    // placeholders (the template has one instance here).
    static T*& QinstancePtr() { return DAT_145a73d10; }
    static T& QInstance() { return *QinstancePtr(); }
    static bool QInitialized() { return QinstancePtr() != 0; }
};

// src: PDB 1.10.155 (base, UnregisterQueue and its parameter); a private stand-in until include/ has it
class IDDQueueCollection : public BSTSingletonExplicit<IDDQueueCollection>
{
public:
    void UnregisterQueue(IGCQueue& arQueue);
};

// src: PDB 1.10.155 (the traits, the static-buffer policy, the singleton base with its policy as its private base and
// QInstancePtr, the singleton and its destructor, which clears the instance pointer)
template <class T, class Op>
struct BSTSDMTraits
{
};

template <class T>
struct BSTSingletonSDMOpStaticBuffer
{
};

template <class Traits>
struct BSTSingletonSDMBase;

template <class T, class Op>
struct BSTSingletonSDMBase<BSTSDMTraits<T, Op> > : public BSTSDMTraits<T, Op>, private Op
{
    static T*& QInstancePtr();
};

template <class T, template <class> class Op>
struct BSTSingletonSDM : public BSTSingletonSDMBase<BSTSDMTraits<T, Op<T> > >
{
    ~BSTSingletonSDM() { this->QInstancePtr() = 0; }
};


// The queue's Pop, a class template member defined beside the class as the original's header defines it. The game
// keeps it out of line (a call) but compiled its callers with this body in view.
template <class T, int Capacity>
bool QueueWithOverflow<T, Capacity>::Pop(T& arItem)
{
    bool bresult = false;
    T* pItem = ItemQueue.Consume();
    if (pItem)
    {
        arItem = *pItem;
        *pItem = T();
        ItemQueue.FreeObject(pItem);
        bresult = true;
    }
    else
    {
        BSAutoLock<BSSpinLock> locker(OverflowLock);
        if (!OverflowA.QEmpty())
        {
            arItem = OverflowA.QFront();
            OverflowA.ClearFront(true);
            bresult = true;
        }
    }

    return bresult;
}

// src: PDB 1.10.155 (the do-nothing policies and CleanupItem with its parameter)
template <class QueuePolicy>
class DoNothingCleanupPolicy
{
public:
    bool CleanupItem(const typename QueuePolicy::ItemType& arItem) { return true; }
};

template <class QueuePolicy>
class DoNothingPostCleanupPolicy
{
};

namespace
{
// src: PDB 1.10.155 (the policy)
struct TempEffectQueuePolicy
{
    typedef NiPointer<BSTempEffect> ItemType;
    enum { QueueSizeC = 16 };
};

// src: PDB 1.10.155 (the virtual function, the destructor, the member); a private stand-in until include/ has it
template <class QueuePolicy>
class ProcessQueuePolicyBase
{
public:
    ~ProcessQueuePolicyBase() {}

    virtual bool ProcessItemImpl(const typename QueuePolicy::ItemType& arItem,
                                 typename QueuePolicy::ItemType& arProcessed) const = 0;

    QueueWithOverflow<typename QueuePolicy::ItemType, 2048> ItemQueue;
};

// src: PDB 1.10.155 (base, the virtual function)
template <class QueuePolicy>
class TempEffectProcessPolicy : public ProcessQueuePolicyBase<QueuePolicy>
{
public:
    virtual bool ProcessItemImpl(const typename QueuePolicy::ItemType& arItem,
                                 typename QueuePolicy::ItemType& arProcessed) const;
};
}

// src: PDB 1.10.155 (bases, members, the virtual functions, CleanNextItem); a private stand-in until include/ has it.
// The item type and the queue's size are reached through the policy (the names ItemType and QueueSizeC are ours: the
// PDB lists only the policy's QName)
template <class QueuePolicy, template <class> class CleanupPolicy, template <class> class ProcessPolicy,
          template <class> class PostCleanupPolicy>
class CleanupQueue
    : public IGCQueue,
      public BSTSingletonSDM<CleanupQueue<QueuePolicy, CleanupPolicy, ProcessPolicy, PostCleanupPolicy>,
                             BSTSingletonSDMOpStaticBuffer>
{
public:
    typedef typename QueuePolicy::ItemType ItemType;

    virtual ~CleanupQueue();
    virtual bool PumpQueue();
    virtual const char* GetName() const;
    virtual bool HasItems() const;
    virtual unsigned int ItemCount() const;
    virtual unsigned int QueueSize() const;
    virtual void PostCleanup();

private:
    // ProcessNextItem (src: PDB 1.10.155), called through its placeholder: the shared map does not name this
    // instance
    bool CleanupQueue_ProcessNextItem();
    bool CleanNextItem();

public:
    QueueWithOverflow<typename QueuePolicy::ItemType, QueuePolicy::QueueSizeC> ItemQueue;
    CleanupPolicy<QueuePolicy> ItemCleanupPolicy;
    ProcessPolicy<QueuePolicy> ItemProcessPolicy;
    PostCleanupPolicy<QueuePolicy> ItemPostCleanupPolicy;
};

// CleanNextItem, the class template's member: pops one item, hands it to the cleanup policy, and the local releases it
template <class QueuePolicy, template <class> class CleanupPolicy, template <class> class ProcessPolicy,
          template <class> class PostCleanupPolicy>
bool CleanupQueue<QueuePolicy, CleanupPolicy, ProcessPolicy, PostCleanupPolicy>::CleanNextItem()
{
    ItemType topItem;
    bool bresult = ItemQueue.Pop(topItem);
    if (bresult)
        ItemCleanupPolicy.CleanupItem(topItem);
    return bresult;
}

typedef CleanupQueue<TempEffectQueuePolicy, DoNothingCleanupPolicy, TempEffectProcessPolicy, DoNothingPostCleanupPolicy>
    TempEffectCleanupQueue;

// QInstancePtr's function-local static for this queue (src: PDB 1.10.155); the shared map does not name it
extern TempEffectCleanupQueue* DAT_145a73d48;

template <>
inline TempEffectCleanupQueue*& BSTSingletonSDMBase<BSTSDMTraits<TempEffectCleanupQueue, BSTSingletonSDMOpStaticBuffer<TempEffectCleanupQueue> > >::QInstancePtr()
{
    return DAT_145a73d48;
}

// Processes every waiting item, pops and releases every queued item, takes the queue out of the collection, then the
// members and bases go.
template <>
TempEffectCleanupQueue::~CleanupQueue()
{
    while (CleanupQueue_ProcessNextItem())
    {
    }

    while (CleanNextItem())
    {
    }

    if (IDDQueueCollection::QInitialized())
        IDDQueueCollection::QInstance().UnregisterQueue(*this);
}
}   // namespace f4m_140d2a4d0

// @f4 0x140d2abe0
// QueueWithOverflow<NiPointer<BSCloneReserver>,64>::~QueueWithOverflow<NiPointer<BSCloneReserver>,64>
namespace f4m_140d2abf0 {
// src: modding community (NiRefObject)
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        long count = _InterlockedDecrement(&m_uiRefCount);
        if (count == 0)
            DeleteThis();
    }

    volatile long m_uiRefCount;   // 08
};

class BSCloneReserver : public NiRefObject
{
};

// src: modding community (NiPointer<T>)
template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    T* m_pObject;
};

struct BSTObjectArenaHeapAlloc;

template <class T, class ALLOC, unsigned int PAGE_SIZE>
class BSTObjectArena
{
public:
    ~BSTObjectArena();
};

namespace BSTLocklessQueue
{
// src: PC_PDB_2019 (ObjMultiProdCons: the item slots come first)
template <class T, unsigned int SIZE, unsigned int FLAGS>
class ObjMultiProdCons
{
public:
    T Items[SIZE];
};
}

// src: PC_PDB_2019 (ItemQueue at +0, OverflowA at +0xe08)
template <class T, unsigned int SIZE>
class QueueWithOverflow
{
public:
    ~QueueWithOverflow();

    typedef BSTObjectArena<T, BSTObjectArenaHeapAlloc, 256> OverflowArena;
    OverflowArena& GetOverflowA() { return *(OverflowArena*)((char*)this + 0xe08); }

    BSTLocklessQueue::ObjMultiProdCons<T, SIZE, 0> ItemQueue;   // 00
};

// src: PC_PDB_2019 0x140d2abf0
template <class T, unsigned int SIZE>
QueueWithOverflow<T, SIZE>::~QueueWithOverflow()
{
    GetOverflowA().~OverflowArena();
}

template class QueueWithOverflow<NiPointer<BSCloneReserver>, 64>;
}   // namespace f4m_140d2abf0

// @f4 0x140d2ac90
// QueueWithOverflow<NiPointer<BSTempEffect>,2048>::~QueueWithOverflow<NiPointer<BSTempEffect>,2048>
namespace f4m_140d2aca0 {
// src: modding community (NiRefObject)
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        long count = _InterlockedDecrement(&m_uiRefCount);
        if (count == 0)
            DeleteThis();
    }

    volatile long m_uiRefCount;   // 08
};

class BSTempEffect : public NiRefObject
{
};

// src: modding community (NiPointer<T>)
template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    T* m_pObject;
};

struct BSTObjectArenaHeapAlloc;

template <class T, class ALLOC, unsigned int PAGE_SIZE>
class BSTObjectArena
{
public:
    ~BSTObjectArena();
};

namespace BSTLocklessQueue
{
// src: PC_PDB_2019 (ObjMultiProdCons: the item slots come first)
template <class T, unsigned int SIZE, unsigned int FLAGS>
class ObjMultiProdCons
{
public:
    T Items[SIZE];
};
}

// src: PC_PDB_2019 (ItemQueue at +0, OverflowA at +0x14408)
template <class T, unsigned int SIZE>
class QueueWithOverflow
{
public:
    ~QueueWithOverflow();

    typedef BSTObjectArena<T, BSTObjectArenaHeapAlloc, 256> OverflowArena;
    OverflowArena& GetOverflowA() { return *(OverflowArena*)((char*)this + 0x14408); }

    BSTLocklessQueue::ObjMultiProdCons<T, SIZE, 0> ItemQueue;   // 00
};

// src: PC_PDB_2019 0x140d2aca0
template <class T, unsigned int SIZE>
QueueWithOverflow<T, SIZE>::~QueueWithOverflow()
{
    GetOverflowA().~OverflowArena();
}

template class QueueWithOverflow<NiPointer<BSTempEffect>, 2048>;
}   // namespace f4m_140d2aca0

// @f4 0x140d2acf0
// QueueWithOverflow<NiPointer<NiAVObject>,64>::~QueueWithOverflow<NiPointer<NiAVObject>,64>
namespace f4m_140d2ad00 {
// src: modding community (NiRefObject)
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        long count = _InterlockedDecrement(&m_uiRefCount);
        if (count == 0)
            DeleteThis();
    }

    volatile long m_uiRefCount;   // 08
};

class NiAVObject : public NiRefObject
{
};

// src: modding community (NiPointer<T>)
template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    T* m_pObject;
};

struct BSTObjectArenaHeapAlloc;

template <class T, class ALLOC, unsigned int PAGE_SIZE>
class BSTObjectArena
{
public:
    ~BSTObjectArena();
};

namespace BSTLocklessQueue
{
// src: PC_PDB_2019 (ObjMultiProdCons: the item slots come first)
template <class T, unsigned int SIZE, unsigned int FLAGS>
class ObjMultiProdCons
{
public:
    T Items[SIZE];
};
}

// src: PC_PDB_2019 (ItemQueue at +0, OverflowA at +0xe08)
template <class T, unsigned int SIZE>
class QueueWithOverflow
{
public:
    ~QueueWithOverflow();

    typedef BSTObjectArena<T, BSTObjectArenaHeapAlloc, 256> OverflowArena;
    OverflowArena& GetOverflowA() { return *(OverflowArena*)((char*)this + 0xe08); }

    BSTLocklessQueue::ObjMultiProdCons<T, SIZE, 0> ItemQueue;   // 00
};

// src: PC_PDB_2019 0x140d2ad00
template <class T, unsigned int SIZE>
QueueWithOverflow<T, SIZE>::~QueueWithOverflow()
{
    GetOverflowA().~OverflowArena();
}

template class QueueWithOverflow<NiPointer<NiAVObject>, 64>;
}   // namespace f4m_140d2ad00

// @f4 0x140d2cbe0
// CleanupQueue<`anonymous namespace'::Actor3DQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::CleanNextItem   ideferreddeleter.h:634
namespace f4m_140d2cbf0 {
// The base of Gamebryo's reference-counted objects.  src: modding community (Buffout 4 PDB)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long refCount;
};

// src: RTTI
class NiAVObject : public NiRefObject {
};

// A counted reference to a Gamebryo object.  src: modding community (Buffout 4 PDB)
template <class T>
class NiPointer {
public:
    NiPointer() : object(0) {}
    ~NiPointer()
    {
        if (object) {
            long count = _InterlockedDecrement(&object->refCount);
            if (count == 0) {
                object->DeleteThis();
            }
        }
    }

    T* object;
};

// QueueWithOverflow<NiPointer<NiAVObject>,64>: a fixed ring of N items that spills into a list.  src: modding community (Buffout 4
// PDB, name)
class Actor3DQueue {
public:
    // QueueWithOverflow<NiPointer<NiAVObject>,64>::Pop  // src: modding community (Buffout 4 PDB)
    bool QueueWithOverflow_Pop(NiPointer<NiAVObject>& item);
};

// CleanupQueue<`anonymous namespace'::Actor3DQueuePolicy, DoNothingCleanupPolicy, DoNothingProcessPolicy, DoNothingPostCleanupPolicy>  src: modding community (Buffout 4 PDB)
class Actor3DCleanupQueue {
public:
    bool CleanNextItem();

    uint8_t pad00[0x80];
    Actor3DQueue queue;
};

// Takes the next item off the queue and lets it go; returns whether there was one.  src: modding community (Buffout 4
// PDB)
bool Actor3DCleanupQueue::CleanNextItem()
{
    NiPointer<NiAVObject> item;
    return queue.QueueWithOverflow_Pop(item);
}
}   // namespace f4m_140d2cbf0

// @f4 0x140d2cce0
// CleanupQueue<`anonymous namespace'::BipedAnimQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::CleanNextItem   ideferreddeleter.h:634
namespace f4m_140d2ccf0 {
// src: PDB 1.10.155 0x140d2ccf0 (function name; the shared map does not name this address)
// src: PDB 1.10.155 (class, struct, member, method, parameter and local names, layouts and template arguments of the stand-in types)

// src: PDB 1.10.155 (the game's global delete over the memory manager, its parameter)
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

// src: PDB 1.10.155 (member, the constructor, IncRef and DecRef); the count changed atomically
struct BSIntrusiveRefCounted
{
    BSIntrusiveRefCounted() : uiRefCount(0) {}

    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;
};

// src: PDB 1.10.155 (Acquire, Release and their parameter)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apPtr)
    {
        if (apPtr)
            apPtr->IncRef();
        return apPtr;
    }

    static void Release(T* apPtr)
    {
        if (apPtr && apPtr->DecRef() == 0)
            delete apPtr;
    }
};

// src: PDB 1.10.155 (member, the constructors, the destructor, the copy and move assignments with their parameters)
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& aRhs) : pPtr(RefManager<T>::Acquire(aRhs.pPtr)) {}
    ~BSTSmartPointer() { RefManager<T>::Release(pPtr); }

    const BSTSmartPointer& operator=(const BSTSmartPointer& aRhs)
    {
        if (aRhs.pPtr != pPtr)
        {
            T* pold = pPtr;
            pPtr = RefManager<T>::Acquire(aRhs.pPtr);
            RefManager<T>::Release(pold);
        }
        return *this;
    }

    const BSTSmartPointer& operator=(BSTSmartPointer&& aRhs)
    {
        T* pold = pPtr;
        if (pold != aRhs.pPtr)
        {
            pPtr = aRhs.pPtr;
            aRhs.pPtr = pold;
        }
        return *this;
    }

    T* pPtr;
};

// src: PDB 1.10.155 (base, the destructor)
class BipedAnim : public BSIntrusiveRefCounted
{
public:
    ~BipedAnim();
};

namespace BSTLocklessQueue
{
// src: PDB 1.10.155 (member, Add, Next); a private stand-in until include/ has it
template <class T, unsigned int Capacity, unsigned int Flags>
class PtrMultiProdCons
{
public:
    void Add(T* apItem);
    T* Next();

    T* QueueA[Capacity];
    uint8_t unknown400[0x200];
};

// src: PDB 1.10.155 (members, Consume, FreeObject); a private stand-in until include/ has it
template <class Queue, class T, unsigned int Capacity, unsigned int Flags>
class ObjQueueBase
{
public:
    T* Consume() { return Queued.Next(); }
    void FreeObject(T* apObject) { Free.Add(apObject); }

    T ObjectA[Capacity];
    Queue Queued;
    Queue Free;
};

// src: PDB 1.10.155 (base)
template <class T, unsigned int Capacity, unsigned int Flags>
class ObjMultiProdCons : public ObjQueueBase<PtrMultiProdCons<T, Capacity * 2, Flags>, T, Capacity, Flags>
{
};
}

// src: PDB 1.10.155 (Deallocate); a private stand-in until include/ has it
struct BSTObjectArenaHeapAlloc
{
    void Deallocate(void* apMemory) const;
};

// src: PDB 1.10.155 (base, members, Page with its members, PageEnd, RemoveHeadPage, QEmpty, QFront, ClearFront and
// their parameters, the destructor); a private stand-in until include/ has it
template <class T, class Allocation, unsigned int PageCapacity>
class BSTObjectArena : protected Allocation
{
public:
    struct Page
    {
        char cBuffer[sizeof(T) * PageCapacity];
        Page* pNext;
    };

    ~BSTObjectArena();

    static const char* PageEnd(const Page* apPage) { return reinterpret_cast<const char*>(&apPage->pNext); }

    void RemoveHeadPage(bool abFree)
    {
        Page* pOldHead = pHead;
        Page* pNewHead = pHead->pNext;
        if (pOldHead == pCurr)
        {
            pCurrAddPos = 0;
            pCurrHeadPos = 0;
            ppTail = &pHead;
            pCurr = 0;
        }
        else
        {
            pCurrHeadPos = pNewHead->cBuffer;
        }

        if (abFree)
        {
            this->Deallocate(pOldHead);
            pHead = pNewHead;
        }
        else
        {
            pOldHead->pNext = pAvail;
            pAvail = pHead;
            pHead = pNewHead;
        }
    }

    unsigned int QSize() const { return Size; }
    bool QEmpty() const { return Size == 0; }
    T& QFront() { return *reinterpret_cast<T*>(pCurrHeadPos); }

    void ClearFront(bool abFree)
    {
        reinterpret_cast<T*>(pCurrHeadPos)->~T();
        pCurrHeadPos += sizeof(T);
        if (pCurrHeadPos >= PageEnd(pHead))
            RemoveHeadPage(abFree);
        --Size;
    }

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;
};

// src: PDB 1.10.155 (members, Pop and its parameter); a private stand-in until include/ has it
template <class T, int Capacity>
class QueueWithOverflow
{
public:
    bool Pop(T& arItem);

    BSTLocklessQueue::ObjMultiProdCons<T, Capacity, 0> ItemQueue;
    BSSpinLock OverflowLock;
    BSTObjectArena<T, BSTObjectArenaHeapAlloc, 256> OverflowA;
};

// src: PDB 1.10.155 (the queue interface's virtual functions)
class IGCQueue
{
public:
    virtual ~IGCQueue() {}
    virtual bool PumpQueue() = 0;
    virtual const char* GetName() const = 0;
    virtual bool HasItems() const = 0;
    virtual unsigned int ItemCount() const = 0;
    virtual unsigned int QueueSize() const = 0;
    virtual void PostCleanup() = 0;
};

// src: PDB 1.10.155 (the traits, the static-buffer policy, the singleton base with its policy as its private base and
// QInstancePtr, the singleton and its destructor, which clears the instance pointer)
template <class T, class Op>
struct BSTSDMTraits
{
};

template <class T>
struct BSTSingletonSDMOpStaticBuffer
{
};

template <class Traits>
struct BSTSingletonSDMBase;

template <class T, class Op>
struct BSTSingletonSDMBase<BSTSDMTraits<T, Op> > : public BSTSDMTraits<T, Op>, private Op
{
    static T*& QInstancePtr();
};

template <class T, template <class> class Op>
struct BSTSingletonSDM : public BSTSingletonSDMBase<BSTSDMTraits<T, Op<T> > >
{
    ~BSTSingletonSDM() { this->QInstancePtr() = 0; }
};


// The queue's Pop, a class template member defined beside the class as the original's header defines it. The game
// keeps it out of line (a call) but compiled its callers with this body in view.
template <class T, int Capacity>
bool QueueWithOverflow<T, Capacity>::Pop(T& arItem)
{
    bool bresult = false;
    T* pItem = ItemQueue.Consume();
    if (pItem)
    {
        arItem = *pItem;
        *pItem = T();
        ItemQueue.FreeObject(pItem);
        bresult = true;
    }
    else
    {
        BSAutoLock<BSSpinLock> locker(OverflowLock);
        if (!OverflowA.QEmpty())
        {
            arItem = OverflowA.QFront();
            OverflowA.ClearFront(true);
            bresult = true;
        }
    }

    return bresult;
}

// src: PDB 1.10.155 (the do-nothing policies and CleanupItem with its parameter)
template <class QueuePolicy>
class DoNothingCleanupPolicy
{
public:
    bool CleanupItem(const typename QueuePolicy::ItemType& arItem) { return true; }
};

template <class QueuePolicy>
class DoNothingProcessPolicy
{
};

template <class QueuePolicy>
class DoNothingPostCleanupPolicy
{
};

namespace
{
// src: PDB 1.10.155 (the policy)
struct BipedAnimQueuePolicy
{
    typedef BSTSmartPointer<BipedAnim> ItemType;
    enum { QueueSizeC = 64 };
};
}

// src: PDB 1.10.155 (bases, members, the virtual functions, CleanNextItem); a private stand-in until include/ has it.
// The item type and the queue's size are reached through the policy (the names ItemType and QueueSizeC are ours: the
// PDB lists only the policy's QName)
template <class QueuePolicy, template <class> class CleanupPolicy, template <class> class ProcessPolicy,
          template <class> class PostCleanupPolicy>
class CleanupQueue
    : public IGCQueue,
      public BSTSingletonSDM<CleanupQueue<QueuePolicy, CleanupPolicy, ProcessPolicy, PostCleanupPolicy>,
                             BSTSingletonSDMOpStaticBuffer>
{
public:
    typedef typename QueuePolicy::ItemType ItemType;

    virtual ~CleanupQueue();
    virtual bool PumpQueue();
    virtual const char* GetName() const;
    virtual bool HasItems() const;
    virtual unsigned int ItemCount() const;
    virtual unsigned int QueueSize() const;
    virtual void PostCleanup();

private:
    bool CleanNextItem();

public:
    uint8_t unknown009[0x77];
    QueueWithOverflow<typename QueuePolicy::ItemType, QueuePolicy::QueueSizeC> ItemQueue;
    CleanupPolicy<QueuePolicy> ItemCleanupPolicy;
    ProcessPolicy<QueuePolicy> ItemProcessPolicy;
    PostCleanupPolicy<QueuePolicy> ItemPostCleanupPolicy;
};

typedef CleanupQueue<BipedAnimQueuePolicy, DoNothingCleanupPolicy, DoNothingProcessPolicy, DoNothingPostCleanupPolicy>
    BipedAnimCleanupQueue;

template <>
bool BipedAnimCleanupQueue::CleanNextItem()
{
    ItemType topItem;
    bool bresult = ItemQueue.Pop(topItem);
    if (bresult)
        ItemCleanupPolicy.CleanupItem(topItem);
    return bresult;
}
}   // namespace f4m_140d2ccf0

// @f4 0x140d2cd60
// CleanupQueue<`anonymous namespace'::CloneReserverQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::CleanNextItem   ideferreddeleter.h:634
namespace f4m_140d2cd70 {
// The base of Gamebryo's reference-counted objects.  src: modding community (Buffout 4 PDB)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long refCount;
};

// src: RTTI
class BSCloneReserver : public NiRefObject {
};

// A counted reference to a Gamebryo object.  src: modding community (Buffout 4 PDB)
template <class T>
class NiPointer {
public:
    NiPointer() : object(0) {}
    ~NiPointer()
    {
        if (object) {
            long count = _InterlockedDecrement(&object->refCount);
            if (count == 0) {
                object->DeleteThis();
            }
        }
    }

    T* object;
};

// A fixed ring of N items that spills into a list when full.  src: PC_PDB_2019 (class name)
template <class T, uint32_t N>
class QueueWithOverflow {
public:
    // QueueWithOverflow<NiPointer<BSCloneReserver>, 64>::Pop  // src: PC_PDB_2019 0x140d31d40
    bool Pop(T& item);
};

// CleanupQueue<`anonymous namespace'::CloneReserverQueuePolicy, DoNothingCleanupPolicy, DoNothingProcessPolicy, DoNothingPostCleanupPolicy>  src: PC_PDB_2019 (class name; the policy classes are in an unnamed namespace)
class CloneReserverCleanupQueue {
public:
    bool CleanNextItem();

    uint8_t pad00[0x80];
    QueueWithOverflow<NiPointer<BSCloneReserver>, 64> queue;
};

// Takes the next item off the queue and lets it go; returns whether there was one.  src: modding community (Buffout 4
// PDB)
bool CloneReserverCleanupQueue::CleanNextItem()
{
    NiPointer<BSCloneReserver> item;
    return queue.Pop(item);
}
}   // namespace f4m_140d2cd70

// @f4 0x140d2cfe0
// CleanupQueue<`anonymous namespace'::TempEffectQueuePolicy,DoNothingCleanupPolicy,A0x7edbdb15::TempEffectProcessPolicy,DoNothingPostCleanupPolicy>::CleanNextItem   ideferreddeleter.h:634
namespace f4m_140d2cff0 {
// The base of Gamebryo's reference-counted objects.  src: modding community (Buffout 4 PDB)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long refCount;
};

// src: RTTI
class BSTempEffect : public NiRefObject {
};

// A counted reference to a Gamebryo object.  src: modding community (Buffout 4 PDB)
template <class T>
class NiPointer {
public:
    NiPointer() : object(0) {}
    ~NiPointer()
    {
        if (object) {
            long count = _InterlockedDecrement(&object->refCount);
            if (count == 0) {
                object->DeleteThis();
            }
        }
    }

    T* object;
};

// A fixed ring of N items that spills into a list when full.  src: PC_PDB_2019 (class name)
template <class T, uint32_t N>
class QueueWithOverflow {
public:
    // QueueWithOverflow<NiPointer<BSTempEffect>, 16>::Pop  // src: PC_PDB_2019 0x140d31ed0
    bool Pop(T& item);
};

// CleanupQueue<`anonymous namespace'::TempEffectQueuePolicy, DoNothingCleanupPolicy, DoNothingProcessPolicy, DoNothingPostCleanupPolicy>  src: PC_PDB_2019 (class name; the policy classes are in an unnamed namespace)
class TempEffectCleanupQueue {
public:
    bool CleanNextItem();

    uint8_t pad00[0x80];
    QueueWithOverflow<NiPointer<BSTempEffect>, 16> queue;
};

// Takes the next item off the queue and lets it go; returns whether there was one.  src: modding community (Buffout 4
// PDB)
bool TempEffectCleanupQueue::CleanNextItem()
{
    NiPointer<BSTempEffect> item;
    return queue.Pop(item);
}
}   // namespace f4m_140d2cff0

// @f4 0x140d2d150
// `anonymous namespace'::ReferenceHandleCleanupPolicy<`anonymous namespace'::ReferenceQueuePolicy>::CleanupItem   deferreddeleter.cpp:304
namespace f4m_140d2d160 {
// The base of every form.  src: RTTI (TESForm), PC_PDB_2019 (layout)
class TESForm {
public:
    virtual ~TESForm();

    // Form flag 0x20 marks a deleted form.
    bool IsDeleted() const { return (formFlags >> 5) & 1; }

    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

// An object that handles can point at; the low 10 bits of its count are references.  src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    uint32_t uiRefCount;
};

// A placed reference.  src: PC_PDB_2019 (TESObjectREFR bases)
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    // TESObjectREFR::GetPersistFlagValue.  src: PC_PDB_2019 0x1403f4da0
    bool TESObjectREFR_GetRefPersists() const;
};


// A BSTArray on the heap allocator.  src: PC_PDB_2019 (BSTArray layout)
template <class T>
class Unknown140d2d160Array : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// A primitive array.  src: PC_PDB_2019 (NiTPrimitiveArray layout, 24 bytes)
template <class T>
class Unknown140d2d160PrimitiveArray {
public:
    virtual ~Unknown140d2d160PrimitiveArray();

    T* pBase;
    uint16_t usMaxSize;
    uint16_t usSize;
    uint16_t usESize;
    uint16_t usGrowBy;
};

// A pointer list.  src: PC_PDB_2019 (NiTList layout, 24 bytes)
template <class T>
class Unknown140d2d160List {
public:
    void* pHead;
    void* pTail;
    uint32_t uiCount;
};

class BGSHotloadCompletedEvent;

// Event sink interface.  src: RTTI
template <class T>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

// An event source.  src: PC_PDB_2019 (BSTEventSource layout)
template <class T>
class BSTEventSource {
public:
    BSSpinLock lock;
    Unknown140d2d160Array<BSTEventSink<T>*> sinks;
    Unknown140d2d160Array<BSTEventSink<T>*> pendingRegisters;
    Unknown140d2d160Array<BSTEventSink<T>*> pendingUnregisters;
    int8_t notifying;
};

// src: PC_PDB_2019 BSTSingletonSDMBase, BSTSDMTraits, BSTSingletonSDMOpStaticBuffer
template <class T>
struct BSTSDMTraits {
};
template <class T>
struct BSTSingletonSDMOpStaticBuffer {
};
template <class T, class Buffer>
struct BSTSingletonSDMBase : public BSTSDMTraits<T>, public Buffer {
};
template <class T, template <class> class Buffer>
struct BSTSingletonSDM : public BSTSingletonSDMBase<T, Buffer<T> > {
};

class TESObjectList;
class TESRegionList;
class TESObjectCELL;
class BGSAddonNode;
class TESFile;

// The loaded plugin files, full and small.  src: PC_PDB_2019 TESFileCollection
class TESFileCollection {
public:
    Unknown140d2d160Array<TESFile*> FileA;
    Unknown140d2d160Array<TESFile*> SmallFileA;
};

// The game's data: forms and plugin files; the members up to the load flags.  src: PC_PDB_2019 TESDataHandler
class TESDataHandler : public BSTEventSource<BGSHotloadCompletedEvent>,
                       public BSTSingletonSDM<TESDataHandler, BSTSingletonSDMOpStaticBuffer> {
public:
    TESObjectList* pObjectList;
    Unknown140d2d160Array<TESForm*> pFormArrayA[159];
    TESRegionList* pRegionList;
    Unknown140d2d160PrimitiveArray<TESObjectCELL*> arrayInteriorCells;
    Unknown140d2d160PrimitiveArray<BGSAddonNode*> arrayAddonNodes;
    Unknown140d2d160List<TESForm*> listBadForms;
    unsigned int iNextID;
    TESFile* pActiveFile;
    BSSimpleList<TESFile*> listFiles;
    TESFileCollection CompiledFileCollection;
    Unknown140d2d160Array<unsigned int> ReleasedFormIDArray;
    bool bMasterSave;
    bool bBlockSave;
    bool bSaveLoadGame;
    bool bAutoSaving;
    bool bExportingPlugin;
    bool bClearingData;
};

// The data handler singleton.
extern TESDataHandler* DAT_1458cf080;


// A smart pointer that holds a reference.  src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    NiPointer(const NiPointer& aRhs) : m_pObject(aRhs.m_pObject)
    {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// A handle: 21 bits of entry index, then 5 bits of age.  src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int I, int J>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : iBits(aRhs.iBits) {}

    unsigned int iBits;
};

// A handle to an object.  src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle>
class BSPointerHandle : public Handle {
};

// The table of objects that handles point at.  src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >
template <class Handle>
class BSPointerHandleManager {
public:
    // src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// src: PC_PDB_2019 HandleManager
class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries.  src: PC_PDB_2019 (static member)
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_HandleEntries[];

// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
    // src: f4decomp_symbols.json (BSPointerHandleManagerInterface::Destroy)
    static void Destroy(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle);
};

// Points the smart pointer at the handle's object; clears a stale handle and the pointer.
// src: PC_PDB_2019 0x14000ab60
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// Points the smart pointer at the handle's object, or at nothing when the handle is null or stale.
// src: PC_PDB_2019 0x14000ac90
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}


namespace {

// src: PC_PDB_2019 (anonymous namespace)::ReferenceQueuePolicy
struct ReferenceQueuePolicy {
};

// Frees the handles of the queued references once nothing else holds them.
// src: PC_PDB_2019 (anonymous namespace)::ReferenceHandleCleanupPolicy<ReferenceQueuePolicy>
template <class Policy>
class ReferenceHandleCleanupPolicy {
public:
    bool CleanupItem(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& arObj);
};

// src: PC_PDB_2019 0x140d2d160
template <class Policy>
bool ReferenceHandleCleanupPolicy<Policy>::CleanupItem(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& arObj)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(arObj, spref);
    bool bResult = false;
    if (!spref || (spref->uiRefCount & 0x3ff) <= 2 || spref->TESObjectREFR_GetRefPersists()) {
        if (!spref || !spref->TESObjectREFR_GetRefPersists() || !DAT_1458cf080 || DAT_1458cf080->bClearingData) {
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::Destroy(arObj);
        }
        bResult = true;
    }
    return bResult;
}

template class ReferenceHandleCleanupPolicy<ReferenceQueuePolicy>;

}
}   // namespace f4m_140d2d160

// @f4 0x140d2d200
// CleanupQueue<`anonymous namespace'::Actor3DQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::CleanupNow   ideferreddeleter.h:553
namespace f4m_140d2d210 {
// src: PC_PDB_2019 0x140d2d210
extern __declspec(thread) int32_t etMemContextS;
struct MemoryContextScope {
    MemoryContextScope(int32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    int32_t saved;
};
class NiAVObject {
public:
    virtual void Slot0();
    virtual void DeleteThis();
    volatile long refCount;
    void IncRef() { _InterlockedIncrement(&refCount); }
    void DecRef() { if (_InterlockedDecrement(&refCount) == 0) DeleteThis(); }
};
struct Queue_140d2d210 { uint8_t pad[8]; };
void CleanupQueue_CleanupNow(Queue_140d2d210* self, NiAVObject* const* aItem)
{
    MemoryContextScope scope(0x56);
    NiAVObject* p = *aItem;
    if (p) p->IncRef();
    if (p) p->DecRef();
}
}   // namespace f4m_140d2d210

// @f4 0x140d2d260
// CleanupQueue<`anonymous namespace'::AnimationQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::CleanupNow   ideferreddeleter.h:553
namespace f4m_140d2d270 {
typedef uint64_t vfunc_t(...);

extern __declspec(thread) uint32_t etMemContextS;


class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};
void CleanupQueue_CleanupNow_2(uint64_t a1,int64_t *a2)
{
    int *v1;
    uint64_t *v3;

    MemoryContextScope ctx0(0x73);
    v3 = (uint64_t *)*a2;
    if (v3 != (uint64_t *)0x0) {
        _InterlockedIncrement((long *)&*(int *)(v3 + 1));
        v1 = (int *)(v3 + 1);
        if (_InterlockedDecrement((long *)&*v1) == 0) {
            (*(vfunc_t *)(*(vfunc_t **)*v3))(v3,1);
        }
    }
    return;
}
}   // namespace f4m_140d2d270

// @f4 0x140d2d3c0
// CleanupQueue<`anonymous namespace'::CloneReserverQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::CleanupNow   ideferreddeleter.h:553
namespace f4m_140d2d3d0 {
// src: PC_PDB_2019 0x140d2d3d0
extern __declspec(thread) int32_t etMemContextS;
struct MemoryContextScope {
    MemoryContextScope(int32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    int32_t saved;
};
class BSCloneReserver {
public:
    virtual void Slot0();
    virtual void DeleteThis();
    volatile long refCount;
    void IncRef() { _InterlockedIncrement(&refCount); }
    void DecRef() { if (_InterlockedDecrement(&refCount) == 0) DeleteThis(); }
};
struct Queue_140d2d3d0 { uint8_t pad[8]; };
void CleanupQueue_CleanupNow_3(Queue_140d2d3d0* self, BSCloneReserver* const* aItem)
{
    MemoryContextScope scope(0x56);
    BSCloneReserver* p = *aItem;
    if (p) p->IncRef();
    if (p) p->DecRef();
}
}   // namespace f4m_140d2d3d0

// @f4 0x140d2d530
// CleanupQueue<`anonymous namespace'::QueuedFileQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::CleanupNow   ideferreddeleter.h:553
namespace f4m_140d2d540 {
typedef uint64_t vfunc_t(...);

extern __declspec(thread) uint32_t etMemContextS;


class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};
void CleanupQueue_CleanupNow_4(uint64_t a1,int64_t *a2)
{
    int *v1;
    uint64_t *v3;

    MemoryContextScope ctx0(0x56);
    v3 = (uint64_t *)*a2;
    if (v3 != (uint64_t *)0x0) {
        _InterlockedIncrement((long *)&*(int *)(v3 + 6));
        v1 = (int *)(v3 + 6);
        if (_InterlockedDecrement((long *)&*v1) == 0) {
            (*(vfunc_t *)(*(vfunc_t **)*v3))(v3,1);
        }
    }
    return;
}
}   // namespace f4m_140d2d540

// @f4 0x140d2d590
// CleanupQueue<`anonymous namespace'::ReferenceQueuePolicy,A0x7edbdb15::ReferenceHandleCleanupPolicy,A0x7edbdb15::ReferenceHandleProcessPolicy,A0x7edbdb15::QueuePostCleanupPolicy>::CleanupNow   ideferreddeleter.h:553
namespace f4m_140d2d5a0 {
typedef uint64_t vfunc_t(...);

extern __declspec(thread) uint32_t etMemContextS;
char ReferenceHandleCleanupPolicy_CleanupItem(int64_t, uint32_t *);
void QueueWithOverflow_Push_3(uint8_t *, uint8_t *);


class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};
void CleanupQueue_CleanupNow_5(int64_t a1,uint64_t a2)
{
    char v2;
    uint32_t home_8 [2];

    home_8[0] = 0;
    MemoryContextScope ctx0(0x56);
    v2 = (char)((*(vfunc_t *)**(uint64_t **)(a1 + 0xe80)) ((uint64_t *)(a1 + 0xe80),a2,home_8));
    if (v2 != '\0') {
        v2 = ReferenceHandleCleanupPolicy_CleanupItem(a1 + 0xe00,home_8);
        if (v2 == '\0') {
            QueueWithOverflow_Push_3((uint8_t *)(a1 + 0x80), (uint8_t *)home_8);
        }
    }
    return;
}
}   // namespace f4m_140d2d5a0

// @f4 0x140d2d620
// CleanupQueue<`anonymous namespace'::TempEffectQueuePolicy,DoNothingCleanupPolicy,A0x7edbdb15::TempEffectProcessPolicy,DoNothingPostCleanupPolicy>::CleanupNow   ideferreddeleter.h:553
namespace f4m_140d2d630 {
class RefObject_140d2d630 {
public:
    virtual ~RefObject_140d2d630();
    virtual void DeleteThis();
    long m_uiRefCount;
};

template <class T>
class NiPointer_140d2d630 {
public:
    NiPointer_140d2d630() : m_pObject(0) {}
    ~NiPointer_140d2d630()
    {
        T* pObject = m_pObject;
        if (pObject) {
            long lNewCount = _InterlockedDecrement(&pObject->m_uiRefCount);
            if (lNewCount == 0)
                pObject->DeleteThis();
        }
    }
    T* m_pObject;
};

class Source_140d2d630 {
public:
    virtual void Get(void* apArg, NiPointer_140d2d630<RefObject_140d2d630>& arResult);
};

struct ContextGuard_140d2d630 {
    ContextGuard_140d2d630(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~ContextGuard_140d2d630() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};

struct Owner_140d2d630 {
    unsigned char pad000[0x800];
    Source_140d2d630 source;
};

// src: PC_PDB_2019 0x140d2d630
void CleanupQueue_CleanupNow_6(Owner_140d2d630* apOwner, void* apArg)
{
    ContextGuard_140d2d630 guard(0x56);
    NiPointer_140d2d630<RefObject_140d2d630> spResult;
    apOwner->source.Get(apArg, spResult);
}
}   // namespace f4m_140d2d630

// @f4 0x140d31470
// QueueWithOverflow<TESBoundObject *,64>::Pop   ideferreddeleter.h:294
namespace f4m_140d31480 {
class TESBoundObject;

namespace BSTLocklessQueue
{
    // Lock-free ring of item pointers; each index sits on its own cache line.
    template <class T, unsigned int SlotCount, unsigned int Flags>
    class PtrMultiProdCons
    {
    public:
        T* Next();
        void Add(T* item);

        T* slots[SlotCount];
        uint32_t readIndex;
        uint32_t unk404;
        uint64_t unk408;
        uint64_t unk410;
        uint64_t unk418;
        uint64_t unk420;
        uint64_t unk428;
        uint64_t unk430;
        uint64_t unk438;
        uint64_t unk440;
        uint64_t unk448;
        uint64_t unk450;
        uint64_t unk458;
        uint64_t unk460;
        uint64_t unk468;
        uint64_t unk470;
        uint64_t unk478;
        uint32_t commitIndex;
        uint32_t unk484;
        uint64_t unk488;
        uint64_t unk490;
        uint64_t unk498;
        uint64_t unk4A0;
        uint64_t unk4A8;
        uint64_t unk4B0;
        uint64_t unk4B8;
        uint64_t unk4C0;
        uint64_t unk4C8;
        uint64_t unk4D0;
        uint64_t unk4D8;
        uint64_t unk4E0;
        uint64_t unk4E8;
        uint64_t unk4F0;
        uint64_t unk4F8;
        uint32_t writeIndex;
        uint32_t unk504;
        uint64_t unk508;
        uint64_t unk510;
        uint64_t unk518;
        uint64_t unk520;
        uint64_t unk528;
        uint64_t unk530;
        uint64_t unk538;
        uint64_t unk540;
        uint64_t unk548;
        uint64_t unk550;
        uint64_t unk558;
        uint64_t unk560;
        uint64_t unk568;
        uint64_t unk570;
        uint64_t unk578;
        uint32_t reserveIndex;
        uint32_t unk584;
        uint64_t unk588;
        uint64_t unk590;
        uint64_t unk598;
        uint64_t unk5A0;
        uint64_t unk5A8;
        uint64_t unk5B0;
        uint64_t unk5B8;
        uint64_t unk5C0;
        uint64_t unk5C8;
        uint64_t unk5D0;
        uint64_t unk5D8;
        uint64_t unk5E0;
        uint64_t unk5E8;
        uint64_t unk5F0;
        uint64_t unk5F8;
    };
}

struct BSTObjectArenaHeapAlloc
{
    void Deallocate(void* block) const;
};

// Paged FIFO; each page holds PageSize items followed by the next-page link.
template <class T, class Allocator, unsigned int PageSize>
class BSTObjectArena : public Allocator
{
public:
    struct Page
    {
        T items[PageSize];
        Page* next;
    };

    void RemoveHeadPage(bool freePage)
    {
        Page* page = head;
        Page* next = head->next;
        if (page == tail) {
            writeCursor = 0;
            readCursor = 0;
            tailLink = &head;
            tail = 0;
        } else {
            readCursor = next->items;
        }
        if (freePage) {
            this->Deallocate(page);
            head = next;
        } else {
            page->next = freePages;
            freePages = head;
            head = next;
        }
    }

    void ClearFront(bool freePage)
    {
        ++readCursor;
        if (readCursor >= head->items + PageSize) {
            RemoveHeadPage(freePage);
        }
        --count;
    }

    Page* head;
    Page** tailLink;
    Page* tail;
    Page* freePages;
    T* writeCursor;
    T* readCursor;
    uint32_t count;
};

// A lockless queue of fixed capacity, backed by a locked overflow arena.
template <class T, unsigned int Capacity>
class QueueWithOverflow
{
public:
    bool Pop(T& out);

    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    BSTLocklessQueue::PtrMultiProdCons<T, 128, 0> queue;
    BSTLocklessQueue::PtrMultiProdCons<T, 128, 0> freeQueue;
    BSSpinLock overflowLock;
    BSTObjectArena<T, BSTObjectArenaHeapAlloc, 256> overflow;
};

// Takes the oldest item, first from the lockless queue, then from the overflow arena.
// src: PC_PDB_2019 0x140d31480
template <class T, unsigned int Capacity>
bool QueueWithOverflow<T, Capacity>::Pop(T& out)
{
    bool result = false;
    T* item = queue.Next();
    if (item) {
        out = *item;
        freeQueue.Add(item);
        result = true;
    } else {
        BSAutoLock<BSSpinLock> lock(overflowLock);
        if (overflow.count != 0) {
            out = *overflow.readCursor;
            overflow.ClearFront(true);
            result = true;
        }
    }
    return result;
}

template class QueueWithOverflow<TESBoundObject*, 64>;
}   // namespace f4m_140d31480

// @f4 0x140d31580
// QueueWithOverflow<MuzzleFlash const *,32>::Pop   ideferreddeleter.h:294
namespace f4m_140d31590 {
class MuzzleFlash;

namespace BSTLocklessQueue
{
    // Lock-free ring of item pointers; each index sits on its own cache line.
    template <class T, unsigned int SlotCount, unsigned int Flags>
    class PtrMultiProdCons
    {
    public:
        T* Next();
        void Add(T* item);

        T* slots[SlotCount];
        uint32_t readIndex;
        uint32_t unk204;
        uint64_t unk208;
        uint64_t unk210;
        uint64_t unk218;
        uint64_t unk220;
        uint64_t unk228;
        uint64_t unk230;
        uint64_t unk238;
        uint64_t unk240;
        uint64_t unk248;
        uint64_t unk250;
        uint64_t unk258;
        uint64_t unk260;
        uint64_t unk268;
        uint64_t unk270;
        uint64_t unk278;
        uint32_t commitIndex;
        uint32_t unk284;
        uint64_t unk288;
        uint64_t unk290;
        uint64_t unk298;
        uint64_t unk2A0;
        uint64_t unk2A8;
        uint64_t unk2B0;
        uint64_t unk2B8;
        uint64_t unk2C0;
        uint64_t unk2C8;
        uint64_t unk2D0;
        uint64_t unk2D8;
        uint64_t unk2E0;
        uint64_t unk2E8;
        uint64_t unk2F0;
        uint64_t unk2F8;
        uint32_t writeIndex;
        uint32_t unk304;
        uint64_t unk308;
        uint64_t unk310;
        uint64_t unk318;
        uint64_t unk320;
        uint64_t unk328;
        uint64_t unk330;
        uint64_t unk338;
        uint64_t unk340;
        uint64_t unk348;
        uint64_t unk350;
        uint64_t unk358;
        uint64_t unk360;
        uint64_t unk368;
        uint64_t unk370;
        uint64_t unk378;
        uint32_t reserveIndex;
        uint32_t unk384;
        uint64_t unk388;
        uint64_t unk390;
        uint64_t unk398;
        uint64_t unk3A0;
        uint64_t unk3A8;
        uint64_t unk3B0;
        uint64_t unk3B8;
        uint64_t unk3C0;
        uint64_t unk3C8;
        uint64_t unk3D0;
        uint64_t unk3D8;
        uint64_t unk3E0;
        uint64_t unk3E8;
        uint64_t unk3F0;
        uint64_t unk3F8;
    };
}

struct BSTObjectArenaHeapAlloc
{
    void Deallocate(void* block) const;
};

// Paged FIFO; each page holds PageSize items followed by the next-page link.
template <class T, class Allocator, unsigned int PageSize>
class BSTObjectArena : public Allocator
{
public:
    struct Page
    {
        T items[PageSize];
        Page* next;
    };

    void RemoveHeadPage(bool freePage)
    {
        Page* page = head;
        Page* next = head->next;
        if (page == tail) {
            writeCursor = 0;
            readCursor = 0;
            tailLink = &head;
            tail = 0;
        } else {
            readCursor = next->items;
        }
        if (freePage) {
            this->Deallocate(page);
            head = next;
        } else {
            page->next = freePages;
            freePages = head;
            head = next;
        }
    }

    void ClearFront(bool freePage)
    {
        ++readCursor;
        if (readCursor >= head->items + PageSize) {
            RemoveHeadPage(freePage);
        }
        --count;
    }

    Page* head;
    Page** tailLink;
    Page* tail;
    Page* freePages;
    T* writeCursor;
    T* readCursor;
    uint32_t count;
};

// A lockless queue of fixed capacity, backed by a locked overflow arena.
template <class T, unsigned int Capacity>
class QueueWithOverflow
{
public:
    bool Pop(T& out);

    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    BSTLocklessQueue::PtrMultiProdCons<T, 64, 0> queue;
    BSTLocklessQueue::PtrMultiProdCons<T, 64, 0> freeQueue;
    BSSpinLock overflowLock;
    BSTObjectArena<T, BSTObjectArenaHeapAlloc, 256> overflow;
};

// Takes the oldest item, first from the lockless queue, then from the overflow arena.
// src: PC_PDB_2019 0x140d31590
template <class T, unsigned int Capacity>
bool QueueWithOverflow<T, Capacity>::Pop(T& out)
{
    bool result = false;
    T* item = queue.Next();
    if (item) {
        out = *item;
        freeQueue.Add(item);
        result = true;
    } else {
        BSAutoLock<BSSpinLock> lock(overflowLock);
        if (overflow.count != 0) {
            out = *overflow.readCursor;
            overflow.ClearFront(true);
            result = true;
        }
    }
    return result;
}

template class QueueWithOverflow<const MuzzleFlash*, 32>;
}   // namespace f4m_140d31590

// @f4 0x140d31690
// QueueWithOverflow<MovieResource,4>::Pop   ideferreddeleter.h:294
namespace f4m_140d316a0 {
class MemoryManager {
protected:
    static void UpdateInitState(char* apMem, uint32_t* apState);
public:
    void Deallocate(void* apMem, bool abAligned);
    static __forceinline MemoryManager* GetSingleton();
};

extern "C" char DAT_1438cc980[];
extern "C" uint32_t DAT_1438cce00;

__forceinline MemoryManager* MemoryManager::GetSingleton() {
    if (DAT_1438cce00 != 2) {
        UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    return reinterpret_cast<MemoryManager*>(DAT_1438cc980);
}

namespace BSTLocklessQueue {

template <class T, uint32_t SIZE, uint32_t UNKNOWN>
class PtrMultiProdCons {
public:
    uint8_t unk00[((SIZE * 8 + 0x7f) & ~0x7f) + 0x200];
    T* Next();
    void Add(T* apData);
};

} // namespace BSTLocklessQueue

class BSTObjectArenaHeapAlloc {
public:
    void Deallocate(void* apMem) const;
};

template <class T, uint32_t PAGE_SIZE = 256>
class BSTObjectArena : public BSTObjectArenaHeapAlloc {
public:
    struct Page {
        T aData[PAGE_SIZE];
        Page* pNext;
    };

    Page* pFirstPage;
    Page** ppLastPageNext;
    Page* pLastPage;
    uint64_t unk18;
    T* pEnd;
    T* pCur;
    uint32_t uiCount;

    __forceinline void PopFront() {
        pCur->~T();
        Page* pPage = pFirstPage;
        pCur++;
        if (pCur >= &pPage->aData[PAGE_SIZE]) {
            Page* pNext = pPage->pNext;
            if (pPage == pLastPage) {
                pEnd = 0;
                pCur = 0;
                ppLastPageNext = &pFirstPage;
                pLastPage = 0;
            } else {
                pCur = pNext->aData;
            }
            Deallocate(pPage);
            pFirstPage = pNext;
        }
        --uiCount;
    }
};

template <class T, uint32_t N>
class QueueWithOverflow {
public:
    uint8_t m_aStorage[(sizeof(T) * N + 0x7f) & ~0x7f];
    BSTLocklessQueue::PtrMultiProdCons<T, N * 2, 0> m_kQueue;
    BSTLocklessQueue::PtrMultiProdCons<T, N * 2, 0> m_kFree;
    BSSpinLock m_kLock;
    BSTObjectArena<T, 256> m_kOverflow;

    bool Pop(T& arOut);
};

struct MovieResource {
    void* p0;
    uint32_t i1;
    uint32_t unk0c;
    __forceinline MovieResource() : p0(0), i1(0) {}
};

typedef QueueWithOverflow<MovieResource, 4> TargetQueue;

// src: PC_PDB_2019 0x140d316a0
template <>
bool TargetQueue::Pop(MovieResource& arOut)
{
    bool bPopped = false;
    MovieResource* pItem = m_kQueue.Next();
    if (pItem) {
        arOut = *pItem;
        *pItem = MovieResource();
        m_kFree.Add(pItem);
        bPopped = true;
    } else {
        BSAutoLock<BSSpinLock> lock(m_kLock);
        if (m_kOverflow.uiCount != 0) {
            arOut = *m_kOverflow.pCur;
            m_kOverflow.PopFront();
            bPopped = true;
        }
    }
    return bPopped;
}
}   // namespace f4m_140d316a0

// @f4 0x140d317c0
// QueueWithOverflow<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,64>::Pop   ideferreddeleter.h:294
namespace f4m_140d317d0 {
class MemoryManager {
protected:
    static void UpdateInitState(char* apMem, uint32_t* apState);
public:
    void Deallocate(void* apMem, bool abAligned);
    static __forceinline MemoryManager* GetSingleton();
};

extern "C" char DAT_1438cc980[];
extern "C" uint32_t DAT_1438cce00;

__forceinline MemoryManager* MemoryManager::GetSingleton() {
    if (DAT_1438cce00 != 2) {
        UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    return reinterpret_cast<MemoryManager*>(DAT_1438cc980);
}

namespace BSTLocklessQueue {

template <class T, uint32_t SIZE, uint32_t UNKNOWN>
class PtrMultiProdCons {
public:
    uint8_t unk00[((SIZE * 8 + 0x7f) & ~0x7f) + 0x200];
    T* Next();
    void Add(T* apData);
};

} // namespace BSTLocklessQueue

class BSTObjectArenaHeapAlloc {
public:
    void Deallocate(void* apMem) const;
};

template <class T, uint32_t PAGE_SIZE = 256>
class BSTObjectArena : public BSTObjectArenaHeapAlloc {
public:
    struct Page {
        T aData[PAGE_SIZE];
        Page* pNext;
    };

    Page* pFirstPage;
    Page** ppLastPageNext;
    Page* pLastPage;
    uint64_t unk18;
    T* pEnd;
    T* pCur;
    uint32_t uiCount;

    __forceinline void PopFront() {
        pCur->~T();
        Page* pPage = pFirstPage;
        pCur++;
        if (pCur >= &pPage->aData[PAGE_SIZE]) {
            Page* pNext = pPage->pNext;
            if (pPage == pLastPage) {
                pEnd = 0;
                pCur = 0;
                ppLastPageNext = &pFirstPage;
                pLastPage = 0;
            } else {
                pCur = pNext->aData;
            }
            Deallocate(pPage);
            pFirstPage = pNext;
        }
        --uiCount;
    }
};

template <class T, uint32_t N>
class QueueWithOverflow {
public:
    uint8_t m_aStorage[(sizeof(T) * N + 0x7f) & ~0x7f];
    BSTLocklessQueue::PtrMultiProdCons<T, N * 2, 0> m_kQueue;
    BSTLocklessQueue::PtrMultiProdCons<T, N * 2, 0> m_kFree;
    BSSpinLock m_kLock;
    BSTObjectArena<T, 256> m_kOverflow;

    bool Pop(T& arOut);
};

class TESObjectREFR;
template <uint32_t A, uint32_t B>
class BSUntypedPointerHandle {
public:
    uint32_t uiHandle;
    __forceinline BSUntypedPointerHandle() : uiHandle(0) {}
};
template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {
public:
    __forceinline BSPointerHandle() {}
};

typedef QueueWithOverflow<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, 64> TargetQueue;

// src: PC_PDB_2019 0x140d317d0
template <>
bool TargetQueue::Pop(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& arOut)
{
    bool bPopped = false;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >* pItem = m_kQueue.Next();
    if (pItem) {
        arOut = *pItem;
        *pItem = BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >();
        m_kFree.Add(pItem);
        bPopped = true;
    } else {
        BSAutoLock<BSSpinLock> lock(m_kLock);
        if (m_kOverflow.uiCount != 0) {
            arOut = *m_kOverflow.pCur;
            m_kOverflow.PopFront();
            bPopped = true;
        }
    }
    return bPopped;
}
}   // namespace f4m_140d317d0

// @f4 0x140d318d0
// QueueWithOverflow<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,2048>::Pop   ideferreddeleter.h:294
namespace f4m_140d318e0 {
class MemoryManager {
protected:
    static void UpdateInitState(char* apMem, uint32_t* apState);
public:
    void Deallocate(void* apMem, bool abAligned);
    static __forceinline MemoryManager* GetSingleton();
};

extern "C" char DAT_1438cc980[];
extern "C" uint32_t DAT_1438cce00;

__forceinline MemoryManager* MemoryManager::GetSingleton() {
    if (DAT_1438cce00 != 2) {
        UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    return reinterpret_cast<MemoryManager*>(DAT_1438cc980);
}

namespace BSTLocklessQueue {

template <class T, uint32_t SIZE, uint32_t UNKNOWN>
class PtrMultiProdCons {
public:
    uint8_t unk00[((SIZE * 8 + 0x7f) & ~0x7f) + 0x200];
    T* Next();
    void Add(T* apData);
};

} // namespace BSTLocklessQueue

class BSTObjectArenaHeapAlloc {
public:
    void Deallocate(void* apMem) const;
};

template <class T, uint32_t PAGE_SIZE = 256>
class BSTObjectArena : public BSTObjectArenaHeapAlloc {
public:
    struct Page {
        T aData[PAGE_SIZE];
        Page* pNext;
    };

    Page* pFirstPage;
    Page** ppLastPageNext;
    Page* pLastPage;
    uint64_t unk18;
    T* pEnd;
    T* pCur;
    uint32_t uiCount;

    __forceinline void PopFront() {
        pCur->~T();
        Page* pPage = pFirstPage;
        pCur++;
        if (pCur >= &pPage->aData[PAGE_SIZE]) {
            Page* pNext = pPage->pNext;
            if (pPage == pLastPage) {
                pEnd = 0;
                pCur = 0;
                ppLastPageNext = &pFirstPage;
                pLastPage = 0;
            } else {
                pCur = pNext->aData;
            }
            Deallocate(pPage);
            pFirstPage = pNext;
        }
        --uiCount;
    }
};

template <class T, uint32_t N>
class QueueWithOverflow {
public:
    uint8_t m_aStorage[(sizeof(T) * N + 0x7f) & ~0x7f];
    BSTLocklessQueue::PtrMultiProdCons<T, N * 2, 0> m_kQueue;
    BSTLocklessQueue::PtrMultiProdCons<T, N * 2, 0> m_kFree;
    BSSpinLock m_kLock;
    BSTObjectArena<T, 256> m_kOverflow;

    bool Pop(T& arOut);
};

class TESObjectREFR;
template <uint32_t A, uint32_t B>
class BSUntypedPointerHandle {
public:
    uint32_t uiHandle;
    __forceinline BSUntypedPointerHandle() : uiHandle(0) {}
};
template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {
public:
    __forceinline BSPointerHandle() {}
};

typedef QueueWithOverflow<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, 2048> TargetQueue;

// src: PC_PDB_2019 0x140d318e0
template <>
bool TargetQueue::Pop(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& arOut)
{
    bool bPopped = false;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >* pItem = m_kQueue.Next();
    if (pItem) {
        arOut = *pItem;
        *pItem = BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >();
        m_kFree.Add(pItem);
        bPopped = true;
    } else {
        BSAutoLock<BSSpinLock> lock(m_kLock);
        if (m_kOverflow.uiCount != 0) {
            arOut = *m_kOverflow.pCur;
            m_kOverflow.PopFront();
            bPopped = true;
        }
    }
    return bPopped;
}
}   // namespace f4m_140d318e0

// @f4 0x140d319e0
// QueueWithOverflow<BSTSmartPointer<BSAnimationGraphManager,BSTSmartPointerIntrusiveRefCount>,64>::Pop   ideferreddeleter.h:294
namespace f4m_140d319f0 {
class MemoryManager {
protected:
    static void UpdateInitState(char* apMem, uint32_t* apState);
public:
    void Deallocate(void* apMem, bool abAligned);
    static __forceinline MemoryManager* GetSingleton();
};

extern "C" char DAT_1438cc980[];
extern "C" uint32_t DAT_1438cce00;

__forceinline MemoryManager* MemoryManager::GetSingleton() {
    if (DAT_1438cce00 != 2) {
        UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    return reinterpret_cast<MemoryManager*>(DAT_1438cc980);
}

namespace BSTLocklessQueue {

template <class T, uint32_t SIZE, uint32_t UNKNOWN>
class PtrMultiProdCons {
public:
    uint8_t unk00[((SIZE * 8 + 0x7f) & ~0x7f) + 0x200];
    T* Next();
    void Add(T* apData);
};

} // namespace BSTLocklessQueue

class BSTObjectArenaHeapAlloc {
public:
    void Deallocate(void* apMem) const;
};

template <class T, uint32_t PAGE_SIZE = 256>
class BSTObjectArena : public BSTObjectArenaHeapAlloc {
public:
    struct Page {
        T aData[PAGE_SIZE];
        Page* pNext;
    };

    Page* pFirstPage;
    Page** ppLastPageNext;
    Page* pLastPage;
    uint64_t unk18;
    T* pEnd;
    T* pCur;
    uint32_t uiCount;

    __forceinline void PopFront() {
        pCur->~T();
        Page* pPage = pFirstPage;
        pCur++;
        if (pCur >= &pPage->aData[PAGE_SIZE]) {
            Page* pNext = pPage->pNext;
            if (pPage == pLastPage) {
                pEnd = 0;
                pCur = 0;
                ppLastPageNext = &pFirstPage;
                pLastPage = 0;
            } else {
                pCur = pNext->aData;
            }
            Deallocate(pPage);
            pFirstPage = pNext;
        }
        --uiCount;
    }
};

template <class T, uint32_t N>
class QueueWithOverflow {
public:
    uint8_t m_aStorage[(sizeof(T) * N + 0x7f) & ~0x7f];
    BSTLocklessQueue::PtrMultiProdCons<T, N * 2, 0> m_kQueue;
    BSTLocklessQueue::PtrMultiProdCons<T, N * 2, 0> m_kFree;
    BSSpinLock m_kLock;
    BSTObjectArena<T, 256> m_kOverflow;

    bool Pop(T& arOut);
};

class BSAnimationGraphManager {
public:
    virtual ~BSAnimationGraphManager();
    volatile long iRefCount;
};
struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class P = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* pObject;
    __forceinline BSTSmartPointer() : pObject(0) {}
    __forceinline ~BSTSmartPointer() {
        T* p = pObject;
        if (p) {
            if (_InterlockedDecrement(&p->iRefCount) == 0) {
                delete p;
            }
        }
    }
    __forceinline BSTSmartPointer& operator=(T* p) {
        if (pObject != p) {
            T* old = pObject;
            if (p) {
                _InterlockedIncrement(&p->iRefCount);
            }
            pObject = p;
            if (old) {
                if (_InterlockedDecrement(&old->iRefCount) == 0) {
                    delete old;
                }
            }
        }
        return *this;
    }
    __forceinline BSTSmartPointer& operator=(const BSTSmartPointer& o) {
        T* p = o.pObject;
        if (p != pObject) {
            T* old = pObject;
            if (p) {
                _InterlockedIncrement(&p->iRefCount);
            }
            pObject = p;
            if (old) {
                if (_InterlockedDecrement(&old->iRefCount) == 0) {
                    delete old;
                }
            }
        }
        return *this;
    }
};

typedef QueueWithOverflow<BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>, 64> TargetQueue;

// src: PC_PDB_2019 0x140d319f0
template <>
bool TargetQueue::Pop(BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>& arOut)
{
    bool bPopped = false;
    BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>* pItem = m_kQueue.Next();
    if (pItem) {
        arOut = *pItem;
        *pItem = 0;
        m_kFree.Add(pItem);
        bPopped = true;
    } else {
        BSAutoLock<BSSpinLock> lock(m_kLock);
        if (m_kOverflow.uiCount != 0) {
            arOut = *m_kOverflow.pCur;
            m_kOverflow.PopFront();
            bPopped = true;
        }
    }
    return bPopped;
}
}   // namespace f4m_140d319f0

// @f4 0x140d31b80
// QueueWithOverflow<BSTSmartPointer<BipedAnim,BSTSmartPointerIntrusiveRefCount>,64>::Pop   ideferreddeleter.h:294
namespace f4m_140d31b90 {
class MemoryManager {
protected:
    static void UpdateInitState(char* apMem, uint32_t* apState);
public:
    void Deallocate(void* apMem, bool abAligned);
    static __forceinline MemoryManager* GetSingleton();
};

extern "C" char DAT_1438cc980[];
extern "C" uint32_t DAT_1438cce00;

__forceinline MemoryManager* MemoryManager::GetSingleton() {
    if (DAT_1438cce00 != 2) {
        UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    return reinterpret_cast<MemoryManager*>(DAT_1438cc980);
}

namespace BSTLocklessQueue {

template <class T, uint32_t SIZE, uint32_t UNKNOWN>
class PtrMultiProdCons {
public:
    uint8_t unk00[((SIZE * 8 + 0x7f) & ~0x7f) + 0x200];
    T* Next();
    void Add(T* apData);
};

} // namespace BSTLocklessQueue

class BSTObjectArenaHeapAlloc {
public:
    void Deallocate(void* apMem) const;
};

template <class T, uint32_t PAGE_SIZE = 256>
class BSTObjectArena : public BSTObjectArenaHeapAlloc {
public:
    struct Page {
        T aData[PAGE_SIZE];
        Page* pNext;
    };

    Page* pFirstPage;
    Page** ppLastPageNext;
    Page* pLastPage;
    uint64_t unk18;
    T* pEnd;
    T* pCur;
    uint32_t uiCount;

    __forceinline void PopFront() {
        pCur->~T();
        Page* pPage = pFirstPage;
        pCur++;
        if (pCur >= &pPage->aData[PAGE_SIZE]) {
            Page* pNext = pPage->pNext;
            if (pPage == pLastPage) {
                pEnd = 0;
                pCur = 0;
                ppLastPageNext = &pFirstPage;
                pLastPage = 0;
            } else {
                pCur = pNext->aData;
            }
            Deallocate(pPage);
            pFirstPage = pNext;
        }
        --uiCount;
    }
};

template <class T, uint32_t N>
class QueueWithOverflow {
public:
    uint8_t m_aStorage[(sizeof(T) * N + 0x7f) & ~0x7f];
    BSTLocklessQueue::PtrMultiProdCons<T, N * 2, 0> m_kQueue;
    BSTLocklessQueue::PtrMultiProdCons<T, N * 2, 0> m_kFree;
    BSSpinLock m_kLock;
    BSTObjectArena<T, 256> m_kOverflow;

    bool Pop(T& arOut);
};

class BipedAnim {
public:
    volatile long iRefCount;
    ~BipedAnim();
    static __forceinline void operator delete(void* p) { MemoryManager::GetSingleton()->Deallocate(p, false); }
};
struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class P = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* pObject;
    __forceinline BSTSmartPointer() : pObject(0) {}
    __forceinline ~BSTSmartPointer() {
        T* p = pObject;
        if (p) {
            if (_InterlockedDecrement(&p->iRefCount) == 0) {
                delete p;
            }
        }
    }
    const BSTSmartPointer& operator=(const BSTSmartPointer& o);
    __forceinline BSTSmartPointer& operator=(T* p) {
        if (pObject != p) {
            T* old = pObject;
            pObject = p;
            if (old) {
                if (_InterlockedDecrement(&old->iRefCount) == 0) {
                    delete old;
                }
            }
        }
        return *this;
    }
};

typedef QueueWithOverflow<BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>, 64> TargetQueue;

// src: PC_PDB_2019 0x140d31b90
template <>
bool TargetQueue::Pop(BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>& arOut)
{
    bool bPopped = false;
    BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>* pItem = m_kQueue.Next();
    if (pItem) {
        arOut = *pItem;
        *pItem = 0;
        m_kFree.Add(pItem);
        bPopped = true;
    } else {
        BSAutoLock<BSSpinLock> lock(m_kLock);
        if (m_kOverflow.uiCount != 0) {
            arOut = *m_kOverflow.pCur;
            m_kOverflow.PopFront();
            bPopped = true;
        }
    }
    return bPopped;
}
}   // namespace f4m_140d31b90

// @f4 0x140d31d30
// QueueWithOverflow<NiPointer<BSCloneReserver>,64>::Pop   ideferreddeleter.h:294
namespace f4m_140d31d40 {
class MemoryManager {
protected:
    static void UpdateInitState(char* apMem, uint32_t* apState);
public:
    void Deallocate(void* apMem, bool abAligned);
    static __forceinline MemoryManager* GetSingleton();
};

extern "C" char DAT_1438cc980[];
extern "C" uint32_t DAT_1438cce00;

__forceinline MemoryManager* MemoryManager::GetSingleton() {
    if (DAT_1438cce00 != 2) {
        UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    return reinterpret_cast<MemoryManager*>(DAT_1438cc980);
}

namespace BSTLocklessQueue {

template <class T, uint32_t SIZE, uint32_t UNKNOWN>
class PtrMultiProdCons {
public:
    uint8_t unk00[((SIZE * 8 + 0x7f) & ~0x7f) + 0x200];
    T* Next();
    void Add(T* apData);
};

} // namespace BSTLocklessQueue

class BSTObjectArenaHeapAlloc {
public:
    void Deallocate(void* apMem) const;
};

template <class T, uint32_t PAGE_SIZE = 256>
class BSTObjectArena : public BSTObjectArenaHeapAlloc {
public:
    struct Page {
        T aData[PAGE_SIZE];
        Page* pNext;
    };

    Page* pFirstPage;
    Page** ppLastPageNext;
    Page* pLastPage;
    uint64_t unk18;
    T* pEnd;
    T* pCur;
    uint32_t uiCount;

    __forceinline void PopFront() {
        pCur->~T();
        Page* pPage = pFirstPage;
        pCur++;
        if (pCur >= &pPage->aData[PAGE_SIZE]) {
            Page* pNext = pPage->pNext;
            if (pPage == pLastPage) {
                pEnd = 0;
                pCur = 0;
                ppLastPageNext = &pFirstPage;
                pLastPage = 0;
            } else {
                pCur = pNext->aData;
            }
            Deallocate(pPage);
            pFirstPage = pNext;
        }
        --uiCount;
    }
};

template <class T, uint32_t N>
class QueueWithOverflow {
public:
    uint8_t m_aStorage[(sizeof(T) * N + 0x7f) & ~0x7f];
    BSTLocklessQueue::PtrMultiProdCons<T, N * 2, 0> m_kQueue;
    BSTLocklessQueue::PtrMultiProdCons<T, N * 2, 0> m_kFree;
    BSSpinLock m_kLock;
    BSTObjectArena<T, 256> m_kOverflow;

    bool Pop(T& arOut);
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
};

template <class T>
class NiPointer {
public:
    T* m_pObject;
    __forceinline NiPointer() : m_pObject(0) {}
    __forceinline ~NiPointer() {
        T* p = m_pObject;
        if (p) {
            long c = _InterlockedExchangeAdd(&p->m_uiRefCount, -1) - 1;
            if (c == 0) {
                p->DeleteThis();
            }
        }
    }
    __forceinline NiPointer& operator=(T* p) {
        if (m_pObject != p) {
            T* old = m_pObject;
            if (p) {
                _InterlockedIncrement(&p->m_uiRefCount);
            }
            m_pObject = p;
            if (old) {
                long c = _InterlockedExchangeAdd(&old->m_uiRefCount, -1) - 1;
                if (c == 0) {
                    old->DeleteThis();
                }
            }
        }
        return *this;
    }
    __forceinline NiPointer& operator=(const NiPointer& o) {
        T* old = m_pObject;
        T* p = o.m_pObject;
        if (old != p) {
            if (p) {
                _InterlockedIncrement(&p->m_uiRefCount);
            }
            m_pObject = p;
            if (old) {
                long c = _InterlockedExchangeAdd(&old->m_uiRefCount, -1) - 1;
                if (c == 0) {
                    old->DeleteThis();
                }
            }
        }
        return *this;
    }
};
class BSCloneReserver : public NiRefObject {};

typedef QueueWithOverflow<NiPointer<BSCloneReserver>, 64> TargetQueue;

// src: PC_PDB_2019 0x140d31d40
template <>
bool TargetQueue::Pop(NiPointer<BSCloneReserver>& arOut)
{
    bool bPopped = false;
    NiPointer<BSCloneReserver>* pItem = m_kQueue.Next();
    if (pItem) {
        arOut = *pItem;
        *pItem = 0;
        m_kFree.Add(pItem);
        bPopped = true;
    } else {
        BSAutoLock<BSSpinLock> lock(m_kLock);
        if (m_kOverflow.uiCount != 0) {
            arOut = *m_kOverflow.pCur;
            m_kOverflow.PopFront();
            bPopped = true;
        }
    }
    return bPopped;
}
}   // namespace f4m_140d31d40

// @f4 0x140d31ec0
// QueueWithOverflow<NiPointer<BSTempEffect>,16>::Pop   ideferreddeleter.h:294
namespace f4m_140d31ed0 {
class MemoryManager {
protected:
    static void UpdateInitState(char* apMem, uint32_t* apState);
public:
    void Deallocate(void* apMem, bool abAligned);
    static __forceinline MemoryManager* GetSingleton();
};

extern "C" char DAT_1438cc980[];
extern "C" uint32_t DAT_1438cce00;

__forceinline MemoryManager* MemoryManager::GetSingleton() {
    if (DAT_1438cce00 != 2) {
        UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    return reinterpret_cast<MemoryManager*>(DAT_1438cc980);
}

namespace BSTLocklessQueue {

template <class T, uint32_t SIZE, uint32_t UNKNOWN>
class PtrMultiProdCons {
public:
    uint8_t unk00[((SIZE * 8 + 0x7f) & ~0x7f) + 0x200];
    T* Next();
    void Add(T* apData);
};

} // namespace BSTLocklessQueue

class BSTObjectArenaHeapAlloc {
public:
    void Deallocate(void* apMem) const;
};

template <class T, uint32_t PAGE_SIZE = 256>
class BSTObjectArena : public BSTObjectArenaHeapAlloc {
public:
    struct Page {
        T aData[PAGE_SIZE];
        Page* pNext;
    };

    Page* pFirstPage;
    Page** ppLastPageNext;
    Page* pLastPage;
    uint64_t unk18;
    T* pEnd;
    T* pCur;
    uint32_t uiCount;

    __forceinline void PopFront() {
        pCur->~T();
        Page* pPage = pFirstPage;
        pCur++;
        if (pCur >= &pPage->aData[PAGE_SIZE]) {
            Page* pNext = pPage->pNext;
            if (pPage == pLastPage) {
                pEnd = 0;
                pCur = 0;
                ppLastPageNext = &pFirstPage;
                pLastPage = 0;
            } else {
                pCur = pNext->aData;
            }
            Deallocate(pPage);
            pFirstPage = pNext;
        }
        --uiCount;
    }
};

template <class T, uint32_t N>
class QueueWithOverflow {
public:
    uint8_t m_aStorage[(sizeof(T) * N + 0x7f) & ~0x7f];
    BSTLocklessQueue::PtrMultiProdCons<T, N * 2, 0> m_kQueue;
    BSTLocklessQueue::PtrMultiProdCons<T, N * 2, 0> m_kFree;
    BSSpinLock m_kLock;
    BSTObjectArena<T, 256> m_kOverflow;

    bool Pop(T& arOut);
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
};

template <class T>
class NiPointer {
public:
    T* m_pObject;
    __forceinline NiPointer() : m_pObject(0) {}
    __forceinline ~NiPointer() {
        T* p = m_pObject;
        if (p) {
            long c = _InterlockedExchangeAdd(&p->m_uiRefCount, -1) - 1;
            if (c == 0) {
                p->DeleteThis();
            }
        }
    }
    __forceinline NiPointer& operator=(T* p) {
        if (m_pObject != p) {
            T* old = m_pObject;
            if (p) {
                _InterlockedIncrement(&p->m_uiRefCount);
            }
            m_pObject = p;
            if (old) {
                long c = _InterlockedExchangeAdd(&old->m_uiRefCount, -1) - 1;
                if (c == 0) {
                    old->DeleteThis();
                }
            }
        }
        return *this;
    }
    __forceinline NiPointer& operator=(const NiPointer& o) {
        T* old = m_pObject;
        T* p = o.m_pObject;
        if (old != p) {
            if (p) {
                _InterlockedIncrement(&p->m_uiRefCount);
            }
            m_pObject = p;
            if (old) {
                long c = _InterlockedExchangeAdd(&old->m_uiRefCount, -1) - 1;
                if (c == 0) {
                    old->DeleteThis();
                }
            }
        }
        return *this;
    }
};
class BSTempEffect : public NiRefObject {};

typedef QueueWithOverflow<NiPointer<BSTempEffect>, 16> TargetQueue;

// src: PC_PDB_2019 0x140d31ed0
template <>
bool TargetQueue::Pop(NiPointer<BSTempEffect>& arOut)
{
    bool bPopped = false;
    NiPointer<BSTempEffect>* pItem = m_kQueue.Next();
    if (pItem) {
        arOut = *pItem;
        *pItem = 0;
        m_kFree.Add(pItem);
        bPopped = true;
    } else {
        BSAutoLock<BSSpinLock> lock(m_kLock);
        if (m_kOverflow.uiCount != 0) {
            arOut = *m_kOverflow.pCur;
            m_kOverflow.PopFront();
            bPopped = true;
        }
    }
    return bPopped;
}
}   // namespace f4m_140d31ed0

// @f4 0x140d32050
// QueueWithOverflow<NiPointer<BSTempEffect>,2048>::Pop   ideferreddeleter.h:294
namespace f4m_140d32060 {
class MemoryManager {
protected:
    static void UpdateInitState(char* apMem, uint32_t* apState);
public:
    void Deallocate(void* apMem, bool abAligned);
    static __forceinline MemoryManager* GetSingleton();
};

extern "C" char DAT_1438cc980[];
extern "C" uint32_t DAT_1438cce00;

__forceinline MemoryManager* MemoryManager::GetSingleton() {
    if (DAT_1438cce00 != 2) {
        UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    return reinterpret_cast<MemoryManager*>(DAT_1438cc980);
}

namespace BSTLocklessQueue {

template <class T, uint32_t SIZE, uint32_t UNKNOWN>
class PtrMultiProdCons {
public:
    uint8_t unk00[((SIZE * 8 + 0x7f) & ~0x7f) + 0x200];
    T* Next();
    void Add(T* apData);
};

} // namespace BSTLocklessQueue

class BSTObjectArenaHeapAlloc {
public:
    void Deallocate(void* apMem) const;
};

template <class T, uint32_t PAGE_SIZE = 256>
class BSTObjectArena : public BSTObjectArenaHeapAlloc {
public:
    struct Page {
        T aData[PAGE_SIZE];
        Page* pNext;
    };

    Page* pFirstPage;
    Page** ppLastPageNext;
    Page* pLastPage;
    uint64_t unk18;
    T* pEnd;
    T* pCur;
    uint32_t uiCount;

    __forceinline void PopFront() {
        pCur->~T();
        Page* pPage = pFirstPage;
        pCur++;
        if (pCur >= &pPage->aData[PAGE_SIZE]) {
            Page* pNext = pPage->pNext;
            if (pPage == pLastPage) {
                pEnd = 0;
                pCur = 0;
                ppLastPageNext = &pFirstPage;
                pLastPage = 0;
            } else {
                pCur = pNext->aData;
            }
            Deallocate(pPage);
            pFirstPage = pNext;
        }
        --uiCount;
    }
};

template <class T, uint32_t N>
class QueueWithOverflow {
public:
    uint8_t m_aStorage[(sizeof(T) * N + 0x7f) & ~0x7f];
    BSTLocklessQueue::PtrMultiProdCons<T, N * 2, 0> m_kQueue;
    BSTLocklessQueue::PtrMultiProdCons<T, N * 2, 0> m_kFree;
    BSSpinLock m_kLock;
    BSTObjectArena<T, 256> m_kOverflow;

    bool Pop(T& arOut);
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
};

template <class T>
class NiPointer {
public:
    T* m_pObject;
    __forceinline NiPointer() : m_pObject(0) {}
    __forceinline ~NiPointer() {
        T* p = m_pObject;
        if (p) {
            long c = _InterlockedExchangeAdd(&p->m_uiRefCount, -1) - 1;
            if (c == 0) {
                p->DeleteThis();
            }
        }
    }
    __forceinline NiPointer& operator=(T* p) {
        if (m_pObject != p) {
            T* old = m_pObject;
            if (p) {
                _InterlockedIncrement(&p->m_uiRefCount);
            }
            m_pObject = p;
            if (old) {
                long c = _InterlockedExchangeAdd(&old->m_uiRefCount, -1) - 1;
                if (c == 0) {
                    old->DeleteThis();
                }
            }
        }
        return *this;
    }
    __forceinline NiPointer& operator=(const NiPointer& o) {
        T* old = m_pObject;
        T* p = o.m_pObject;
        if (old != p) {
            if (p) {
                _InterlockedIncrement(&p->m_uiRefCount);
            }
            m_pObject = p;
            if (old) {
                long c = _InterlockedExchangeAdd(&old->m_uiRefCount, -1) - 1;
                if (c == 0) {
                    old->DeleteThis();
                }
            }
        }
        return *this;
    }
};
class BSTempEffect : public NiRefObject {};

typedef QueueWithOverflow<NiPointer<BSTempEffect>, 2048> TargetQueue;

// src: PC_PDB_2019 0x140d32060
template <>
bool TargetQueue::Pop(NiPointer<BSTempEffect>& arOut)
{
    bool bPopped = false;
    NiPointer<BSTempEffect>* pItem = m_kQueue.Next();
    if (pItem) {
        arOut = *pItem;
        *pItem = 0;
        m_kFree.Add(pItem);
        bPopped = true;
    } else {
        BSAutoLock<BSSpinLock> lock(m_kLock);
        if (m_kOverflow.uiCount != 0) {
            arOut = *m_kOverflow.pCur;
            m_kOverflow.PopFront();
            bPopped = true;
        }
    }
    return bPopped;
}
}   // namespace f4m_140d32060

// @f4 0x140d321e0
// QueueWithOverflow<NiPointer<NiAVObject>,64>::Pop   ideferreddeleter.h:294
namespace f4m_140d321f0 {
class MemoryManager {
protected:
    static void UpdateInitState(char* apMem, uint32_t* apState);
public:
    void Deallocate(void* apMem, bool abAligned);
    static __forceinline MemoryManager* GetSingleton();
};

extern "C" char DAT_1438cc980[];
extern "C" uint32_t DAT_1438cce00;

__forceinline MemoryManager* MemoryManager::GetSingleton() {
    if (DAT_1438cce00 != 2) {
        UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    return reinterpret_cast<MemoryManager*>(DAT_1438cc980);
}

namespace BSTLocklessQueue {

template <class T, uint32_t SIZE, uint32_t UNKNOWN>
class PtrMultiProdCons {
public:
    uint8_t unk00[((SIZE * 8 + 0x7f) & ~0x7f) + 0x200];
    T* Next();
    void Add(T* apData);
};

} // namespace BSTLocklessQueue

class BSTObjectArenaHeapAlloc {
public:
    void Deallocate(void* apMem) const;
};

template <class T, uint32_t PAGE_SIZE = 256>
class BSTObjectArena : public BSTObjectArenaHeapAlloc {
public:
    struct Page {
        T aData[PAGE_SIZE];
        Page* pNext;
    };

    Page* pFirstPage;
    Page** ppLastPageNext;
    Page* pLastPage;
    uint64_t unk18;
    T* pEnd;
    T* pCur;
    uint32_t uiCount;

    __forceinline void PopFront() {
        pCur->~T();
        Page* pPage = pFirstPage;
        pCur++;
        if (pCur >= &pPage->aData[PAGE_SIZE]) {
            Page* pNext = pPage->pNext;
            if (pPage == pLastPage) {
                pEnd = 0;
                pCur = 0;
                ppLastPageNext = &pFirstPage;
                pLastPage = 0;
            } else {
                pCur = pNext->aData;
            }
            Deallocate(pPage);
            pFirstPage = pNext;
        }
        --uiCount;
    }
};

template <class T, uint32_t N>
class QueueWithOverflow {
public:
    uint8_t m_aStorage[(sizeof(T) * N + 0x7f) & ~0x7f];
    BSTLocklessQueue::PtrMultiProdCons<T, N * 2, 0> m_kQueue;
    BSTLocklessQueue::PtrMultiProdCons<T, N * 2, 0> m_kFree;
    BSSpinLock m_kLock;
    BSTObjectArena<T, 256> m_kOverflow;

    bool Pop(T& arOut);
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
};

template <class T>
class NiPointer {
public:
    T* m_pObject;
    __forceinline NiPointer() : m_pObject(0) {}
    __forceinline ~NiPointer() {
        T* p = m_pObject;
        if (p) {
            long c = _InterlockedExchangeAdd(&p->m_uiRefCount, -1) - 1;
            if (c == 0) {
                p->DeleteThis();
            }
        }
    }
    __forceinline NiPointer& operator=(T* p) {
        if (m_pObject != p) {
            T* old = m_pObject;
            if (p) {
                _InterlockedIncrement(&p->m_uiRefCount);
            }
            m_pObject = p;
            if (old) {
                long c = _InterlockedExchangeAdd(&old->m_uiRefCount, -1) - 1;
                if (c == 0) {
                    old->DeleteThis();
                }
            }
        }
        return *this;
    }
    __forceinline NiPointer& operator=(const NiPointer& o) {
        T* old = m_pObject;
        T* p = o.m_pObject;
        if (old != p) {
            if (p) {
                _InterlockedIncrement(&p->m_uiRefCount);
            }
            m_pObject = p;
            if (old) {
                long c = _InterlockedExchangeAdd(&old->m_uiRefCount, -1) - 1;
                if (c == 0) {
                    old->DeleteThis();
                }
            }
        }
        return *this;
    }
};
class NiAVObject : public NiRefObject {};

typedef QueueWithOverflow<NiPointer<NiAVObject>, 64> TargetQueue;

// src: PC_PDB_2019 0x140d321f0
template <>
bool TargetQueue::Pop(NiPointer<NiAVObject>& arOut)
{
    bool bPopped = false;
    NiPointer<NiAVObject>* pItem = m_kQueue.Next();
    if (pItem) {
        arOut = *pItem;
        *pItem = 0;
        m_kFree.Add(pItem);
        bPopped = true;
    } else {
        BSAutoLock<BSSpinLock> lock(m_kLock);
        if (m_kOverflow.uiCount != 0) {
            arOut = *m_kOverflow.pCur;
            m_kOverflow.PopFront();
            bPopped = true;
        }
    }
    return bPopped;
}
}   // namespace f4m_140d321f0

// @f4 0x140d32370
// QueueWithOverflow<NiPointer<QueuedFile>,64>::Pop   ideferreddeleter.h:294
namespace f4m_140d32380 {
class MemoryManager {
protected:
    static void UpdateInitState(char* apMem, uint32_t* apState);
public:
    void Deallocate(void* apMem, bool abAligned);
    static __forceinline MemoryManager* GetSingleton();
};

extern "C" char DAT_1438cc980[];
extern "C" uint32_t DAT_1438cce00;

__forceinline MemoryManager* MemoryManager::GetSingleton() {
    if (DAT_1438cce00 != 2) {
        UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    return reinterpret_cast<MemoryManager*>(DAT_1438cc980);
}

namespace BSTLocklessQueue {

template <class T, uint32_t SIZE, uint32_t UNKNOWN>
class PtrMultiProdCons {
public:
    uint8_t unk00[((SIZE * 8 + 0x7f) & ~0x7f) + 0x200];
    T* Next();
    void Add(T* apData);
};

} // namespace BSTLocklessQueue

class BSTObjectArenaHeapAlloc {
public:
    void Deallocate(void* apMem) const;
};

template <class T, uint32_t PAGE_SIZE = 256>
class BSTObjectArena : public BSTObjectArenaHeapAlloc {
public:
    struct Page {
        T aData[PAGE_SIZE];
        Page* pNext;
    };

    Page* pFirstPage;
    Page** ppLastPageNext;
    Page* pLastPage;
    uint64_t unk18;
    T* pEnd;
    T* pCur;
    uint32_t uiCount;

    __forceinline void PopFront() {
        pCur->~T();
        Page* pPage = pFirstPage;
        pCur++;
        if (pCur >= &pPage->aData[PAGE_SIZE]) {
            Page* pNext = pPage->pNext;
            if (pPage == pLastPage) {
                pEnd = 0;
                pCur = 0;
                ppLastPageNext = &pFirstPage;
                pLastPage = 0;
            } else {
                pCur = pNext->aData;
            }
            Deallocate(pPage);
            pFirstPage = pNext;
        }
        --uiCount;
    }
};

template <class T, uint32_t N>
class QueueWithOverflow {
public:
    uint8_t m_aStorage[(sizeof(T) * N + 0x7f) & ~0x7f];
    BSTLocklessQueue::PtrMultiProdCons<T, N * 2, 0> m_kQueue;
    BSTLocklessQueue::PtrMultiProdCons<T, N * 2, 0> m_kFree;
    BSSpinLock m_kLock;
    BSTObjectArena<T, 256> m_kOverflow;

    bool Pop(T& arOut);
};

class NiRefObjectVDel {
public:
    virtual ~NiRefObjectVDel();
    uint8_t unk08[0x28];
    volatile long m_uiRefCount;
};

template <class T>
class NiPointer {
public:
    T* m_pObject;
    __forceinline NiPointer() : m_pObject(0) {}
    __forceinline ~NiPointer() {
        T* p = m_pObject;
        if (p) {
            long c = _InterlockedExchangeAdd(&p->m_uiRefCount, -1) - 1;
            if (c == 0) {
                delete p;
            }
        }
    }
    __forceinline NiPointer& operator=(T* p) {
        if (m_pObject != p) {
            T* old = m_pObject;
            if (p) {
                _InterlockedIncrement(&p->m_uiRefCount);
            }
            m_pObject = p;
            if (old) {
                long c = _InterlockedExchangeAdd(&old->m_uiRefCount, -1) - 1;
                if (c == 0) {
                    delete old;
                }
            }
        }
        return *this;
    }
    __forceinline NiPointer& operator=(const NiPointer& o) {
        T* old = m_pObject;
        T* p = o.m_pObject;
        if (old != p) {
            if (p) {
                _InterlockedIncrement(&p->m_uiRefCount);
            }
            m_pObject = p;
            if (old) {
                long c = _InterlockedExchangeAdd(&old->m_uiRefCount, -1) - 1;
                if (c == 0) {
                    delete old;
                }
            }
        }
        return *this;
    }
};
class QueuedFile : public NiRefObjectVDel {};

typedef QueueWithOverflow<NiPointer<QueuedFile>, 64> TargetQueue;

// src: PC_PDB_2019 0x140d32380
template <>
bool TargetQueue::Pop(NiPointer<QueuedFile>& arOut)
{
    bool bPopped = false;
    NiPointer<QueuedFile>* pItem = m_kQueue.Next();
    if (pItem) {
        arOut = *pItem;
        *pItem = 0;
        m_kFree.Add(pItem);
        bPopped = true;
    } else {
        BSAutoLock<BSSpinLock> lock(m_kLock);
        if (m_kOverflow.uiCount != 0) {
            arOut = *m_kOverflow.pCur;
            m_kOverflow.PopFront();
            bPopped = true;
        }
    }
    return bPopped;
}
}   // namespace f4m_140d32380

// @f4 0x140d32600
// `anonymous namespace'::ProcessQueuePolicyBase<`anonymous namespace'::TempEffectQueuePolicy>::PopProcessedItem   deferreddeleter.cpp:69
namespace f4m_140d32610 {
// The engine's reference-counted base: a private stand-in.
// src: PDB 1.10.155 (class name, member names)
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    uint32_t IncRefCount() { return _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    uint32_t DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount));
        if (newRefCount == 0)
        {
            DeleteThis();
        }
        return newRefCount;
    }

    uint32_t m_uiRefCount;
};

// The engine's counted pointer: a private stand-in.
// src: PDB 1.10.155 (class name, member name)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(NULL) {}
    NiPointer(const NiPointer& other) : m_pObject(other.m_pObject)
    {
        if (m_pObject)
        {
            m_pObject->IncRefCount();
        }
    }
    ~NiPointer()
    {
        if (m_pObject)
        {
            m_pObject->DecRefCount();
        }
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// Private stand-ins with the members this function uses.
// src: PDB 1.10.155 (class names, member names, enumerators)
class NiObject : public NiRefObject
{
};

class BSTempEffect : public NiObject
{
};

enum ProcessResult
{
    Success = 0,
    Discard = 1,
    EmptyQueue = 2,
};

template <class T, unsigned int N>
class QueueWithOverflow
{
public:
    // src: PC_PDB_2019 0x140d32060
    bool Pop(T& aItem);
};

namespace
{
    struct TempEffectQueuePolicy;

    template <class Policy>
    class ProcessQueuePolicyBase
    {
    public:
        ProcessResult PopProcessedItem(NiPointer<BSTempEffect>& aItem);

        virtual bool ProcessItemImpl(const NiPointer<BSTempEffect>&, NiPointer<BSTempEffect>&) const = 0;

        uint8_t unknown008[0x78];
        QueueWithOverflow<NiPointer<BSTempEffect>, 2048> ItemQueue;
    };

    // src: PDB 1.10.155 0x140d32610 (function name, parameter and local names)
    template <class Policy>
    ProcessResult ProcessQueuePolicyBase<Policy>::PopProcessedItem(NiPointer<BSTempEffect>& aItem)
    {
        NiPointer<BSTempEffect> topItem;
        ProcessResult result = EmptyQueue;
        if (ItemQueue.Pop(topItem))
        {
            result = ProcessItemImpl(topItem, aItem) ? Success : Discard;
        }
        return result;
    }

    template ProcessResult ProcessQueuePolicyBase<TempEffectQueuePolicy>::PopProcessedItem(NiPointer<BSTempEffect>&);
}
}   // namespace f4m_140d32610

// @f4 0x140d32720
// CleanupQueue<`anonymous namespace'::MovieResourceQueuePolicy,A0x7edbdb15::MovieResourceCleanupPolicy,DoNothingProcessPolicy,A0x7edbdb15::QueuePostCleanupPolicy>::PostCleanup   ideferreddeleter.h:610
namespace f4m_140d32730 {
extern __declspec(thread) int etMemContextS;

extern "C" __declspec(dllimport) uint32_t __stdcall GetCurrentThreadId(void);
extern "C" __declspec(dllimport) void __stdcall Sleep(uint32_t);

struct MovieResource
{
    void* pTextureSet;
    uint32_t uiQueueFrame;
};

struct Container
{
};

struct Object
{
};

struct ContextScope
{
    int saved;
    ContextScope(int c) : saved(etMemContextS)
    {
        etMemContextS = c;
    }
    ~ContextScope()
    {
        etMemContextS = saved;
    }
};

uint8_t QueueWithOverflow_Pop_2(int64_t, MovieResource*);
MovieResource* BSTLocklessQueue_PtrMultiProdCons_Next(void*);
void BSTLocklessQueue_PtrMultiProdCons_Add(void*, MovieResource*);
Object* BSTObjectArenaHeapAlloc_Allocate(Container*, uint32_t);

void CleanupQueue_PostCleanup(int64_t a0)
{
    ContextScope scope(0x46);
    MovieResource item;
    item.pTextureSet = 0;
    item.uiQueueFrame = 0;

    if (QueueWithOverflow_Pop_2(a0 + 0x700, &item) != 0)
    {
        do
        {
            MovieResource* slot = BSTLocklessQueue_PtrMultiProdCons_Next((uint8_t*)a0 + 0x380);
            if (slot != 0)
            {
                *slot = item;
                BSTLocklessQueue_PtrMultiProdCons_Add((uint8_t*)a0 + 0x100, slot);
            }
            else
            {
                BSSpinLock* lock = (BSSpinLock*)((uint8_t*)a0 + 0x600);
                uint32_t threadId = GetCurrentThreadId();

                if (lock->owningThread == threadId)
                {
                    _InterlockedIncrement((long*)&lock->lockCount);
                }
                else
                {
                    uint32_t spin = 0;
                    while (_InterlockedCompareExchange((long*)&lock->lockCount, 1, 0) != 0)
                    {
                        if (spin < 0x2710)
                        {
                            ++spin;
                            Sleep(0);
                        }
                        else
                        {
                            Sleep(1);
                        }
                    }
                    lock->owningThread = threadId;
                    _mm_mfence();
                }

                struct { uint8_t* rz_v; } arena = { (uint8_t*)a0 + 0x608 };
                uint8_t* block = *(uint8_t**)(arena.rz_v + 0x10);
                if (block == 0 || *(uint8_t**)(arena.rz_v + 0x20) == block + 0x1000)
                {
                    uint8_t* page = *(uint8_t**)(arena.rz_v + 0x18);
                    if (page != 0)
                    {
                        *(uint8_t**)(arena.rz_v + 0x18) = *(uint8_t**)(page + 0x1000);
                    }
                    else
                    {
                        page = (uint8_t*)BSTObjectArenaHeapAlloc_Allocate((Container*)arena.rz_v, 0x1008);
                    }

                    uint8_t* fresh;
                    if (page != 0)
                    {
                        uint8_t** next = (uint8_t**)(page + 0x1000);
                        *next = 0;
                        **(uint8_t***)(arena.rz_v + 8) = page;
                        *(uint8_t***)(arena.rz_v + 8) = next;
                        fresh = page;
                    }
                    else
                    {
                        fresh = 0;
                    }

                    *(uint8_t**)(arena.rz_v + 0x10) = fresh;
                    *(uint8_t**)(arena.rz_v + 0x20) = fresh;
                    if (*(uint8_t**)(arena.rz_v + 0x28) == 0)
                        *(uint8_t**)(arena.rz_v + 0x28) = fresh;
                }

                uint8_t* entry = *(uint8_t**)(arena.rz_v + 0x20);
                ++*(uint32_t*)(arena.rz_v + 0x30);
                *(uint8_t**)(arena.rz_v + 0x20) = entry + 0x10;
                if (entry != 0)
                    *(MovieResource*)entry = item;

                lock->Unlock();
            }
        } while (QueueWithOverflow_Pop_2(a0 + 0x700, &item) != 0);
    }
}
}   // namespace f4m_140d32730

// @f4 0x140d32970
// CleanupQueue<`anonymous namespace'::ReferenceQueuePolicy,A0x7edbdb15::ReferenceHandleCleanupPolicy,A0x7edbdb15::ReferenceHandleProcessPolicy,A0x7edbdb15::QueuePostCleanupPolicy>::PostCleanup   ideferreddeleter.h:610
namespace f4m_140d32980 {
extern __declspec(thread) int etMemContextS;

extern "C" __declspec(dllimport) uint32_t __stdcall GetCurrentThreadId(void);
extern "C" __declspec(dllimport) void __stdcall Sleep(uint32_t);

class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ReferenceHandle;

struct ContextScope
{
    int saved;
    ContextScope(int c) : saved(etMemContextS)
    {
        etMemContextS = c;
    }
    ~ContextScope()
    {
        etMemContextS = saved;
    }
};

uint8_t QueueWithOverflow_Pop_3(int64_t, ReferenceHandle*);
ReferenceHandle* BSTLocklessQueue_PtrMultiProdCons_Next_2(void*);
void BSTLocklessQueue_PtrMultiProdCons_Add_2(void*, ReferenceHandle*);
void* BSTObjectArenaHeapAlloc_Allocate(void*, uint32_t);

// src: PC_PDB_2019 0x140d32980
class ReferenceCleanupQueue { public: void PostCleanup(); };
void ReferenceCleanupQueue::PostCleanup()
{
    int64_t a0 = (int64_t)this;
    ContextScope scope(0x56);
    ReferenceHandle item;
    item.iBits = 0;

    if (QueueWithOverflow_Pop_3(a0 + 0x13380, &item) != 0)
    {
        do
        {
            ReferenceHandle* slot = BSTLocklessQueue_PtrMultiProdCons_Next_2((uint8_t*)a0 + 0x780);
            if (slot != 0)
            {
                *slot = item;
                BSTLocklessQueue_PtrMultiProdCons_Add_2((uint8_t*)a0 + 0x180, slot);
            }
            else
            {
                BSSpinLock* lock = (BSSpinLock*)((uint8_t*)a0 + 0xD80);
                uint32_t threadId = GetCurrentThreadId();

                if (lock->owningThread == threadId)
                {
                    _InterlockedIncrement((long*)&lock->lockCount);
                }
                else
                {
                    uint32_t spin = 0;
                    while (_InterlockedCompareExchange((long*)&lock->lockCount, 1, 0) != 0)
                    {
                        if (spin < 0x2710)
                        {
                            ++spin;
                            Sleep(0);
                        }
                        else
                        {
                            Sleep(1);
                        }
                    }
                    lock->owningThread = threadId;
                    _mm_mfence();
                }

                struct { uint8_t* rz_v; } arena = { (uint8_t*)a0 + 0xD88 };
                uint8_t* block = *(uint8_t**)(arena.rz_v + 0x10);
                if (block == 0 || *(uint8_t**)(arena.rz_v + 0x20) == block + 0x400)
                {
                    uint8_t* page = *(uint8_t**)(arena.rz_v + 0x18);
                    if (page != 0)
                    {
                        *(uint8_t**)(arena.rz_v + 0x18) = *(uint8_t**)(page + 0x400);
                    }
                    else
                    {
                        page = (uint8_t*)BSTObjectArenaHeapAlloc_Allocate(arena.rz_v, 0x408);
                    }

                    uint8_t* fresh;
                    if (page != 0)
                    {
                        uint8_t** next = (uint8_t**)(page + 0x400);
                        *next = 0;
                        **(uint8_t***)(arena.rz_v + 8) = page;
                        *(uint8_t***)(arena.rz_v + 8) = next;
                        fresh = page;
                    }
                    else
                    {
                        fresh = 0;
                    }

                    *(uint8_t**)(arena.rz_v + 0x10) = fresh;
                    *(uint8_t**)(arena.rz_v + 0x20) = fresh;
                    if (*(uint8_t**)(arena.rz_v + 0x28) == 0)
                        *(uint8_t**)(arena.rz_v + 0x28) = fresh;
                }

                uint8_t* entry = *(uint8_t**)(arena.rz_v + 0x20);
                ++*(uint32_t*)(arena.rz_v + 0x30);
                *(uint8_t**)(arena.rz_v + 0x20) = entry + 4;
                if (entry != 0)
                    *(ReferenceHandle*)entry = item;

                lock->Unlock();
            }
        } while (QueueWithOverflow_Pop_3(a0 + 0x13380, &item) != 0);
    }
}
}   // namespace f4m_140d32980

// @f4 0x140d32b80
// `anonymous namespace'::ReferenceHandleProcessPolicy<`anonymous namespace'::ReferenceQueuePolicy>::ProcessItemImpl   deferreddeleter.cpp:364
namespace f4m_140d32b90 {
// src: PC_PDB_2019 (BSReadWriteLock, 8 bytes)
class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

    unsigned int uiWriterThread;
    unsigned int uiLock;
};

// Scoped read lock.  src: PC_PDB_2019 (BSAutoReadLock)
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    unsigned int uiBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle kHandle;
};

class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

enum EXTRA_DATA_TYPE
{
    EXTRA_REFR_INTERACTION = 0xa9,
};

// src: PC_PDB_2019 (BaseExtraList)
class BaseExtraList
{
public:
    bool HasExtra(unsigned char aucType) const;

    char cData[0x18];
};

// src: PC_PDB_2019 (ExtraDataList: its list at 0x08, its lock at 0x20)
class ExtraDataList
{
public:
    bool HasType(EXTRA_DATA_TYPE aeType) const
    {
        BSAutoReadLock kLock(&kLock_);
        return kExtraData.HasExtra(aeType);
    }

    void* pVTable;
    BaseExtraList kExtraData;               // 0x08
    mutable BSReadWriteLock kLock_;         // 0x20
};

class NiAVObject;
class TESObjectREFR;
class Actor;

// src: PC_PDB_2019 (TESObjectCELL)
class TESObjectCELL
{
public:
    void RemoveAutoWaterFromWaterCollisionManager();
    void RemoveReference(TESObjectREFR* apRef);
};

// src: PC_PDB_2019 (TESObjectREFR, 0x110 bytes: the handle reference count at 0x20, parent cell at 0xb8, extra data
// at 0x100, model state at 0x10a)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    virtual void unresolved_vfunc_074();   // slot 74 (+0x250)
    virtual void unresolved_vfunc_075();   // slot 75 (+0x258)
    virtual void unresolved_vfunc_076();   // slot 76 (+0x260)
    virtual void unresolved_vfunc_077();   // slot 77 (+0x268)
    virtual void unresolved_vfunc_078();   // slot 78 (+0x270)
    virtual void unresolved_vfunc_079();   // slot 79 (+0x278)
    virtual void unresolved_vfunc_080();   // slot 80 (+0x280)
    virtual void unresolved_vfunc_081();   // slot 81 (+0x288)
    virtual void unresolved_vfunc_082();   // slot 82 (+0x290)
    virtual void unresolved_vfunc_083();   // slot 83 (+0x298)
    virtual void unresolved_vfunc_084();   // slot 84 (+0x2a0)
    virtual void unresolved_vfunc_085();   // slot 85 (+0x2a8)
    virtual void unresolved_vfunc_086();   // slot 86 (+0x2b0)
    virtual void unresolved_vfunc_087();   // slot 87 (+0x2b8)
    virtual void unresolved_vfunc_088();   // slot 88 (+0x2c0)
    virtual void unresolved_vfunc_089();   // slot 89 (+0x2c8)
    virtual void unresolved_vfunc_090();   // slot 90 (+0x2d0)
    virtual void unresolved_vfunc_091();   // slot 91 (+0x2d8)
    virtual void unresolved_vfunc_092();   // slot 92 (+0x2e0)
    virtual void unresolved_vfunc_093();   // slot 93 (+0x2e8)
    virtual void unresolved_vfunc_094();   // slot 94 (+0x2f0)
    virtual void unresolved_vfunc_095();   // slot 95 (+0x2f8)
    virtual void unresolved_vfunc_096();   // slot 96 (+0x300)
    virtual void unresolved_vfunc_097();   // slot 97 (+0x308)
    virtual void unresolved_vfunc_098();   // slot 98 (+0x310)
    virtual void unresolved_vfunc_099();   // slot 99 (+0x318)
    virtual void unresolved_vfunc_100();   // slot 100 (+0x320)
    virtual void unresolved_vfunc_101();   // slot 101 (+0x328)
    virtual void unresolved_vfunc_102();   // slot 102 (+0x330)
    virtual void unresolved_vfunc_103();   // slot 103 (+0x338)
    virtual void unresolved_vfunc_104();   // slot 104 (+0x340)
    virtual void unresolved_vfunc_105();   // slot 105 (+0x348)
    virtual void unresolved_vfunc_106();   // slot 106 (+0x350)
    virtual void unresolved_vfunc_107();   // slot 107 (+0x358)
    virtual void unresolved_vfunc_108();   // slot 108 (+0x360)
    virtual void unresolved_vfunc_109();   // slot 109 (+0x368)
    virtual void unresolved_vfunc_110();   // slot 110 (+0x370)
    virtual void unresolved_vfunc_111();   // slot 111 (+0x378)
    virtual void unresolved_vfunc_112();   // slot 112 (+0x380)
    virtual void unresolved_vfunc_113();   // slot 113 (+0x388)
    virtual void unresolved_vfunc_114();   // slot 114 (+0x390)
    virtual void unresolved_vfunc_115();   // slot 115 (+0x398)
    virtual void unresolved_vfunc_116();   // slot 116 (+0x3a0)
    virtual void unresolved_vfunc_117();   // slot 117 (+0x3a8)
    virtual void unresolved_vfunc_118();   // slot 118 (+0x3b0)
    virtual void unresolved_vfunc_119();   // slot 119 (+0x3b8)
    virtual void unresolved_vfunc_120();   // slot 120 (+0x3c0)
    virtual void unresolved_vfunc_121();   // slot 121 (+0x3c8)
    virtual void unresolved_vfunc_122();   // slot 122 (+0x3d0)
    virtual void unresolved_vfunc_123();   // slot 123 (+0x3d8)
    virtual void unresolved_vfunc_124();   // slot 124 (+0x3e0)
    virtual void unresolved_vfunc_125();   // slot 125 (+0x3e8)
    virtual void unresolved_vfunc_126();   // slot 126 (+0x3f0)
    virtual void unresolved_vfunc_127();   // slot 127 (+0x3f8)
    virtual void unresolved_vfunc_128();   // slot 128 (+0x400)
    virtual void unresolved_vfunc_129();   // slot 129 (+0x408)
    virtual void unresolved_vfunc_130();   // slot 130 (+0x410)
    virtual void unresolved_vfunc_131();   // slot 131 (+0x418)
    virtual void unresolved_vfunc_132();   // slot 132 (+0x420)
    virtual void unresolved_vfunc_133();   // slot 133 (+0x428)
    virtual void unresolved_vfunc_134();   // slot 134 (+0x430)
    virtual void unresolved_vfunc_135();   // slot 135 (+0x438)
    virtual void Set3D(NiAVObject* apObject, bool abQueueAttach);   // slot 136 (+0x440)
    virtual void unresolved_vfunc_137();   // slot 137 (+0x448)
    virtual void unresolved_vfunc_138();   // slot 138 (+0x450)
    virtual void unresolved_vfunc_139();   // slot 139 (+0x458)
    virtual NiAVObject* Get3D() const;   // slot 140 (+0x460)
    virtual void unresolved_vfunc_141();   // slot 141 (+0x468)
    virtual void unresolved_vfunc_142();   // slot 142 (+0x470)
    virtual void unresolved_vfunc_143();   // slot 143 (+0x478)
    virtual void unresolved_vfunc_144();   // slot 144 (+0x480)
    virtual void unresolved_vfunc_145();   // slot 145 (+0x488)
    virtual void unresolved_vfunc_146();   // slot 146 (+0x490)
    virtual void unresolved_vfunc_147();   // slot 147 (+0x498)
    virtual void unresolved_vfunc_148();   // slot 148 (+0x4a0)
    virtual void unresolved_vfunc_149();   // slot 149 (+0x4a8)
    virtual void unresolved_vfunc_150();   // slot 150 (+0x4b0)
    virtual void unresolved_vfunc_151();   // slot 151 (+0x4b8)
    virtual void unresolved_vfunc_152();   // slot 152 (+0x4c0)
    virtual void unresolved_vfunc_153();   // slot 153 (+0x4c8)
    virtual void unresolved_vfunc_154();   // slot 154 (+0x4d0)
    virtual void unresolved_vfunc_155();   // slot 155 (+0x4d8)
    virtual void unresolved_vfunc_156();   // slot 156 (+0x4e0)
    virtual void unresolved_vfunc_157();   // slot 157 (+0x4e8)
    virtual void unresolved_vfunc_158();   // slot 158 (+0x4f0)
    virtual void unresolved_vfunc_159();   // slot 159 (+0x4f8)
    virtual void unresolved_vfunc_160();   // slot 160 (+0x500)
    virtual void unresolved_vfunc_161();   // slot 161 (+0x508)
    virtual void unresolved_vfunc_162();   // slot 162 (+0x510)
    virtual void unresolved_vfunc_163();   // slot 163 (+0x518)
    virtual void unresolved_vfunc_164();   // slot 164 (+0x520)
    virtual void unresolved_vfunc_165();   // slot 165 (+0x528)
    virtual void unresolved_vfunc_166();   // slot 166 (+0x530)
    virtual void unresolved_vfunc_167();   // slot 167 (+0x538)
    virtual void unresolved_vfunc_168();   // slot 168 (+0x540)
    virtual void unresolved_vfunc_169();   // slot 169 (+0x548)
    virtual void unresolved_vfunc_170();   // slot 170 (+0x550)
    virtual void unresolved_vfunc_171();   // slot 171 (+0x558)
    virtual void unresolved_vfunc_172();   // slot 172 (+0x560)
    virtual void unresolved_vfunc_173();   // slot 173 (+0x568)
    virtual void unresolved_vfunc_174();   // slot 174 (+0x570)
    virtual void unresolved_vfunc_175();   // slot 175 (+0x578)
    virtual void unresolved_vfunc_176();   // slot 176 (+0x580)
    virtual void unresolved_vfunc_177();   // slot 177 (+0x588)
    virtual void unresolved_vfunc_178();   // slot 178 (+0x590)
    virtual void unresolved_vfunc_179();   // slot 179 (+0x598)
    virtual void unresolved_vfunc_180();   // slot 180 (+0x5a0)
    virtual void unresolved_vfunc_181();   // slot 181 (+0x5a8)
    virtual void unresolved_vfunc_182();   // slot 182 (+0x5b0)
    virtual void unresolved_vfunc_183();   // slot 183 (+0x5b8)
    virtual void unresolved_vfunc_184();   // slot 184 (+0x5c0)
    virtual void unresolved_vfunc_185();   // slot 185 (+0x5c8)
    virtual void unresolved_vfunc_186();   // slot 186 (+0x5d0)
    virtual void unresolved_vfunc_187();   // slot 187 (+0x5d8)
    virtual void unresolved_vfunc_188();   // slot 188 (+0x5e0)
    virtual void unresolved_vfunc_189();   // slot 189 (+0x5e8)
    virtual void unresolved_vfunc_190();   // slot 190 (+0x5f0)
    virtual void SetParentCell(TESObjectCELL* apCell);   // slot 191 (+0x5f8)
    void RemoveParentsFromPersistentChildren();
    void RemoveInventoryChanges();
    BSPointerHandle<TESObjectREFR> GetHandle();

    char cData30[0xb8 - 0x30];
    TESObjectCELL* pParentCell;     // 0xb8
    char cData0C0[0x100 - 0xc0];
    ExtraDataList* pExtraList;      // 0x100
    unsigned short usRefScale;      // 0x108
    unsigned char eModelState;      // 0x10a
};

// src: PC_PDB_2019 (Actor)
class Actor : public TESObjectREFR
{
public:
    virtual void unresolved_vfunc_192();   // slot 192 (+0x600)
    virtual void unresolved_vfunc_193();   // slot 193 (+0x608)
    virtual void unresolved_vfunc_194();   // slot 194 (+0x610)
    virtual void unresolved_vfunc_195();   // slot 195 (+0x618)
    virtual void unresolved_vfunc_196();   // slot 196 (+0x620)
    virtual void unresolved_vfunc_197();   // slot 197 (+0x628)
    virtual void unresolved_vfunc_198();   // slot 198 (+0x630)
    virtual void unresolved_vfunc_199();   // slot 199 (+0x638)
    virtual void unresolved_vfunc_200();   // slot 200 (+0x640)
    virtual void unresolved_vfunc_201();   // slot 201 (+0x648)
    virtual void unresolved_vfunc_202();   // slot 202 (+0x650)
    virtual void unresolved_vfunc_203();   // slot 203 (+0x658)
    virtual void unresolved_vfunc_204();   // slot 204 (+0x660)
    virtual void unresolved_vfunc_205();   // slot 205 (+0x668)
    virtual void unresolved_vfunc_206();   // slot 206 (+0x670)
    virtual void unresolved_vfunc_207();   // slot 207 (+0x678)
    virtual void unresolved_vfunc_208();   // slot 208 (+0x680)
    virtual void unresolved_vfunc_209();   // slot 209 (+0x688)
    virtual void unresolved_vfunc_210();   // slot 210 (+0x690)
    virtual void unresolved_vfunc_211();   // slot 211 (+0x698)
    virtual void unresolved_vfunc_212();   // slot 212 (+0x6a0)
    virtual void unresolved_vfunc_213();   // slot 213 (+0x6a8)
    virtual void unresolved_vfunc_214();   // slot 214 (+0x6b0)
    virtual void unresolved_vfunc_215();   // slot 215 (+0x6b8)
    virtual void unresolved_vfunc_216();   // slot 216 (+0x6c0)
    virtual void unresolved_vfunc_217();   // slot 217 (+0x6c8)
    virtual void unresolved_vfunc_218();   // slot 218 (+0x6d0)
    virtual void unresolved_vfunc_219();   // slot 219 (+0x6d8)
    virtual void unresolved_vfunc_220();   // slot 220 (+0x6e0)
    virtual void unresolved_vfunc_221();   // slot 221 (+0x6e8)
    virtual void unresolved_vfunc_222();   // slot 222 (+0x6f0)
    virtual void unresolved_vfunc_223();   // slot 223 (+0x6f8)
    virtual void unresolved_vfunc_224();   // slot 224 (+0x700)
    virtual void unresolved_vfunc_225();   // slot 225 (+0x708)
    virtual void unresolved_vfunc_226();   // slot 226 (+0x710)
    virtual void unresolved_vfunc_227();   // slot 227 (+0x718)
    virtual void unresolved_vfunc_228();   // slot 228 (+0x720)
    virtual void unresolved_vfunc_229();   // slot 229 (+0x728)
    virtual void unresolved_vfunc_230();   // slot 230 (+0x730)
    virtual void unresolved_vfunc_231();   // slot 231 (+0x738)
    virtual void unresolved_vfunc_232();   // slot 232 (+0x740)
    virtual void unresolved_vfunc_233();   // slot 233 (+0x748)
    virtual void unresolved_vfunc_234();   // slot 234 (+0x750)
    virtual void unresolved_vfunc_235();   // slot 235 (+0x758)
    virtual void unresolved_vfunc_236();   // slot 236 (+0x760)
    virtual void unresolved_vfunc_237();   // slot 237 (+0x768)
    virtual void unresolved_vfunc_238();   // slot 238 (+0x770)
    virtual void unresolved_vfunc_239();   // slot 239 (+0x778)
    virtual void unresolved_vfunc_240();   // slot 240 (+0x780)
    virtual void unresolved_vfunc_241();   // slot 241 (+0x788)
    virtual void unresolved_vfunc_242();   // slot 242 (+0x790)
    virtual void unresolved_vfunc_243();   // slot 243 (+0x798)
    virtual void unresolved_vfunc_244();   // slot 244 (+0x7a0)
    virtual void unresolved_vfunc_245();   // slot 245 (+0x7a8)
    virtual void unresolved_vfunc_246();   // slot 246 (+0x7b0)
    virtual void unresolved_vfunc_247();   // slot 247 (+0x7b8)
    virtual void unresolved_vfunc_248();   // slot 248 (+0x7c0)
    virtual void unresolved_vfunc_249();   // slot 249 (+0x7c8)
    virtual void unresolved_vfunc_250();   // slot 250 (+0x7d0)
    virtual void unresolved_vfunc_251();   // slot 251 (+0x7d8)
    virtual void unresolved_vfunc_252();   // slot 252 (+0x7e0)
    virtual void unresolved_vfunc_253();   // slot 253 (+0x7e8)
    virtual void unresolved_vfunc_254();   // slot 254 (+0x7f0)
    virtual void unresolved_vfunc_255();   // slot 255 (+0x7f8)
    virtual void StopCombat();   // slot 256 (+0x800)
};

// src: PC_PDB_2019 (TESDataHandler: a state flag at 0x100d)
class TESDataHandler
{
public:
    char cData[0x100d];
    bool bStateFlag;        // 0x100d (a state flag; its PDB name is not in the facts)
};

class ProcessLists
{
public:
    void RemoveActorFromTempChangeList(Actor* apActor);
};

// src: PC_PDB_2019 (RefrInteraction)
class RefrInteraction
{
public:
    static void ClearAllInteractions(TESObjectREFR& arRef);
};

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static void Destroy(const BSPointerHandle<T>& aItem);
};

class HandleManager;

__declspec(noalias) bool BSPointerHandleManagerInterface_GetSmartPointer(const BSPointerHandle<TESObjectREFR>& arHandle, NiPointer<TESObjectREFR>& arspRefr) throw();   // BSPointerHandleManagerInterface<TESObjectREFR>::GetSmartPointer
// Not in the shared symbol map under their own names: TESObjectREFR::GetPersistFlagValue and TESObjectREFR::IsLODWater.
bool TESObjectREFR_GetRefPersists(TESObjectREFR* apRef);
bool TESObjectREFR_IsProceduralWater(TESObjectREFR* apRef);

// src: PC_PDB_2019 (ModelLoader)
class ModelLoader
{
public:
    void CancelReference(TESObjectREFR* apRef);
};

extern TESDataHandler* DAT_1458cf080;   // TESDataHandler::pinstanceS
extern ModelLoader* DAT_1458cee90;   // ModelLoader::pinstanceS
extern ProcessLists* DAT_1458cee98;     // ProcessLists::pinstanceS

namespace
{
    struct ReferenceQueuePolicy
    {
    };

    template <class Policy>
    class ReferenceHandleProcessPolicy
    {
    protected:
        virtual bool ProcessItemImpl(const BSPointerHandle<TESObjectREFR>& aItem,
                                     BSPointerHandle<TESObjectREFR>& arProcessedItem) const;
    };

    // Deletes a queued reference (unless it is persistent while the data handler state flag at 0x100d is clear): detaches it
    // from LOD water, its persistent children, its 3D or pending model load, combat, its inventory changes, its
    // interactions and its cell, destroys its handle and hands back the handle it ends up with.
    // src: PC_PDB_2019 0x140d32b90
    template <>
    bool ReferenceHandleProcessPolicy<ReferenceQueuePolicy>::ProcessItemImpl(const BSPointerHandle<TESObjectREFR>& aItem,
                                                                               BSPointerHandle<TESObjectREFR>& arProcessedItem) const
    {
        bool bProcessed;
        NiPointer<TESObjectREFR> spRef;
        BSPointerHandleManagerInterface_GetSmartPointer(aItem, spRef);
        arProcessedItem = aItem;
        if (!spRef || (TESObjectREFR_GetRefPersists(spRef) && DAT_1458cf080 && !DAT_1458cf080->bStateFlag))
        {
            bProcessed = false;
        }
        else
        {
            bProcessed = true;
                if (TESObjectREFR_IsProceduralWater(spRef) && spRef->pParentCell)
                spRef->pParentCell->RemoveAutoWaterFromWaterCollisionManager();
            spRef->RemoveParentsFromPersistentChildren();
            spRef->SetDelete(true);
            if (spRef->Get3D())
                spRef->Set3D(0, true);
            else if (spRef->eModelState == 1)
                DAT_1458cee90->CancelReference(spRef);
            Actor* pActor = spRef->cFormType == 0x41 ? static_cast<Actor*>(static_cast<TESObjectREFR*>(spRef)) : 0;
            if (pActor)
            {
                pActor->StopCombat();
                DAT_1458cee98->RemoveActorFromTempChangeList(pActor);
            }
            spRef->RemoveInventoryChanges();
            if (spRef->pExtraList->HasType(EXTRA_REFR_INTERACTION))
                RefrInteraction::ClearAllInteractions(*spRef);
            if (spRef->pParentCell)
            {
                spRef->pParentCell->RemoveReference(spRef);
                spRef->SetParentCell(0);
            }
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::Destroy(spRef->GetHandle());
            arProcessedItem = spRef->GetHandle();
        }
        return bProcessed;
    }
}
}   // namespace f4m_140d32b90

// @f4 0x140d33270
// CleanupQueue<`anonymous namespace'::Actor3DQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::PumpQueue   ideferreddeleter.h:567
namespace f4m_140d33280 {
// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for its lifetime.  src: reasoned
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// The base of Gamebryo's reference-counted objects.  src: modding community (Buffout 4 PDB)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long refCount;
};

// src: RTTI
class NiAVObject : public NiRefObject {
};

// A counted reference to a Gamebryo object.  src: modding community (Buffout 4 PDB)
template <class T>
class NiPointer {
public:
    NiPointer() : object(0) {}
    ~NiPointer()
    {
        if (object) {
            long count = _InterlockedDecrement(&object->refCount);
            if (count == 0) {
                object->DeleteThis();
            }
        }
    }

    T* object;
};

// QueueWithOverflow<NiPointer<NiAVObject>,64>: a fixed ring of N items that spills into a list.  src: modding community (Buffout 4
// PDB, name)
class Actor3DQueue {
public:
    // QueueWithOverflow<NiPointer<NiAVObject>,64>::Pop  // src: modding community (Buffout 4 PDB)
    bool QueueWithOverflow_Pop(NiPointer<NiAVObject>& item);
};

// CleanupQueue<`anonymous namespace'::Actor3DQueuePolicy, DoNothingCleanupPolicy, DoNothingProcessPolicy, DoNothingPostCleanupPolicy>  src: modding community (Buffout 4 PDB)
class Actor3DCleanupQueue {
public:
    // Takes the next item off the queue and lets it go; returns whether there was one.  src: modding community
    // (Buffout 4 PDB)
    bool CleanNextItem()
    {
        NiPointer<NiAVObject> item;
        return queue.QueueWithOverflow_Pop(item);
    }

    bool PumpQueue();

    uint8_t pad00[0x80];
    Actor3DQueue queue;
};

// Lets the next queued item go in memory context 86; returns whether there was one.  src: modding community (Buffout 4
// PDB)
bool Actor3DCleanupQueue::PumpQueue()
{
    MemoryContextScope context(86);
    return CleanNextItem() ? true : false;
}
}   // namespace f4m_140d33280

// @f4 0x140d332f0
// CleanupQueue<`anonymous namespace'::AnimationQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::PumpQueue   ideferreddeleter.h:567
namespace f4m_140d33300 {
extern __declspec(thread) int32_t etMemContextS;  // allocation context

struct AllocContext
{
	AllocContext(int32_t a_context) : saved(etMemContextS) { etMemContextS = a_context; }
	void Restore() { etMemContextS = saved; }

	int32_t saved;
};

class QueuedItem
{
public:
	virtual void DeletingDestructor(uint32_t a_flags);  // 00

	long refCount;  // 08
};

template <class T>
class BSTSmartPointer
{
public:
	BSTSmartPointer() : ptr(0) {}
	~BSTSmartPointer()
	{
		if (ptr && _InterlockedDecrement(&ptr->refCount) == 0)
			ptr->DeletingDestructor(1);
	}

	T* ptr;
};

struct ItemQueue
{
	bool QueueWithOverflow_Pop_4(BSTSmartPointer<QueuedItem>& a_out);  // try pop
};

// src: RTTI owner (CleanupQueue<AnimationQueuePolicy, ...>, virtual function slot 1) - pops and drops one item
class AnimationCleanupQueue
{
public:
	bool CleanupQueue_PumpQueue();

	uint8_t   unk00[0x80];
	ItemQueue queue;  // 80
};

bool AnimationCleanupQueue::CleanupQueue_PumpQueue()
{
	AllocContext context(115);
	bool popped;
	{
		BSTSmartPointer<QueuedItem> item;
		popped = queue.QueueWithOverflow_Pop_4(item);
	}
	context.Restore();
	return popped ? true : false;
}
}   // namespace f4m_140d33300

// @f4 0x140d33460
// CleanupQueue<`anonymous namespace'::CloneReserverQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::PumpQueue   ideferreddeleter.h:567
namespace f4m_140d33470 {
// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for its lifetime.  src: reasoned
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// The base of Gamebryo's reference-counted objects.  src: modding community (Buffout 4 PDB)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long refCount;
};

// src: RTTI
class BSCloneReserver : public NiRefObject {
};

// A counted reference to a Gamebryo object.  src: modding community (Buffout 4 PDB)
template <class T>
class NiPointer {
public:
    NiPointer() : object(0) {}
    ~NiPointer()
    {
        if (object) {
            long count = _InterlockedDecrement(&object->refCount);
            if (count == 0) {
                object->DeleteThis();
            }
        }
    }

    T* object;
};

// A fixed ring of N items that spills into a list when full.  src: PC_PDB_2019 (class name)
template <class T, uint32_t N>
class QueueWithOverflow {
public:
    // QueueWithOverflow<NiPointer<BSCloneReserver>, 64>::Pop  // src: PC_PDB_2019 0x140d31d40
    bool Pop(T& item);
};

// CleanupQueue<`anonymous namespace'::CloneReserverQueuePolicy, DoNothingCleanupPolicy, DoNothingProcessPolicy, DoNothingPostCleanupPolicy>  src: PC_PDB_2019 (class name; the policy classes are in an unnamed namespace)
class CloneReserverCleanupQueue {
public:
    // Takes the next item off the queue and lets it go; returns whether there was one.  src: modding community
    // (Buffout 4 PDB)
    bool CleanNextItem()
    {
        NiPointer<BSCloneReserver> item;
        return queue.Pop(item);
    }

    bool PumpQueue();

    uint8_t pad00[0x80];
    QueueWithOverflow<NiPointer<BSCloneReserver>, 64> queue;
};

// Lets the next queued item go in memory context 86; returns whether there was one.  src: modding community (Buffout 4
// PDB)
bool CloneReserverCleanupQueue::PumpQueue()
{
    MemoryContextScope context(86);
    return CleanNextItem() ? true : false;
}
}   // namespace f4m_140d33470

// @f4 0x140d33530
// CleanupQueue<`anonymous namespace'::MuzzleFlashQueuePolicy,A0x7edbdb15::PointerCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::PumpQueue   ideferreddeleter.h:567
namespace f4m_140d33540 {
// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for its lifetime.  src: reasoned
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// CleanupQueue<`anonymous namespace'::MuzzleFlashQueuePolicy, PointerCleanupPolicy, DoNothingProcessPolicy,
// DoNothingPostCleanupPolicy>: a queue of objects released a few at a time.  src: modding community (Buffout 4 PDB)
class MuzzleFlashCleanupQueue {
public:
    bool PumpQueue();

    // CleanupQueue::CleanNextItem  // src: modding community (Buffout 4 PDB)
    bool CleanupQueue_CleanNextItem();
};

// Releases the next queued item in memory context 86; returns whether there was one.  src: modding community
// (Buffout 4 PDB)
bool MuzzleFlashCleanupQueue::PumpQueue()
{
    MemoryContextScope context(86);
    return CleanupQueue_CleanNextItem() ? true : false;
}
}   // namespace f4m_140d33540

// @f4 0x140d33580
// CleanupQueue<`anonymous namespace'::QueuedFileQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::PumpQueue   ideferreddeleter.h:567
namespace f4m_140d33590 {
// addr: 0x140d33590
// src: public symbols, PC_PDB_2019 0x140d33590
// CleanupQueue<QueuedFileQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::PumpQueue

extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

struct ScopedMemoryContext_140d33590
{
    explicit ScopedMemoryContext_140d33590(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext_140d33590() throw() { etMemContextS = saved; }

    uint32_t saved;
};

class QueuedFile_140d33590
{
public:
    virtual void* DeleteThis(unsigned int flags);
    char pad[0x28];
    volatile long m_uiRefCount;
};

inline long AtomicDecrement_140d33590(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

template <class T>
class NiPointer_140d33590
{
public:
    NiPointer_140d33590() throw() : m_pObject(0) {}
    ~NiPointer_140d33590() throw()
    {
        if (m_pObject && AtomicDecrement_140d33590(&m_pObject->m_uiRefCount) == 0)
            m_pObject->DeleteThis(1);
    }
    T* m_pObject;
};

struct Queue_140d33590 { char data[0xf00]; };
bool QueueWithOverflow_Pop_5(Queue_140d33590* q, NiPointer_140d33590<QueuedFile_140d33590>& out) throw();

struct CleanupQueue_140d33590
{
    char pad[0x80];
    Queue_140d33590 ItemQueue;

    // Pops one queued entry; the entry is released when it leaves scope.
    bool PopItem()
    {
        NiPointer_140d33590<QueuedFile_140d33590> item;
        return QueueWithOverflow_Pop_5(&ItemQueue, item);
    }

    bool CleanupQueue_PumpQueue_2();
};

bool CleanupQueue_140d33590::CleanupQueue_PumpQueue_2()
{
    ScopedMemoryContext_140d33590 scope(0x56);
    if (PopItem())
        return true;
    return false;
}
}   // namespace f4m_140d33590

// @f4 0x140d33680
// CleanupQueue<`anonymous namespace'::TempEffectQueuePolicy,DoNothingCleanupPolicy,A0x7edbdb15::TempEffectProcessPolicy,DoNothingPostCleanupPolicy>::PumpQueue   ideferreddeleter.h:567
namespace f4m_140d33690 {
// src: PC_PDB_2019 0x140d33690

// Files the allocations of a scope under one memory context.
struct MemoryContextScope {
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }

    uint32_t uiPrevious;
};

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject) {
            unsigned int uiCount = _InterlockedDecrement(reinterpret_cast<long*>(&m_pObject->m_uiRefCount));
            if (!uiCount)
                m_pObject->Release();
        }
    }

    T* m_pObject;
};

class BSTempEffect : public NiRefObject {
public:
    void Release() { DeleteThis(); }
};

// A fixed queue of 16 items with an overflow array.
template <class T, int N>
class QueueWithOverflow {
public:
    bool QueueWithOverflow_Pop_6(T& arItem);
};

// The deferred-deletion queue of temporary effects.
class TempEffectCleanupQueue {
public:
    virtual bool CleanupQueue_PumpQueue_3();
    bool CleanupQueue_ProcessNextItem();

    unsigned char unknown8[0x78];
    QueueWithOverflow<NiPointer<BSTempEffect>, 16> ItemQueue;   // 0x80
};

bool TempEffectCleanupQueue::CleanupQueue_PumpQueue_3()
{
    MemoryContextScope Context(0x56);
    bool bProcessed = CleanupQueue_ProcessNextItem();
    bool bPopped;
    {
        NiPointer<BSTempEffect> spEffect;
        bPopped = ItemQueue.QueueWithOverflow_Pop_6(spEffect);
    }
    return bPopped || bProcessed;
}
}   // namespace f4m_140d33690

// @f4 0x140d33940
// QueueWithOverflow<MuzzleFlash const *,32>::Push   ideferreddeleter.h:275
namespace f4m_140d33950 {
extern void* BSTLocklessQueue_PtrMultiProdCons_Next_3(void*);
extern void BSTLocklessQueue_PtrMultiProdCons_Add_3(void*, void*);
extern void* BSTObjectArena_Reserve(void*);

struct LockGuard_140d33950 {
    BSSpinLock* m_target;
    LockGuard_140d33950(BSSpinLock* target) : m_target(target) {
        m_target->Lock(0);
    }
    ~LockGuard_140d33950() {
        if (m_target) {
            m_target->Unlock();
        }
    }
};

struct S_140d33950 {
    void QueueWithOverflow_Push_4(uint64_t* a2);
};

void S_140d33950::QueueWithOverflow_Push_4(uint64_t* a2) {
    uint64_t* item = (uint64_t*)BSTLocklessQueue_PtrMultiProdCons_Next_3((char*)this + 0x500);
    if (item) {
        *item = *a2;
        BSTLocklessQueue_PtrMultiProdCons_Add_3((char*)this + 0x100, item);
        return;
    }
    LockGuard_140d33950 lock((BSSpinLock*)((char*)this + 0x900));
    item = (uint64_t*)BSTObjectArena_Reserve((char*)this + 0x908);
    if (item) {
        *item = *a2;
    }
}
}   // namespace f4m_140d33950

// @f4 0x140d339f0
// QueueWithOverflow<MovieResource,4>::Push   ideferreddeleter.h:275
namespace f4m_140d33a00 {
template <int N>
struct F4Skip {
    F4Skip<N / 2> a;
    F4Skip<N - N / 2> b;
};

template <>
struct F4Skip<1> {
    uint8_t x;
};

struct LockGuard {
    BSSpinLock* m_target;
    LockGuard(BSSpinLock* target) : m_target(target) {
        m_target->Lock(nullptr);
    }
    ~LockGuard() {
        if (m_target) {
            m_target->Unlock();
        }
    }
};

struct S140d33a00Node {
    uint64_t a;
    uint64_t b;
};

struct S140d33a00 {
    F4Skip<0x80> s0;
    uint64_t m_o80;
    F4Skip<0x278> s88;
    uint64_t m_o300;
    F4Skip<0x278> s308;
    BSSpinLock m_o580;
    uint64_t m_o588;
};

S140d33a00Node* BSTLocklessQueue_PtrMultiProdCons_Next(uint64_t* a1);
void BSTLocklessQueue_PtrMultiProdCons_Add(uint64_t* a1, S140d33a00Node* a2);
S140d33a00Node* BSTObjectArena_Reserve_2(uint64_t* a1);

void QueueWithOverflow_Push_5(S140d33a00* a1, const S140d33a00Node* a2) {
    S140d33a00Node* node = BSTLocklessQueue_PtrMultiProdCons_Next(&a1->m_o300);
    if (node) {
        *node = *a2;
        BSTLocklessQueue_PtrMultiProdCons_Add(&a1->m_o80, node);
    } else {
        LockGuard guard(&a1->m_o580);
        S140d33a00Node* node2 = BSTObjectArena_Reserve_2(&a1->m_o588);
        if (node2) {
            *node2 = *a2;
        }
    }
}
}   // namespace f4m_140d33a00

// @f4 0x140d33b60
// QueueWithOverflow<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,2048>::Push   ideferreddeleter.h:275
namespace f4m_140d33b70 {
extern uint32_t* BSTLocklessQueue_PtrMultiProdCons_Next_4(void* a_ptr);
extern void BSTLocklessQueue_PtrMultiProdCons_Add_4(void* a_ptr, uint32_t* a_val);
extern uint32_t* BSTObjectArena_Reserve_3(void* a_ptr);

struct LockGuard_140d33b70 {
    BSSpinLock* target;
    explicit LockGuard_140d33b70(BSSpinLock* a_lock) : target(a_lock) {
        target->Lock(0);
    }
    ~LockGuard_140d33b70() {
        if (target) {
            target->Unlock();
        }
    }
};

struct Obj_140d33b70 {
    void QueueWithOverflow_Push_6(const uint32_t* a_val);
};

void Obj_140d33b70::QueueWithOverflow_Push_6(const uint32_t* a_val) {
    char* self = reinterpret_cast<char*>(this);
    uint32_t* slot = BSTLocklessQueue_PtrMultiProdCons_Next_4(self + 0xa200);
    if (slot) {
        *slot = *a_val;
        BSTLocklessQueue_PtrMultiProdCons_Add_4(self + 0x2000, slot);
        return;
    }

    LockGuard_140d33b70 lock(reinterpret_cast<BSSpinLock*>(self + 0x12400));
    uint32_t* fallback = BSTObjectArena_Reserve_3(self + 0x12408);
    if (fallback) {
        *fallback = *a_val;
    }
}
}   // namespace f4m_140d33b70

// @f4 0x142bd9660
// `dynamic atexit destructor for 'fDDUpdateBudgetMS''
namespace f4m_142bd9670 {
// src: PC_PDB_2019 0x142a9f0f0: fDDUpdateBudgetMS. One definition, two functions: its dynamic initializer 0x142a9f0f0 and its atexit
// destructor 0x142bd9670.
SettingT<INISettingCollection> fDDUpdateBudgetMS("fUpdateBudgetMS:DeferredDeleter", 1.0f);
}   // namespace f4m_142bd9670
