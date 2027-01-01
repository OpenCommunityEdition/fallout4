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

// @f4 0x142bd9660
// `dynamic atexit destructor for 'fDDUpdateBudgetMS''
namespace f4m_142bd9670 {
// src: PC_PDB_2019 0x142a9f0f0: fDDUpdateBudgetMS. One definition, two functions: its dynamic initializer 0x142a9f0f0 and its atexit
// destructor 0x142bd9670.
SettingT<INISettingCollection> fDDUpdateBudgetMS("fUpdateBudgetMS:DeferredDeleter", 1.0f);
}   // namespace f4m_142bd9670
