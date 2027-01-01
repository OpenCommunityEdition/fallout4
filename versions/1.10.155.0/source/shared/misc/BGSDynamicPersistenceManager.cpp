#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include <stdint.h>
#include <stddef.h>
#include "BSSpinLock.h"
#include "BSScrapArray.h"
#include <emmintrin.h>
#include <string.h>

// @f4 0x14018b5d0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14018b5e0 {
extern void* DAT_1458cd0a0;

void BSResource_Streamer_RescheduleEntry(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_3917b636_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14018b5e0

// @f4 0x14018b620
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14018b630 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14018b630

// @f4 0x14018b670
// QueuedPromoteReferencesTask::~QueuedPromoteReferencesTask   bgsdynamicpersistencemanager.cpp:39
namespace f4m_14018b680 {
void BSTArrayBase_dtor(BSTArrayBase*) throw();
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator*) throw();

struct StoredArray_14018b680 {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase entries;
    ~StoredArray_14018b680() throw()
    {
        if (allocator.data) {
            allocator.Deallocate();
            entries.size = 0;
        }
        BSTArrayBase_dtor(&entries);
        BSTArrayHeapAllocator_dtor(&allocator);
    }
};

class QueuedTaskBase_FUN_141ca4c30
{
public:
    virtual ~QueuedTaskBase_FUN_141ca4c30() throw();
    char pad[0x38];
};

// src: RTTI (vtable ??_7QueuedPromoteReferencesTask@@6B@)
class QueuedPromoteReferencesTask : public QueuedTaskBase_FUN_141ca4c30
{
public:
    virtual ~QueuedPromoteReferencesTask();

    StoredArray_14018b680 first;    // 0x40
    StoredArray_14018b680 second;   // 0x58
};

QueuedPromoteReferencesTask::~QueuedPromoteReferencesTask()
{
}
}   // namespace f4m_14018b680

// @f4 0x14018b700
// QueuedPromoteReferencesTask::Run   bgsdynamicpersistencemanager.cpp:44
namespace f4m_14018b710 {
extern uint8_t BSResource_IEntryDB_bPrimaryLoadingThreadActive;
extern void* DAT_1458d0888;

struct Owner_14018b710 {
    uint8_t unk00[0x40];
    uint8_t unk40[0x18];
    uint8_t unk58[0x18];
    void* unk70;
};

bool BSResource_IEntryDB_QIsPrimaryLoadingThread();
void BGSDynamicPersistenceManager_PromoteReferences(void* context, void* a, void* b, void* c);

void QueuedPromoteReferencesTask_Run(Owner_14018b710* owner)
{
    uint8_t saved = 1;
    if (BSResource_IEntryDB_QIsPrimaryLoadingThread())
    {
        saved = BSResource_IEntryDB_bPrimaryLoadingThreadActive;
        BSResource_IEntryDB_bPrimaryLoadingThreadActive = 0;
    }

    BGSDynamicPersistenceManager_PromoteReferences(DAT_1458d0888, &owner->unk40, owner->unk70, &owner->unk58);

    bool stillSet = BSResource_IEntryDB_QIsPrimaryLoadingThread();
    uint8_t current = BSResource_IEntryDB_bPrimaryLoadingThreadActive;
    BSResource_IEntryDB_bPrimaryLoadingThreadActive = stillSet ? saved : current;
}
}   // namespace f4m_14018b710

// @f4 0x14018b770
// QueuedPromoteReferencesTask::AddReference   bgsdynamicpersistencemanager.cpp:82
namespace f4m_14018b780 {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

void BSTArray_Add(void*);

void QueuedPromoteReferencesTask_AddReference(Object* apArg1)
{
    BSTArray_Add(&apArg1->m40);
}
}   // namespace f4m_14018b780

// @f4 0x14018b780
// QueuedPromoteReferencesTask::QueueMe   bgsdynamicpersistencemanager.cpp:88
namespace f4m_14018b790 {
extern void* DAT_1458d0888;
void BGSDynamicPersistenceManager_QueueTask(void*, void*);

void QueuedPromoteReferencesTask_QueueMe(void* apArg1)
{
    BGSDynamicPersistenceManager_QueueTask(DAT_1458d0888, apArg1);
}
}   // namespace f4m_14018b790

// @f4 0x14018b7a0
// QueuedPromoteReferencesTask::Finish   bgsdynamicpersistencemanager.cpp:61
namespace f4m_14018b7b0 {
extern void* DAT_1458d0888;
void BGSDynamicPersistenceManager_RemoveTask(void*, void*);

void QueuedPromoteReferencesTask_Finish(void* apArg1)
{
    BGSDynamicPersistenceManager_RemoveTask(DAT_1458d0888, apArg1);
}
}   // namespace f4m_14018b7b0

// @f4 0x14018b7c0
// QueuedPromoteReferencesTask::Cancel   bgsdynamicpersistencemanager.cpp:68
namespace f4m_14018b7d0 {
// Cancels the task: unless the state is 5, the object at DAT_1458d0888 drops it (BGSDynamicPersistenceManager_RemoveTask).
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

class QueuedPromoteReferencesTask;

// The object at DAT_1458d0888 (its type is not named by an allowed source)
class Unknown1458d0888
{
public:
    void BGSDynamicPersistenceManager_RemoveTask(QueuedPromoteReferencesTask* task);
};

extern Unknown1458d0888* DAT_1458d0888;

// src: RTTI (IOTask)
class IOTask
{
public:
    virtual ~IOTask();
};

// src: RTTI (QueuedPromoteReferencesTask; IOTask first)
class QueuedPromoteReferencesTask : public IOTask
{
public:
    void QueuedPromoteReferencesTask_Cancel(int32_t state, void* data);   // IOTask slot 04 of the symbol map's QueuedPromoteReferencesTask vtable
};

void QueuedPromoteReferencesTask::QueuedPromoteReferencesTask_Cancel(int32_t state, void*)
{
    if (state != 5)
        DAT_1458d0888->BGSDynamicPersistenceManager_RemoveTask(this);
}
}   // namespace f4m_14018b7d0

// @f4 0x14018b7e0
// QueuedPromoteReferencesTask::GenerateKey   bgsdynamicpersistencemanager.cpp:75
namespace f4m_14018b7f0 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

extern "C" long volatile IOTask_iStaticCounter;
extern "C" long volatile IOTask_iStaticOffset;

enum BS_TASK_STATE : int;

class IOTask {
public:
    virtual void GenerateKey_14018b7f0();

protected:
    union {
        uint64_t iKey;
        struct {
            uint16_t sequence;
            uint16_t serialLow;
            uint16_t serialHigh;
            uint8_t type;
            uint8_t priority;
        } keyFields;
    };
    IOTask* pLeft;
    IOTask* pRight;
    IOTask** ppRoot;
    uint64_t uiParentAndBlack;
    volatile int iRefCount;
    BS_TASK_STATE eState;
    const bool bPausable;
};

class CellLoaderTask : public IOTask {
public:
    void GenerateKey_14018b7f0() override;
};

// src: PC_PDB_2019 0x14018b7f0
void CellLoaderTask::GenerateKey_14018b7f0()
{
    const unsigned int sequence = _InterlockedIncrement(&IOTask_iStaticCounter);
    const unsigned char priority = keyFields.priority;
    const unsigned int serial = _InterlockedIncrement(&IOTask_iStaticOffset);
    iKey = (int64_t(serial) << 16) + (uint64_t(priority) << 56) + static_cast<unsigned short>(sequence);
}
}   // namespace f4m_14018b7f0

// @f4 0x14018b820
// BGSDynamicPersistenceManager::BGSDynamicPersistenceManager   bgsdynamicpersistencemanager.cpp:94
namespace f4m_14018b830 {
// The two dwords at +0x18, also read as one qword.  src: reasoned name
union Pair
{
    struct { volatile uint32_t a; volatile uint32_t b; };
    volatile uint64_t q;
};

// The constructed array holder.  src: reasoned name
struct Object
{
    BSTArrayHeapAllocator alloc;   // +0x00
    BSTArrayBase         base;     // +0x10
    uint32_t             pad14;    // +0x14
    Pair                 pair18;   // +0x18
    uint32_t             field20;  // +0x20
};

// Initialises an array allocator.  src: BSTArray
extern "C" void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* alloc);
// Initialises an array size.  src: BSTArray
extern "C" void BSTArrayBase_ctor(BSTArrayBase* base);
// The last constructed holder.  src: reasoned name
extern "C" Object* DAT_1458d0888;

// Constructs the holder and its array.  src: reasoned name
Object* BGSDynamicPersistenceManager_ctor(Object* self)
{
    DAT_1458d0888 = self;
    BSTArrayHeapAllocator_ctor(&self->alloc);
    BSTArrayBase_ctor(&self->base);
    self->pair18.a = 0;
    self->pair18.b = 0;
    uint64_t v = self->pair18.q;
    (void)v;
    self->field20 = 0;
    return self;
}
}   // namespace f4m_14018b830

// @f4 0x14018b860
// BGSDynamicPersistenceManager::~BGSDynamicPersistenceManager   bgsdynamicpersistencemanager.cpp:99
namespace f4m_14018b870 {
extern void* DAT_1458d0888;
void BSTArray_dtor();

void BGSDynamicPersistenceManager_dtor()
{
    BSTArray_dtor();
    DAT_1458d0888 = 0;
}
}   // namespace f4m_14018b870

// @f4 0x14018b880
// BGSDynamicPersistenceManager::Create   bgsdynamicpersistencemanager.cpp:104
namespace f4m_14018b890 {
// The thread's memory-context id (the .tls slot the heap routes allocations through).
extern __declspec(thread) unsigned int etMemContextS;

// The manager's instance pointer (set by the singleton base) and the manager pointer.
extern void* DAT_1458d0888;
extern void* pDynamicPersistenceManager;

class BGSDynamicPersistenceManager;

// The engine heap.
class MemoryManager {
public:
    void* Allocate(unsigned __int64 size, unsigned int alignment, bool aligned);
protected:
    static void UpdateInitState(char* heap, unsigned int* state);
    friend class BGSDynamicPersistenceManager;
};

extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;

// The array constructors are not in the shared headers yet; call them by placeholder.
extern void BSTArrayHeapAllocator_ctor(void* allocator);   // BSTArrayHeapAllocator::BSTArrayHeapAllocator
extern void BSTArrayBase_ctor(void* base);       // BSTArrayBase::BSTArrayBase

// The manager's task queue: BSTArray<NiPointer<QueuedPromoteReferencesTask>, BSTArrayHeapAllocator>.
// Stand-in: the shared headers do not carry the full BSTArray template yet.
struct TaskQueueArray {
    BSTArrayHeapAllocator TaskHeapAllocator;   // the block and its capacity
    BSTArrayBase TaskCount;                     // the element count
};

class BGSDynamicPersistenceManager {
public:
    static void Create();

private:
    TaskQueueArray TaskArray;     // the queued promotion tasks
    union {
        BSSpinLock TaskArrayLock;                    // guards TaskArray
        volatile unsigned __int64 TaskArrayLockPair; // the lock's two words, read as one
    };
    volatile int iPauseCount;     // pauses promotion while non-zero
};

// The saved memory-context id for the duration of a guarded allocation.
struct SavedMemoryContext {
    unsigned int id;
};

// src: PC_PDB_2019 0x14018b890
void BGSDynamicPersistenceManager::Create()
{
    SavedMemoryContext saved;
    saved.id = etMemContextS;
    etMemContextS = 0x56;
    if (DAT_1438cce00 != 2)
        MemoryManager::UpdateInitState((char*)&DAT_1438cc980, &DAT_1438cce00);
    BGSDynamicPersistenceManager* mgr = (BGSDynamicPersistenceManager*)DAT_1438cc980.Allocate(sizeof(BGSDynamicPersistenceManager), 0, false);
    if (mgr)
    {
        DAT_1458d0888 = mgr;
        BSTArrayHeapAllocator_ctor(&mgr->TaskArray);
        BSTArrayBase_ctor(&mgr->TaskArray.TaskCount);
        mgr->TaskArrayLock.owningThread = 0;
        mgr->TaskArrayLock.lockCount = 0;
        mgr->TaskArrayLockPair;
        mgr->iPauseCount = 0;
        pDynamicPersistenceManager = mgr;
    }
    else
    {
        pDynamicPersistenceManager = mgr;
    }
    etMemContextS = saved.id;
}
}   // namespace f4m_14018b890

// @f4 0x14018b950
// BGSDynamicPersistenceManager::Destroy   bgsdynamicpersistencemanager.cpp:111
namespace f4m_14018b960 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void* DAT_1458d0888;
extern void* pDynamicPersistenceManager;

void BSTArray_dtor(void*);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void BGSDynamicPersistenceManager_Destroy()
{
    void* value = pDynamicPersistenceManager;
    if (value != 0) {
        BSTArray_dtor(value);
        DAT_1458d0888 = 0;
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, value, 0);
    }
    pDynamicPersistenceManager = 0;
}
}   // namespace f4m_14018b960

// @f4 0x14018c450
// BGSDynamicPersistenceManager::QueueTask   bgsdynamicpersistencemanager.cpp:495
namespace f4m_14018c460 {
class IOTask {
public:
    uint8_t unk00[0x30];
    volatile long refCount;   // +0x30
};

class QueuedPromoteReferencesTask : public IOTask {};

struct Item_14018c460 {
    explicit Item_14018c460(QueuedPromoteReferencesTask* apTask) : object(apTask)
    {
        if (apTask) {
            _InterlockedIncrement(&apTask->refCount);
        }
    }
    void* operator new(size_t, void* a_where) { return a_where; }
    void operator delete(void*, void*) {}

    QueuedPromoteReferencesTask* object;
};

class BGSDynamicPersistenceManager {
public:
    void QueueTask(QueuedPromoteReferencesTask* apTask);


    BSTArrayHeapAllocator allocator;   // +0x00
    BSTArrayBase count;                // +0x10
    uint32_t pad14;
    BSSpinLock lock;                   // +0x18
    volatile uint32_t suspended;       // +0x20
};

class IOManager {
public:
    bool AddTask(IOTask* a_task);
};

extern IOManager* pIOManager;

// src: PC_PDB_2019 0x14018c460
// Keeps a new reference to the task in the queue (under its lock), then hands it to the IO manager unless suspended.
void BGSDynamicPersistenceManager::QueueTask(QueuedPromoteReferencesTask* apTask)
{
    lock.Lock();
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    const uint32_t index = count.AddUninitialized(functor, allocator.capacity, 8);
    if (index != 0xffffffff) {
        new (static_cast<Item_14018c460*>(allocator.data) + index) Item_14018c460(apTask);
    }
    lock.Unlock();
    if (!suspended) {
        pIOManager->AddTask(apTask);
    }
}
}   // namespace f4m_14018c460

// @f4 0x14018c500
// BGSDynamicPersistenceManager::RemoveTask   bgsdynamicpersistencemanager.cpp:507
namespace f4m_14018c510 {
// BGSDynamicPersistenceManager_RemoveTask: under the array's spin lock, removes the first element equal to the given
// pointer.

void BSSpinLock_Lock(BSSpinLock* a_lock, const char* a_unk) throw();

struct ScopedSpinLock
{
    explicit ScopedSpinLock(BSSpinLock* a_lock) throw() : lock(a_lock)
    {
        BSSpinLock_Lock(lock, 0);
    }

    ~ScopedSpinLock() throw()
    {
        {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = remaining;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

struct LockedPointerArray
{
    void BGSDynamicPersistenceManager_RemoveTask(void* a_item);
    void BSTArray_RemoveFast(uint32_t a_index, uint32_t a_count) throw();

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    uint32_t pad14;
    BSSpinLock lock;
};

void LockedPointerArray::BGSDynamicPersistenceManager_RemoveTask(void* a_item)
{
    ScopedSpinLock guard(&lock);
    int found = -1;
    for (uint32_t i = 0; i < base.size && found == -1; ++i) {
        if (static_cast<void**>(allocator.data)[i] == a_item) {
            found = i;
        }
    }
    if (found != -1) {
        BSTArray_RemoveFast(found, 1);
    }
}
}   // namespace f4m_14018c510

// @f4 0x14018c880
// BGSDynamicPersistenceManager::Resume   bgsdynamicpersistencemanager.cpp:563
namespace f4m_14018c890 {
// Reasoned: drops a reference (count at 0x20) and destroys the object with the last one.
struct FUN_14018c890_Object
{
    void BGSDynamicPersistenceManager_QueuePausedTasks(); // destroys
    void BGSDynamicPersistenceManager_Resume();

    uint8_t       unk00[0x20];
    volatile long refCount; // 0x20
};

void FUN_14018c890_Object::BGSDynamicPersistenceManager_Resume()
{
    if (_InterlockedDecrement(&refCount) == 0)
        BGSDynamicPersistenceManager_QueuePausedTasks();
}
}   // namespace f4m_14018c890

// @f4 0x14018c8a0
// BGSDynamicPersistenceManager::QueuePausedTasks   bgsdynamicpersistencemanager.cpp:572
namespace f4m_14018c8b0 {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

class IOTask
{
public:
    virtual void DeleteThis(uint32_t aFlags);
};

class QueuedPromoteReferencesTask : public IOTask
{
public:
    virtual void DeleteThis(uint32_t aFlags);
    char pad08[0x28];
    volatile long refCount;         // 0x30
    uint32_t state;                 // 0x34
};

class IOManager
{
public:
    bool AddTask(IOTask* apTask);
};

extern IOManager* pIOManager;

struct TaskArray_14018c8b0
{
    QueuedPromoteReferencesTask** data;     // 0x00
    uint32_t pad08[2];
    uint32_t size;                          // 0x10
};

class BGSDynamicPersistenceManager
{
public:
    void QueuePausedTasks();

    TaskArray_14018c8b0 TaskArray;          // 0x00
    BSSpinLock TaskArrayLock;               // 0x18
    volatile int iPauseCount;               // 0x20
};

// src: PC_PDB_2019 0x14018c8b0
void BGSDynamicPersistenceManager::QueuePausedTasks()
{
    TaskArrayLock.Lock(0);
    for (uint32_t i = 0; i < TaskArray.size; ++i)
    {
        QueuedPromoteReferencesTask* task = TaskArray.data[i];
        if (task)
            _InterlockedIncrement(&task->refCount);
        if (task->state == 0)
            pIOManager->AddTask(task);
        if (AtomicDecrement(&task->refCount) == 0)
            task->DeleteThis(1);
    }
    TaskArrayLock.Unlock();
}
}   // namespace f4m_14018c8b0

// @f4 0x14018c960
// BGSDynamicPersistenceManager::RunQueuedTasks   bgsdynamicpersistencemanager.cpp:586
namespace f4m_14018c970 {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

struct ScrapPtrArray_14018c970 : BSScrapArrayAllocator {
    BSTArrayBase base;
};

struct Item_14018c970 {
    virtual void Release0(int deleteSelf);
    virtual void Release1();
    virtual void Start();
    virtual void Finish();
    char pad[0x28];
    volatile long refCount;
    uint32_t state;
};

struct Owner_14018c970 {
    char pad[0x18];
    BSSpinLock lock;
    volatile long refCount;
};

void BGSDynamicPersistenceManager_Pause(Owner_14018c970*) throw();
void BGSDynamicPersistenceManager_QueuePausedTasks(Owner_14018c970*) throw();
void BSTArray_ctor(ScrapPtrArray_14018c970*, Owner_14018c970*) throw();
void BSTArrayBase_dtor(BSTArrayBase*) throw();

void BGSDynamicPersistenceManager_RunQueuedTasks(Owner_14018c970* self)
{
    BGSDynamicPersistenceManager_Pause(self);
    self->lock.Lock(0);
    ScrapPtrArray_14018c970 items;
    BSTArray_ctor(&items, self);
    self->lock.Unlock();

    for (uint32_t i = 0; i < items.base.size; ++i) {
        Item_14018c970** data = (Item_14018c970**)items.data;
        Item_14018c970* item = data[i];
        if (item->state != 6) {
            item->Start();
            data[i]->Finish();
        }
    }
    if (AtomicDecrement(&self->refCount) == 0)
        BGSDynamicPersistenceManager_QueuePausedTasks(self);

    if (items.data) {
        Item_14018c970** p = (Item_14018c970**)items.data;
        uint32_t count = items.base.size;
        if (count) {
        for (uint64_t n = count; n; --n, ++p) {
            Item_14018c970* item = *p;
            if (item && AtomicDecrement(&item->refCount) == 0)
                item->Release0(1);
        }
        }
        items.Deallocate();
        items.base.size = 0;
    }
    BSTArrayBase_dtor(&items.base);
}
}   // namespace f4m_14018c970

// @f4 0x14018ca70
// BGSDynamicPersistenceManager::RefPromoteAutoLock::RefPromoteAutoLock   bgsdynamicpersistencemanager.cpp:610
namespace f4m_14018ca80 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

extern BSSpinLock DAT_1458d46d0;

struct GlobalLock_14018ca80
{
    GlobalLock_14018ca80();
};

// Locks the global spin lock DAT_1458d46d0 for this scope (re-entrant for the owning thread).
GlobalLock_14018ca80::GlobalLock_14018ca80()
{
    uint32_t thread = GetCurrentThreadId();
    if (DAT_1458d46d0.owningThread == thread)
    {
        _InterlockedIncrement((long*)&DAT_1458d46d0.lockCount);
    }
    else
    {
        uint32_t spins = 0;
        while (_InterlockedCompareExchange((long*)&DAT_1458d46d0.lockCount, 1, 0) != 0)
        {
            if (spins < 10000)
            {
                ++spins;
                Sleep(0);
            }
            else
            {
                Sleep(1);
            }
        }
        DAT_1458d46d0.owningThread = thread;
        _mm_mfence();
    }
}
}   // namespace f4m_14018ca80

// @f4 0x14018cb10
// BGSDynamicPersistenceManager::RefPromoteAutoLock::~RefPromoteAutoLock   bgsdynamicpersistencemanager.cpp:616
namespace f4m_14018cb20 {
extern int DAT_1458d46d0;
extern int DAT_1458d46d4;

void BGSDynamicPersistenceManager_RefPromoteAutoLock_dtor()
{
    int current = DAT_1458d46d4;
    int decremented = current - 1;

    if (decremented == 0) {
        DAT_1458d46d0 = decremented;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&DAT_1458d46d4, decremented, current);
    } else {
        _InterlockedDecrement((long*)&DAT_1458d46d4);
    }
}
}   // namespace f4m_14018cb20

// @f4 0x14018cb40
// <lambda_8f7f5810bda77e6066fe0cdd27debdc2>::<lambda_8f7f5810bda77e6066fe0cdd27debdc2>   aiprocess.h:1380
namespace f4m_14018cb50 {
void* lambda_8f7f5810_ctor(void** self, void* value) { *self = value; return self; }
}   // namespace f4m_14018cb50

// @f4 0x14018cb50
// <lambda_8f7f5810bda77e6066fe0cdd27debdc2>::operator()   aiprocess.h:1380
namespace f4m_14018cb60 {
struct Target;
void BSTArray_Add_2(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_8f7f5810_op_call(Target** slot)
{
    BSTArray_Add_2(*slot);
    return 1;
}
}   // namespace f4m_14018cb60

// @f4 0x14018cb80
// <lambda_415ce86825c212899dcf7adc83abda23>::operator()   aiprocess.h:1395
namespace f4m_14018cb90 {
struct Target;
void BSTArray_Add_3(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_415ce868_op_call(Target** slot)
{
    BSTArray_Add_3(*slot);
    return 1;
}
}   // namespace f4m_14018cb90

// @f4 0x14018ce90
// <lambda_bc1ff12ea630f13d30902817d0e7ee57>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14018cea0 {
extern void* DAT_1438ccfd0;

void BSResource_Streamer_RescheduleEntry_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_bc1ff12e_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_2(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14018cea0

// @f4 0x14018cf10
// <lambda_f8b0ce1b3adbe18bf14ad917fbf913b2>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14018cf20 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_3(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_f8b0ce1b_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_3(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14018cf20

// @f4 0x14018cfa0
// <lambda_030f33e1d9f473c7282fc1cc93b89fb3>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14018cfb0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_030f33e1_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14018cfb0

// @f4 0x14018cff0
// <lambda_030f33e1d9f473c7282fc1cc93b89fb3>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14018d000 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_030f33e1(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14018d000

// @f4 0x14018d070
// <lambda_b2c00633163bf8db3532ed14579da27d>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14018d080 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_b2c00633_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_14018d080

// @f4 0x14018d090
// <lambda_b2c00633163bf8db3532ed14579da27d>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14018d0a0 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_b2c00633(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_14018d0a0

// @f4 0x14018d140
// <lambda_94d1aa38cde769e862e4ed0fe3f8d950>::operator()   aiprocess.h:1441
namespace f4m_14018d150 {
class TESForm;
class FormEntryArray;

struct FormEntry14018d150 {
    TESForm* form;
};

struct FormTypeCollector14018d150 {
    const uint8_t* formType;
    FormEntryArray** output;
};

uint32_t BSTArray_Add_2(FormEntryArray* output, const FormEntry14018d150* entry);

// src: reasoned name from comparing the form type before appending its entry.
int CollectMatchingFormType_14018d150(FormTypeCollector14018d150* collector, const FormEntry14018d150& entry)
{
    const uint8_t wantedType = *collector->formType;
    const uint8_t entryType = reinterpret_cast<const uint8_t*>(entry.form)[0x1a];
    if (entryType == wantedType) {
        BSTArray_Add_2(*collector->output, &entry);
    }
    return 1;
}
}   // namespace f4m_14018d150

// @f4 0x14018d180
// <lambda_74b230859b6a5eb34737a0a925913dfb>::operator()   aiprocess.h:1453
namespace f4m_14018d190 {
void BSTArray_Add_3(void* apArg1);

int lambda_74b23085_op_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_Add_3(apArg1);
    return 1;
}
}   // namespace f4m_14018d190

// @f4 0x14018d1c0
// <lambda_9bd1df53322ce9b34914ced427539045>::operator()   aiprocess.h:1441
namespace f4m_14018d1d0 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void BSTArray_Add_3(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int lambda_9bd1df53_op_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_Add_3(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_14018d1d0

// @f4 0x14018d1f0
// BSScrapArray<NiPointer<QueuedPromoteReferencesTask> >::BSScrapArray<NiPointer<QueuedPromoteReferencesTask> ><NiPointer<QueuedPromoteReferencesTask>,BSTArrayHeapAllocator>   bsscraparray.inl:84
namespace f4m_14018d200 {
void BSTArray_ctor(void* apThis);

void* BSScrapArray_ctor(void* apThis)
{
	BSTArray_ctor(apThis);
	return apThis;
}
}   // namespace f4m_14018d200

// @f4 0x14018d210
// BSTArray<NiPointer<QueuedPromoteReferencesTask>,BSScrapArrayAllocator>::BSTArray<NiPointer<QueuedPromoteReferencesTask>,BSScrapArrayAllocator><NiPointer<QueuedPromoteReferencesTask>,BSTArrayHeapAlloca   bstarray.inl:121
namespace f4m_14018d220 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

class ScrapHeap;

// The scrap-heap block of a BSScrapArray.  src: PC_PDB_2019 (layout)
class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : pScrapHeap(0), pBuffer(0), uiAllocSize(0) {}

    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown14018d220Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// BSTArrayBase::BSTArrayBase and BSTArrayBase::InitialReserve.  src: f4decomp_symbols.json
void BSTArrayBase_ctor(BSTArrayBase* base) throw();
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, Unknown14018d220Functor& functor, uint32_t count, uint32_t itemSize);

// A queued task that promotes references; reference-counted, its count at 0x30.  src: PC_PDB_2019 (class name)
class QueuedPromoteReferencesTask {
public:
    void IncRef() { _InterlockedIncrement(reinterpret_cast<long*>(&refCount)); }

    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    uint32_t refCount;
};

// A NiPointer<QueuedPromoteReferencesTask>.  src: PC_PDB_2019 (class name)
class Unknown14018d220Ptr {
public:
    Unknown14018d220Ptr(const Unknown14018d220Ptr& other) : object(other.object)
    {
        QueuedPromoteReferencesTask* held = other.object;
        if (held) {
            held->IncRef();
        }
        object = held;
    }

    QueuedPromoteReferencesTask* object;
};

// A BSTArray of task pointers on the heap allocator.
class Unknown14018d220Source : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    const Unknown14018d220Ptr* begin() const
    {
        const Unknown14018d220Ptr* first;
        if (size == 0) {
            first = nullptr;
        } else {
            first = static_cast<const Unknown14018d220Ptr*>(data);
        }
        return first;
    }
    const Unknown14018d220Ptr* end() const
    {
        const Unknown14018d220Ptr* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<const Unknown14018d220Ptr*>(data) + size;
        }
        return last;
    }
};

// A BSTArray of task pointers on the scrap heap.
class Unknown14018d220 : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // Builds the array as a copy of a heap array.  src: PC_PDB_2019 0x14018d220 (copy constructor)
    Unknown14018d220* BSTArray_ctor(const Unknown14018d220Source& aCopy);

    void Add(const Unknown14018d220Ptr& item)
    {
        Unknown14018d220Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), uiAllocSize, sizeof(Unknown14018d220Ptr));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (static_cast<Unknown14018d220Ptr*>(pBuffer) + index) Unknown14018d220Ptr(item);
        }
    }
};

Unknown14018d220* Unknown14018d220::BSTArray_ctor(const Unknown14018d220Source& aCopy)
{
    pScrapHeap = 0;
    pBuffer = 0;
    uiAllocSize = 0;
    BSTArrayBase_ctor(this);
    Unknown14018d220Functor functor;
    functor.vtable = DAT_142c49db8;
    functor.allocator = this;
    BSTArrayBase_InitialReserve(this, functor, aCopy.size, sizeof(Unknown14018d220Ptr));
    const Unknown14018d220Ptr* item = aCopy.begin();
    const Unknown14018d220Ptr* last = aCopy.end();
    for (; item != last; ++item) {
        Add(*item);
    }
    return this;
}
}   // namespace f4m_14018d220

// @f4 0x14018d310
// BSTArray<NiPointer<QueuedPromoteReferencesTask>,BSTArrayHeapAllocator>::Add<QueuedPromoteReferencesTask *>   bstarray.inl:629
namespace f4m_14018d320 {
// A reference-counted object the array keeps pointers to.
struct ReferencedObject_14018d320 {
    void* dispatch;
    uint64_t unk08[5];
    long referenceCount;
};

// The array's element: keeps its object alive for as long as it is stored.
struct ObjectPointer_14018d320 {
    ReferencedObject_14018d320* object;

    explicit ObjectPointer_14018d320(ReferencedObject_14018d320* value) : object(value)
    {
        if (value)
            _InterlockedIncrement(&value->referenceCount);
    }
};

// A BSTArray of ObjectPointer on the heap allocator.
struct ObjectPointerArray_14018d320 : BSTArrayHeapAllocator {
    BSTArrayBase base;
};

// Appends an object pointer, growing the block when needed; returns its index, or -1.
uint32_t BSTArray_Add_4(ObjectPointerArray_14018d320* array, ReferencedObject_14018d320* object)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    uint32_t index = array->base.AddUninitialized(allocator, array->capacity, sizeof(ObjectPointer_14018d320));
    if (index != uint32_t(-1))
        new (static_cast<ObjectPointer_14018d320*>(array->data) + index) ObjectPointer_14018d320(object);
    return index;
}
}   // namespace f4m_14018d320

// @f4 0x14018d380
// BSTArray<`anonymous namespace'::QueuedDemote,BSTArrayHeapAllocator>::Add<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,TESForm *>   bstarray.inl:641
namespace f4m_14018d390 {
struct QueuedDemote
{
    uint32_t handle;
    uint8_t pad4[0x4];
    void* form;
};

struct TESForm
{
    volatile uint32_t value;
};

class DemoteArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
};

uint32_t BSTArray_Add_5(DemoteArray* array, TESForm* aP0, void* aP1)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    uint32_t result = array->AddUninitialized(functor, array->capacity, 0x10);
    if (result != 0xFFFFFFFF)
    {
        void* dst = (uint8_t*)array->data + (((uint64_t)result) << 4);
        uint32_t field = aP0->value;
        if (dst != 0)
        {
            QueuedDemote* item = (QueuedDemote*)dst;
            (&item->handle)[0] = field;
            (&item->form)[0] = aP1;
        }
    }
    return result;
}
}   // namespace f4m_14018d390

// @f4 0x14018d3f0
// BSTBTreePolicy<unsigned int,unsigned int,BSTScrapSet<unsigned int>::Entry,BSTObjectArenaScrapAlloc,128,0>::ClearEachImpl<BSTBTreePolicy<unsigned int,unsigned int,BSTScrapSet<unsigned int>::Entry,BSTOb   bstbtree.h:359
namespace f4m_14018d400 {
struct TreeNode;

struct ListNode
{
	uint8_t unk00[0x20];
	ListNode* next;
};

struct NodeContainer
{
	void* vtable;
	int32_t count;
	TreeNode* root;
	ListNode* pending;
};

void BSTBTreePolicy_ClearNode(NodeContainer* container, TreeNode** root, void* context, bool releaseNodes);
void BSTObjectArenaScrapAlloc_Deallocate(NodeContainer* container, ListNode* node);

// Clears the tree, optionally releases the pending node list, then resets the count.
void BSTBTreePolicy_ClearEachImpl(NodeContainer* container, void* context, bool releaseNodes)
{
	BSTBTreePolicy_ClearNode(container, &container->root, context, releaseNodes);
	if (releaseNodes)
	{
		ListNode* node = container->pending;
		while (node)
		{
			ListNode* current = node;
			node = node->next;
			BSTObjectArenaScrapAlloc_Deallocate(container, current);
		}
	}
	container->count = 0;
}
}   // namespace f4m_14018d400

// @f4 0x14018d450
// BSTBTreePolicy<unsigned int,unsigned int,BSTScrapSet<unsigned int>::Entry,BSTObjectArenaScrapAlloc,128,0>::ClearNode<BSTBTreePolicy<unsigned int,unsigned int,BSTScrapSet<unsigned int>::Entry,BSTObject   bstbtree.h:1145
namespace f4m_14018d460 {
struct Node;

struct Pool {
  unsigned int field_0x00;
  unsigned int field_0x04;
  unsigned int field_0x08;
  unsigned int used_bytes_0x0c;
  unsigned __int64 field_0x10;
  Node* free_head_0x18;
};

struct Node {
  unsigned __int64 field_0x00;
  unsigned __int64 field_0x08;
  unsigned __int64 field_0x10;
  unsigned __int64 field_0x18;
  Node* children_0x20[9];
  unsigned int count_0x68;
};

void BSTObjectArenaScrapAlloc_Deallocate(Pool* pool, Node* node);

// Releases the node held in *slot together with its children.
int BSTBTreePolicy_ClearNode(Pool* pool, Node** slot, void* context, bool release) {
  Node* node = *slot;
  if (node != nullptr) {
    unsigned int count = node->count_0x68;
    if (count != 0) {
      Node** cursor = node->children_0x20;
      do {
        BSTBTreePolicy_ClearNode(pool, cursor, context, release);
        ++cursor;
      } while (--count != 0);
      BSTBTreePolicy_ClearNode(pool, cursor, context, release);
    }
    if (release) {
      BSTObjectArenaScrapAlloc_Deallocate(pool, node);
      pool->used_bytes_0x0c -= 8;
      *slot = nullptr;
      return 0;
    }
    node->children_0x20[0] = pool->free_head_0x18;
    node->count_0x68 = 0;
    pool->free_head_0x18 = node;
    *slot = nullptr;
    return 0;
  }
  *slot = nullptr;
  return 0;
}
}   // namespace f4m_14018d460

// @f4 0x14018d650
// Find<NiPointer<QueuedPromoteReferencesTask>,ArrayEqualFunctor<NiPointer<QueuedPromoteReferencesTask>,QueuedPromoteReferencesTask *>,BSTArrayHeapAllocator,QueuedPromoteReferencesTask *>   bstarrayalg.h:197
namespace f4m_14018d660 {
// The engine's dynamic array: the heap block, then the element count.  src: modding community (layout)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    int32_t GetItemIndex(const T& item, uint32_t startIndex) const;
};

// Index of the first element equal to item at or after startIndex, or -1.  src: reasoned name
template <class T, class Allocator>
int32_t BSTArray<T, Allocator>::GetItemIndex(const T& item, uint32_t startIndex) const
{
    int32_t index = -1;
    for (uint32_t i = startIndex; i < size && index == -1; ++i) {
        if (static_cast<T*>(data)[i] == item) {
            index = i;
        }
    }
    return index;
}

template int32_t BSTArray<void*>::GetItemIndex(void* const& item, uint32_t startIndex) const;
}   // namespace f4m_14018d660

// @f4 0x14018d6a0
// Find<NiPointer<QueuedPromoteReferencesTask>,BSTArrayHeapAllocator,QueuedPromoteReferencesTask *>   bstarrayalg.h:220
namespace f4m_14018d6b0 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_f(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14018d6b0

// @f4 0x14018d6f0
// BSTBTreePolicy<unsigned int,unsigned int,BSTScrapSet<unsigned int>::Entry,BSTObjectArenaScrapAlloc,128,0>::InsertEntry<BSTBTreePolicy<unsigned int,unsigned int,BSTScrapSet<unsigned int>::Entry,BSTObje   bstbtree.h:531
namespace f4m_14018d700 {
struct BSTObjectArenaScrapAlloc;
template <class Key> struct BSTScrapSet {
  struct Entry {
    Key key;
    Entry() {}
    Entry(const Entry &other) : key(other.key) {}
  };
};
template <class Key, class Value, class Entry, class Allocator,
          unsigned PageBytes, bool IsMap>
class BSTBTreePolicy;

typedef BSTBTreePolicy<unsigned int, unsigned int,
                       BSTScrapSet<unsigned int>::Entry,
                       BSTObjectArenaScrapAlloc, 128, false>
    UInt32ScrapTree;

template <>
class BSTBTreePolicy<unsigned int, unsigned int,
                     BSTScrapSet<unsigned int>::Entry, BSTObjectArenaScrapAlloc,
                     128, false> {
  typedef unsigned int Key;
  typedef BSTScrapSet<Key>::Entry Entry;
  enum { Half = 4, Capacity = 2 * Half };
  struct Node {
    Entry keys[Capacity];
    Node *children[Capacity + 1];
    unsigned size;
    void BSTBTreePolicy_ShiftRight(unsigned, unsigned);
    void BSTBTreePolicy_MoveToNode(unsigned, Node *, unsigned, unsigned);
  };
  struct EntryAccum {
    Entry entry;
    Node *right;
    void BSTBTreePolicy_EntryAccum_AdoptNodeEntry(Node *, unsigned);
  };
  struct NoOpFunctor {};
  template <class Functor> struct PreviousValueInvokedDetect {
    Functor *visitor;
    unsigned countAdded;
  };
  Node *BSTBTreePolicy_NewNode();
  template <class Visitor>
  bool InsertEntry(Node *, unsigned &, EntryAccum &, const Key &, const Key &,
                   Visitor &, bool);
};

// src: PDB, BSTBTreePolicy::InsertEntry for the unsigned int scrap set.
template <>
bool UInt32ScrapTree::InsertEntry(
    Node *node, unsigned &split, EntryAccum &result, const Key &key,
    const Key &value, PreviousValueInvokedDetect<NoOpFunctor> &existing,
    bool unique) {
  const unsigned size = node->size;
  unsigned lo = 0, hi = size;
  while (lo < hi) {
    const unsigned mid = (lo + hi) >> 1;
    if (key <= node->keys[mid].key)
      hi = mid;
    else
      lo = mid + 1;
  }
  if (hi < size && node->keys[hi].key == key) {
    if (!unique) {
      existing.countAdded = 0;
      return true;
    }
    existing.countAdded = 0;
    return false;
  }
  EntryAccum incoming;
  incoming.right = 0;
  Node *child = node->children[hi];
  if (child) {
    bool ok = InsertEntry(child, split, incoming, key, value, existing, unique);
    if (!split)
      return ok;
  } else {
    incoming.entry.key = key;
    split = 1;
  }
  if (size < Capacity) {
    node->BSTBTreePolicy_ShiftRight(hi, size);
    new (node->keys + hi) Entry(incoming.entry);
    node->children[hi + 1] = incoming.right;
    node->size = size + 1;
    split = 0;
    return true;
  }
  Node *right = BSTBTreePolicy_NewNode();
  if (hi < Half) {
    result.BSTBTreePolicy_EntryAccum_AdoptNodeEntry(node, Half - 1);
    const unsigned moveCount = Half - 1 - hi;
    if (moveCount) {
      size_t bytes = moveCount * sizeof(Entry);
      memmove_s(node->keys + hi + 1, bytes, node->keys + hi, bytes);
      bytes = moveCount * sizeof(Node *);
      memmove_s(node->children + 2 + hi, bytes, node->children + 1 + hi, bytes);
    }
    new (node->keys + hi) Entry(incoming.entry);
    node->children[hi + 1] = incoming.right;
    memcpy_s(right->keys, Half * sizeof(Entry), node->keys + Half,
             Half * sizeof(Entry));
    memcpy_s(right->children + 1, Half * sizeof(Node *),
             node->children + Half + 1, Half * sizeof(Node *));
  } else {
    unsigned dest = 0;
    const unsigned shift = hi - Half;
    if (shift) {
      result.BSTBTreePolicy_EntryAccum_AdoptNodeEntry(node, Half);
      const unsigned prefix = shift - 1;
      right->BSTBTreePolicy_MoveToNode(0, node, Half + 1, prefix);
      new (right->keys + prefix) Entry(incoming.entry);
      right->children[prefix + 1] = incoming.right;
      dest = shift;
    } else {
      result.entry.key = incoming.entry.key;
      result.right = incoming.right;
    }
    if (dest < Half)
      right->BSTBTreePolicy_MoveToNode(dest, node, Half + dest, Half - dest);
  }
  node->size = Half;
  right->size = Half;
  right->children[0] = result.right;
  result.right = right;
  return true;
}
}   // namespace f4m_14018d700

// @f4 0x14018d9d0
// BSTBTreePolicy<unsigned int,unsigned int,BSTScrapSet<unsigned int>::Entry,BSTObjectArenaScrapAlloc,128,0>::InsertEntry<BSTBTreePolicy<unsigned int,unsigned int,BSTScrapSet<unsigned int>::Entry,BSTObje   bstbtree.h:461
namespace f4m_14018d9e0 {
struct BSTObjectArenaScrapAlloc {
    void* arena;
};
template <class Key> class BSTScrapSet {
public:
    struct Entry { Key key; Entry() {} Entry(const Entry& rhs) : key(rhs.key) {} };
};

extern bool BSTBTreePolicy_InsertEntry(void *self, void *apNode, unsigned &aruiHeightModified,
    void *arAccum, unsigned const &arKey, unsigned const &arValue,
    void *arPreviousValue, bool abRequireUnique);
extern void *BSTObjectArenaScrapAlloc_Allocate(BSTObjectArenaScrapAlloc const *self, unsigned auiSize);

template <class Key, class Value, class Entry, class Allocator, unsigned PageBytes, bool IsMap>
class BSTBTreePolicy;

typedef BSTBTreePolicy<unsigned, unsigned, BSTScrapSet<unsigned>::Entry,
                       BSTObjectArenaScrapAlloc, 128, false> UIntTree;
template <>
class BSTBTreePolicy<unsigned, unsigned, BSTScrapSet<unsigned>::Entry,
                     BSTObjectArenaScrapAlloc, 128, false> : public BSTObjectArenaScrapAlloc {
    typedef BSTScrapSet<unsigned>::Entry Entry;
    struct Node {
        Entry keys[8];
        Node *children[9];
        unsigned size;
    };
    struct EntryAccum { Entry entry; Node *right; EntryAccum() : right(0) {} };
    struct NoOpFunctor {};
    template <class Visitor> struct PreviousValueInvokedDetect {
        Visitor &visitor;
        unsigned countAdded;
        PreviousValueInvokedDetect(Visitor& previous) : visitor(previous), countAdded(1) {}
    };
    unsigned uiActiveEntry, uiAllocatedSize;
    Node *pRoot, *pAvailNodes;
    template <class Visitor>
    bool InsertEntry(Node *&arpNode, const unsigned &arKey, const unsigned &arValue,
                     Visitor &arPreviousValue, bool abRequireUnique);
};

template <>
// src: PC_PDB_2019 0x14018d9e0
bool UIntTree::InsertEntry(Node *&arpNode, const unsigned &arKey, const unsigned &arValue,
                          NoOpFunctor &arPreviousValue, bool abRequireUnique)
{
    Node *oldRoot = arpNode;
    EntryAccum accum;
    unsigned uiheightModified = 0;
    PreviousValueInvokedDetect<NoOpFunctor> pvhid(arPreviousValue);
    bool inserted = BSTBTreePolicy_InsertEntry(this, oldRoot, uiheightModified, &accum,
                                  arKey, arValue, &pvhid, abRequireUnique);
    if (uiheightModified) {
        Node *root = pAvailNodes;
        if (root) {
            pAvailNodes = root->children[0];
        } else {
            root = static_cast<Node*>(BSTObjectArenaScrapAlloc_Allocate(this, 128));
            uiAllocatedSize += 8;
        }
        root->size = 1;
        root->children[0] = oldRoot;
        root->keys[0] = accum.entry;
        root->children[1] = accum.right;
        arpNode = root;
    }
    uiActiveEntry += pvhid.countAdded;
    return inserted;
}
}   // namespace f4m_14018d9e0

// @f4 0x14018dab0
// BSTBTreePolicy<unsigned int,unsigned int,BSTScrapSet<unsigned int>::Entry,BSTObjectArenaScrapAlloc,128,0>::InsertEntryAtRoot<BSTBTreePolicy<unsigned int,unsigned int,BSTScrapSet<unsigned int>::Entry,B   bstbtree.h:507
namespace f4m_14018dac0 {
extern "C" void *BSTObjectArenaScrapAlloc_Allocate(void *pool, unsigned int size);
extern "C" void BSTBTreePolicy_InsertEntry_2(void *pool, void *slot, unsigned long long a3,
                              unsigned long long a4, unsigned long long a5, bool a6);

// Pool node handed out by the allocator; links via the next pointer.
struct PoolNode_14018dac0 {
    char pad_a[0x20];
    PoolNode_14018dac0 *next;
    char pad_b[0x40];
    unsigned int state;
};

// Owner holding the active slot and the free list head.
struct SlotPool_14018dac0 {
    char pad_a[0xc];
    unsigned int node_count;
    PoolNode_14018dac0 *slot;
    PoolNode_14018dac0 *free_list;
};

// Acquires the pool slot from the free list or a fresh allocation,
// then forwards the arguments to the per-type handler.
// src: reasoned name
void AcquireSlotAndDispatch_14018dac0(SlotPool_14018dac0 *pool, unsigned long long a2,
                             unsigned long long a3, unsigned long long a4, bool a5) {
    if (pool->slot == 0) {
        PoolNode_14018dac0 *node = pool->free_list;
        if (node != 0) {
            pool->free_list = node->next;
        } else {
            node = (PoolNode_14018dac0 *)BSTObjectArenaScrapAlloc_Allocate(pool, 0x80);
            pool->node_count += 0x8;
        }
        node->state = 0;
        pool->slot = node;
        node->next = 0;
    }
    BSTBTreePolicy_InsertEntry_2(pool, (void *)&pool->slot, a2, a3, a4, a5);
}
}   // namespace f4m_14018dac0

// @f4 0x14018db50
// BSTBTreePolicy<unsigned int,unsigned int,BSTScrapSet<unsigned int>::Entry,BSTObjectArenaScrapAlloc,128,0>::SetAtIfNotPresentImpl<BSTBTreePolicy<unsigned int,unsigned int,BSTScrapSet<unsigned int>::Ent   bstbtree.h:280
namespace f4m_14018db60 {
void BSTBTreePolicy_InsertEntryAtRoot(void* first, void* second, void* third, void* fourth, uint8_t fifth);

void BSTBTreePolicy_SetAtIfNotPresentImpl(void* first, void* second, void* third, void* fourth)
{
    BSTBTreePolicy_InsertEntryAtRoot(first, second, third, fourth, 1);
}
}   // namespace f4m_14018db60

// @f4 0x14018db80
// BSScrapArray<NiPointer<QueuedPromoteReferencesTask> >::BSScrapArray<NiPointer<QueuedPromoteReferencesTask> >   bsscraparray.inl:35
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace f4m_14018db90 {
#ifndef F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
#define F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
class ScrapHeap;

#endif

extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t count, uint32_t elementSize);

#ifndef F4_ARRAY_STORAGE_DECLARED
#define F4_ARRAY_STORAGE_DECLARED
template <class Allocator>
struct ArrayStorage {
    Allocator allocator;
    BSTArrayBase array;
};
#endif

// Initialize empty backing storage, then allocate space for the requested element count.
ArrayStorage<BSScrapArrayAllocator>* BSScrapArray_ctor_2(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t count)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    BSTArrayBase_ctor(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    BSTArrayBase_InitialReserve(&storage->array, allocate, count, 8);
    return storage;
}
}   // namespace f4m_14018db90
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x14018dbf0
// BSTArray<`anonymous namespace'::QueuedDemote,BSTArrayHeapAllocator>::BSTArray<`anonymous namespace'::QueuedDemote,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_14018dc00 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_2(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_14018dc00

// @f4 0x14018dc10
// BSTArray<NiPointer<QueuedPromoteReferencesTask>,BSScrapArrayAllocator>::BSTArray<NiPointer<QueuedPromoteReferencesTask>,BSScrapArrayAllocator>   bstarray.inl:56
namespace f4m_14018dc20 {
class BSScrapArrayAllocator;

template <typename T>
struct BSTArrayAllocatorFunctor {
    virtual void unk00();

    void* owner;               // 0x08
};

void BSTArrayBase_ctor(void* array);
void BSTArrayBase_InitialReserve(void* array, BSTArrayAllocatorFunctor<BSScrapArrayAllocator>* functor,
                   unsigned int count, unsigned int elementSize);

struct ScrapArrayOwner {
    void* field00;             // 0x00
    void* field08;             // 0x08
    unsigned int field10;      // 0x10
    char unk14[4];
    char array[0x08];          // 0x18

    ScrapArrayOwner* BSTArray_ctor_3(unsigned int count);
};

ScrapArrayOwner* ScrapArrayOwner::BSTArray_ctor_3(unsigned int count)
{
    this->field00 = 0;
    this->field08 = 0;
    this->field10 = 0;
    BSTArrayBase_ctor(&this->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor;
    functor.owner = this;
    BSTArrayBase_InitialReserve(&this->array, &functor, count, 8);
    return this;
}
}   // namespace f4m_14018dc20

// @f4 0x14018dc80
// BSTArray<NiPointer<QueuedPromoteReferencesTask>,BSTArrayHeapAllocator>::BSTArray<NiPointer<QueuedPromoteReferencesTask>,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_14018dc90 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_4(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_14018dc90

// @f4 0x14018dcd0
// BSTBTree<unsigned int,unsigned int,BSTScrapSet<unsigned int>::Entry,BSTObjectArenaScrapAlloc,128,0>::BSTBTree<unsigned int,unsigned int,BSTScrapSet<unsigned int>::Entry,BSTObjectArenaScrapAlloc,128,0>   bstbtree.h:1212
namespace f4m_14018dce0 {
struct Result
{
    uint8_t unknown000[0x20];
    void* unknown020;
    uint8_t unknown028[0x40];
    uint32_t unknown068;
};

struct Object
{
    uint8_t unknown000[0x8];
    uint32_t unknown008;
    uint32_t unknown00c;
    Result* unknown010;
    void* unknown018;
};

void BSTObjectArenaScrapAllocBase_ctor(Object* object);
Result* BSTObjectArenaScrapAlloc_Allocate(Object* object, uint32_t size);

Object* BSTBTree_ctor(Object* object)
{
    BSTObjectArenaScrapAllocBase_ctor(object);
    object->unknown00c = 8;
    object->unknown008 = 0;
    object->unknown010 = nullptr;
    object->unknown018 = nullptr;
    Result* result = BSTObjectArenaScrapAlloc_Allocate(object, 0x80);
    result->unknown068 = 0;
    result->unknown020 = nullptr;
    object->unknown010 = result;
    return object;
}
}   // namespace f4m_14018dce0

// @f4 0x14018dd20
// BSTBTreePolicy<unsigned int,unsigned int,BSTScrapSet<unsigned int>::Entry,BSTObjectArenaScrapAlloc,128,0>::BSTBTreePolicy<unsigned int,unsigned int,BSTScrapSet<unsigned int>::Entry,BSTObjectArenaScrap   bstbtree.h:212
namespace f4m_14018dd30 {
struct Result
{
    uint8_t unknown000[0x20];
    void* unknown020;
    uint8_t unknown028[0x40];
    uint32_t unknown068;
};

struct Object
{
    uint8_t unknown000[0x8];
    uint32_t unknown008;
    uint32_t unknown00c;
    Result* unknown010;
    void* unknown018;
};

void BSTObjectArenaScrapAllocBase_ctor(Object* object);
Result* BSTObjectArenaScrapAlloc_Allocate(Object* object, uint32_t size);

Object* BSTBTreePolicy_ctor(Object* object)
{
    BSTObjectArenaScrapAllocBase_ctor(object);
    object->unknown00c = 8;
    object->unknown008 = 0;
    object->unknown010 = nullptr;
    object->unknown018 = nullptr;
    Result* result = BSTObjectArenaScrapAlloc_Allocate(object, 0x80);
    result->unknown068 = 0;
    result->unknown020 = nullptr;
    object->unknown010 = result;
    return object;
}
}   // namespace f4m_14018dd30

// @f4 0x14018dd70
// BSTHashMapBase<BSTHashMapTraits<unsigned int,unsigned int,BSTBTreePolicy<unsigned int,unsigned int,BSTScrapSet<unsigned int>::Entry,BSTObjectArenaScrapAlloc,128,0> > >::BSTHashMapBase<BSTHashMapTraits   bsthashmap.h:151
namespace f4m_14018dd80 {
struct Result
{
    uint8_t unknown000[0x20];
    void* unknown020;
    uint8_t unknown028[0x40];
    uint32_t unknown068;
};

struct Object
{
    uint8_t unknown000[0x8];
    uint32_t unknown008;
    uint32_t unknown00c;
    Result* unknown010;
    void* unknown018;
};

void BSTObjectArenaScrapAllocBase_ctor(Object* object);
Result* BSTObjectArenaScrapAlloc_Allocate(Object* object, uint32_t size);

Object* BSTHashMapBase_ctor(Object* object)
{
    BSTObjectArenaScrapAllocBase_ctor(object);
    object->unknown00c = 8;
    object->unknown008 = 0;
    object->unknown010 = nullptr;
    object->unknown018 = nullptr;
    Result* result = BSTObjectArenaScrapAlloc_Allocate(object, 0x80);
    result->unknown068 = 0;
    result->unknown020 = nullptr;
    object->unknown010 = result;
    return object;
}
}   // namespace f4m_14018dd80

// @f4 0x14018ddc0
// BSTObjectArena<UnloadedRefData const *,BSTObjectArenaScrapAlloc,32>::BSTObjectArena<UnloadedRefData const *,BSTObjectArenaScrapAlloc,32>   bstobjectarena.h:145
namespace f4m_14018ddd0 {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_ctor(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace f4m_14018ddd0

// @f4 0x14018de00
// BSTScrapSet<unsigned int>::BSTScrapSet<unsigned int>   bstscrapset.h:48
namespace f4m_14018de10 {
struct Result
{
    uint8_t unknown000[0x20];
    void* unknown020;
    uint8_t unknown028[0x40];
    uint32_t unknown068;
};

struct Object
{
    uint8_t unknown000[0x8];
    uint32_t unknown008;
    uint32_t unknown00c;
    Result* unknown010;
    void* unknown018;
};

void BSTObjectArenaScrapAllocBase_ctor(Object* object);
Result* BSTObjectArenaScrapAlloc_Allocate(Object* object, uint32_t size);

Object* BSTScrapSet_ctor(Object* object)
{
    BSTObjectArenaScrapAllocBase_ctor(object);
    object->unknown00c = 8;
    object->unknown008 = 0;
    object->unknown010 = nullptr;
    object->unknown018 = nullptr;
    Result* result = BSTObjectArenaScrapAlloc_Allocate(object, 0x80);
    result->unknown068 = 0;
    result->unknown020 = nullptr;
    object->unknown010 = result;
    return object;
}
}   // namespace f4m_14018de10

// @f4 0x14018df50
// BSTArray<`anonymous namespace'::QueuedDemote,BSTArrayHeapAllocator>::~BSTArray<`anonymous namespace'::QueuedDemote,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_14018df60 {
struct Anonymous_namespace_QueuedDemote;  // `anonymous_namespace'::QueuedDemote
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<`anonymous_namespace'::QueuedDemote, BSTArrayHeapAllocator>
struct Anonymous_namespace_QueuedDemoteArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_2();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void Anonymous_namespace_QueuedDemoteArray::BSTArray_dtor_2()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_14018df60

// @f4 0x14018df90
// BSTArray<UnloadedRefData,BSTArrayHeapAllocator>::~BSTArray<UnloadedRefData,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_14018dfa0 {
struct UnloadedRefData;  // UnloadedRefData
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<UnloadedRefData, BSTArrayHeapAllocator>
struct UnloadedRefDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_3();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void UnloadedRefDataArray::BSTArray_dtor_3()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_14018dfa0

// @f4 0x14018dfd0
// BSTArray<NiPointer<QueuedPromoteReferencesTask>,BSScrapArrayAllocator>::~BSTArray<NiPointer<QueuedPromoteReferencesTask>,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_14018dfe0 {
// A reference-counted object that deletes itself on the last release.  src: PC_PDB_2019 (class name)
class QueuedPromoteReferencesTask
{
public:
    virtual ~QueuedPromoteReferencesTask();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    long refCount;
};

// A counted reference to an object.  src: PC_PDB_2019 (class name)
template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        T* held = object;
        if (held) {
            uint32_t newRefCount = _InterlockedDecrement(&held->refCount);
            if (newRefCount == 0) {
                delete held;
            }
        }
    }

    T* object;
};

// The block of a BSTArray taken from a thread's scrap heap.  src: PC_PDB_2019 (class name)
class BSScrapArrayAllocator
{
public:
    void Deallocate();

    uint64_t unk00;
    void* data;
    uint32_t capacity;
};

void BSTArrayBase_dtor(BSTArrayBase* base);

// The engine's dynamic array: the allocator's block followed by the element count.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray();

    void Clear(bool freeMemory)
    {
        T* items = static_cast<T*>(this->data);
        if (items) {
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i) {
                items[i].~T();
            }
            if (freeMemory) {
                this->Deallocate();
            }
            size = 0;
        }
    }
};

// Destroys every element, frees the block, and destroys the bases.
// src: PC_PDB_2019 0x14018dfe0
template <class T, class Allocator>
BSTArray<T, Allocator>::~BSTArray()
{
    Clear(true);
    BSTArrayBase_dtor(this);
}

template BSTArray<NiPointer<QueuedPromoteReferencesTask>, BSScrapArrayAllocator>::~BSTArray();
}   // namespace f4m_14018dfe0

// @f4 0x14018e040
// BSTArray<NiPointer<QueuedPromoteReferencesTask>,BSTArrayHeapAllocator>::~BSTArray<NiPointer<QueuedPromoteReferencesTask>,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_14018e050 {
// A reference-counted object that deletes itself on the last release.  src: PC_PDB_2019 (class name)
class QueuedPromoteReferencesTask
{
public:
    virtual ~QueuedPromoteReferencesTask();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    long refCount;
};

// A counted reference to an object.  src: PC_PDB_2019 (class name)
template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        T* held = object;
        if (held) {
            uint32_t newRefCount = _InterlockedDecrement(&held->refCount);
            if (newRefCount == 0) {
                delete held;
            }
        }
    }

    T* object;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// The engine's dynamic array: the allocator's block followed by the element count.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray();

    void Clear(bool freeMemory)
    {
        T* items = static_cast<T*>(this->data);
        if (items) {
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i) {
                items[i].~T();
            }
            if (freeMemory) {
                this->Deallocate();
            }
            size = 0;
        }
    }
};

// Destroys every element, frees the block, and destroys the bases.
// src: PC_PDB_2019 0x14018e050
template <class T, class Allocator>
BSTArray<T, Allocator>::~BSTArray()
{
    Clear(true);
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}

template BSTArray<NiPointer<QueuedPromoteReferencesTask>, BSTArrayHeapAllocator>::~BSTArray();
}   // namespace f4m_14018e050

// @f4 0x14018e100
// BSTBTreePolicy<unsigned int,unsigned int,BSTScrapSet<unsigned int>::Entry,BSTObjectArenaScrapAlloc,128,0>::~BSTBTreePolicy<unsigned int,unsigned int,BSTScrapSet<unsigned int>::Entry,BSTObjectArenaScra   bstbtree.h:237
namespace f4m_14018e110 {
struct BTree;

struct BTreePage
{
    uint32_t keys[8];
    union
    {
        BTreePage* children[9];
        BTreePage* nextFree;
    };
    uint32_t keyCount;
};

struct PageReleasePolicy {};

void BSTBTreePolicy_ClearNode(BTree* tree, BTreePage** child, const PageReleasePolicy* policy, bool freeStorage);
void BSTObjectArenaScrapAlloc_Deallocate(BTree* tree, BTreePage* page);
void BSTObjectArenaScrapAllocBase_dtor(BTree* tree);

struct BTree
{
    void* allocator;
    uint32_t size;
    uint32_t activeSlots;
    BTreePage* root;
    BTreePage* freePages;

    void BSTBTreePolicy_dtor();
};

void BTree::BSTBTreePolicy_dtor()
{
    BTreePage* page = root;
    if (page)
    {
        PageReleasePolicy policy;
        uint32_t remaining = page->keyCount;
        if (remaining)
        {
            BTreePage** child = page->children;
            do
            {
                BSTBTreePolicy_ClearNode(this, child, &policy, true);
                ++child;
            } while (--remaining);
            BSTBTreePolicy_ClearNode(this, child, &policy, true);
        }
        BSTObjectArenaScrapAlloc_Deallocate(this, page);
        activeSlots -= 8;
    }
    root = 0;
    BTreePage* const& head = freePages;
    BTreePage* freePage = head;
    if (freePage)
    {
        do
        {
            BTreePage* pageToFree = freePage;
            freePage = freePage->nextFree;
            BSTObjectArenaScrapAlloc_Deallocate(this, pageToFree);
        } while (freePage);
    }
    size = 0;
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace f4m_14018e110

// @f4 0x14018e1d0
// BSTObjectArena<UnloadedRefData const *,BSTObjectArenaScrapAlloc,32>::~BSTObjectArena<UnloadedRefData const *,BSTObjectArenaScrapAlloc,32>   bstobjectarena.h:149
namespace f4m_14018e1e0 {
// One block of the arena: 32 slots, then the link to the next block.
struct ArenaPage
{
    void* slots[32];
    ArenaPage* next;
};

struct ObjectArena
{
    void* unknown00;
    ArenaPage* head;        // 08: oldest block
    ArenaPage** tailLink;   // 10
    ArenaPage* current;     // 18: block being filled
    ArenaPage* freePages;   // 20
    void** writePos;        // 28
    void** readPos;         // 30
    uint32_t count;         // 38
};

void BSTObjectArenaScrapAlloc_Deallocate(ObjectArena* arena, ArenaPage* page);
void BSTObjectArenaScrapAllocBase_dtor(ObjectArena* arena);

inline void ReleaseHead(ObjectArena* arena, ArenaPage* page, ArenaPage* next)
{
    if (page == arena->current) {
        arena->writePos = 0;
        arena->readPos = 0;
        arena->tailLink = &arena->head;
        arena->current = 0;
    } else {
        arena->readPos = next->slots;
    }
    BSTObjectArenaScrapAlloc_Deallocate(arena, page);
    arena->head = next;
}

// Drops every queued slot, frees all blocks (used and spare), then finishes the clear.
void BSTObjectArena_dtor(ObjectArena* arena)
{
    while (arena->count) {
        ArenaPage* page = arena->head;
        ++arena->readPos;
        if (arena->readPos >= page->slots + 32) {
            ArenaPage* next = page->next;
            ReleaseHead(arena, page, next);
        }
        --arena->count;
    }
    while (arena->head) {
        ArenaPage* next = arena->head->next;
        ReleaseHead(arena, arena->head, next);
    }
    arena->current = 0;
    arena->writePos = 0;
    arena->readPos = 0;
    arena->tailLink = &arena->head;
    while (arena->freePages) {
        ArenaPage* next = arena->freePages->next;
        BSTObjectArenaScrapAlloc_Deallocate(arena, arena->freePages);
        arena->freePages = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(arena);
}
}   // namespace f4m_14018e1e0

// @f4 0x14018e4f0
// NiPointer<QueuedPromoteReferencesTask>::`scalar deleting destructor'
namespace f4m_14018e500 {
// NiPointer_scalar_deleting_destructor: deleting destructor of a holder that keeps one reference to a counted object.
// Drops the reference, deleting the object with the last one, then returns the holder to its
// pool when bit 0 of a_flags asks for it.

struct PoolState
{
    int state;
};

struct InstancePool
{
    unsigned char pad00[0x10];
};

extern InstancePool DAT_1438cc980;
extern PoolState DAT_1438cce00;

void MemoryManager_UpdateInitState(InstancePool* a_pool, PoolState* a_state);
void MemoryManager_Deallocate(InstancePool* a_pool, void* a_block, int a_unk);

class CountedObject
{
public:
    virtual ~CountedObject();

    unsigned char pad08[0x28];
    volatile long refCount;
};

struct CountedHolder
{
    CountedHolder* NiPointer_scalar_deleting_destructor(unsigned int a_flags);

    CountedObject* object;
};

CountedHolder* CountedHolder::NiPointer_scalar_deleting_destructor(unsigned int a_flags)
{
    CountedObject* counted = object;
    if (counted && _InterlockedDecrement(&counted->refCount) == 0) {
        delete counted;
    }
    if (a_flags & 1) {
        if (DAT_1438cce00.state != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, this, 0);
    }
    return this;
}
}   // namespace f4m_14018e500

// @f4 0x14018e560
// BGSDynamicPersistenceManager::`scalar deleting destructor'
namespace f4m_14018e570 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern void* DAT_1458d0888;
void BSTArray_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSDynamicPersistenceManager_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSTArray_dtor(apArg1, apArg2);
    DAT_1458d0888 = 0;
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_14018e570

// @f4 0x14018e5c0
// BSTScrapSet<unsigned int>::Entry::`scalar deleting destructor'
namespace f4m_14018e5d0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScrapSet_Entry_scalar_deleting_destructor(void* apArg1, unsigned char apArg2)
{
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_14018e5d0

// @f4 0x14018e610
// QueuedPromoteReferencesTask::`scalar deleting destructor'
namespace f4m_14018e620 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void QueuedPromoteReferencesTask_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* QueuedPromoteReferencesTask_scalar_deleting_destructor(void* object, uint32_t flags)
{
    QueuedPromoteReferencesTask_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_14018e620

// @f4 0x14018e680
// BSTArray<UnloadedRefData,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_14018e690 {
// UnloadedRefData
struct UnloadedRefData {
    uint32_t value0;
    uint32_t value1;
    uint32_t value2;
};

// BSTArray<UnloadedRefData, BSTArrayHeapAllocator>
struct UnloadedRefDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const UnloadedRefData& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t UnloadedRefDataArray::Add(const UnloadedRefData& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(UnloadedRefData));
    if (index != (uint32_t)-1) {
        new (&static_cast<UnloadedRefData*>(data)[index]) UnloadedRefData(item);
    }
    return index;
}
}   // namespace f4m_14018e690

// @f4 0x14018e700
// BSTArray<NiPointer<QueuedPromoteReferencesTask>,BSScrapArrayAllocator>::Add   bstarray.inl:584
namespace f4m_14018e710 {
// A reference-counted object; the count sits at +0x30.  src: reasoned name
struct ReferenceObject
{
    uintptr_t unknown0;
    uintptr_t unknown8;
    uintptr_t unknown10;
    uintptr_t unknown18;
    uintptr_t unknown20;
    uintptr_t unknown28;
    long referenceCount;
};

// A pointer that keeps its object alive.  src: reasoned name (copy increments the count)
struct ObjectPointer
{
    ReferenceObject* object;

    ObjectPointer(const ObjectPointer& source) : object(source.object)
    {
        Attach(source.object);
    }

    void Attach(ReferenceObject* value)
    {
        if (value)
            _InterlockedIncrement(&value->referenceCount);
        object = value;
    }
};

// BSScrapArrayAllocator: the heap block of a scrap array.  src: RTTI (class key)
class BSScrapArrayAllocator
{
public:
    void* heap;
    ObjectPointer* entries;
    uint32_t capacity;
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapAllocatorFunctor;

// BSTArray<ObjectPointer, BSScrapArrayAllocator>
struct ObjectArray : BSScrapArrayAllocator, BSTArrayBase
{
};

// Appends a copy of value, sharing its object, and hands back its index or -1.
uint32_t BSTArray_Add_6(ObjectArray* array, const ObjectPointer& value)
{
    ScrapAllocatorFunctor allocator(array);
    const uint32_t index = array->AddUninitialized(allocator, array->capacity, sizeof(ObjectPointer));
    if (index != uint32_t(-1))
        ::new (array->entries + index) ObjectPointer(value);
    return index;
}
}   // namespace f4m_14018e710

// @f4 0x14018e770
// BSTArray<NiPointer<QueuedPromoteReferencesTask>,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_14018e780 {
extern void* DAT_142c4a948;

struct QueuedPromoteReferencesTask;

struct NiPointerQueuedPromoteReferencesTask
{
    QueuedPromoteReferencesTask* m_pObject;
};

struct QueuedPromoteReferencesTask
{
    char pad00[0x30];
    unsigned int m_refCount;
};

unsigned int BSTArrayBase_AddUninitialized(void*, void*, unsigned int, unsigned int);

template <class T, class Allocator>
class BSTArrayAdd
{
public:
    unsigned int Add(const T& aValue);
    Allocator allocator;
    BSTArrayBase base;
};

// src: PC_PDB_2019 0x14018e780
unsigned int BSTArrayAdd<NiPointerQueuedPromoteReferencesTask, BSTArrayHeapAllocator>::Add(const NiPointerQueuedPromoteReferencesTask& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    unsigned int index = BSTArrayBase_AddUninitialized(&base, &functor, allocator.capacity, sizeof(NiPointerQueuedPromoteReferencesTask));
    if (index != 0xFFFFFFFF) {
        NiPointerQueuedPromoteReferencesTask* slot = (NiPointerQueuedPromoteReferencesTask*)allocator.data + index;
        if (slot) {
            QueuedPromoteReferencesTask* object = aValue.m_pObject;
            slot->m_pObject = object;
            object = aValue.m_pObject;
            if (object) {
                _InterlockedIncrement((long*)&object->m_refCount);
            }
            slot->m_pObject = object;
        }
    }
    return index;
}
}   // namespace f4m_14018e780

// @f4 0x14018e7e0
// BSTObjectArena<UnloadedRefData const *,BSTObjectArenaScrapAlloc,32>::Add   bstobjectarena.h:185
namespace f4m_14018e7f0 {
struct TargetObject
{
    uint8_t unknown000[0x38];
    uint32_t unknown038;
};

struct SourceObject
{
    void* unknown000;
};

struct DestinationObject
{
    void* unknown000;
};

DestinationObject* BSTObjectArena_Reserve(TargetObject* object, SourceObject* source);

uint32_t BSTObjectArena_Add(TargetObject* object, SourceObject* source)
{
    DestinationObject* result = BSTObjectArena_Reserve(object, source);
    if (result != NULL)
        result->unknown000 = source->unknown000;
    return object->unknown038 - 1;
}
}   // namespace f4m_14018e7f0

// @f4 0x14018e820
// BSTArray<`anonymous namespace'::QueuedDemote,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_14018e830 {
struct Anonymous_namespace_QueuedDemote;  // `anonymous_namespace'::QueuedDemote

// BSTArray<`anonymous_namespace'::QueuedDemote, BSTArrayHeapAllocator>
struct Anonymous_namespace_QueuedDemoteArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t Anonymous_namespace_QueuedDemoteArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(`anonymous_namespace'::QueuedDemote) */);
}
}   // namespace f4m_14018e830

// @f4 0x14018e860
// BSTArray<UnloadedRefData,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_14018e870 {
struct UnloadedRefData;  // UnloadedRefData

// BSTArray<UnloadedRefData, BSTArrayHeapAllocator>
struct UnloadedRefDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t UnloadedRefDataArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 12  /* sizeof(UnloadedRefData) */);
}
}   // namespace f4m_14018e870

// @f4 0x14018e8a0
// BSTArray<NiPointer<QueuedPromoteReferencesTask>,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_14018e8b0 {
struct NiPointerQueuedPromoteReferencesTask;  // NiPointer<QueuedPromoteReferencesTask>
class ScrapHeap;

// BSTArray<NiPointer<QueuedPromoteReferencesTask>, BSScrapArrayAllocator>
struct NiPointerQueuedPromoteReferencesTaskArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiPointerQueuedPromoteReferencesTaskArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(NiPointer<QueuedPromoteReferencesTask>) */);
}
}   // namespace f4m_14018e8b0

// @f4 0x14018e8e0
// BSTArray<NiPointer<QueuedPromoteReferencesTask>,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_14018e8f0 {
struct NiPointerQueuedPromoteReferencesTask;  // NiPointer<QueuedPromoteReferencesTask>

// BSTArray<NiPointer<QueuedPromoteReferencesTask>, BSTArrayHeapAllocator>
struct NiPointerQueuedPromoteReferencesTaskArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiPointerQueuedPromoteReferencesTaskArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(NiPointer<QueuedPromoteReferencesTask>) */);
}
}   // namespace f4m_14018e8f0

// @f4 0x14018e920
// BSTBTreePolicy<unsigned int,unsigned int,BSTScrapSet<unsigned int>::Entry,BSTObjectArenaScrapAlloc,128,0>::EntryAccum::AdoptNodeEntry   bstbtree.h:151
namespace f4m_14018e930 {
extern void (*imp_memcpy_s)(void*, size_t, const void*, size_t);

struct Stream_14018e930 {
    uint64_t unk00;
    uint64_t unk08;
};

struct Buf_14018e930 {
    uint32_t vals[8];
    uint64_t ptrs[1];
};

// src: reasoned name (copy 4-byte value and update stream pointer)
void BSTBTreePolicy_EntryAccum_AdoptNodeEntry(Stream_14018e930* dst, Buf_14018e930* buf, uint32_t idx) {
    imp_memcpy_s(dst, 4, &buf->vals[idx], 4);
    dst->unk08 = buf->ptrs[idx + 1];
}
}   // namespace f4m_14018e930

// @f4 0x14018e970
// BSTObjectArena<UnloadedRefData const *,BSTObjectArenaScrapAlloc,32>::Begin   bstobjectarena.h:554
namespace f4m_14018e980 {
// A two-pointer value: the position a chunk cursor reports and the queue it
// belongs to.
struct QueuePosition {
    void* first;
    void* second;

    QueuePosition() {}
    QueuePosition(const QueuePosition& other)
    {
        first = other.first;
        second = other.second;
    }
};

// Queue storage: the element marker, the block pointer, its block links and
// the position inside the current block.
struct ChunkedQueueState {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
};

// The two markers are equal, so the walk stays on the current block: report
// the block's position, or the link stored at the end of the block when the
// position has reached it.
static QueuePosition AtBlockEnd(ChunkedQueueState* cursor)
{
    QueuePosition position;
    void* value = cursor->unk28;

    if (cursor->unk18) {
        char* blockEnd = (char*)cursor->unk18 + 0x100;
        if (value >= (void*)blockEnd) {
            void* link = *(void**)blockEnd;
            if (link)
                value = link;
        }
    }
    position.first = value;
    position.second = 0;
    return position;
}

// The two markers differ, so the walk reports the element marker together
// with the pointer the cursor holds at 0x08; a null element yields a null
// position.
static QueuePosition AtElement(ChunkedQueueState* cursor)
{
    QueuePosition position;
    void* element = cursor->unk08;

    position.second = element;
    position.first = element ? cursor->unk30 : 0;
    return position;
}

// Writes the position the walk reached into out and returns out.
QueuePosition* BSTObjectArena_Begin(ChunkedQueueState* cursor, QueuePosition* out)
{
    *out = (cursor->unk30 == cursor->unk28) ? AtBlockEnd(cursor) : AtElement(cursor);
    return out;
}
}   // namespace f4m_14018e980

// @f4 0x14018e9e0
// BSTArray<`anonymous namespace'::QueuedDemote,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_14018e9f0 {
struct Anonymous_namespace_QueuedDemote;  // `anonymous_namespace'::QueuedDemote

// BSTArray<`anonymous_namespace'::QueuedDemote, BSTArrayHeapAllocator>
struct Anonymous_namespace_QueuedDemoteArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void Anonymous_namespace_QueuedDemoteArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_14018e9f0

// @f4 0x14018ea10
// BSTArray<UnloadedRefData,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_14018ea20 {
struct UnloadedRefData;  // UnloadedRefData

// BSTArray<UnloadedRefData, BSTArrayHeapAllocator>
struct UnloadedRefDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void UnloadedRefDataArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_14018ea20

// @f4 0x14018ea40
// BSTArray<NiPointer<QueuedPromoteReferencesTask>,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_14018ea50 {
// A reference-counted object that deletes itself on the last release.  src: PC_PDB_2019 (class name)
class QueuedPromoteReferencesTask
{
public:
    virtual ~QueuedPromoteReferencesTask();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    long refCount;
};

// A counted reference to an object.  src: PC_PDB_2019 (class name)
template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        T* held = object;
        if (held) {
            uint32_t newRefCount = _InterlockedDecrement(&held->refCount);
            if (newRefCount == 0) {
                delete held;
            }
        }
    }

    T* object;
};

// The block of a BSTArray taken from a thread's scrap heap.  src: PC_PDB_2019 (class name)
class BSScrapArrayAllocator
{
public:
    void Deallocate();

    uint64_t unk00;
    void* data;
    uint32_t capacity;
};

// The engine's dynamic array: the allocator's block followed by the element count.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    void Clear(bool freeMemory);
};

// Destroys every element, optionally frees the block, and empties the array.
// src: PC_PDB_2019 0x14018ea50
template <class T, class Allocator>
void BSTArray<T, Allocator>::Clear(bool freeMemory)
{
    T* items = static_cast<T*>(this->data);
    if (items) {
        uint32_t count = size;
        for (uint32_t i = 0; i < count; ++i) {
            items[i].~T();
        }
        if (freeMemory) {
            this->Deallocate();
        }
        size = 0;
    }
}

template void BSTArray<NiPointer<QueuedPromoteReferencesTask>, BSScrapArrayAllocator>::Clear(bool);
}   // namespace f4m_14018ea50

// @f4 0x14018eac0
// BSTArray<NiPointer<QueuedPromoteReferencesTask>,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_14018ead0 {
// A reference-counted object that deletes itself on the last release.  src: PC_PDB_2019 (class name)
class QueuedPromoteReferencesTask
{
public:
    virtual ~QueuedPromoteReferencesTask();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    long refCount;
};

// A counted reference to an object.  src: PC_PDB_2019 (class name)
template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        T* held = object;
        if (held) {
            uint32_t newRefCount = _InterlockedDecrement(&held->refCount);
            if (newRefCount == 0) {
                delete held;
            }
        }
    }

    T* object;
};

// The engine's dynamic array: the allocator's block followed by the element count.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    void Clear(bool freeMemory);
};

// Destroys every element, optionally frees the block, and empties the array.
// src: PC_PDB_2019 0x14018ead0
template <class T, class Allocator>
void BSTArray<T, Allocator>::Clear(bool freeMemory)
{
    T* items = static_cast<T*>(this->data);
    if (items) {
        uint32_t count = size;
        for (uint32_t i = 0; i < count; ++i) {
            items[i].~T();
        }
        if (freeMemory) {
            this->Deallocate();
        }
        size = 0;
    }
}

template void BSTArray<NiPointer<QueuedPromoteReferencesTask>, BSTArrayHeapAllocator>::Clear(bool);
}   // namespace f4m_14018ead0

// @f4 0x14018eb40
// BSTObjectArena<UnloadedRefData const *,BSTObjectArenaScrapAlloc,32>::Clear   bstobjectarena.h:367
namespace f4m_14018eb50 {
// One block of the arena: 32 slots, then the link to the next block.
struct ArenaPage
{
    void* slots[32];
    ArenaPage* next;
};

struct ObjectArena
{
    void* unknown00;
    ArenaPage* head;        // 08: oldest block
    ArenaPage** tailLink;   // 10
    ArenaPage* current;     // 18: block being filled
    ArenaPage* freePages;   // 20
    void** writePos;        // 28
    void** readPos;         // 30
    uint32_t count;         // 38
};

void BSTObjectArenaScrapAlloc_Deallocate(ObjectArena* arena, ArenaPage* page);

inline void ReleaseHead(ObjectArena* arena, ArenaPage* page, ArenaPage* next, bool release)
{
    if (page == arena->current) {
        arena->writePos = 0;
        arena->readPos = 0;
        arena->tailLink = &arena->head;
        arena->current = 0;
    } else {
        arena->readPos = next->slots;
    }
    if (release) {
        BSTObjectArenaScrapAlloc_Deallocate(arena, page);
    } else {
        page->next = arena->freePages;
        arena->freePages = arena->head;
    }
    arena->head = next;
}

// Drops every queued slot; blocks are freed when release is set, else kept on the spare list.
void BSTObjectArena_Clear(ObjectArena* arena, bool release)
{
    while (arena->count) {
        ArenaPage* page = arena->head;
        ++arena->readPos;
        if (arena->readPos >= page->slots + 32) {
            ArenaPage* next = page->next;
            ReleaseHead(arena, page, next, release);
        }
        --arena->count;
    }
    while (arena->head) {
        ArenaPage* next = arena->head->next;
        ReleaseHead(arena, arena->head, next, release);
    }
    arena->current = 0;
    arena->writePos = 0;
    arena->readPos = 0;
    arena->tailLink = &arena->head;
    if (release) {
    while (arena->freePages) {
        ArenaPage* next = arena->freePages->next;
        BSTObjectArenaScrapAlloc_Deallocate(arena, arena->freePages);
        arena->freePages = next;
    }
    }
}
}   // namespace f4m_14018eb50

// @f4 0x14018ec90
// BSTObjectArena<UnloadedRefData const *,BSTObjectArenaScrapAlloc,32>::ClearFront   bstobjectarena.h:346
namespace f4m_14018eca0 {
// BSTObjectArena_ClearFront: drops the oldest slot of a pool that keeps its slots in linked blocks of 32. When the first block is
// used up it is unlinked and either given back to the allocator or kept on the free list; the pool starts over
// when that block was also the last. The pool is a private stand-in.

struct SlotBlock
{
    void* slots[32];
    SlotBlock* next;
};

struct SlotPool
{
    void BSTObjectArena_ClearFront(bool releaseBlock);

    uint8_t unknown000[8];
    SlotBlock* head;
    SlotBlock** tail;
    SlotBlock* current;
    SlotBlock* freeBlocks;
    void** writeCursor;
    void** readCursor;
    uint32_t count;
};

void BSTObjectArenaScrapAlloc_Deallocate(SlotPool* pool, SlotBlock* block);

void SlotPool::BSTObjectArena_ClearFront(bool releaseBlock)
{
    ++readCursor;
    if (readCursor >= head->slots + 32)
    {
        SlotBlock* next = head->next;
        if (head == current)
        {
            tail = &head;
            writeCursor = 0;
            readCursor = 0;
            current = 0;
        }
        else
        {
            readCursor = next->slots;
        }
        if (releaseBlock)
        {
            BSTObjectArenaScrapAlloc_Deallocate(this, head);
        }
        else
        {
            head->next = freeBlocks;
            freeBlocks = head;
        }
        head = next;
    }
    --count;
}
}   // namespace f4m_14018eca0

// @f4 0x14018ed20
// BSTBTreePolicy<unsigned int,unsigned int,BSTScrapSet<unsigned int>::Entry,BSTObjectArenaScrapAlloc,128,0>::ClearImpl   bstbtree.h:401
namespace f4m_14018ed30 {
extern void BSTBTreePolicy_ClearNode(void* self, void* a2, uint32_t* a3, bool flag);
extern void BSTObjectArenaScrapAlloc_Deallocate(void* self, void* node);

void BSTBTreePolicy_ClearImpl(void* self, bool freeNodes)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint32_t dummy;
    BSTBTreePolicy_ClearNode(self, base + 0x10, &dummy, freeNodes);
    if (freeNodes) {
        for (uint8_t* node = *reinterpret_cast<uint8_t**>(base + 0x18); node != nullptr; ) {
            uint8_t* cur = node;
            node = *reinterpret_cast<uint8_t**>(node + 0x20);
            BSTObjectArenaScrapAlloc_Deallocate(self, cur);
        }
    }
    *reinterpret_cast<uint32_t*>(base + 8) = 0;
}
}   // namespace f4m_14018ed30

// @f4 0x14018ed80
// BSTBTreePolicy<unsigned int,unsigned int,BSTScrapSet<unsigned int>::Entry,BSTObjectArenaScrapAlloc,128,0>::DeleteNode   bstbtree.h:1122
namespace f4m_14018ed90 {
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* self);

struct Node_14018ed90 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

struct List_14018ed90 {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10;
    Node_14018ed90* head;
};

extern "C" void BSTBTreePolicy_DeleteNode(List_14018ed90* self, Node_14018ed90* node, uint8_t flag)
{
    if (flag) {
        BSTObjectArenaScrapAlloc_Deallocate(self);
        self->unk0c += 0xFFFFFFF8;
        return;
    }
    Node_14018ed90* head = self->head;
    *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(node) + 0x68) = 0;
    *reinterpret_cast<Node_14018ed90**>(reinterpret_cast<uint8_t*>(node) + 0x20) = head;
    self->head = node;
}
}   // namespace f4m_14018ed90

// @f4 0x14018edc0
// BSTArray<`anonymous namespace'::QueuedDemote,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_14018edd0 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems()
{
}
}   // namespace f4m_14018edd0

// @f4 0x14018edd0
// BSTArray<UnloadedRefData,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_14018ede0 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_2()
{
}
}   // namespace f4m_14018ede0

// @f4 0x14018ede0
// BSTArray<NiPointer<QueuedPromoteReferencesTask>,BSScrapArrayAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_14018edf0 {
struct RefCountedObject
{
    virtual void unk00(int flags) = 0;

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    long refCount;
};

struct RefArray_14018edf0
{
    uint64_t unk00;
    RefCountedObject** items;
};

void BSTArray_DestructItems_3(RefArray_14018edf0* array, uint32_t startIndex, uint32_t count)
{
    RefCountedObject** slot = &array->items[startIndex];
    for (uint32_t i = 0; i < count; ++i)
    {
        RefCountedObject* object = *slot;
        if (object != 0 && _InterlockedDecrement(&object->refCount) == 0)
            object->unk00(1);
        ++slot;
    }
}
}   // namespace f4m_14018edf0

// @f4 0x14018ee30
// BSTArray<NiPointer<QueuedPromoteReferencesTask>,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_14018ee40 {
// Releases a_count ref-counted pointers of an array, starting at index a_start (deleting each that drops to zero).

class RefCounted30
{
public:
	virtual void DeleteThis(uint32_t a_flags);

	uint64_t unk08;              // 08
	uint64_t unk10;              // 10
	uint64_t unk18;              // 18
	uint64_t unk20;              // 20
	uint64_t unk28;              // 28
	long refCount;               // 30
};

struct PointerArray
{
	void BSTArray_DestructItems_4(uint32_t a_start, uint32_t a_count);

	RefCounted30** data;  // 00
};

void PointerArray::BSTArray_DestructItems_4(uint32_t a_start, uint32_t a_count)
{
	RefCounted30** entry = data + a_start;
	for (uint32_t i = 0; i < a_count; ++i) {
		RefCounted30* object = entry[i];
		if (object && _InterlockedDecrement(&object->refCount) == 0)
			object->DeleteThis(1);
	}
}
}   // namespace f4m_14018ee40

// @f4 0x14018ef20
// BSTArray<NiPointer<QueuedPromoteReferencesTask>,BSScrapArrayAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_14018ef30 {
struct DispatchView14018ef30 { const void* dispatch; void* receiver; };
extern const char DAT_142c49db8[];
void BSTArrayBase_InitialReserve(void* storage, const DispatchView14018ef30* view, uint32_t index, uint32_t width);

void BSTArray_InitialReserve(void* self, uint32_t index)
{
    DispatchView14018ef30 view = { DAT_142c49db8, self };
    BSTArrayBase_InitialReserve(static_cast<unsigned char*>(self) + 0x18, &view, index, 8);
}
}   // namespace f4m_14018ef30

// @f4 0x14018ef60
// BSTArray<`anonymous namespace'::QueuedDemote,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_14018ef70 {
struct Anonymous_namespace_QueuedDemote;  // `anonymous_namespace'::QueuedDemote

// BSTArray<`anonymous_namespace'::QueuedDemote, BSTArrayHeapAllocator>
struct Anonymous_namespace_QueuedDemoteArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void Anonymous_namespace_QueuedDemoteArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 16  /* sizeof(`anonymous_namespace'::QueuedDemote) */);
}
}   // namespace f4m_14018ef70

// @f4 0x14018ef90
// BSTArray<NiPointer<QueuedPromoteReferencesTask>,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_14018efa0 {
struct NiPointerQueuedPromoteReferencesTask;  // NiPointer<QueuedPromoteReferencesTask>

// BSTArray<NiPointer<QueuedPromoteReferencesTask>, BSTArrayHeapAllocator>
struct NiPointerQueuedPromoteReferencesTaskArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void NiPointerQueuedPromoteReferencesTaskArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 8  /* sizeof(NiPointer<QueuedPromoteReferencesTask>) */);
}
}   // namespace f4m_14018efa0

// @f4 0x14018efc0
// BSTBTreePolicy<unsigned int,unsigned int,BSTScrapSet<unsigned int>::Entry,BSTObjectArenaScrapAlloc,128,0>::MoveToNode   bstbtree.h:952
namespace f4m_14018efd0 {
// Parallel record table: 32-bit words from the start, 64-bit entries from offset 0x28.
struct ParallelTable
{
    uint32_t words[1];
    uint8_t unk_04[0x24];
    uint64_t entries[1];
};

// Copies a run of words and a run of 64-bit entries between two tables.
void BSTBTreePolicy_MoveToNode(ParallelTable* dest, uint32_t destIndex, ParallelTable* source, uint32_t sourceIndex, uint32_t count)
{
    if (count != 0)
    {
        memcpy_s(&dest->words[destIndex], count * sizeof(uint32_t), &source->words[sourceIndex], count * sizeof(uint32_t));
        memcpy_s(&dest->entries[destIndex], count * sizeof(uint64_t), &source->entries[sourceIndex], count * sizeof(uint64_t));
    }
}
}   // namespace f4m_14018efd0

// @f4 0x14018f050
// BSTBTreePolicy<unsigned int,unsigned int,BSTScrapSet<unsigned int>::Entry,BSTObjectArenaScrapAlloc,128,0>::NewNode   bstbtree.h:1100
namespace f4m_14018f060 {
extern void* BSTObjectArenaScrapAlloc_Allocate(void* pool, uint32_t size);

void* BSTBTreePolicy_NewNode(void* pool)
{
    uint8_t* node = *reinterpret_cast<uint8_t**>(static_cast<uint8_t*>(pool) + 0x18);
    if (node != nullptr) {
        *reinterpret_cast<void**>(static_cast<uint8_t*>(pool) + 0x18) =
            *reinterpret_cast<void**>(node + 0x20);
    } else {
        node = static_cast<uint8_t*>(BSTObjectArenaScrapAlloc_Allocate(pool, 0x80));
        *reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(pool) + 0xc) += 8;
    }
    *reinterpret_cast<void**>(node + 0x20) = nullptr;
    *reinterpret_cast<uint32_t*>(node + 0x68) = 0;
    return node;
}
}   // namespace f4m_14018f060

// @f4 0x14018f160
// BSTArray<`anonymous namespace'::QueuedDemote,BSTArrayHeapAllocator>::Remove   bstarray.inl:1040
namespace f4m_14018f170 {
struct ArrayEntry;

struct EntryArray
{
    ArrayEntry* entries;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t count;
};

void BSTArrayBase_MoveItems(uint32_t* count, ArrayEntry* entries, uint32_t destination,
                  uint32_t source, uint32_t tailCount, uint32_t elementSize);

void BSTArray_Remove(EntryArray* array, uint32_t index, uint32_t removeCount)
{
    uint32_t& count = array->count;
    if (removeCount == count)
    {
        if (array->entries)
            count = 0;
        return;
    }

    BSTArrayBase_MoveItems(&count, array->entries, index, index + removeCount,
                  count - index - removeCount, 0x10);
    count -= removeCount;
}
}   // namespace f4m_14018f170

// @f4 0x14018f1c0
// BSTArray<NiPointer<QueuedPromoteReferencesTask>,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_14018f1d0 {
extern "C" long _InterlockedDecrement(long volatile* value);

class IOTask {
public:
    virtual ~IOTask();

    long DecRefCount() {
        return _InterlockedDecrement(&iRefCount);
    }

private:
    unsigned __int64 iKey;
    IOTask* pLeft;
    IOTask* pRight;
    IOTask** ppRoot;
    unsigned __int64 uiParentAndBlack;
    volatile long iRefCount;
    unsigned eState;
    const bool bPausable;
    IOTask();
};

template <class T> class NiPointer {
public:
    ~NiPointer() {
        T* task = ptr;
        if (task) {
            const unsigned newRefCount = task->DecRefCount();
            if (newRefCount == 0)
                delete task;
        }
    }

private:
    T* ptr;
};

class QueuedPromoteReferencesTask : public IOTask {};
template <class T, class Allocator> class BSTArray;
template <> class BSTArray<NiPointer<QueuedPromoteReferencesTask>, BSTArrayHeapAllocator>
    : public BSTArrayHeapAllocator, public BSTArrayBase {
    void RemoveFast(unsigned int aiIndex, unsigned int aiHowMany);
};

// src: PC_PDB_2019 0x14018f1d0
void BSTArray<NiPointer<QueuedPromoteReferencesTask>, BSTArrayHeapAllocator>::RemoveFast(unsigned int aiIndex, unsigned int aiHowMany)
{
    typedef NiPointer<QueuedPromoteReferencesTask> Item;
    const unsigned remaining = size - aiIndex - aiHowMany;
    const unsigned moved = remaining < aiHowMany ? remaining : aiHowMany;
    Item* item = static_cast<Item*>(data) + aiIndex;
    for (unsigned int i = 0; i < aiHowMany; ++i)
        item[i].~Item();
    MoveItems(data, aiIndex, size - moved, moved, sizeof(Item));
    size -= aiHowMany;
}
}   // namespace f4m_14018f1d0

// @f4 0x14018f270
// BSTObjectArena<UnloadedRefData const *,BSTObjectArenaScrapAlloc,32>::RemoveHeadPage   bstobjectarena.h:105
namespace f4m_14018f280 {
struct QueuePage {
    void* entries[32];
    QueuePage* next;
};

struct PagedQueue {
    void* allocator;
    QueuePage* first;
    QueuePage** appendLink;
    QueuePage* last;
    QueuePage* freePages;
    void* readCursor;
    QueuePage* readPage;

    void BSTObjectArena_RemoveHeadPage(bool releasePage);
};

void BSTObjectArenaScrapAlloc_Deallocate(PagedQueue*, QueuePage*);

void PagedQueue::BSTObjectArena_RemoveHeadPage(bool releasePage)
{
    QueuePage*& head = first;
    QueuePage* page = head;
    QueuePage* next = page->next;
    if (page == last) {
        appendLink = &head;
        readCursor = 0;
        readPage = 0;
        last = 0;
    } else {
        readPage = next;
    }

    if (releasePage) {
        BSTObjectArenaScrapAlloc_Deallocate(this, page);
        head = next;
    } else {
        page->next = freePages;
        QueuePage* recycled = head;
        head = next;
        freePages = recycled;
    }
}
}   // namespace f4m_14018f280

// @f4 0x14018f2f0
// BSTObjectArena<UnloadedRefData const *,BSTObjectArenaScrapAlloc,32>::Reserve   bstobjectarena.h:72
namespace f4m_14018f300 {
struct PoolBlock_14018f300
{
    void* items[32];
    PoolBlock_14018f300* next;
};

struct BlockPool_14018f300
{
    uint64_t unk00;
    uint64_t unk08;
    PoolBlock_14018f300** tailLink;
    PoolBlock_14018f300* current;
    PoolBlock_14018f300* freeList;
    void** cursor;
    PoolBlock_14018f300* first;
    uint32_t count;
};

void* BSTObjectArenaScrapAlloc_Allocate(BlockPool_14018f300* pool, size_t size);

void** BSTObjectArena_Reserve(BlockPool_14018f300* pool)
{
    if (!pool->current || pool->cursor == pool->current->items + 32) {
        PoolBlock_14018f300* block = pool->freeList;
        if (block) {
            pool->freeList = block->next;
        } else {
            block = (PoolBlock_14018f300*)BSTObjectArenaScrapAlloc_Allocate(pool, sizeof(PoolBlock_14018f300));
        }
        if (block) {
            block->next = 0;
            *pool->tailLink = block;
            pool->tailLink = &block->next;
        }
        pool->current = block;
        pool->cursor = block->items;
        if (!pool->first) {
            pool->first = block;
        }
    }
    void** slot = pool->cursor;
    ++pool->count;
    pool->cursor = slot + 1;
    return slot;
}
}   // namespace f4m_14018f300

// @f4 0x14018f3a0
// BSTBTreePolicy<unsigned int,unsigned int,BSTScrapSet<unsigned int>::Entry,BSTObjectArenaScrapAlloc,128,0>::SetAtIfNotPresentImpl   bstbtree.h:291
namespace f4m_14018f3b0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    int mc; // +0xc
    void* m10; // +0x10
    Object2* m18; // +0x18
};

struct Object2
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
};

struct Object3
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
    uint8_t pad28[0x40];
    int m68; // +0x68
};

struct Object4
{
    int m0; // +0x0
    uint8_t pad4[0x1c];
    void* m20; // +0x20
    void* m28; // +0x28
    uint8_t pad30[0x38];
    int m68; // +0x68
};

struct StackObj40
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    void* m8; // +0x8
};

struct StackObj50
{
    void* m0; // +0x0
    int m8; // +0x8
};

unsigned char BSTBTreePolicy_InsertEntry(void*, void*, void*, void*, void*, void*, void*, unsigned char);
void* BSTObjectArenaScrapAlloc_Allocate(void*, int);

int BSTBTreePolicy_SetAtIfNotPresentImpl_2(Object* arKey, void* arValue, void* apArg1)
{
    char tmp;
    StackObj50 tmp2;
    StackObj40 tmp3;
    int tmp4;
    if (arKey->m10 == 0)
    {
        Object3* value4;
        if (arKey->m18 != 0)
        {
            void* value = arKey->m18;
            arKey->m18 = (Object2*)arKey->m18->m20;
            value4 = (Object3*)value;
        }
        else
        {
            void* result = BSTObjectArenaScrapAlloc_Allocate(arKey, 0x80);
            arKey->mc += 8;
            value4 = (Object3*)result;
        }
        value4->m68 = 0;
        arKey->m10 = value4;
        value4->m20 = 0;
    }
    void* value5 = arKey->m10;
    tmp2.m0 = &tmp;
    tmp3.m8 = 0;
    tmp4 = 0;
    tmp2.m8 = 1;
    unsigned char result2 = BSTBTreePolicy_InsertEntry(arKey, value5, &tmp4, &tmp3, arValue, apArg1, &tmp2, 1);
    if (tmp4 != 0)
    {
        Object4* value9;
        if (arKey->m18 != 0)
        {
            void* value7 = arKey->m18;
            arKey->m18 = (Object2*)arKey->m18->m20;
            value9 = (Object4*)value7;
        }
        else
        {
            void* result3 = BSTObjectArenaScrapAlloc_Allocate(arKey, 0x80);
            arKey->mc += 8;
            value9 = (Object4*)result3;
        }
        value9->m68 = 1;
        value9->m20 = value5;
        value9->m0 = tmp3.m0;
        value9->m28 = tmp3.m8;
        arKey->m10 = value9;
    }
    arKey->m8 += tmp2.m8;
    return result2;
}
}   // namespace f4m_14018f3b0

// @f4 0x14018f540
// BSTBTreePolicy<unsigned int,unsigned int,BSTScrapSet<unsigned int>::Entry,BSTObjectArenaScrapAlloc,128,0>::ShiftRight   bstbtree.h:883
namespace f4m_14018f550 {
struct Object
{
    uint32_t unknown000[10];
    uint64_t unknown028[2];
};

extern void (*imp_memmove_s)(void*, uint64_t, const void*, uint64_t);

void BSTBTreePolicy_ShiftRight(Object* object, uint32_t first, uint32_t last)
{
    uint32_t count = last - first;
    if (count == 0)
        return;
    uint64_t bytes = (uint64_t)count * 4;
    imp_memmove_s(object->unknown000 + first + 1, bytes, object->unknown000 + first, bytes);
    uint64_t otherBytes = (uint64_t)count * 8;
    imp_memmove_s(object->unknown028 + first + 1, otherBytes, object->unknown028 + first, otherBytes);
}
}   // namespace f4m_14018f550

// @f4 0x14018f610
// BSTObjectArena<UnloadedRefData const *,BSTObjectArenaScrapAlloc,32>::begin   bstobjectarena.h:555
namespace f4m_14018f620 {
struct Entry;

struct Block_14018f620
{
    Entry* slots[32];   // 0x000
    Entry* next;        // 0x100
};

struct Iterator_14018f620
{
    Iterator_14018f620(Entry* a_entry, void* a_owner) : entry(a_entry), owner(a_owner) {}

    Entry* entry;       // 00
    void* owner;        // 08
};

struct Container_14018f620
{
    uint64_t unk00;     // 00
    void* owner;        // 08
    uint64_t unk10;     // 10
    Block_14018f620* block;       // 18
    uint64_t unk20;     // 20
    Entry* end;         // 28
    Entry* cur;         // 30

    Entry* GetEndEntry() const
    {
        Entry* entry = end;
        Block_14018f620* b = block;
        if (b && entry >= (Entry*)&b->next && b->next)
            entry = b->next;
        return entry;
    }

    Iterator_14018f620 BSTObjectArena_begin();
};

Iterator_14018f620 Container_14018f620::BSTObjectArena_begin()
{
    return cur == end ? Iterator_14018f620(GetEndEntry(), 0) : Iterator_14018f620(owner ? cur : 0, owner);
}
}   // namespace f4m_14018f620

// @f4 0x1429ae0d0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_1429ae0e0 {
extern unsigned char DAT_1438cd038[];
void destroy_HandleEntries();
int atexit_f(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_HandleEntries() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_f(destroy_HandleEntries);
}
}   // namespace f4m_1429ae0e0

// @f4 0x1429ae100
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_1429ae110 {
extern uint8_t BSPointerHandleManager_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_HandleManagerLock(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_1429ae110

// @f4 0x1429ae110
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_1429ae120 {
extern uint8_t destroy_MaxKeyValue;
void* atexit_f(void*);

void* init_MaxKeyValue(void) {
    return atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_1429ae120

// @f4 0x1429ae120
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::Ent   bsresourcestreamer.h:162
namespace f4m_1429ae130 {
extern uint8_t destroy_MaxKeyValue_2;
void* atexit_f(void*);

void* init_MaxKeyValue_2(void) {
    return atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_1429ae130

// @f4 0x1429ae130
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_1429ae140 {
extern uint8_t destroy_MaxKeyValue_3;
void* atexit_f(void*);

void* init_MaxKeyValue_3(void) {
    return atexit_f(&destroy_MaxKeyValue_3);
}
}   // namespace f4m_1429ae140

// @f4 0x1429ae140
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_1429ae150 {
extern uint8_t destroy_MaxKeyValue_4;
void* atexit_f(void*);

void* init_MaxKeyValue_4(void) {
    return atexit_f(&destroy_MaxKeyValue_4);
}
}   // namespace f4m_1429ae150

// @f4 0x1429ae150
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_1429ae160 {
extern uint8_t destroy_MaxKeyValue_5;
void* atexit_f(void*);

void* init_MaxKeyValue_5(void) {
    return atexit_f(&destroy_MaxKeyValue_5);
}
}   // namespace f4m_1429ae160

// @f4 0x1429ae160
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_1429ae170 {
extern uint8_t destroy_MaxKeyValue_6;
void* atexit_f(void*);

void* init_MaxKeyValue_6(void) {
    return atexit_f(&destroy_MaxKeyValue_6);
}
}   // namespace f4m_1429ae170

// @f4 0x1429ae170
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_1429ae180 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_1429ae180

// @f4 0x1429ae190
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_1429ae1a0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_1429ae1a0

// @f4 0x1429ae1b0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_1429ae1c0 {
struct Object_1429ae1c0;

void SubgraphIdentifier_ctor(Object_1429ae1c0* object, bool flag); // constructor

extern Object_1429ae1c0 EmptyIdentifierSC_f;

// Static initialiser: constructs the object with the flag cleared.
void SubgraphDataUtils_init_EmptyIdentifierSC()
{
    SubgraphIdentifier_ctor(&EmptyIdentifierSC_f, false);
}
}   // namespace f4m_1429ae1c0

// @f4 0x1429ae1c0
// `anonymous namespace'::`dynamic initializer for 'PromoteLock''   bgsdynamicpersistencemanager.cpp:35
namespace f4m_1429ae1d0 {
extern uint32_t DAT_1458d46d4;

void init_PromoteLock()
{
    DAT_1458d46d4 = 0;
}
}   // namespace f4m_1429ae1d0

// @f4 0x1429ae1d0
// `anonymous namespace'::`dynamic initializer for 'QueuedActorDemoteA''   bgsdynamicpersistencemanager.cpp:349
namespace f4m_1429ae1e0 {
extern unsigned char DAT_1458d46d8[];
extern unsigned char DAT_1458d46e8[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_f(void (*)());
void destroy_QueuedActorDemoteA();

void init_QueuedActorDemoteA()
{
    BSTArrayHeapAllocator_ctor(DAT_1458d46d8);
    BSTArrayBase_ctor(DAT_1458d46e8);
    atexit_f(destroy_QueuedActorDemoteA);
}
}   // namespace f4m_1429ae1e0

// @f4 0x1429ae200
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_1429ae210 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_1429ae210

// @f4 0x1429ae220
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_1429ae230 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_1429ae230

// @f4 0x1429ae240
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_1429ae250 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_1429ae250

// @f4 0x1429ae260
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_1429ae270 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_1429ae270

// @f4 0x1429ae280
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_1429ae290 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_1429ae290

// @f4 0x1429ae2a0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_1429ae2b0 {
extern "C" float fBS2HkScaleSC_f;
extern "C" float vBS2HkScaleSC_f;
extern "C" float DAT_1458d4704;
extern "C" float DAT_1458d4708;

// src: reasoned name - copies the source float into the three component globals.
void bhkConvert_init_vBS2HkScaleSC()
{
    float v = fBS2HkScaleSC_f;
    vBS2HkScaleSC_f = v;
    DAT_1458d4704 = v;
    DAT_1458d4708 = v;
}
}   // namespace f4m_1429ae2b0

// @f4 0x1429ae2d0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_1429ae2e0 {
extern "C" float fHk2BSScaleSC;
extern "C" float vHk2BSScaleSC_f;
extern "C" float DAT_1458d46f4;
extern "C" float DAT_1458d46f8;

// src: reasoned name - copies the source float into the three component globals.
void bhkConvert_init_vHk2BSScaleSC()
{
    float v = fHk2BSScaleSC;
    vHk2BSScaleSC_f = v;
    DAT_1458d46f4 = v;
    DAT_1458d46f8 = v;
}
}   // namespace f4m_1429ae2e0

// @f4 0x142b58de0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142b58df0 {
class BSHandleRefObject142b58df0 {
public:
    virtual ~BSHandleRefObject142b58df0();
    virtual void DeleteThis();

    volatile long referenceCountAndFlags;
};

struct ObjectHandleSlot142b58df0 {
    BSHandleRefObject142b58df0* object;
    uint64_t handleState;
};

const int objectHandleSlotCount = 1 << 21;
extern ObjectHandleSlot142b58df0 DAT_1438cd038[objectHandleSlotCount];

// src: reasoned name from releasing every object reference in the global handle table.
void ReleaseObjectHandleTable_142b58df0()
{
    const long referenceCountMask = 0x3ff;
    int remaining = objectHandleSlotCount - 1;
    ObjectHandleSlot142b58df0* slot = DAT_1438cd038 + objectHandleSlotCount;
    do {
        BSHandleRefObject142b58df0* object = (--slot)->object;
        if (object && (_InterlockedDecrement(&object->referenceCountAndFlags) & referenceCountMask) == 0) {
            object->DeleteThis();
        }
    } while (--remaining >= 0);
}
}   // namespace f4m_142b58df0

// @f4 0x142b58e40
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142b58e50 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_7()
{
}
}   // namespace f4m_142b58e50

// @f4 0x142b58e50
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResourc
namespace f4m_142b58e60 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_8()
{
}
}   // namespace f4m_142b58e60

// @f4 0x142b58e60
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142b58e70 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_9()
{
}
}   // namespace f4m_142b58e70

// @f4 0x142b58e70
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142b58e80 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_10()
{
}
}   // namespace f4m_142b58e80

// @f4 0x142b58e80
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142b58e90 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_11()
{
}
}   // namespace f4m_142b58e90

// @f4 0x142b58e90
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142b58ea0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_12()
{
}
}   // namespace f4m_142b58ea0

// @f4 0x142b58ea0
// `anonymous namespace'::`dynamic atexit destructor for 'QueuedActorDemoteA''
namespace f4m_142b58eb0 {
extern int DAT_1458d46e8;
extern void* DAT_1458d46d8;
void BSTArray_DestructItems(void*, int, int);
void BSTArrayBase_dtor(void*);
void BSTArrayHeapAllocator_Deallocate(void*);
void BSTArrayHeapAllocator_dtor(void*);

void destroy_QueuedActorDemoteA()
{
    if (DAT_1458d46d8 != 0)
    {
        BSTArray_DestructItems(&DAT_1458d46d8, 0, DAT_1458d46e8);
        BSTArrayHeapAllocator_Deallocate(&DAT_1458d46d8);
        DAT_1458d46e8 = 0;
    }
    BSTArrayBase_dtor(&DAT_1458d46e8);
    BSTArrayHeapAllocator_dtor(&DAT_1458d46d8);
}
}   // namespace f4m_142b58eb0
