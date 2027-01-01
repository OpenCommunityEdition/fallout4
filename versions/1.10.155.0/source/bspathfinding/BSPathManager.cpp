#include "f4_common.h"
#include "BSPathingLocation.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include <windows.h>
#include "BSReadWriteLock.h"
#include "BSNonReentrantSpinLock.h"
#include <stdint.h>
#include <new>
#include "BSScrapArray.h"
#include "NiPoint3.h"
#include <string.h>
#include <Windows.h>
#include <xlocale>

// @f4 0x1424a4360
// BSPathManagerUtils::QIsTaskletThread   bspathmanager.cpp:1984
namespace f4m_1424a4370 {
extern "C" int atexit(void (*)(void));
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

extern void* DAT_1458cd0a8;
extern void* DAT_1458cd0b0;
extern void* DAT_1458cd0b8;
extern uint8_t DAT_1458cd0c1;
extern uint32_t DAT_1458cd0c8;
extern void QInstance_2_destroy_instance();

struct BSPathManagerTaskletThreadInfo
{
    uint8_t pad0[0x40];
    uint32_t threadId;
};

static bool QTaskletThreadIdMatches(uint32_t threadId)
{
    if ((DAT_1458cd0c8 & 1) == 0)
    {
        DAT_1458cd0c8 |= 1;
        DAT_1458cd0b0 = nullptr;
        DAT_1458cd0b8 = nullptr;
        DAT_1458cd0c1 = 0;
        DAT_1458cd0a8 = nullptr;
        atexit(&QInstance_2_destroy_instance);
    }
    return threadId == ((BSPathManagerTaskletThreadInfo*)DAT_1458cd0a8)->threadId;
}

namespace BSPathManagerUtils {
    bool QIsTaskletThread();
}

// src: PC_PDB_2019 0x1424a4370
bool BSPathManagerUtils::QIsTaskletThread()
{
    if ((DAT_1458cd0c8 & 1) == 0)
    {
        DAT_1458cd0c8 |= 1;
        DAT_1458cd0b0 = nullptr;
        DAT_1458cd0b8 = nullptr;
        DAT_1458cd0c1 = 0;
        DAT_1458cd0a8 = nullptr;
        atexit(&QInstance_2_destroy_instance);
    }
    return DAT_1458cd0a8 != nullptr && QTaskletThreadIdMatches(GetCurrentThreadId());
}
}   // namespace f4m_1424a4370

// @f4 0x1424a4420
// BSActorPathingMessage::BSActorPathingMessage   bspathmanager.cpp:69
namespace f4m_1424a4430 {
struct TargetStruct
{
    int32_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" TargetStruct* BSActorPathingMessage_ctor(TargetStruct* self)
{
    self->unk00 = -1;
    self->unk08 = 0;
    self->unk10 = 0;

    return self;
}
}   // namespace f4m_1424a4430

// @f4 0x1424a4440
// BSActorPathingMessage::BSActorPathingMessage   bspathmanager.cpp:78
namespace f4m_1424a4450 {
extern "C" long _InterlockedIncrement(long* addend);

struct RefCountedFirst
{
    uint8_t unknown000[8];
    long unknown008;
};

struct RefCountedSecond
{
    long unknown000;
};

struct Object
{
    uint32_t unknown000;
    uint8_t unknown004[4];
    RefCountedFirst* unknown008;
    RefCountedSecond* unknown010;
};

Object* BSActorPathingMessage_ctor_2(Object* object, uint32_t value, RefCountedFirst** first, RefCountedSecond** second)
{
    object->unknown000 = value;
    object->unknown008 = *first;
    RefCountedFirst* firstRef = *first;
    if (firstRef != NULL)
        _InterlockedIncrement(&firstRef->unknown008);
    object->unknown010 = *second;
    RefCountedSecond* secondRef = *second;
    if (secondRef != NULL)
        _InterlockedIncrement(&secondRef->unknown000);
    return object;
}
}   // namespace f4m_1424a4450

// @f4 0x1424a4480
// BSActorPathingMessage::BSActorPathingMessage   bspathmanager.cpp:87
namespace f4m_1424a4490 {
struct RefCountedA_1424a4490
{
    void* vtable;
    long refCount;
};

struct RefCountedB_1424a4490
{
    long refCount;
};

struct SourceData_1424a4490
{
    uint32_t value;          
    RefCountedA_1424a4490* first;      
    RefCountedB_1424a4490* second;     
};

struct DestData_1424a4490
{
    uint32_t value;          
    RefCountedA_1424a4490* first;      
    RefCountedB_1424a4490* second;     
};

DestData_1424a4490* BSActorPathingMessage_ctor_3(DestData_1424a4490* dest, const SourceData_1424a4490* src)
{
    dest->value = src->value;
    dest->first = src->first;
    RefCountedA_1424a4490* first = src->first;
    if (first)
        _InterlockedIncrement(&first->refCount);
    dest->second = src->second;
    RefCountedB_1424a4490* second = src->second;
    if (second)
        _InterlockedIncrement(&second->refCount);
    return dest;
}
}   // namespace f4m_1424a4490

// @f4 0x1424a44c0
// BSActorPathingMessage::operator=   bspathmanager.cpp:96
namespace f4m_1424a44d0 {
extern "C" void BSTSmartPointer_op_assign(void* a, void* b);

struct RefCounted_1424a44d0 {
    void** vtable;
    volatile long refCount;
};

struct Cls_1424a44d0 {
    uint32_t unk00;
    uint32_t pad04;
    RefCounted_1424a44d0* ptr08;
    uint8_t unk10[0x10];
};

extern "C" Cls_1424a44d0* BSActorPathingMessage_op_assign(Cls_1424a44d0* self, Cls_1424a44d0* other)
{
    self->unk00 = other->unk00;
    RefCounted_1424a44d0* src = other->ptr08;
    RefCounted_1424a44d0* dst = self->ptr08;
    if (src != dst) {
        if (src != nullptr) {
            _InterlockedIncrement(&src->refCount);
        }
        self->ptr08 = src;
        if (dst != nullptr) {
            if (_InterlockedDecrement(&dst->refCount) == 0) {
                void** vt = dst->vtable;
                typedef void (*DtorFn)(RefCounted_1424a44d0*, int);
                reinterpret_cast<DtorFn>(vt[0])(dst, 1);
            }
        }
    }
    BSTSmartPointer_op_assign(&self->unk10, &other->unk10);
    return self;
}
}   // namespace f4m_1424a44d0

// @f4 0x1424a4530
// BSActorPathingMessageQueue::Push   bspathmanager.cpp:112
namespace f4m_1424a4540 {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) {
        target->Lock();
    }
    ~LockGuard() {
        if (target) {
            target->Unlock();
        }
    }
    BSSpinLock* target;
};

struct Obj_1424a4540 {
    uint8_t unk00[8];
    uint8_t sub8[0x28];
    BSSpinLock lock;
};

extern "C" void BSTArray_Add(void* sub, void* arg);

bool BSActorPathingMessageQueue_Push(Obj_1424a4540* self, void* arg) {
    LockGuard guard(&self->lock);
    BSTArray_Add(self->sub8, arg);
    return true;
}
}   // namespace f4m_1424a4540

// @f4 0x1424a45b0
// BSActorPathingMessageQueue::TryPush   bspathmanager.cpp:123
namespace f4m_1424a45c0 {
// src: reasoned name unknown; kept as the placeholder.
// Runs BSTArray_Add on the inner object only if the spin lock can be taken without waiting; returns whether it ran.

extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

inline bool TryLock1424a45c0(BSSpinLock& lock)
{
    uint32_t thread = GetCurrentThreadId();
    bool locked;
    if (lock.owningThread == thread)
    {
        _InterlockedIncrement((long*)&lock.lockCount);
        locked = true;
    }
    else
    {
        locked = _InterlockedCompareExchange((long*)&lock.lockCount, 1, 0) == 0;
        if (locked)
        {
            lock.owningThread = thread;
            _mm_mfence();
        }
    }
    return locked;
}

inline void Unlock1424a45c0(BSSpinLock& lock)
{
    uint32_t count = lock.lockCount;
    uint32_t remaining = count - 1;
    if (remaining == 0)
    {
        lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock.lockCount, remaining, count);
    }
    else
    {
        _InterlockedDecrement((long*)&lock.lockCount);
    }
}

struct Inner1424a45c0
{
    void BSTArray_Add(void* argument);
};

struct Owner1424a45c0
{
    void* unk00;
    Inner1424a45c0 inner;
    uint8_t unk09[0x30 - 0x09];
    BSSpinLock lock;

    bool BSActorPathingMessageQueue_TryPush(void* argument);
};

bool Owner1424a45c0::BSActorPathingMessageQueue_TryPush(void* argument)
{
    bool locked = TryLock1424a45c0(lock);
    if (locked)
    {
        inner.BSTArray_Add(argument);
        Unlock1424a45c0(lock);
    }
    return locked;
}
}   // namespace f4m_1424a45c0

// @f4 0x1424a4820
// BSPathManager::BSPathManager   bspathmanager.cpp:1742
namespace f4m_1424a4830 {
// src: REASONED initializes the selected object fields to their observed default values.
uint8_t* InitializeFields8And10And19And0(uint8_t* fields) {
    *reinterpret_cast<uint64_t*>(fields + 8) = 0;
    *reinterpret_cast<uint64_t*>(fields + 16) = 0;
    fields[25] = 0;
    *reinterpret_cast<uint64_t*>(fields + 0) = 0;
    return fields;
}
}   // namespace f4m_1424a4830

// @f4 0x1424a49d0
// BSPathManager::Release   bspathmanager.cpp:1768
namespace f4m_1424a49e0 {
extern char DAT_1438cc980;      // the memory manager
extern int DAT_1438cce00;       // its initialization state (2 = ready)
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

extern "C" __declspec(dllimport) int __stdcall SetEvent(void* event);
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObjectEx(void* handle, unsigned long milliseconds, int alertable);

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

struct ScopedMemoryContext_1424a49e0
{
    explicit ScopedMemoryContext_1424a49e0(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext_1424a49e0() throw() { etMemContextS = saved; }

    uint32_t saved;
};

// worker thread object (dtor at 0x1424a6cd0)
class Worker_FUN_1424a6cd0
{
public:
    ~Worker_FUN_1424a6cd0() throw();

    static void operator delete(void* memory) throw()
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        ((MemoryManager*)&DAT_1438cc980)->Deallocate(memory, false);
    }

    char pad00[0x60];
    void* wakeEvent;    // 0x60
    void* thread;       // 0x68
    char pad70[4];
    bool running;       // 0x74
    bool quit;          // 0x75
};

struct WorkerHolder_1424a49e0
{
    Worker_FUN_1424a6cd0* worker;

    void BSPathManager_Release();
};

// Stops the worker thread, waits for it to exit and frees it.
void WorkerHolder_1424a49e0::BSPathManager_Release()
{
    ScopedMemoryContext_1424a49e0 context(0x4a);
    Worker_FUN_1424a6cd0* w = worker;
    w->running = false;
    SetEvent(w->wakeEvent);
    w->quit = true;
    SetEvent(w->wakeEvent);
    WaitForSingleObjectEx(w->thread, 0xffffffff, 0);
    delete worker;
    worker = 0;
}
}   // namespace f4m_1424a49e0

// @f4 0x1424a4e80
// BSPathManager::DrawPath   bspathmanager.cpp:1848
namespace f4m_1424a4e90 {
// Under memory context 8, hands the block to one of the owner's two allocators (+0x100 when the flag is set,
// +0x2e00 otherwise) through its virtual slot 1; always returns true. Real name unknown.

// The thread's current memory context id.
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() throw() { etMemContextS = saved; }
    uint32_t saved;
};

class BlockAllocator
{
public:
    virtual ~BlockAllocator();
    virtual void Release(void* block);

    void ReleaseBlock(void* block) throw() { Release(block); }
};

struct AllocatorPair
{
    char unk0000[0x100];
    BlockAllocator first;                     // 0100
    char unk0108[0x2e00 - 0x108];
    BlockAllocator second;                    // 2e00
};

struct AllocatorOwner
{
    bool BSPathManager_DrawPath(void* block, bool useFirst);

    AllocatorPair* allocators;
};

bool AllocatorOwner::BSPathManager_DrawPath(void* block, bool useFirst)
{
    MemoryContextScope scope(8);
    BlockAllocator& allocator = useFirst ? allocators->first : allocators->second;
    allocator.ReleaseBlock(block);
    return true;
}
}   // namespace f4m_1424a4e90

// @f4 0x1424a4ef0
// BSPathManager::DrawPath   bspathmanager.cpp:1855
namespace f4m_1424a4f00 {
extern __declspec(thread) uint32_t etMemContextS;

struct SavedContext
{
    uint32_t value;
};

struct Pool
{
    virtual ~Pool();
    virtual void Unk01(void* block);
};

struct PoolSet
{
    uint8_t unk0000[0x100];
    Pool primary;
    uint8_t unk0108[0x2cf8];
    Pool secondary;
};

struct PoolOwner
{
    PoolSet* pools;

    bool BSPathManager_DrawPath_2(void* block, bool usePrimary);
};

bool PoolOwner::BSPathManager_DrawPath_2(void* block, bool usePrimary)
{
    SavedContext saved = { etMemContextS };
    etMemContextS = 8;
    Pool* pool = usePrimary ? &pools->primary : &pools->secondary;
    pool->Unk01(block);
    etMemContextS = saved.value;
    return true;
}
}   // namespace f4m_1424a4f00

// @f4 0x1424a4f60
// BSPathManager::GetRayCastPath   bspathmanager.cpp:1870
namespace f4m_1424a4f70 {
struct Object;

struct Object
{
	unsigned __int64 u0;
};

extern __declspec(thread) unsigned int etMemContextS;
void PathManagerImpl_GetRayCastPath(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64);

void BSPathManager_GetRayCastPath(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned __int64 auiArg4)
{
	unsigned int v0 = etMemContextS;
	etMemContextS = 0x4a;
	PathManagerImpl_GetRayCastPath(apThis->u0, auiArg1, auiArg2, auiArg3, auiArg4);
	etMemContextS = v0;
}
}   // namespace f4m_1424a4f70

// @f4 0x1424a4fc0
// BSPathManager::GetRayCastPathToNavMesh   bspathmanager.cpp:1863
namespace f4m_1424a4fd0 {
struct Object;

struct Object
{
	unsigned __int64 u0;
};

extern __declspec(thread) unsigned int etMemContextS;
void PathManagerImpl_GetRayCastPathToNavmesh(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned char);

void BSPathManager_GetRayCastPathToNavMesh(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned __int64 auiArg4, unsigned char auiArg5)
{
	unsigned int v0 = etMemContextS;
	etMemContextS = 0x4a;
	PathManagerImpl_GetRayCastPathToNavmesh(apThis->u0, auiArg1, auiArg2, auiArg3, auiArg4, (unsigned char)((unsigned char)auiArg5));
	etMemContextS = v0;
}
}   // namespace f4m_1424a4fd0

// @f4 0x1424a5020
// BSPathManager::QueueHavokPathRequest   bspathmanager.cpp:1879
namespace f4m_1424a5030 {
void PathManagerImpl_QueueHavokPathRequest(void*);

void BSPathManager_QueueHavokPathRequest(void* apArg1)
{
    PathManagerImpl_QueueHavokPathRequest(*(void**)apArg1);
}
}   // namespace f4m_1424a5030

// @f4 0x1424a5030
// BSPathManager::Update   bspathmanager.cpp:1886
namespace f4m_1424a5040 {
// Runs PathManagerImpl_Update on the object at +0x0 inside the thread's memory context 0x4a, restoring the previous context afterwards.
// Real names unknown.

// The thread's current memory context id (a field of the thread-local block).
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for a scope.  Reasoned name.
struct MemoryContextScope1424a5040
{
    MemoryContextScope1424a5040(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope1424a5040() { etMemContextS = saved; }

    uint32_t saved;
};

struct Target1424a5040;
void PathManagerImpl_Update(Target1424a5040* target, void* argument) throw();

struct Owner1424a5040
{
    void Run(void* argument);
    Target1424a5040* target;   // 0
};

void Owner1424a5040::Run(void* argument)
{
    MemoryContextScope1424a5040 scope(0x4a);
    PathManagerImpl_Update(target, argument);
}
}   // namespace f4m_1424a5040

// @f4 0x1424a5120
// BSPathManager::QPaused   bspathmanager.cpp:1909
namespace f4m_1424a5130 {
// The object reached through the owner's first pointer field.
struct InnerObject {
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
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    void* unk90;
    uint32_t unk98;
};

// The owner of that object.
struct OuterObject {
    InnerObject* inner;
};

// True when the inner object's state word equals two.
bool BSPathManager_QPaused(OuterObject* self)
{
    InnerObject* inner = self->inner;
    return inner->unk98 == 2;
}
}   // namespace f4m_1424a5130

// @f4 0x1424a5190
// BSPathManager::QIdle   bspathmanager.cpp:1915
namespace f4m_1424a51a0 {
struct FUN_1424a51a0_Data
{
    uint8_t  unk00[0x98];
    uint32_t count; // 0x98
};

// Reasoned: whether the referenced data's count is 0.
struct FUN_1424a51a0_Ref
{
    FUN_1424a51a0_Data* data;
    bool BSPathManager_QIdle() const;
};

bool FUN_1424a51a0_Ref::BSPathManager_QIdle() const
{
    return data->count == 0;
}
}   // namespace f4m_1424a51a0

// @f4 0x1424a5250
// BSPathManager::SetRequestPathBuilder   bspathmanager.cpp:1955
namespace f4m_1424a5260 {
void PathManagerImpl_SetRequestPathBuilder(void*);

void BSPathManager_SetRequestPathBuilder(void* apArg1)
{
    PathManagerImpl_SetRequestPathBuilder(*(void**)apArg1);
}
}   // namespace f4m_1424a5260

// @f4 0x1424a5260
// BSPathManager::GetRequestPathBuilder   bspathmanager.cpp:1962
namespace f4m_1424a5270 {
void PathManagerImpl_GetRequestPathBuilder(void*);

void BSPathManager_GetRequestPathBuilder(void* apArg1)
{
    PathManagerImpl_GetRequestPathBuilder(*(void**)apArg1);
}
}   // namespace f4m_1424a5270

// @f4 0x1424a5270
// PathingTaskData::PathingTaskData   bspathmanager.cpp:595
namespace f4m_1424a5280 {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A lock that many readers or one writer can hold.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSReadWriteLock {
    BSReadWriteLock() : writerThread(0), lockCount(0) {}

    volatile uint32_t writerThread;
    volatile uint32_t lockCount;
};

// How many pathing tasks exist.  src: reasoned (.data)
extern uint32_t ActivePathingTaskDatas;

// One path request and the state of its search.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class PathingTaskData {
public:
    PathingTaskData();

    uint32_t state;
    void* request;
    void* messageQueue;
    void* path;
    void* searcher;
    BSReadWriteLock lock;
    BSTArray startNodes;
    BSTArray goalNodes;
    void* result;
    uint32_t flags;
    bool done;
    bool cancelled;
};

// src: modding community (Buffout 4 PDB)
PathingTaskData::PathingTaskData() : state(0), request(0), messageQueue(0), path(0), searcher(0), result(0), flags(0),
    done(false), cancelled(false)
{
    ++ActivePathingTaskDatas;
}
}   // namespace f4m_1424a5280

// @f4 0x1424a52f0
// PathingTaskData::PathingTaskData   bspathmanager.cpp:602
namespace f4m_1424a5300 {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A lock that many readers or one writer can hold.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSReadWriteLock {
    BSReadWriteLock() : writerThread(0), lockCount(0) {}

    volatile uint32_t writerThread;
    volatile uint32_t lockCount;
};

// How many pathing tasks exist.  src: reasoned (.data)
extern uint32_t ActivePathingTaskDatas;

// A counted pointer.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTSmartPointer {
    void* object;
};

// One path request and the state of its search.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class PathingTaskData {
public:
    PathingTaskData();
    PathingTaskData(BSTSmartPointer& request, BSTSmartPointer& messageQueue);

    // PathingTaskData::SetRequest  // src: modding community (Buffout 4 PDB)
    void PathingTaskData_Setup(BSTSmartPointer& request, BSTSmartPointer& messageQueue);

    uint32_t state;
    void* request;
    void* messageQueue;
    void* path;
    void* searcher;
    BSReadWriteLock lock;
    BSTArray startNodes;
    BSTArray goalNodes;
    void* result;
    uint32_t flags;
    bool done;
    bool cancelled;
};

// src: modding community (Buffout 4 PDB)
PathingTaskData::PathingTaskData(BSTSmartPointer& request, BSTSmartPointer& messageQueue) : state(0), request(0), messageQueue(0), path(0), searcher(0), result(0), flags(0),
    done(false), cancelled(false)
{
    ++ActivePathingTaskDatas;
    PathingTaskData_Setup(request, messageQueue);
}
}   // namespace f4m_1424a5300

// @f4 0x1424a5780
// PathingTaskData::Setup   bspathmanager.cpp:610
namespace f4m_1424a5790 {
class ShaderProperty {
public:
    virtual ~ShaderProperty();

    volatile long refCount;
};

struct TextureSet {
    volatile long refCount;
};

void BSActorPathingMessageQueue_scalar_deleting_destructor(TextureSet* set, uint32_t flags);

struct PropertyPointer {
    PropertyPointer& operator=(const PropertyPointer& other) {
        ShaderProperty* incoming = other.object;
        ShaderProperty* old = object;
        if (incoming != old) {
            if (incoming) {
                _InterlockedIncrement(&incoming->refCount);
            }
            object = incoming;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                delete old;
            }
        }
        return *this;
    }

    ShaderProperty* object;
};

struct TexturePointer {
    TexturePointer& operator=(const TexturePointer& other) {
        TextureSet* incoming = other.object;
        TextureSet* old = object;
        if (incoming != old) {
            if (incoming) {
                _InterlockedIncrement(&incoming->refCount);
            }
            object = incoming;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                BSActorPathingMessageQueue_scalar_deleting_destructor(old, 1);
            }
        }
        return *this;
    }

    TextureSet* object;
};

struct MaterialBinding {
    void PathingTaskData_Setup(const PropertyPointer& newProperty, const TexturePointer& newTextures);

    uint64_t unk00;
    PropertyPointer property;
    uint8_t unk10[0x50];
    TexturePointer textures;
};

// Sets both the shader property and the texture set.
void MaterialBinding::PathingTaskData_Setup(const PropertyPointer& newProperty, const TexturePointer& newTextures) {
    property = newProperty;
    textures = newTextures;
}
}   // namespace f4m_1424a5790

// @f4 0x1424a6a90
// PathManagerMessage::PathManagerMessage   bspathmanager.cpp:900
namespace f4m_1424a6aa0 {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
    int m8; // +0x8
};

struct Object2
{
    int m0; // +0x0
};


extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* PathingTaskData_dtor(void*);

void* PathManagerMessage_ctor(Object* apArg1)
{
    apArg1->m0 = 0;
    (&apArg1->m8)[0] = -1;
    void* value5 = apArg1->m0;
    if (apArg1->m0 != 0)
    {
        Object2* value = apArg1->m0;
        apArg1->m0 = 0;
        if (_InterlockedDecrement((long*)&value->m0) == 0)
        {
            PathingTaskData_dtor(value);
            if (DAT_1438cce00 != 2)
            {
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(DAT_1438cc980, value, 0);
        }
        value5 = value;
    }
    return apArg1;
}
}   // namespace f4m_1424a6aa0

// @f4 0x1424a6b60
// PathManagerMessage::operator=   bspathmanager.cpp:925
namespace f4m_1424a6b70 {
void BSTSmartPointer_op_assign_2(void*, void*);

void* PathManagerMessage_op_assign(void* apArg1, void* apArg2)
{
    BSTSmartPointer_op_assign_2(apArg1, apArg2);
    int32_t value = *(int32_t*)((uint8_t*)apArg2 + 8);
    *(int32_t*)((uint8_t*)apArg1 + 8) = value;
    return apArg1;
}
}   // namespace f4m_1424a6b70

// @f4 0x1424a6cc0
// PathManagerImpl::~PathManagerImpl   bspathmanager.cpp:949
namespace f4m_1424a6cd0 {
struct ScatterTable_1424a6cd0 {
    uint8_t unk00[8];                 
};

struct Message_1424a6cd0 {
    void* unk00;
    uint8_t unk08[8];
};

struct TaskQueue_1424a6cd0 {
    BSTArrayHeapAllocator allocator;  
    BSTArrayBase base;                
};

extern uint8_t DAT_14302e348[];

struct MessageQueue_1424a6cd0 {
    void* vtable;
    uint8_t unk008[0x2c78];
    void* unk2c80;
    uint8_t unk2c88[0x78];

    void Destroy()
    {
        unk2c80 = 0;
        vtable = DAT_14302e348;
    }
};

struct Manager_1424a6cd0 {
    void* vtable;                                    
    uint8_t unk08[0x58];                             
    HANDLE unk60;                                    
    HANDLE unk68;                                    
    uint8_t unk70[0x10];                             
    TaskQueue_1424a6cd0 unk80;
    uint8_t unk98[0x68];
    MessageQueue_1424a6cd0 unk100;
    MessageQueue_1424a6cd0 unk2e00;
    uint8_t unk5b00[0x10];
    ScatterTable_1424a6cd0 unk5b10;
};

extern uint8_t DAT_14302e330[];

void BSTSmartPointerIntrusiveRefCount_Release(void*);

extern "C" {
void BSTScatterTableBase_dtor(void* table);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);
void BSThread_dtor(Manager_1424a6cd0* object);
}

// src: PC_PDB_2019 0x1424a6cd0
void PathManagerImpl_dtor(Manager_1424a6cd0* object)
{
    BSTScatterTableBase_dtor(&object->unk5b10);

    object->unk2e00.Destroy();
    object->unk100.Destroy();

    TaskQueue_1424a6cd0* queue = &object->unk80;

    Message_1424a6cd0* message = (Message_1424a6cd0*)queue->allocator.data;
    if (message != 0) {
        uint32_t count = queue->base.size;
        for (uint32_t i = 0; i != count; ++i) {
            BSTSmartPointerIntrusiveRefCount_Release(message->unk00);
            ++message;
        }
        queue->allocator.Deallocate();
        queue->base.size = 0;
    }
    BSTArrayBase_dtor(&queue->base);
    BSTArrayHeapAllocator_dtor(&queue->allocator);

    object->vtable = DAT_14302e330;
    CloseHandle(object->unk68);
    CloseHandle(object->unk60);
    BSThread_dtor(object);
}
}   // namespace f4m_1424a6cd0

// @f4 0x1424a6da0
// PathManagerImpl::Initialize   bspathmanager.cpp:954
namespace f4m_1424a6db0 {
// The dedicated pathing-server thread.  src: reasoned name
struct PathingServer {
    char pad00[0x68];
    void* threadHandle;   // +0x68
    char pad70[0x04];
    uint8_t started;      // +0x74
    char pad75[0x23];
    void* pending98;      // +0x98
    char padA0[0x08];
    uint32_t fieldA8;     // +0xa8
    uint8_t fieldAC;      // +0xac
    char padAD[0x0b];
    uint32_t fieldB8;     // +0xb8
};

void BSThread_Initialize(PathingServer* self, int stackSize, const char* name);
void BSThread_SetThreadPriority(PathingServer* self, int priority);

extern "C" __declspec(dllimport) int __stdcall ResetEvent(void* handle);

// Starts the pathing server thread and resets its work state.  src: reasoned name
bool PathManagerImpl_Initialize(PathingServer* self)
{
    BSThread_Initialize(self, 0x10000, "Pathing Server");
    BSThread_SetThreadPriority(self, -1);

    if (!self->started) {
        ResetEvent(self->threadHandle);
        self->started = 1;
    }

    self->pending98 = 0;
    self->fieldA8 = 0;
    self->fieldAC = 0;
    self->fieldB8 = 0;
    return true;
}
}   // namespace f4m_1424a6db0

// @f4 0x1424a6e10
// PathManagerImpl::Release   bspathmanager.cpp:974
namespace f4m_1424a6e20 {
extern "C" __declspec(dllimport) int __stdcall SetEvent(void* handle);
extern "C" __declspec(dllimport) uint32_t __stdcall WaitForSingleObjectEx(void* handle, uint32_t milliseconds, int alertable);
extern "C" void* imp_SetEvent;
extern "C" void* imp_WaitForSingleObjectEx;

struct Cls_1424a6e20 {
    uint8_t unk00[0x60];
    void* handle60;
    void* handle68;
    uint8_t unk70[4];
    uint8_t flag74;
    uint8_t flag75;
};

extern "C" uint32_t PathManagerImpl_Release(Cls_1424a6e20* self)
{
    self->flag74 = 0;
    SetEvent(self->handle60);
    self->flag75 = 1;
    SetEvent(self->handle60);
    return WaitForSingleObjectEx(self->handle68, 0xFFFFFFFFU, 0);
}
}   // namespace f4m_1424a6e20

// @f4 0x1424a6e60
// PathManagerImpl::SendMessageTo   bspathmanager.cpp:1510
namespace f4m_1424a6e70 {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t arg);
void BSTArray_Add_2(void* sub, void* arg);
}

struct _1424a6e70_AutoLock {
    BSSpinLock* lock;
    _1424a6e70_AutoLock(BSSpinLock* l) : lock(l) { BSSpinLock_Lock(l, 0); }
    ~_1424a6e70_AutoLock() {
        if (lock) {
            uint32_t old = lock->lockCount;
            uint32_t next = old - 1;
            if (next == 0) {
                lock->owningThread = next;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, next, old);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }
};

struct _LockedUpdater_1424a6e70 {
    uint8_t pad00[0x78];
    BSSpinLock lock;
    uint8_t sub[8];

    void UpdateMember_1424a6e70(void* arg);
};

// Acquires member spin-lock and updates subobject via BSTArray_Add_2.
// src: reasoned name
void _LockedUpdater_1424a6e70::UpdateMember_1424a6e70(void* arg) {
    _1424a6e70_AutoLock guard(&lock);
    BSTArray_Add_2(sub, arg);
}
}   // namespace f4m_1424a6e70

// @f4 0x1424a7560
// PathManagerImpl::DrawPath   bspathmanager.cpp:1245
namespace f4m_1424a7570 {
extern "C" bool PathManagerImpl_DrawPath(void* self, uint32_t a2, uint8_t flag)
{
    uint8_t* p = static_cast<uint8_t*>(self);
    void** obj;
    if (flag) {
        obj = reinterpret_cast<void**>(p + 0x100);
    } else {
        obj = reinterpret_cast<void**>(p + 0x2E00);
    }
    void** vtable = static_cast<void**>(*obj);
    typedef void (*Fn)(void*);
    Fn fn = reinterpret_cast<Fn>(vtable[1]);
    fn(obj);
    return true;
}
}   // namespace f4m_1424a7570

// @f4 0x1424a75a0
// PathManagerImpl::DrawPath   bspathmanager.cpp:1256
namespace f4m_1424a75b0 {
extern "C" bool PathManagerImpl_DrawPath_2(void* self, uint32_t unused, bool flag)
{
    uint8_t* p = static_cast<uint8_t*>(self);
    if (flag) {
        p += 0x100;
    } else {
        p += 0x2E00;
    }
    void** vtbl = *reinterpret_cast<void***>(p);
    typedef void (*Fn)(void*);
    Fn fn = reinterpret_cast<Fn>(vtbl[1]);
    fn(p);
    return true;
}
}   // namespace f4m_1424a75b0

// @f4 0x1424a79a0
// PathManagerImpl::RequestPause   bspathmanager.cpp:1310
namespace f4m_1424a79b0 {
// Under the object's spin lock (+0xb0): an idle state (0) becomes 1 (clearing the following word), state 3
// becomes 2; the request counter (+0xb8) is bumped either way. Real names unknown.

void BSSpinLock_Lock(BSSpinLock* lock, const char* name) throw();   // BSSpinLock::Lock

// Holds a BSSpinLock for a scope.  src: modding community (BSAutoLock)
struct BSAutoLock1424a79b0
{
    BSAutoLock1424a79b0(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoLock1424a79b0()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            if (count - 1 == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, 0, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

struct StatefulObject1424a79b0
{
    void Request();

    char unk00[0x98];
    int32_t state;        // 98
    int32_t stateData;    // 9c
    char unka0[0xb0 - 0xa0];
    BSSpinLock lock;      // b0
    int32_t requests;     // b8
};

void StatefulObject1424a79b0::Request()
{
    BSAutoLock1424a79b0 locker(&lock);
    switch (state) {
    case 0:
        state = 1;
        stateData = 0;
        break;
    case 3:
        state = 2;
        break;
    }
    ++requests;
}
}   // namespace f4m_1424a79b0

// @f4 0x1424a7f50
// PathManagerImpl::TaskTryLock   bspathmanager.cpp:1481
namespace f4m_1424a7f60 {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) {
        target->Lock();
    }
    ~LockGuard() {
        if (target) {
            target->Unlock();
        }
    }
    BSSpinLock* target;
};

struct Obj_1424a7f60 {
    uint8_t unk00[0x98];
    uint32_t val98;
    uint32_t unk9c;
    BSSpinLock lock;
    uint32_t count;
};

bool PathManagerImpl_TaskTryLock(Obj_1424a7f60* self) {
    LockGuard guard(&self->lock);
    bool empty = (self->val98 == 0);
    if (empty) {
        ++self->count;
    }
    return empty;
}
}   // namespace f4m_1424a7f60

// @f4 0x1424a7fd0
// PathManagerImpl::TaskUnlock   bspathmanager.cpp:1492
namespace f4m_1424a7fe0 {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) {
        target->Lock();
    }
    ~LockGuard() {
        if (target) {
            target->Unlock();
        }
    }
    BSSpinLock* target;
};

struct Obj_1424a7fe0 {
    uint8_t unk00[0xa0];
    BSSpinLock lock;
    int32_t count;
};

void PathManagerImpl_TaskUnlock(Obj_1424a7fe0* self) {
    LockGuard guard(&self->lock);
    --self->count;
}
}   // namespace f4m_1424a7fe0

// @f4 0x1424a8600
// <lambda_86052b62d1e7bb4edac03888b0675c35>::operator()   bspathmanager.cpp:1106
namespace f4m_1424a8610 {
uint64_t BSJobs_JobList_AddJob(uint64_t, uint64_t, uint64_t, uint32_t);

extern unsigned char PathingTaskData_ProcessPhysicsPathingTask[];

uint32_t lambda_86052b62_op_call(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg3);
    const uint8_t value2 = *reinterpret_cast<const uint8_t*>(value1 + 0x68);
    if (value2 != 0) {
        const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1);
        const uint32_t value4 = *reinterpret_cast<const uint32_t*>(value3);
        *reinterpret_cast<uint8_t*>(value1 + 0x6d) = static_cast<uint8_t>(value4 == 0);
        const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
        const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arg3);
        const uint64_t value8 = *reinterpret_cast<const uint64_t*>(value6);
        const uint64_t callResult1 = BSJobs_JobList_AddJob(value8, reinterpret_cast<uintptr_t>(PathingTaskData_ProcessPhysicsPathingTask), value7, 0);
        const uint64_t value10 = *reinterpret_cast<const uint64_t*>(arg1);
        *reinterpret_cast<uint32_t*>(value10) = (*reinterpret_cast<const uint32_t*>(value10) + 1);
        return 1;
    }
    const uint8_t value3 = *reinterpret_cast<const uint8_t*>(value1 + 0x69);
    if (value3 == 0) {
        return 1;
    }
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint32_t value5 = *reinterpret_cast<const uint32_t*>(value4);
    *reinterpret_cast<uint8_t*>(value1 + 0x6d) = static_cast<uint8_t>(value5 == 0);
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    const uint64_t value8 = *reinterpret_cast<const uint64_t*>(arg3);
    const uint64_t value9 = *reinterpret_cast<const uint64_t*>(value7);
    const uint64_t callResult1 = BSJobs_JobList_AddJob(value9, reinterpret_cast<uintptr_t>(PathingTaskData_ProcessPhysicsPathingTask), value8, 0);
    const uint64_t value11 = *reinterpret_cast<const uint64_t*>(arg1);
    *reinterpret_cast<uint32_t*>(value11) = (*reinterpret_cast<const uint32_t*>(value11) + 1);
    return 1;
}
}   // namespace f4m_1424a8610

// @f4 0x1424a8660
// <lambda_51e1baebce256686ecbad5d4fb0dffa0>::operator()   bspathmanager.cpp:1120
namespace f4m_1424a8670 {
int64_t BSPrecisionTimer_GetTimer();
int atexit_f(void (*func)());

// A countdown measured in performance-counter ticks.
struct TickTimer {
    void* unk00;
    int64_t start;
    int64_t duration;
    bool unk18;
    bool unk19;

    bool IsExpired() const { return duration != 0 && BSPrecisionTimer_GetTimer() - start > duration; }
};

// The shared timer, the guard bit that records its construction, and its exit-time cleanup.
extern TickTimer DAT_1458cd0a8;
extern uint32_t DAT_1458cd0c8;
void QInstance_2_destroy_instance_2();

// Returns the shared timer, constructing it and registering its cleanup on first use.
inline TickTimer& GetTimer()
{
    if (!(DAT_1458cd0c8 & 1)) {
        DAT_1458cd0c8 |= 1;
        DAT_1458cd0a8.start = 0;
        DAT_1458cd0a8.duration = 0;
        DAT_1458cd0a8.unk19 = false;
        DAT_1458cd0a8.unk00 = 0;
        atexit_f(QInstance_2_destroy_instance_2);
    }
    return DAT_1458cd0a8;
}

// The object whose pending work is flushed before the timer is read.
struct TimedOwner {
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
    bool unk68;
    bool unk69;
};

void PathingTaskData_ProcessPhysicsPathingTask_2(TimedOwner* owner);

// Flushes the owner's pending work, then returns nonzero while the shared timer has not run out.
int lambda_51e1baeb_op_call(void*, void*, TimedOwner** ownerRef)
{
    TimedOwner* owner = *ownerRef;
    if (owner->unk68 || owner->unk69) {
        PathingTaskData_ProcessPhysicsPathingTask_2(owner);
    }
    return !GetTimer().IsExpired();
}
}   // namespace f4m_1424a8670

// @f4 0x1424a8730
// <lambda_0e022c9fd02e0c8f945772d4ffe4a671>::operator()   bspathmanager.cpp:1131
namespace f4m_1424a8740 {
uint64_t PathManagerServer_AttachTask(uint64_t, uint64_t);

uint32_t lambda_0e022c9f_op_call(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg3);
    const uint8_t value2 = *reinterpret_cast<const uint8_t*>(value1 + 0x68);
    if (value2 != 0) {
        return 1;
    }
    const uint8_t value3 = *reinterpret_cast<const uint8_t*>(value1 + 0x69);
    if (value3 != 0) {
        return 1;
    }
    const uint8_t value4 = *reinterpret_cast<const uint8_t*>(value1 + 0x6c);
    if (value4 == 0) {
        return 1;
    }
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg1);
    PathManagerServer_AttachTask(value5, arg3);
    return 1;
}
}   // namespace f4m_1424a8740

// @f4 0x1424a8760
// BSCRC32::CRC<BSPathingRequest *>   bscrc32.h:107
namespace f4m_1424a8770 {
extern "C" {
void BSCRC32_GenerateCRC(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *value, seed);
    return hash;
}
}   // namespace f4m_1424a8770

// @f4 0x1424a8780
// BSCRC32::CRC<BSPathingRequest *>   bscrc32.h:96
namespace f4m_1424a8790 {
void BSCRC32_GenerateCRC(uint32_t*, uint64_t, uint32_t);

uint32_t BSCRC32_CRC_2(uint64_t* source, uint32_t scale, uint32_t count)
{
    uint32_t value;
    BSCRC32_GenerateCRC(&value, *source, scale);
    return value;
}
}   // namespace f4m_1424a8790

// @f4 0x1424a87c0
// BSTScatterTableKernel<BSTScatterTableTraits<BSPathingRequest *,BSTSmartPointer<PathingTaskData,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPath   bstscattertable.h:606
namespace f4m_1424a87d0 {
// Releases the entry's value object.  src: reasoned (call on removal)
extern void BSTSmartPointerIntrusiveRefCount_Release(void* value);

struct ScatterTableEntry1424a87d0
{
    uint64_t key;
    void* value;
    ScatterTableEntry1424a87d0* next;
};

struct ScatterTable1424a87d0
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry1424a87d0* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, unlinks and destroys the entry)
bool ScatterTable_Remove_1424a87d0(ScatterTable1424a87d0* table, ScatterTableEntry1424a87d0* entries, uint32_t hash, const uint64_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry1424a87d0* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry1424a87d0* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    ScatterTableEntry1424a87d0* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                        BSTSmartPointerIntrusiveRefCount_Release(entry->value);
                    } else {
                        entry->next = 0;
                        BSTSmartPointerIntrusiveRefCount_Release(entry->value);
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_1424a87d0

// @f4 0x1424a8980
// BSTArray<BSPathingNode,BSScrapArrayAllocator>::ConstructItems<BSPathingNode const &>   bstarray.inl:1352
namespace f4m_1424a8990 {
struct FormatResource;
struct FormatName;

struct FormatStyle;
FormatStyle* BSPathingNode_ctor(FormatStyle* destination, const FormatStyle& source) throw();

struct FormatStyle
{
    __forceinline FormatStyle(const FormatStyle& source) throw()
    {
        BSPathingNode_ctor(this, source);
    }

    uint32_t color;
    float size;
    float spacing;
    const FormatName* name;
    const FormatName* alternateName;
    FormatResource* resource;
    uint16_t attributes;
    uint8_t alignment;
    uint8_t styleFlags;
    FormatResource* overrideResource;
    uint32_t overrideColor;
    float overrideSize;
    uint32_t overrideFlags;
};

struct StyleArray
{
    void* heap;
    FormatStyle* entries;
};


void BSTArray_ConstructItems(StyleArray* array, uint32_t start, uint32_t count, const FormatStyle& source)
{
    FormatStyle* destination = array->entries + start;
    if (count != 0)
    {
        size_t remaining = count;
        do
        {
            new (destination) FormatStyle(source);
            ++destination;
        }
        while (--remaining != 0);
    }
}
}   // namespace f4m_1424a8990

// @f4 0x1424a8a20
// BSTArray<BSPathingNode,BSTArrayHeapAllocator>::CopyTo<BSPathingNode,BSScrapArrayAllocator>   bstarray.inl:166
namespace f4m_1424a8a30 {
// Reference counter of the engine's intrusive smart pointers.  // src: PC_PDB_2019
struct BSIntrusiveRefCounted
{
    uint32_t IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    uint32_t DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    uint32_t uiRefCount;
};

// The message a path node carries an action for.  // src: PC_PDB_2019
class MovementMessage : public BSIntrusiveRefCounted
{
public:
    virtual ~MovementMessage();
};

// Intrusive smart pointer: assigning releases the old target and takes a reference on the new one.  // src: CommonLibF4
template <class T, template <class> class RefManager>
class BSTSmartPointer
{
public:
    BSTSmartPointer& operator=(const BSTSmartPointer& arRHS)
    {
        if (arRHS.pPtr != pPtr) {
            T* pOld = pPtr;
            T* pNew = arRHS.pPtr;
            if (pNew)
                pNew->IncRef();
            pPtr = pNew;
            if (pOld && pOld->DecRef() == 0)
                delete pOld;
        }
        return *this;
    }

    T* pPtr;  // 0x00
};

// Copies a location's position, cell and triangle.  // BSPathingLocation::operator= at 0x1424891f0
extern "C" void BSPathingLocation_op_assign(BSPathingLocation* pDest, const BSPathingLocation* pSource);

// Copy a vector field by field.  // src: reasoned
inline void AssignPoint(NiPoint3& arDest, const NiPoint3& arSource)
{
    arDest.x = arSource.x;
    arDest.y = arSource.y;
    arDest.z = arSource.z;
}

// One waypoint of a built path: where it is and how it is left.  // src: PC_PDB_2019
class BSPathingNode
{
public:
    BSPathingLocation Location;                                                          // 0x00
    BSTSmartPointer<MovementMessage, BSTSmartPointerIntrusiveRefCount> spActionAtNode;   // 0x30
    NiPoint3 Tangent;                                                                    // 0x38
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apEntry) : pEntry(apEntry) {}

        const T& operator*() const { return *pEntry; }
        const_iterator& operator++() { ++pEntry; return *this; }
        bool operator!=(const const_iterator& arRhs) const { return pEntry != arRhs.pEntry; }

        const T* pEntry;
    };

    const_iterator begin() const
    {
        const T* first = 0;
        if (size)
            first = static_cast<const T*>(this->data);
        return const_iterator(first);
    }

    const_iterator end() const
    {
        const T* last;
        if (!size)
            last = 0;
        else
            last = static_cast<const T*>(this->data) + size;
        return const_iterator(last);
    }

    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }

    uint32_t Add(const T& arItem);
    bool SetSize(uint32_t auiSize);

    template <class T2, class Allocator2>
    bool CopyTo(BSTArray<T2, Allocator2>& arDestArray) const;
};

// Copies every node into the destination array, growing it only when its buffer is too small.
// src: PC_PDB_2019 0x1424a8a30
template <>
template <>
bool BSTArray<BSPathingNode, BSTArrayHeapAllocator>::CopyTo<BSPathingNode, BSScrapArrayAllocator>(BSTArray<BSPathingNode, BSScrapArrayAllocator>& arDestArray) const
{
    bool bResult = false;
    if (arDestArray.size >= size)
    {
        uint32_t uiIndex = 0;
        for (const BSPathingNode& rItem : *this)
        {
            BSPathingNode& rDest = arDestArray[uiIndex++];
            BSPathingLocation_op_assign(&rDest.Location, &rItem.Location);
            rDest.spActionAtNode = rItem.spActionAtNode;
            AssignPoint(rDest.Tangent, rItem.Tangent);
        }
        arDestArray.SetSize(size);
        bResult = true;
    }
    else
    {
        const uint32_t uiCapacity = arDestArray.capacity;
        if (uiCapacity >= size
            || arDestArray.SetAllocSize(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(&arDestArray), uiCapacity, size, sizeof(BSPathingNode)))
        {
            uint32_t uiIndex = 0;
            const uint32_t uiDestSize = arDestArray.size;
            for (const BSPathingNode& rItem : *this)
            {
                if (uiIndex < uiDestSize)
                {
                    BSPathingNode& rDest = arDestArray[uiIndex++];
                    BSPathingLocation_op_assign(&rDest.Location, &rItem.Location);
                    rDest.spActionAtNode = rItem.spActionAtNode;
                    AssignPoint(rDest.Tangent, rItem.Tangent);
                }
                else
                {
                    arDestArray.Add(rItem);
                }
            }
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace f4m_1424a8a30

// @f4 0x1424a8c30
// BSTScatterTableBase<BSTScatterTableTraits<BSPathingRequest *,BSTSmartPointer<PathingTaskData,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPathin   bstscattertable.h:1505
namespace f4m_1424a8c40 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// A request for a path.  src: modding community (Buffout 4 PDB, name)
class BSPathingRequest;

// The work of one pathing task.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (flags at +0x68,
// +0x69 and +0x6c)
class PathingTaskData {
public:
    uint8_t pad00[0x68];
    bool flag68;
    bool flag69;
    uint8_t pad6a[2];
    bool flag6c;
};

// The reference count policy of a smart pointer.  src: modding community (Buffout 4 PDB, name)
template <class T>
struct BSTSmartPointerIntrusiveRefCount;

// A counted reference.  src: modding community (Buffout 4 PDB, name)
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* operator->() const { return object; }

    T* object;
};

namespace {
// The server that runs pathing tasks.  src: modding community (Buffout 4 PDB, name)
class PathManagerServer {
public:
    // `anonymous_namespace'::PathManagerServer::AttachTask  // src: modding community (Buffout 4 PDB)
    void PathManagerServer_AttachTask(BSTSmartPointer<PathingTaskData>& task);
};
}

// A hash table: pathing requests to their tasks.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class TaskTable {
public:
    struct Entry {
        BSPathingRequest* key;
        BSTSmartPointer<PathingTaskData> value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<_lambda_0e022c9fd02e0c8f945772d4ffe4a671_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// _lambda_0e022c9fd02e0c8f945772d4ffe4a671_: attaches each task whose flags allow it (its type has no name in C++).
struct AttachReadyTasks {
    BSContainer::ForEachResult operator()(BSPathingRequest*& request, BSTSmartPointer<PathingTaskData>& task)
    {
        if (!task->flag68 && !task->flag69 && task->flag6c) {
            server->PathManagerServer_AttachTask(task);
        }
        return BSContainer::kContinue;
    }

    PathManagerServer* server;
};

// Calls the functor on each used entry until it says to stop.
template <>
void TaskTable::BSTScatterTableBase_ForEachImpl<AttachReadyTasks>(AttachReadyTasks& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key, entry->value);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace f4m_1424a8c40

// @f4 0x1424a8ce0
// BSTScatterTableBase<BSTScatterTableTraits<BSPathingRequest *,BSTSmartPointer<PathingTaskData,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPathin   bstscattertable.h:1505
namespace f4m_1424a8cf0 {
namespace BSContainer {
enum ForEachResult { kStop = 0, kContinue = 1 };
}

struct BSPathingRequest;

struct PathingTaskData {
    unsigned char pad[0x68];
    unsigned char flag68;
    unsigned char flag69;
};

extern "C" {
extern int64_t DAT_1458cd0b0;
extern int64_t DAT_1458cd0b8;
extern unsigned char DAT_1458cd0c1;
extern int64_t DAT_1458cd0a8;
extern unsigned int DAT_1458cd0c8;
extern unsigned char QInstance_2_destroy_instance;
extern void PathingTaskData_ProcessPhysicsPathingTask_2(PathingTaskData* aTask);
extern int64_t BSPrecisionTimer_GetTimer(void);
extern void atexit_f(void* aFunction);
}

struct PathingFunctor {
    BSContainer::ForEachResult operator()(BSPathingRequest* const&, PathingTaskData* const& aValue) const;
};

BSContainer::ForEachResult PathingFunctor::operator()(BSPathingRequest* const&, PathingTaskData* const& aValue) const
{
    PathingTaskData* object = aValue;
    if (object->flag68 != 0 || object->flag69 != 0)
        PathingTaskData_ProcessPhysicsPathingTask_2(object);

    if ((DAT_1458cd0c8 & 1) == 0)
    {
        DAT_1458cd0c8 |= 1;
        DAT_1458cd0b0 = 0;
        DAT_1458cd0b8 = 0;
        DAT_1458cd0c1 = 0;
        DAT_1458cd0a8 = 0;
        atexit_f(&QInstance_2_destroy_instance);
    }

    unsigned int e = DAT_1458cd0b8 != 0 && (BSPrecisionTimer_GetTimer() - DAT_1458cd0b0) > DAT_1458cd0b8;
    return *(unsigned char const*)&e ? BSContainer::kStop : BSContainer::kContinue;
}

struct Entry {
    BSPathingRequest* key;
    PathingTaskData* value;
    Entry* next;
};

struct Table {
    unsigned char pad0[4];
    unsigned int uiSize;
    unsigned char pad1[0x18];
    Entry* pTable;
};

// src: PC_PDB_2019 0x1424a8cf0
void BSTScatterTableBase_ForEachImpl_2(Table const* self, PathingFunctor const& aFunctor)
{
    Entry* p = 0;
    Entry* end1 = 0;
    if (self->pTable) {
        end1 = self->pTable + self->uiSize;
        p = self->pTable;
        bool done = false;
        do {
            if (p >= end1) { done = true; break; }
            if (p->next != 0) { done = true; break; }
            p += 1;
        } while (!done);
    }
    Entry* end2 = self->pTable ? self->pTable + self->uiSize : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    if (p != end2) {
        do {
            if (result != BSContainer::kContinue) break;
            result = aFunctor(p->key, p->value);
            do { p += 1; } while (p < end1 && p->next == 0);
        } while (p != end2);
    }
}
}   // namespace f4m_1424a8cf0

// @f4 0x1424a8e00
// BSTScatterTableBase<BSTScatterTableTraits<BSPathingRequest *,BSTSmartPointer<PathingTaskData,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPathin   bstscattertable.h:1505
namespace f4m_1424a8e10 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// The reference count policy of a smart pointer.  src: modding community (Buffout 4 PDB, name)
template <class T>
struct BSTSmartPointerIntrusiveRefCount;

// A counted reference.  src: modding community (Buffout 4 PDB, name)
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* operator->() const { return object; }
    operator T*() const { return object; }

    T* object;
};

// A request for a path.  src: modding community (Buffout 4 PDB, name)
class BSPathingRequest;

// The work of one pathing task.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (flags at +0x68,
// +0x69 and +0x6d)
class PathingTaskData {
public:
    // PathingTaskData::ProcessPhysicsPathingTask  // src: modding community (Buffout 4 PDB)
    static void PathingTaskData_ProcessPhysicsPathingTask_2(void* task);

    uint8_t pad00[0x68];
    bool flag68;
    bool flag69;
    uint8_t pad6a[3];
    bool flag6d;
};

namespace BSJobs {
// A list of jobs for the job threads.  src: modding community (Buffout 4 PDB, name)
class JobList {
public:
    // BSJobs::JobList::AddJob  // src: modding community (Buffout 4 PDB)
    void BSJobs_JobList_AddJob(void (*job)(void*), void* data, const char* name);
};
}

// A hash table: pathing requests to their tasks.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class TaskTable {
public:
    struct Entry {
        BSPathingRequest* key;
        BSTSmartPointer<PathingTaskData> value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<_lambda_86052b62d1e7bb4edac03888b0675c35_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl_3(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// _lambda_86052b62d1e7bb4edac03888b0675c35_: adds a physics job for each task whose flags ask for one (its type has no name in C++).
struct AddPhysicsJobs {
    BSContainer::ForEachResult operator()(BSPathingRequest*& request, BSTSmartPointer<PathingTaskData>& task)
    {
        if (task->flag68 || task->flag69) {
            task->flag6d = count == 0;
            jobs->BSJobs_JobList_AddJob(PathingTaskData::PathingTaskData_ProcessPhysicsPathingTask_2, task, 0);
            ++count;
        }
        return BSContainer::kContinue;
    }

    uint32_t& count;
    BSJobs::JobList*& jobs;
};

// Calls the functor on each used entry until it says to stop.
template <>
void TaskTable::BSTScatterTableBase_ForEachImpl_3<AddPhysicsJobs>(AddPhysicsJobs& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key, entry->value);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace f4m_1424a8e10

// @f4 0x1424a8ed0
// BSTScatterTableKernel<BSTScatterTableTraits<BSPathingRequest *,BSTSmartPointer<PathingTaskData,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPath   bstscattertable.h:342
namespace f4m_1424a8ee0 {
struct HashEntry
{
    unsigned long long key;     // 00
    unsigned long long value;   // 08
    HashEntry* next;            // 10
};

struct HashTableHeader_1424a8ee0
{
    unsigned int pad00;         // 00
    unsigned int capacity;      // 04
    unsigned long long pad08;   // 08
    HashEntry* sentinel;        // 10
};

bool BSTScatterTableKernel_GetAt(HashTableHeader_1424a8ee0* table, HashEntry* entries, unsigned int hash, const unsigned long long* key)
{
    HashEntry* found = 0;
    if (entries) {
        HashEntry* entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry) {
                    break;
                }
            } while (entry != table->sentinel);
        }
    }
    return found ? true : false;
}
}   // namespace f4m_1424a8ee0

// @f4 0x1424a8f40
// BSTScatterTableKernel<BSTScatterTableTraits<BSPathingRequest *,BSTSmartPointer<PathingTaskData,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPath   bstscattertable.h:342
namespace f4m_1424a8f50 {
struct ScatterValue1424a8f50 {
    void* object;
};

void BSTSmartPointer_op_assign_2(ScatterValue1424a8f50& out, const ScatterValue1424a8f50* value);

struct ScatterEntry1424a8f50 {
    uint64_t key;
    ScatterValue1424a8f50 value;
    ScatterEntry1424a8f50* next;
};

struct ScatterTable1424a8f50 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    ScatterEntry1424a8f50* sentinel;

    bool GetImpl(ScatterEntry1424a8f50* entries, uint32_t hash, const uint64_t& key, ScatterValue1424a8f50& out);
};

// src: reasoned name (scatter-table lookup that copies the value out when the key is found)
bool ScatterTable1424a8f50::GetImpl(ScatterEntry1424a8f50* entries, uint32_t hash, const uint64_t& key,
                                    ScatterValue1424a8f50& out)
{
    ScatterEntry1424a8f50* result = 0;
    if (entries) {
        ScatterEntry1424a8f50* e = &entries[hash & (capacity - 1)];
        if (e && e->next) {
            do {
                if (e->key == key) {
                    result = e;
                    break;
                }
                e = e->next;
            } while (e && e != sentinel);
        }
    }
    bool found = result != 0;
    if (found)
        BSTSmartPointer_op_assign_2(out, &result->value);
    return found;
}
}   // namespace f4m_1424a8f50

// @f4 0x1424a8fb0
// BSTScatterTableBase<BSTScatterTableTraits<BSPathingRequest *,BSTSmartPointer<PathingTaskData,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPathin   bstscattertable.h:962
namespace f4m_1424a8fc0 {
// Clears a hash map's buckets: runs the entry callback on every chained entry,
// releases its stored value, then frees the bucket block when asked to.
// src: reasoned name (hash map clear)

void BSTSmartPointerIntrusiveRefCount_Release(void* object);
void MemoryManager_Deallocate(void*, void*, bool);
void MemoryManager_UpdateInitState(void*, int*);

extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;

struct MapEntry_1424a8fc0 {
    void* key;                 // 0x00
    void* value;               // 0x08
    MapEntry_1424a8fc0* next;  // 0x10
};

struct HashMap_1424a8fc0 {
    uint32_t unk00;                // 0x00
    uint32_t count;                // 0x04
    uint32_t unk08;                // 0x08
    uint32_t unk0c;                // 0x0c
    uint32_t unk10;                // 0x10
    uint32_t unk14;                // 0x14
    void* allocator;               // 0x18
    MapEntry_1424a8fc0* buckets;   // 0x20
};

typedef void (*EntryCallback_1424a8fc0)(MapEntry_1424a8fc0* entry, void** value);

int BSTScatterTableBase_KillTable(HashMap_1424a8fc0* map, EntryCallback_1424a8fc0 callback, bool freeBuckets)
{
    MapEntry_1424a8fc0* entry = map->buckets;
    if (entry != 0) {
        uint32_t remaining = map->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->next != 0) {
                    callback(entry, &entry->value);
                    entry->next = 0;
                    BSTSmartPointerIntrusiveRefCount_Release(entry->value);
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeBuckets) {
            MapEntry_1424a8fc0* released = map->buckets;
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, released, false);
            map->count = 0;
            map->buckets = 0;
        }
    } else {
        map->count = 0;
    }
    map->unk08 = map->count;
    map->unk0c = map->count;
    return map->count;
}
}   // namespace f4m_1424a8fc0

// @f4 0x1424a9090
// BSTScatterTableBase<BSTScatterTableTraits<BSPathingRequest *,BSTSmartPointer<PathingTaskData,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPathin   bstscattertable.h:962
namespace f4m_1424a90a0 {
// Clears a hash map's buckets: runs the entry callback on every chained entry,
// releases its stored value, then frees the bucket block when asked to.
// src: reasoned name (hash map clear)

void BSTSmartPointerIntrusiveRefCount_Release(void* object);
void ClearDataMapFunctor_op_call(void* owner, void* key, void** value);
void MemoryManager_Deallocate(void*, void*, bool);
void MemoryManager_UpdateInitState(void*, int*);

extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;

struct MapEntry_1424a90a0 {
    void* key;                 // 0x00
    void* value;               // 0x08
    MapEntry_1424a90a0* next;  // 0x10
};

struct HashMap_1424a90a0 {
    uint32_t unk00;                // 0x00
    uint32_t count;                // 0x04
    uint32_t unk08;                // 0x08
    uint32_t unk0c;                // 0x0c
    uint32_t unk10;                // 0x10
    uint32_t unk14;                // 0x14
    void* allocator;               // 0x18
    MapEntry_1424a90a0* buckets;   // 0x20
};

int BSTScatterTableBase_KillTable_2(HashMap_1424a90a0* map, void* owner, bool freeBuckets)
{
    MapEntry_1424a90a0* entry = map->buckets;
    if (entry != 0) {
        uint32_t remaining = map->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->next != 0) {
                    ClearDataMapFunctor_op_call(owner, entry->key, &entry->value);
                    entry->next = 0;
                    BSTSmartPointerIntrusiveRefCount_Release(entry->value);
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeBuckets) {
            MapEntry_1424a90a0* released = map->buckets;
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, released, false);
            map->count = 0;
            map->buckets = 0;
        }
    } else {
        map->count = 0;
    }
    map->unk08 = map->count;
    map->unk0c = map->count;
    return map->count;
}
}   // namespace f4m_1424a90a0

// @f4 0x1424a9170
// BSTScatterTableKernel<BSTScatterTableTraits<BSPathingRequest *,BSTSmartPointer<PathingTaskData,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPath   bstscattertable.h:438
namespace f4m_1424a9180 {
struct RefObj_1424a9180 {
    volatile long refCount;
};

extern "C" {
extern uint32_t DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void MemoryManager_UpdateInitState(MemoryManager* mm, uint32_t* state);
void PathingTaskData_dtor(RefObj_1424a9180* obj);
}

struct SmartPtr_1424a9180 {
    RefObj_1424a9180* ptr;

    __forceinline SmartPtr_1424a9180& operator=(const SmartPtr_1424a9180& other) {
        RefObj_1424a9180* old = ptr;
        RefObj_1424a9180* p = other.ptr;
        if (p != old) {
            if (p) {
                _InterlockedIncrement(&p->refCount);
            }
            ptr = p;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                PathingTaskData_dtor(old);
                if (DAT_1438cce00 != 2) {
                    MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                }
                DAT_1438cc980.Deallocate(old, false);
            }
        }
        return *this;
    }

    SmartPtr_1424a9180(const SmartPtr_1424a9180& other) : ptr(other.ptr) {
        if (other.ptr) {
            _InterlockedIncrement(&other.ptr->refCount);
        }
    }
};

struct ScatterEntry_1424a9180 {
    uint64_t key;
    SmartPtr_1424a9180 value;
    ScatterEntry_1424a9180* next;

    ScatterEntry_1424a9180(const uint64_t& newKey, const SmartPtr_1424a9180& newValue, ScatterEntry_1424a9180* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_1424a9180;
extern ScatterEntry_1424a9180* BSTScatterTableKernel_GetNewEntry(ScatterTable_1424a9180* table, ScatterEntry_1424a9180* entries);
extern void BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable_1424a9180 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1424a9180* sentinel;

    bool SetAt(ScatterEntry_1424a9180* entries, uint32_t hash, const uint64_t* key, const SmartPtr_1424a9180* value);
};

// src: PC_PDB_2019 0x1424a9180
bool ScatterTable_1424a9180::SetAt(ScatterEntry_1424a9180* entries, uint32_t hash, const uint64_t* key, const SmartPtr_1424a9180* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_1424a9180* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_1424a9180(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_1424a9180* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry_1424a9180* freeEntry = BSTScatterTableKernel_GetNewEntry(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key, 0);
                    ScatterEntry_1424a9180* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_1424a9180(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_1424a9180), entry, sizeof(ScatterEntry_1424a9180));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_1424a9180(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1424a9180

// @f4 0x1424a9360
// BSTScatterTableBase<BSTScatterTableTraits<BSPathingRequest *,BSTSmartPointer<PathingTaskData,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPathin   bstscattertable.h:1058
namespace f4m_1424a9370 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash(ScatterTable* table);
void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash(table);
    }
}
}   // namespace f4m_1424a9370

// @f4 0x1424a93f0
// BSTArray<BSRayCastPath *,BSTArrayHeapAllocator>::BSTArray<BSRayCastPath *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1424a9400 {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor: construct the array allocator and base, then return it.
void* BSTArray_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace f4m_1424a9400

// @f4 0x1424a9410
// BSTArray<BSRayCastPathRequest *,BSTArrayHeapAllocator>::BSTArray<BSRayCastPathRequest *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1424a9420 {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_2: construct the array allocator and base, then return it.
void* BSTArray_ctor_2(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace f4m_1424a9420

// @f4 0x1424a9430
// BSTArray<PathManagerMessage,BSTArrayHeapAllocator>::BSTArray<PathManagerMessage,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1424a9440 {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_3: construct the array allocator and base, then return it.
void* BSTArray_ctor_3(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace f4m_1424a9440

// @f4 0x1424a9450
// BSTCommonStaticMessageQueue<NiPointer<NiAVObject>,256>::BSTCommonStaticMessageQueue<NiPointer<NiAVObject>,256>   bstmessagequeue.h:237
namespace f4m_1424a9460 {
extern "C" void BSTLocklessQueue_ObjQueueBase_ctor(void* queue);
extern "C" char DAT_14302e378[];  // vtable of BSTCommonStaticMessageQueue<NiPointer<NiAVObject>, 0xBAA>

// The queue storage embedded in the object.  src: reasoned name
struct MessageQueue {
    char data[0x2c00];
};

// A static message queue that keeps a pointer to its own inline storage.
// src: reasoned name
struct StaticMessageQueue {
    void* vfptr;             // +0x00
    char pad08[0x78];        // +0x08
    MessageQueue queue;      // +0x80
    MessageQueue* pQueue;    // +0x2c80
};

// src: reasoned name
StaticMessageQueue* BSTCommonStaticMessageQueue_ctor(StaticMessageQueue* self)
{
    self->vfptr = DAT_14302e378;

    MessageQueue* queue = &self->queue;
    if (queue != NULL) {
        BSTLocklessQueue_ObjQueueBase_ctor(queue);
        self->pQueue = queue;
    } else {
        self->pQueue = NULL;
    }

    return self;
}
}   // namespace f4m_1424a9460

// @f4 0x1424a9520
// BSTObjectArena<BSTSmartPointer<PathingTaskData,BSTSmartPointerIntrusiveRefCount>,BSTObjectArenaScrapAlloc,32>::BSTObjectArena<BSTSmartPointer<PathingTaskData,BSTSmartPointerIntrusiveRefCount>,BSTObjec   bstobjectarena.h:145
namespace f4m_1424a9530 {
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
}   // namespace f4m_1424a9530

// @f4 0x1424a9660
// BSTLocklessQueue::ObjMultiProdCons<NiPointer<NiAVObject>,256,0>::ObjMultiProdCons<NiPointer<NiAVObject>,256,0>
namespace f4m_1424a9670 {
void BSTLocklessQueue_ObjQueueBase_ctor(void* apThis);

void* BSTLocklessQueue_ObjMultiProdCons_ctor(void* apThis)
{
	BSTLocklessQueue_ObjQueueBase_ctor(apThis);
	return apThis;
}
}   // namespace f4m_1424a9670

// @f4 0x1424a9680
// BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<NiPointer<NiAVObject>,512,0>,NiPointer<NiAVObject>,256,0>::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<NiPointer<NiAVObject>,512,0   bstlocklessqueue.h:386
namespace f4m_1424a9690 {
class NiAVObject;
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    T* m_pObject;
};
namespace BSTLocklessQueue {

template <class T, uint32_t CAPACITY, uint32_t UNKNOWN>
class PtrMultiProdCons {
public:
    PtrMultiProdCons() {
        memset(QueueA, 0, sizeof(QueueA));
        uiQueueStart = 0;
        uiQueueEnd = 0;
        uiQueueFetched = 0;
        uiQueueAlloced = 0;
    }
    void Add(T* apObj);

    T* QueueA[CAPACITY];
    __declspec(align(128)) volatile uint32_t uiQueueStart;
    __declspec(align(128)) volatile uint32_t uiQueueFetched;
    __declspec(align(128)) volatile uint32_t uiQueueEnd;
    __declspec(align(128)) volatile uint32_t uiQueueAlloced;
};

template <class T, uint32_t CAPACITY>
class PtrSingleProdCons {
public:
    PtrSingleProdCons() {
        memset(QueueA, 0, sizeof(QueueA));
        uiQueueStart = 0;
        uiQueueEnd = 0;
    }
    void Add(T* apObj);

    T* QueueA[CAPACITY];
    __declspec(align(128)) volatile uint32_t uiQueueStart;
    __declspec(align(128)) volatile uint32_t uiQueueEnd;
};

template <class QueueContainer, class T, uint32_t COUNT, uint32_t UNKNOWN>
class ObjQueueBase {
private:
    ObjQueueBase();

public:
    T ObjectA[COUNT];
    QueueContainer Queued;
    QueueContainer Free;
};

// src: PC_PDB_2019 0x1424a9690
template <>
ObjQueueBase<
    PtrMultiProdCons<NiPointer<NiAVObject>, 512, 0>,
    NiPointer<NiAVObject>,
    256,
    0>::ObjQueueBase() {
    for (uint32_t i = 0; i < 256; ++i) {
        Free.Add(&ObjectA[i]);
    }
}

}  // namespace BSTLocklessQueue
}   // namespace f4m_1424a9690

// @f4 0x1424a9850
// BSTLocklessQueue::PtrMultiProdCons<NiPointer<NiAVObject>,512,0>::PtrMultiProdCons<NiPointer<NiAVObject>,512,0>   bstlocklessqueue.h:193
namespace f4m_1424a9860 {
// A fixed buffer followed by its counters.  src: reasoned name
struct Buffers {
    char data[0x1000];
    uint32_t count1000;
    char unknown1004[0x7c];
    uint32_t count1080;
    char unknown1084[0x7c];
    uint32_t count1100;
    char unknown1104[0x7c];
    uint32_t count1180;

    Buffers* BSTLocklessQueue_PtrMultiProdCons_ctor();
};

// Starts with a cleared buffer and every counter at zero.
Buffers* Buffers::BSTLocklessQueue_PtrMultiProdCons_ctor()
{
    memset(data, 0, sizeof(data));
    count1000 = 0;
    count1100 = 0;
    count1080 = 0;
    count1180 = 0;
    return this;
}
}   // namespace f4m_1424a9860

// @f4 0x1424a98f0
// `anonymous namespace'::PathManagerServer::PathManagerServer   bspathmanager.cpp:340
namespace f4m_1424a9900 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x48];
    unsigned char m50; // +0x50
    uint8_t pad51[0x7];
    void* m58; // +0x58
    void* m60; // +0x60
    void* m68; // +0x68
    int m70; // +0x70
    uint8_t m74;
    int8_t m74_hi; // +0x74
};

struct Object2
{
    void* m0; // +0x0
};

extern unsigned char DAT_14302e330[];
extern "C" __declspec(dllimport) void* __stdcall CreateEventA(int, int, int, int32_t);
void BSThread_ctor(void*);

void* PathManagerServer_ctor(Object* apArg1)
{
    BSThread_ctor(apArg1);
    apArg1->m0 = DAT_14302e330;
    Object2* __restrict sub = (Object2*)&apArg1->m50;
    sub->m0 = 0;
    apArg1->m58 = sub;
    apArg1->m60 = (CreateEventA(0, 0, 0, 0));
    (&apArg1->m68)[0] = (CreateEventA(0, 0 + 1, 0, 0));
    apArg1->m70 = 0;
    (&apArg1->m74)[0] = 0x0; apArg1->m74_hi = 0x0;
    return apArg1;
}
}   // namespace f4m_1424a9900

// @f4 0x1424a9960
// BSTArray<BSRayCastPath *,BSTArrayHeapAllocator>::~BSTArray<BSRayCastPath *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1424a9970 {
struct BSRayCastPath;  // BSRayCastPath
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSRayCastPath*, BSTArrayHeapAllocator>
struct BSRayCastPathPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSRayCastPathPtrArray::BSTArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_1424a9970

// @f4 0x1424a99a0
// BSTArray<BSRayCastPathRequest *,BSTArrayHeapAllocator>::~BSTArray<BSRayCastPathRequest *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1424a99b0 {
struct BSRayCastPathRequest;  // BSRayCastPathRequest
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSRayCastPathRequest*, BSTArrayHeapAllocator>
struct BSRayCastPathRequestPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_2();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSRayCastPathRequestPtrArray::BSTArray_dtor_2()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_1424a99b0

// @f4 0x1424a99e0
// BSTArray<PathManagerMessage,BSTArrayHeapAllocator>::~BSTArray<PathManagerMessage,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1424a99f0 {
void BSTSmartPointerIntrusiveRefCount_Release(uint64_t);
void BSTArrayHeapAllocator_Deallocate(uint64_t);
void BSTArrayBase_dtor(uint64_t);
void BSTArrayHeapAllocator_dtor(uint64_t);

void BSTArray_dtor_3(int64_t *argument1)

{
  uint64_t *value1;
  uint64_t value2;
  
  value1 = (uint64_t *)*argument1;
  if (value1 != (uint64_t *)0x0) {
    if (*(uint32_t *)(argument1 + 2) != 0) {
      value2 = (uint64_t)*(uint32_t *)(argument1 + 2);
      do {
        BSTSmartPointerIntrusiveRefCount_Release((uint64_t)(*value1));
        value1 = value1 + 2;
        value2 = value2 - 1;
      } while (value2 != 0);
    }
    BSTArrayHeapAllocator_Deallocate((uint64_t)(argument1));
    *(uint32_t *)(argument1 + 2) = 0;
  }
  BSTArrayBase_dtor((uint64_t)(argument1 + 2));
  BSTArrayHeapAllocator_dtor((uint64_t)(argument1));
  return;
}
}   // namespace f4m_1424a99f0

// @f4 0x1424a9c30
// BSTScatterTableBase<BSTScatterTableTraits<BSPathingRequest *,BSTSmartPointer<PathingTaskData,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPathin   bstscattertable.h:1024
namespace f4m_1424a9c40 {
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
void BSTScatterTableKernel_NoOpFunctor(uint64_t, uint64_t);
void BSTSmartPointerIntrusiveRefCount_Release(uint64_t);
void MemoryManager_UpdateInitState(uint64_t, uint64_t);
void MemoryManager_Deallocate(uint64_t, uint64_t, uint64_t);

void BSTScatterTableBase_dtor(int64_t argument1)

{
  uint64_t value1;
  int64_t value2;
  int value3;
  
  value2 = *(int64_t *)(argument1 + 0x20);
  if (value2 != 0) {
    value3 = *(int *)(argument1 + 4);
    while (value3 != 0) {
      value3 = value3 + -1;
      if (*(int64_t *)(value2 + 0x10) != 0) {
        BSTScatterTableKernel_NoOpFunctor((uint64_t)(value2),(uint64_t)(value2 + 8));
        *(uint64_t *)(value2 + 0x10) = 0;
        BSTSmartPointerIntrusiveRefCount_Release((uint64_t)(*(uint64_t *)(value2 + 8)));
      }
      value2 = value2 + 0x18;
    }
    value1 = *(uint64_t *)(argument1 + 0x20);
    if (DAT_1438cce00 != 2) {
      MemoryManager_UpdateInitState((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(reinterpret_cast<uintptr_t>(&DAT_1438cce00)));
    }
    MemoryManager_Deallocate((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(value1),(uint64_t)(0));
    *(uint64_t *)(argument1 + 4) = 0;
    *(uint64_t *)(argument1 + 0x20) = 0;
    *(uint32_t *)(argument1 + 0xc) = 0;
    return;
  }
  *(uint64_t *)(argument1 + 4) = 0;
  *(uint32_t *)(argument1 + 0xc) = 0;
  return;
}
}   // namespace f4m_1424a9c40

// @f4 0x1424a9d60
// BSTSmartPointer<PathingTaskData,BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer<PathingTaskData,BSTSmartPointerIntrusiveRefCount>   bstsmartpointer.h:165
namespace f4m_1424a9d70 {
// Allocator instance used for the block and the lock word that guards it.
extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;

// Intrusive reference count of the block released below.
struct RefCountedBlock
{
    volatile long refCount;
};

void PathingTaskData_dtor(RefCountedBlock* object);
void MemoryManager_UpdateInitState(void* allocator, int* lockState);
void MemoryManager_Deallocate(void* allocator, void* object, bool aligned);

// Drops the count of the held block; the last owner runs its finaliser and
// hands the block to the default allocator.
void BSTSmartPointer_dtor(RefCountedBlock** slot)
{
    RefCountedBlock* object = *slot;
    if (object == nullptr)
        return;

    if (_InterlockedDecrement(&object->refCount) != 0)
        return;

    PathingTaskData_dtor(object);

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, object, false);
}
}   // namespace f4m_1424a9d70

// @f4 0x1424a9dc0
// BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<NiPointer<NiAVObject>,512,0>,NiPointer<NiAVObject>,256,0>::~ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<NiPointer<NiAVObject>,512,
namespace f4m_1424a9dd0 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};


// Two hundred and fifty-six reference-counted pointers; BSTLocklessQueue_ObjQueueBase_dtor releases them last to first.
struct PointerArray256_1424a9dd0
{
	NiPointer<NiRefObject> m_items[256];  // 000

	void BSTLocklessQueue_ObjQueueBase_dtor();
};

void PointerArray256_1424a9dd0::BSTLocklessQueue_ObjQueueBase_dtor()
{
	NiPointer<NiRefObject>* item = m_items + 256;
	for (int i = 255; i >= 0; --i) {
		--item;
		item->Release();
	}
}
}   // namespace f4m_1424a9dd0

// @f4 0x1424a9e30
// `anonymous namespace'::PathManagerServer::~PathManagerServer   bspathmanager.cpp:343
namespace f4m_1424a9e40 {
extern "C" void* DAT_14302e330;
extern "C" void* imp_CloseHandle;
extern "C" void BSThread_dtor(void* self);

struct PathManagerServer_1424a9e40 {
    void* vtable;
    uint64_t unk08[11];
    void* handle60;
    void* handle68;
};

extern "C" void PathManagerServer_dtor(PathManagerServer_1424a9e40* self)
{
    self->vtable = &DAT_14302e330;
    reinterpret_cast<void(__stdcall*)(void*)>(imp_CloseHandle)(self->handle68);
    reinterpret_cast<void(__stdcall*)(void*)>(imp_CloseHandle)(self->handle60);
    BSThread_dtor(self);
}
}   // namespace f4m_1424a9e40

// @f4 0x1424a9e70
// BSTSmartPointer<PathingTaskData,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:194
namespace f4m_1424a9e80 {
// src: PDB 1.10.155
struct BSIntrusiveRefCounted
{
    unsigned int uiRefCount;
};

// src: PDB 1.10.155
struct PathingTaskData : BSIntrusiveRefCounted
{
};

// src: PDB 1.10.155 (BSTSmartPointer<PathingTaskData, BSTSmartPointerIntrusiveRefCount>)
struct BSTSmartPointerPathingTaskData
{
    PathingTaskData* pPtr;
};

extern unsigned char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

void PathingTaskData_dtor(PathingTaskData* apTaskData);
void MemoryManager_UpdateInitState(void* apBuffer, unsigned int* apInitState);
void MemoryManager_Deallocate(void* apBuffer, void* apMemory, bool abUnk);

// BSTSmartPointer<PathingTaskData,BSTSmartPointerIntrusiveRefCount>::operator=  // src: PDB 1.10.155
BSTSmartPointerPathingTaskData* BSTSmartPointer_op_assign_2(BSTSmartPointerPathingTaskData* self, const BSTSmartPointerPathingTaskData* aRhs)
{
    if (aRhs->pPtr != self->pPtr)
    {
        PathingTaskData* pNew = aRhs->pPtr;
        PathingTaskData* pOld = self->pPtr;
        if (pNew != NULL)
            _InterlockedIncrement((long*)&pNew->uiRefCount);
        self->pPtr = pNew;
        if (pOld != NULL && _InterlockedDecrement((long*)&pOld->uiRefCount) == 0)
        {
            PathingTaskData_dtor(pOld);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(DAT_1438cc980, pOld, false);
        }
    }
    return self;
}
}   // namespace f4m_1424a9e80

// @f4 0x1424a9ef0
// BSTSmartPointer<PathingTaskData,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:175
namespace f4m_1424a9f00 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void PathingTaskData_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void** BSTSmartPointer_op_assign_3(void** self, long* rhs) {
    long* old = static_cast<long*>(*self);
    if (rhs != old) {
        if (rhs != nullptr) {
            _InterlockedIncrement(rhs);
        }
        *self = rhs;
        if (old != nullptr && _InterlockedDecrement(old) == 0) {
            PathingTaskData_dtor(old);
            HeapFree(old);
        }
    }
    return self;
}
}   // namespace f4m_1424a9f00

// @f4 0x1424aa220
// BSTCommonStaticMessageQueue<NiPointer<NiAVObject>,256>::`scalar deleting destructor'
namespace f4m_1424aa230 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_14302e348[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* BSTCommonStaticMessageQueue_scalar_deleting_destructor(void** self, uint32_t flags) {
    self[1424] = nullptr;
    self[0] = DAT_14302e348;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1424aa230

// @f4 0x1424aa280
// BSTMessageQueue<NiPointer<NiAVObject> >::`scalar deleting destructor'
namespace f4m_1424aa290 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_14302e348[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* BSTMessageQueue_scalar_deleting_destructor(void** self, uint32_t flags) {
    *self = DAT_14302e348;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1424aa290

// @f4 0x1424aa2d0
// BSTScatterTableEntry<BSPathingRequest *,BSTSmartPointer<PathingTaskData,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_1424aa2e0 {
struct MemoryManager
{
    static MemoryManager& GetSingleton();
};

extern MemoryManager DAT_1438cc980;
extern uint32_t      DAT_1438cce00; // 2 once the heap is initialised

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned); // frees a block

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

struct Owner_1424aa2e0;

void BSTSmartPointerIntrusiveRefCount_Release(Owner_1424aa2e0* owner); // forgets the registration

struct Registration_1424aa2e0
{
    Registration_1424aa2e0* BSTScatterTableEntry_scalar_deleting_destructor(uint32_t flags);

    uint64_t         unk00;
    Owner_1424aa2e0* owner; // 0x08
    void*            unk10; // 0x10
};

// Deleting destructor: clears the registration and frees it when bit 0 is set.
Registration_1424aa2e0* Registration_1424aa2e0::BSTScatterTableEntry_scalar_deleting_destructor(uint32_t flags)
{
    unk10 = NULL;
    BSTSmartPointerIntrusiveRefCount_Release(owner);
    if (flags & 1)
    {
        MemoryManager_Deallocate(&MemoryManager::GetSingleton(), this, false);
    }
    return this;
}
}   // namespace f4m_1424aa2e0

// @f4 0x1424aa340
// BSTSmartPointer<PathingTaskData,BSTSmartPointerIntrusiveRefCount>::`scalar deleting destructor'
namespace f4m_1424aa350 {
// Releases the object held by a smart pointer and reports the release to the
// allocation tracker.  The tracker is bypassed while its state is 2.

extern "C" {
void PathingTaskData_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* tracker, void* state);
void MemoryManager_Deallocate(void* tracker, void* ptr, void* tag);
extern int DAT_1438cce00;
extern char DAT_1438cc980;
}

extern "C" long _InterlockedDecrement(volatile long* value);

struct RefCounted {
    long refCount;
};

struct ManagedPointer {
    RefCounted* object;

    ManagedPointer* BSTSmartPointer_scalar_deleting_destructor(unsigned int flags);
};

ManagedPointer* ManagedPointer::BSTSmartPointer_scalar_deleting_destructor(unsigned int flags) {
    RefCounted* object = this->object;
    if (object) {
        if (_InterlockedDecrement(&object->refCount) == 0) {
            PathingTaskData_dtor(object);
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
        }
    }
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, this, 0);
    }
    return this;
}
}   // namespace f4m_1424aa350

// @f4 0x1424aa3e0
// BSRayCastPath::`scalar deleting destructor'
namespace f4m_1424aa3f0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BSRayCastPath_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSRayCastPath_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSRayCastPath_dtor(apArg1, apArg2);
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
}   // namespace f4m_1424aa3f0

// @f4 0x1424aa440
// BSRayCastPathRequest::`scalar deleting destructor'
namespace f4m_1424aa450 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BSRayCastPathRequest_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSRayCastPathRequest_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSRayCastPathRequest_dtor(apArg1, apArg2);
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
}   // namespace f4m_1424aa450

// @f4 0x1424aa4a0
// PathManagerImpl::`scalar deleting destructor'
namespace f4m_1424aa4b0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void PathManagerImpl_dtor(void*, int);

void* PathManagerImpl_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    PathManagerImpl_dtor(apArg1, apArg2);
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
}   // namespace f4m_1424aa4b0

// @f4 0x1424aa500
// PathManagerMessage::`scalar deleting destructor'
namespace f4m_1424aa510 {
extern "C" uint8_t DAT_1438cc980[];
extern "C" uint32_t DAT_1438cce00;

extern "C" void MemoryManager_UpdateInitState(void* pObject, uint32_t* puiState);
extern "C" void BSTSmartPointerIntrusiveRefCount_Release(void* pObject);

inline MemoryManager* GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    return (MemoryManager*)DAT_1438cc980;
}

// The refcounted pointer held by the object.  src: reasoned name
struct RefCounted;

// The owning object.  src: reasoned name
struct Owner
{
    RefCounted* m_pRef;  // 0x00
};

// Releases the member and optionally frees the object.  src: reasoned name
void* PathManagerMessage_scalar_deleting_destructor(Owner* pOwner, uint32_t uiFlags)
{
    BSTSmartPointerIntrusiveRefCount_Release(pOwner->m_pRef);
    if ((uiFlags & 1) != 0)
        GetMemoryManager()->Deallocate(pOwner, false);
    return pOwner;
}
}   // namespace f4m_1424aa510

// @f4 0x1424aa560
// `anonymous namespace'::PathManagerServer::`scalar deleting destructor'
namespace f4m_1424aa570 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x58];
    void* m60; // +0x60
    void* m68; // +0x68
};

extern int DAT_1438cce00;
extern unsigned char DAT_14302e330[];
extern unsigned char DAT_1438cc980[];
extern "C" __declspec(dllimport) void* __stdcall CloseHandle(void*);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSThread_dtor(void*);

void* PathManagerServer_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_14302e330;
    CloseHandle(apArg1->m68);
    CloseHandle(apArg1->m60);
    BSThread_dtor(apArg1);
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
}   // namespace f4m_1424aa570

// @f4 0x1424aa5e0
// PathingTaskData::`scalar deleting destructor'
namespace f4m_1424aa5f0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void PathingTaskData_dtor(void*, int);

void* PathingTaskData_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    PathingTaskData_dtor(apArg1, apArg2);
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
}   // namespace f4m_1424aa5f0

// @f4 0x1424aa650
// BSTArray<BSRayCastPath *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_1424aa660 {
struct BSRayCastPath;  // BSRayCastPath

// BSTArray<BSRayCastPath*, BSTArrayHeapAllocator>
struct BSRayCastPathPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSRayCastPath* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSRayCastPathPtrArray::Add(BSRayCastPath* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSRayCastPath*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSRayCastPath**>(data)[index]) BSRayCastPath*(item);
    }
    return index;
}
}   // namespace f4m_1424aa660

// @f4 0x1424aa6b0
// BSTArray<BSRayCastPathRequest *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_1424aa6c0 {
struct BSRayCastPathRequest;  // BSRayCastPathRequest

// BSTArray<BSRayCastPathRequest*, BSTArrayHeapAllocator>
struct BSRayCastPathRequestPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSRayCastPathRequest* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSRayCastPathRequestPtrArray::Add(BSRayCastPathRequest* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSRayCastPathRequest*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSRayCastPathRequest**>(data)[index]) BSRayCastPathRequest*(item);
    }
    return index;
}
}   // namespace f4m_1424aa6c0

// @f4 0x1424aa710
// BSTArray<BSActorPathingMessage,BSTSmallArrayHeapAllocator<24> >::Add   bstarray.inl:584
namespace f4m_1424aa720 {
extern void* DAT_142c6ca70;
extern uint32_t BSTArrayBase_AddUninitialized(void* base, void* functor, uint32_t capacity, uint32_t elemSize);

struct Functor_1424aa720 {
    void* vftable;
    void* alloc;
};

struct Elem_1424aa720 {
    uint32_t m_o00;
    uint32_t m_o04;
    void* m_o08;
    void* m_o10;
};

uint32_t BSTArray_Add(void* rcx, Elem_1424aa720* rdx) {
    uint32_t cap = *(uint32_t*)rcx & 0x7FFFFFFFu;
    Functor_1424aa720 functor;
    functor.vftable = &DAT_142c6ca70;
    functor.alloc = rcx;
    uint32_t idx = BSTArrayBase_AddUninitialized((char*)rcx + 0x20, &functor, cap, 0x18);
    if (idx != 0xFFFFFFFFu) {
        void* buf = (*(uint32_t*)rcx & 0x80000000u) ? (void*)((char*)rcx + 8) : *(void**)((char*)rcx + 8);
        Elem_1424aa720* dst = (Elem_1424aa720*)((char*)buf + (uint64_t)idx * 0x18);
        if (dst) {
            dst->m_o00 = rdx->m_o00;
            dst->m_o08 = rdx->m_o08;
            if (rdx->m_o08) {
                _InterlockedIncrement((long*)((char*)rdx->m_o08 + 8));
            }
            dst->m_o10 = rdx->m_o10;
            if (rdx->m_o10) {
                _InterlockedIncrement((long*)rdx->m_o10);
            }
        }
    }
    return idx;
}
}   // namespace f4m_1424aa720

// @f4 0x1424aa7b0
// BSTArray<BSPathingNode,BSScrapArrayAllocator>::Add   bstarray.inl:584
namespace f4m_1424aa7c0 {
extern void* DAT_142c49db8;
extern void* DAT_142c496c8;

struct Functor_1424aa7c0 {
    void* vftable;
    void* m_o08;
};

struct Elem_1424aa7c0 {
    uint8_t m_o00[0x48];
};

struct Array_1424aa7c0 {
    uint8_t m_o00[8];
    Elem_1424aa7c0* m_o08;
    uint32_t m_o10;
    uint32_t m_o14;
    uint8_t m_o18[1];
};

extern uint32_t BSTArrayBase_AddUninitialized(void* a1, Functor_1424aa7c0* a2, uint32_t a3, uint32_t a4);
extern void BSPathingNode_ctor(void* a1, const void* a2);

uint32_t BSTArray_Add_3(Array_1424aa7c0* a1, const void* a2) {
    Functor_1424aa7c0 functor;
    functor.vftable = &DAT_142c49db8;
    functor.m_o08 = a1;
    uint32_t idx = BSTArrayBase_AddUninitialized(a1->m_o18, &functor, a1->m_o10, 0x48);
    functor.vftable = &DAT_142c496c8;
    if (idx != 0xFFFFFFFF) {
        Elem_1424aa7c0* dst = a1->m_o08 + idx;
        if (dst) {
            BSPathingNode_ctor(dst, a2);
        }
    }
    return idx;
}
}   // namespace f4m_1424aa7c0

// @f4 0x1424aa830
// BSTArray<PathManagerMessage,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_1424aa840 {
struct Object;
struct Arg1;
struct Elem2_0;
struct Type3_0;

struct Object
{
	BSTArrayHeapAllocator k0;
	BSTArrayBase k10;
};

struct Arg1
{
	Type3_0* p0;
	unsigned int u8;
};

struct Elem2_0
{
	Type3_0* p0;
	unsigned int u8;
	char pad0c[0x4];
};

struct Type3_0
{
	volatile long u0;
};



unsigned int BSTArray_Add_2(Object* apThis, Arg1* apArg1)
{
	unsigned int v0 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kLocalm18(&apThis->k0);
	unsigned int r0 = apThis->k10.AddUninitialized(kLocalm18, v0, 0x10);
	unsigned int v1 = (unsigned int)r0;
	if ((unsigned int)r0 != 0xffffffff)
	{
	Elem2_0* v2 = (Elem2_0*)&((Elem2_0*)apThis->k0.data)[(unsigned __int64)v1];
	if (v2)
	{
	v2->p0 = apArg1->p0;
	Type3_0* v3 = (Type3_0*)apArg1->p0;
	if (v3)
	{
	_InterlockedIncrement(&v3->u0);
	}
	v2->u8 = apArg1->u8;
	}
	}
	return v1;
}
}   // namespace f4m_1424aa840

// @f4 0x1424aa8b0
// BSTObjectArena<BSTSmartPointer<PathingTaskData,BSTSmartPointerIntrusiveRefCount>,BSTObjectArenaScrapAlloc,32>::Add   bstobjectarena.h:176
namespace f4m_1424aa8c0 {
struct RefCountedValue_1424aa8c0
{
    long refCount;
};

struct RefHolder_1424aa8c0
{
    RefCountedValue_1424aa8c0* value;
};

struct Owner_1424aa8c0
{
    uint8_t unk00[0x38];
    uint32_t count;
};

RefCountedValue_1424aa8c0** BSTObjectArena_Reserve(void* context);

uint32_t BSTObjectArena_Add(Owner_1424aa8c0* owner, RefHolder_1424aa8c0* source)
{
    RefCountedValue_1424aa8c0** slot = BSTObjectArena_Reserve(owner);
    if (slot)
    {
        *slot = source->value;
        if (source->value)
            _InterlockedIncrement(&source->value->refCount);
    }
    return owner->count - 1;
}
}   // namespace f4m_1424aa8c0

// @f4 0x1424aa8f0
// BSTLocklessQueue::PtrMultiProdCons<NiPointer<NiAVObject>,512,0>::Add   bstlocklessqueue.h:218
namespace f4m_1424aa900 {
struct LockFreeQueue_1424aa900 {
    void* items[0x200];
    volatile long readHead;
    uint32_t pad00;
    uint64_t gap1_00;
    uint64_t gap1_01;
    uint64_t gap1_02;
    uint64_t gap1_03;
    uint64_t gap1_04;
    uint64_t gap1_05;
    uint64_t gap1_06;
    uint64_t gap1_07;
    uint64_t gap1_08;
    uint64_t gap1_09;
    uint64_t gap1_10;
    uint64_t gap1_11;
    uint64_t gap1_12;
    uint64_t gap1_13;
    uint64_t gap1_14;
    volatile long readTail;
    uint32_t pad01;
    uint64_t gap2_00;
    uint64_t gap2_01;
    uint64_t gap2_02;
    uint64_t gap2_03;
    uint64_t gap2_04;
    uint64_t gap2_05;
    uint64_t gap2_06;
    uint64_t gap2_07;
    uint64_t gap2_08;
    uint64_t gap2_09;
    uint64_t gap2_10;
    uint64_t gap2_11;
    uint64_t gap2_12;
    uint64_t gap2_13;
    uint64_t gap2_14;
    volatile long writeTail;
    uint32_t pad02;
    uint64_t gap3_00;
    uint64_t gap3_01;
    uint64_t gap3_02;
    uint64_t gap3_03;
    uint64_t gap3_04;
    uint64_t gap3_05;
    uint64_t gap3_06;
    uint64_t gap3_07;
    uint64_t gap3_08;
    uint64_t gap3_09;
    uint64_t gap3_10;
    uint64_t gap3_11;
    uint64_t gap3_12;
    uint64_t gap3_13;
    uint64_t gap3_14;
    volatile long writeHead;

    void BSTLocklessQueue_PtrMultiProdCons_Add(void* item);
};

// Pushes an item into a lock-free ring buffer and advances the write tail.
// src: reasoned name
void LockFreeQueue_1424aa900::BSTLocklessQueue_PtrMultiProdCons_Add(void* item) {
    long head;
    for (head = writeHead; ; head = writeHead) {
        if (((readTail ^ (head + 1)) & 0x1ff) == 0) {
            Sleep(0);
        } else if (_InterlockedCompareExchange(&writeHead, head + 1, head) == head) {
            break;
        }
    }
    items[head & 0x1ff] = item;
    long tail = writeTail;
    if (items[tail & 0x1ff]) {
        do {
            if (writeTail == writeHead) {
                break;
            }
            if (_InterlockedCompareExchange(&writeTail, tail + 1, tail) != tail) {
                break;
            }
            tail = writeTail;
        } while (items[tail & 0x1ff]);
    }
}
}   // namespace f4m_1424aa900

// @f4 0x1424aa9c0
// BSTArray<BSRayCastPath *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1424aa9d0 {
struct BSRayCastPath;  // BSRayCastPath

// BSTArray<BSRayCastPath*, BSTArrayHeapAllocator>
struct BSRayCastPathPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSRayCastPathPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSRayCastPath*));
}
}   // namespace f4m_1424aa9d0

// @f4 0x1424aaa00
// BSTArray<BSRayCastPathRequest *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1424aaa10 {
struct BSRayCastPathRequest;  // BSRayCastPathRequest

// BSTArray<BSRayCastPathRequest*, BSTArrayHeapAllocator>
struct BSRayCastPathRequestPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSRayCastPathRequestPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSRayCastPathRequest*));
}
}   // namespace f4m_1424aaa10

// @f4 0x1424aaa40
// BSTArray<BSActorPathingMessage,BSTSmallArrayHeapAllocator<24> >::AddUninitialized   bstarray.inl:731
namespace f4m_1424aaa50 {
// The block of a BSTSmallArray: a few items inline, the top bit of the capacity says which storage is live.
// src: RTTI (class key and template argument); layout: modding community
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t unknown004;
    char storage[N];
};

// src: modding community (BSTSmallArray layout)
class Array : public BSTSmallArrayHeapAllocator<0x18>, public BSTArrayBase {
public:
    uint32_t BSTArray_AddUninitialized();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_AddUninitialized()
{
    uint32_t oldCapacity = capacity & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x18> > functor(this);
    return AddUninitialized(functor, oldCapacity, 24);
}
}   // namespace f4m_1424aaa50

// @f4 0x1424aaa80
// BSTArray<BSPathingNode,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1424aaa90 {
struct BSPathingNode;  // BSPathingNode
class ScrapHeap;

// BSTArray<BSPathingNode, BSScrapArrayAllocator>
struct BSPathingNodeArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSPathingNodeArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 72  /* sizeof(BSPathingNode) */);
}
}   // namespace f4m_1424aaa90

// @f4 0x1424aaac0
// BSTArray<PathManagerMessage,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1424aaad0 {
struct PathManagerMessage;  // PathManagerMessage

// BSTArray<PathManagerMessage, BSTArrayHeapAllocator>
struct PathManagerMessageArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t PathManagerMessageArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(PathManagerMessage) */);
}
}   // namespace f4m_1424aaad0

// @f4 0x1424aab10
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPathingRequest *,BSTSmartPointer<PathingTaskData,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_1424aab20 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_1424aab20

// @f4 0x1424aab60
// `anonymous namespace'::PathManagerServer::AttachTask   bspathmanager.cpp:364
namespace f4m_1424aab70 {
struct Item_1424aab70
{
    long refCount;
    uint8_t unk04[0x1c];
    Item_1424aab70* next;
    uint8_t unk28[0x43];
    uint8_t unk6b;
    uint8_t unk6c;
};

struct State_1424aab70
{
    uint8_t unk00[0x58];
    Item_1424aab70** tail;
    HANDLE event;
    uint8_t unk68[0x08];
    long lock;
    uint8_t enabled;
};

bool PathManagerServer_AttachTask(State_1424aab70* state, Item_1424aab70** item)
{
    bool acquired;
    if (state->enabled)
        acquired = _InterlockedCompareExchange(&state->lock, 1, 0) == 0;
    else
        acquired = false;

    if (acquired)
    {
        _mm_mfence();
        _InterlockedIncrement(&(*item)->refCount);
        (*item)->next = 0;
        (*item)->unk6b = 0;
        *state->tail = *item;
        state->tail = &(*item)->next;
        (*item)->unk6c = 0;
        _mm_mfence();
        _InterlockedExchange(&state->lock, 0);
        SetEvent(state->event);
    }
    else
    {
        (*item)->unk6c = 1;
    }
    return acquired;
}
}   // namespace f4m_1424aab70

// @f4 0x1424aabf0
// BSTObjectArena<BSTSmartPointer<PathingTaskData,BSTSmartPointerIntrusiveRefCount>,BSTObjectArenaScrapAlloc,32>::Begin   bstobjectarena.h:554
namespace f4m_1424aac00 {
struct Cursor {
    char* position;
    void* owner;

    Cursor() {}
    Cursor(char* positionValue, void* ownerValue) : position(positionValue), owner(ownerValue) {}
};

struct Container {
    char pad_00[8];
    void* field_08;
    char pad_10[8];
    char* field_18;
    char pad_20[8];
    char* field_28;
    char* field_30;
};

inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->field_28;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x100;
        if (begin >= limit) {
            char* target = *reinterpret_cast<char**>(limit);
            if (target != 0) {
                begin = target;
            }
        }
    }
    return Cursor(begin, 0);
}

inline Cursor FilledCursor(Container* container)
{
    void* owner = container->field_08;
    return Cursor(owner != 0 ? container->field_30 : 0, owner);
}

// Builds a cursor from the container's two position fields and stores it in the result.
Cursor* BSTObjectArena_Begin(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace f4m_1424aac00

// @f4 0x1424aaca0
// BSPathManager::CheckUpdateTime   bspathmanager.h:178
namespace f4m_1424aacb0 {
struct Object;

struct Object
{
	char pad00[0x8];
	unsigned __int64 u8;
	unsigned __int64 u10;
};

unsigned __int64 BSPrecisionTimer_GetTimer();

unsigned char BSPathManager_CheckUpdateTime(Object* apThis)
{
	if (apThis->u10)
	{
	unsigned __int64 r0 = BSPrecisionTimer_GetTimer();
	unsigned __int64 v0 = r0 - apThis->u8;
	if ((__int64)(v0) > (__int64)apThis->u10)
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace f4m_1424aacb0

// @f4 0x1424aacd0
// BSTArray<BSRayCastPath *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1424aace0 {
struct BSRayCastPath;  // BSRayCastPath

// BSTArray<BSRayCastPath*, BSTArrayHeapAllocator>
struct BSRayCastPathPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSRayCastPathPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1424aace0

// @f4 0x1424aad00
// BSTArray<BSRayCastPathRequest *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1424aad10 {
struct BSRayCastPathRequest;  // BSRayCastPathRequest

// BSTArray<BSRayCastPathRequest*, BSTArrayHeapAllocator>
struct BSRayCastPathRequestPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSRayCastPathRequestPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1424aad10

// @f4 0x1424aad30
// BSTArray<PathManagerMessage,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1424aad40 {
extern "C" void BSTSmartPointerIntrusiveRefCount_Release(void* obj);

struct Element_1424aad40 {
    void* ptr;
    uint64_t unk08;
};

struct Array_1424aad40 {
    Element_1424aad40* data;
    uint32_t capacity;
    uint32_t pad0c;
    uint32_t size;
};

extern "C" void BSTArray_Clear(Array_1424aad40* self, uint8_t deallocate)
{
    Element_1424aad40* data = self->data;
    if (data != nullptr) {
        uint32_t size = self->size;
        if (size != 0) {
            Element_1424aad40* p = data;
            for (uint32_t i = 0; i < size; ++i) {
                BSTSmartPointerIntrusiveRefCount_Release(p->ptr);
                ++p;
            }
        }
        if (deallocate != 0) {
            reinterpret_cast<BSTArrayHeapAllocator*>(self)->Deallocate();
        }
        self->size = 0;
    }
}
}   // namespace f4m_1424aad40

// @f4 0x1424aada0
// BSTObjectArena<BSTSmartPointer<PathingTaskData,BSTSmartPointerIntrusiveRefCount>,BSTObjectArenaScrapAlloc,32>::Clear   bstobjectarena.h:367
namespace f4m_1424aadb0 {
// The page allocator of an object arena: pages from the scrap heap.  src: PC_PDB_2019 (class name)
struct BSTObjectArenaScrapAlloc {
    // BSTObjectArenaScrapAlloc::Deallocate  // src: PC_PDB_2019 0x141b138c0
    void Deallocate(void* block) const;

    void* heap;  // src: reasoned (8 bytes before the arena's fields)
};

// The game's heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
        }
        return DAT_1438cc980;
    }

    // MemoryManager::Deallocate  // src: PC_PDB_2019 0x141b0f2e0
    void Deallocate(void* block, bool aligned);

protected:
    // MemoryManager::UpdateInitState  // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* instance, unsigned int* state);

    // The singleton and its init state (2 when ready).  src: reasoned
    static MemoryManager DAT_1438cc980;
    static unsigned int DAT_1438cce00;
};

// A reference count kept inside the object.  src: PC_PDB_2019 (class name)
class BSIntrusiveRefCounted {
public:
    long refCount;
};

// The release policy of BSTSmartPointer for objects with their own reference count.  src: PC_PDB_2019 (class name)
struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Release(T* object)
    {
        if (_InterlockedDecrement(&object->refCount) == 0) {
            object->~T();
            T::operator delete(object);
        }
    }
};

// A pointer that holds a reference to its object.  src: PC_PDB_2019 (class name)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    ~BSTSmartPointer()
    {
        if (object) {
            RefManager::Release(object);
        }
    }
    T* object;
};

// The data of one pathing task.  src: PC_PDB_2019 (class name)
class PathingTaskData : public BSIntrusiveRefCounted {
public:
    // PathingTaskData::~PathingTaskData  // src: PC_PDB_2019 0x1424a53b0
    ~PathingTaskData();
    void operator delete(void* block) { MemoryManager::GetSingleton().Deallocate(block, false); }
};

// An arena of objects in pages of N items, used as a queue: items are added at the back and removed from the front.
// src: PC_PDB_2019 (class name)
template <class T, class Allocator, uint32_t N>
class BSTObjectArena : public Allocator {
public:
    // One page: N items, then the link to the next page.  src: reasoned (the link follows the items)
    struct Page {
        T items[N];
        Page* next;
    };

    void Clear(bool freePages);

    // src: reasoned (the field offsets are read from the code)
    Page* head;
    Page** tail;
    Page* last;
    Page* freePages;
    T* back;
    T* front;
    uint32_t size;
};

// Removes every item and page; with freePages, also frees the pages kept for reuse.  src: PC_PDB_2019 0x1424aadb0
template <>
void BSTObjectArena<BSTSmartPointer<PathingTaskData, BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::Clear(bool freePages)
{
    while (size) {
        front->~BSTSmartPointer();
        ++front;
        Page* page = head;
        Page** link = &page->next;
        if (front >= reinterpret_cast<BSTSmartPointer<PathingTaskData, BSTSmartPointerIntrusiveRefCount>*>(link)) {
            Page* next = *link;
            if (page == last) {
                back = 0;
                front = 0;
                tail = &head;
                last = 0;
            } else {
                front = next->items;
            }
            if (freePages) {
                this->Deallocate(page);
                head = next;
            } else {
                *link = this->freePages;
                this->freePages = head;
                head = next;
            }
        }
        --size;
    }
    while (head) {
        Page* next = head->next;
        if (head == last) {
            back = 0;
            front = 0;
            tail = &head;
            last = 0;
        } else {
            front = next->items;
        }
        if (freePages) {
            this->Deallocate(head);
        } else {
            head->next = this->freePages;
            this->freePages = head;
        }
        head = next;
    }
    last = 0;
    back = 0;
    front = 0;
    tail = &head;
    if (freePages) {
        while (this->freePages) {
            Page* next = this->freePages->next;
            this->Deallocate(this->freePages);
            this->freePages = next;
        }
    }
}
}   // namespace f4m_1424aadb0

// @f4 0x1424aaf30
// BSTLocklessQueue::PtrMultiProdCons<NiPointer<NiAVObject>,512,0>::Clear   bstlocklessqueue.h:202
namespace f4m_1424aaf40 {
// BSTLocklessQueue_PtrMultiProdCons_Clear: clears the object's 0x1000-byte table and empties its four 128-byte buckets.
// src: reasoned (name unknown)

struct Bucket_1424aaf40 {
    uint32_t count;        // 00
    uint32_t entries[31];  // 04
};

struct Object_1424aaf40 {
    void BSTLocklessQueue_PtrMultiProdCons_Clear();

    uint64_t       table[0x200];  // 0
    Bucket_1424aaf40 buckets[4];    // 1000
};

void Object_1424aaf40::BSTLocklessQueue_PtrMultiProdCons_Clear()
{
    memset(table, 0, sizeof(table));
    buckets[0].count = 0;
    buckets[2].count = 0;
    buckets[1].count = 0;
    buckets[3].count = 0;
}
}   // namespace f4m_1424aaf40

// @f4 0x1424aaf70
// BSTObjectArena<BSTSmartPointer<PathingTaskData,BSTSmartPointerIntrusiveRefCount>,BSTObjectArenaScrapAlloc,32>::ClearFront   bstobjectarena.h:346
namespace f4m_1424aaf80 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void PathingTaskData_dtor(void*);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSTObjectArena_RemoveHeadPage(void*, uint8_t);
extern "C" long _InterlockedDecrement(long volatile*);

struct Queue {
    uint8_t pad0[0x8];
    uint8_t* base;
    uint8_t pad10[0x20];
    long** cur;
    uint32_t count;
};

struct Container {
    uint64_t unk0;
    uint64_t limit;
    uint64_t pad10;
    uint64_t pad18;
    uint64_t pad20;
    uint64_t pad28;
    long** cur;
    uint32_t count;
};

void BSTObjectArena_ClearFront(Container* self, uint8_t flag)
{
    long* obj = *self->cur;
    if (obj != nullptr)
    {
        if (_InterlockedDecrement(obj) == 0)
        {
            PathingTaskData_dtor(obj);
            if (DAT_1438cce00 != 2)
            {
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(DAT_1438cc980, obj, 0);
        }
    }
    self->cur = self->cur + 1;
    if ((uint64_t)self->cur >= self->limit + 0x100)
    {
        BSTObjectArena_RemoveHeadPage(self, flag);
    }
    self->count--;
}
}   // namespace f4m_1424aaf80

// @f4 0x1424ab060
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPathingRequest *,BSTSmartPointer<PathingTaskData,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_1424ab070 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1424ab070

// @f4 0x1424ab0e0
// BSTArray<PathManagerMessage,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_1424ab0f0 {
void BSTSmartPointerIntrusiveRefCount_Release(void* object);

struct Entry16_1424ab0f0
{
    void* object;
    void* unk08;
};

struct Owner_1424ab0f0
{
    Entry16_1424ab0f0* entries;
};

void BSTArray_DestructItems(Owner_1424ab0f0* owner, uint32_t index, uint32_t count)
{
    Entry16_1424ab0f0* entry = &owner->entries[index];
    for (uint32_t i = 0; i < count; ++i)
    {
        BSTSmartPointerIntrusiveRefCount_Release(entry->object);
        ++entry;
    }
}
}   // namespace f4m_1424ab0f0

// @f4 0x1424ab1b0
// BSTScatterTableKernel<BSTScatterTableTraits<BSPathingRequest *,BSTSmartPointer<PathingTaskData,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPath   bstscattertable.h:301
namespace f4m_1424ab1c0 {
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_2(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_2(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_1424ab1c0

// @f4 0x1424ab210
// BSTScatterTableBase<BSTScatterTableTraits<BSPathingRequest *,BSTSmartPointer<PathingTaskData,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPathin   bstscattertable.h:1133
namespace f4m_1424ab220 {
struct HashEntry {
    uint64_t key;
    uint64_t value;
    HashEntry* next;
};

struct HashTable {
    uint32_t field_00;
    uint32_t capacity;
    uint64_t field_08;
    HashEntry* sentinel;
    uint64_t field_18;
    HashEntry* entries;
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTSmartPointer_op_assign_2(void* destination, void* source);

// Looks up a key in a chained hash table and copies the found value to the destination.
bool BSTScatterTableBase_GetAtImpl(HashTable* table, uint64_t* key, void* destination)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);

    HashEntry* found = 0;
    if (table->entries) {
        HashEntry* entry = &table->entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }

    bool result = found != 0;
    if (result)
        BSTSmartPointer_op_assign_2(destination, &found->value);
    return result;
}
}   // namespace f4m_1424ab220

// @f4 0x1424ab2d0
// BSTScatterTableKernel<BSTScatterTableTraits<BSPathingRequest *,BSTSmartPointer<PathingTaskData,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPath   bstscattertable.h:236
namespace f4m_1424ab2e0 {
// BSTScatterTableEntry<BSPathingRequest*, BSTSmartPointer<PathingTaskData,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct BSPathingRequestBSTSmartPointerPathingTaskDataBSTSmartPointerIntrusiveRefCountEntry {
    void* key;
    void* value;
    BSPathingRequestBSTSmartPointerPathingTaskDataBSTSmartPointerIntrusiveRefCountEntry* next;
};

// BSTScatterTableKernel for keys BSPathingRequest* and values BSTSmartPointer<PathingTaskData,BSTSmartPointerIntrusiveRefCount>: the counts of a hash table.
struct BSPathingRequestBSTSmartPointerPathingTaskDataBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSPathingRequestBSTSmartPointerPathingTaskDataBSTSmartPointerIntrusiveRefCountEntry* GetNewEntry(BSPathingRequestBSTSmartPointerPathingTaskDataBSTSmartPointerIntrusiveRefCountEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSPathingRequestBSTSmartPointerPathingTaskDataBSTSmartPointerIntrusiveRefCountEntry* BSPathingRequestBSTSmartPointerPathingTaskDataBSTSmartPointerIntrusiveRefCountEntryKernel::GetNewEntry(BSPathingRequestBSTSmartPointerPathingTaskDataBSTSmartPointerIntrusiveRefCountEntry* entries)
{
    BSPathingRequestBSTSmartPointerPathingTaskDataBSTSmartPointerIntrusiveRefCountEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_1424ab2e0

// @f4 0x1424ab330
// `anonymous namespace'::PathManagerServer::GetNextTask   bspathmanager.cpp:283
namespace f4m_1424ab340 {
// 198 B: spin-locked pop of a refcounted linked-list head with deferred release,
// guarded unlock (mfence + xchg 0), returning whether a head existed.
struct Node {
    volatile long refs;
    unsigned char pad[0x1C];
    Node* next20;
};

struct S {
    unsigned char pad[0x50];
    Node* head50;
    void* field58;
    unsigned char pad60[0x10];
    volatile long lock70;
};

extern "C" {
    __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

extern void BSTSmartPointer_op_assign_3(void* a, Node* b);

// src: reasoned name (spin-locked head pop with deferred release)
bool PathManagerServer_GetNextTask(S* self, void* arg2)
{
    unsigned spins = 0;
    if (_InterlockedCompareExchange(&self->lock70, 1, 0) != 0) {
        do {
            if (spins < 10000u) {
                spins++;
                Sleep(0);
            } else {
                Sleep(1);
            }
        } while (_InterlockedCompareExchange(&self->lock70, 1, 0) != 0);
    }
    _mm_mfence();
    Node* head = self->head50;
    bool had = head != 0;
    BSTSmartPointer_op_assign_3(arg2, head);
    if (had) {
        _InterlockedDecrement(&head->refs);
        Node* next = head->next20;
        if (next != 0)
            self->head50 = next;
        else {
            self->head50 = 0;
            self->field58 = &self->head50;
        }
    }
    if (&self->lock70 != 0) {
        _mm_mfence();
        _InterlockedExchange(&self->lock70, 0);
    }
    return had;
}
}   // namespace f4m_1424ab340

// @f4 0x1424ab450
// BSTScatterTableDefaultHashPolicy<BSPathingRequest *>::Hash   bstscattertable.h:1634
namespace f4m_1424ab460 {
void BSCRC32_GenerateCRC(uint32_t* result, uint64_t value, uint32_t seed);

uint32_t BSTScatterTableDefaultHashPolicy_Hash(void* unused, const uint64_t* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *value, 0);
    return hash;
}
}   // namespace f4m_1424ab460

// @f4 0x1424ab4e0
// BSTArray<BSActorPathingMessage,BSTSmallArrayHeapAllocator<24> >::MoveItems   bstarray.inl:1478
namespace f4m_1424ab4f0 {
// src: REASONED chooses inline or heap data using the storage flag, then moves the requested elements.
void MoveInlineArrayItemsOfSize18(uint8_t* array, uint32_t dest, uint32_t source, uint32_t count) {
    void* items = (*reinterpret_cast<const uint32_t*>(array) & 0x80000000u)
        ? array + 8 : *reinterpret_cast<void**>(array + 8);
    reinterpret_cast<BSTArrayBase*>(array + 0x20)->MoveItems(items, dest, source, count, 0x18);
}
}   // namespace f4m_1424ab4f0

// @f4 0x1424ab520
// BSTLocklessQueue::PtrMultiProdCons<NiPointer<NiAVObject>,512,0>::Next   bstlocklessqueue.h:289
namespace f4m_1424ab530 {
struct LockFreeQueue_1424ab530 {
    void* items[0x200];
    volatile long readHead;
    uint32_t pad00;
    uint64_t gap1_00;
    uint64_t gap1_01;
    uint64_t gap1_02;
    uint64_t gap1_03;
    uint64_t gap1_04;
    uint64_t gap1_05;
    uint64_t gap1_06;
    uint64_t gap1_07;
    uint64_t gap1_08;
    uint64_t gap1_09;
    uint64_t gap1_10;
    uint64_t gap1_11;
    uint64_t gap1_12;
    uint64_t gap1_13;
    uint64_t gap1_14;
    volatile long readTail;
    uint32_t pad01;
    uint64_t gap2_00;
    uint64_t gap2_01;
    uint64_t gap2_02;
    uint64_t gap2_03;
    uint64_t gap2_04;
    uint64_t gap2_05;
    uint64_t gap2_06;
    uint64_t gap2_07;
    uint64_t gap2_08;
    uint64_t gap2_09;
    uint64_t gap2_10;
    uint64_t gap2_11;
    uint64_t gap2_12;
    uint64_t gap2_13;
    uint64_t gap2_14;
    volatile long writeHead;

    void* BSTLocklessQueue_PtrMultiProdCons_Next();
};

// Pops the next item from a lock-free ring buffer and advances the read tail.
// src: reasoned name
void* LockFreeQueue_1424ab530::BSTLocklessQueue_PtrMultiProdCons_Next() {
    for (;;) {
        long head = readHead;
        if (head == writeHead) {
            return nullptr;
        }
        if (_InterlockedCompareExchange(&readHead, head + 1, head) == head) {
            void* item = items[head & 0x1ff];
            items[head & 0x1ff] = nullptr;
            long tail = readTail;
            if (!items[readTail & 0x1ff]) {
                do {
                    if (readTail == readHead) {
                        break;
                    }
                    if (_InterlockedCompareExchange(&readTail, tail + 1, tail) != tail) {
                        break;
                    }
                    tail = readTail;
                } while (!items[readTail & 0x1ff]);
            }
            return item;
        }
    }
}
}   // namespace f4m_1424ab530

// @f4 0x1424ab5e0
// BSTScatterTableKernel<BSTScatterTableTraits<BSPathingRequest *,BSTSmartPointer<PathingTaskData,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPath   bstscattertable.h:148
namespace f4m_1424ab5f0 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor()
{
}
}   // namespace f4m_1424ab5f0

// @f4 0x1424ab5f0
// `anonymous namespace'::PathManagerServer::OpenAttach   bspathmanager.cpp:346
namespace f4m_1424ab600 {
void PathManagerServer_OpenAttach(void *object) {
  char *bytes = static_cast<char *>(object);
  if (bytes[0x74] == 0) {
    HANDLE event = *reinterpret_cast<HANDLE *>(bytes + 0x68);
    ResetEvent(event);
    bytes[0x74] = 1;
  }
}
}   // namespace f4m_1424ab600

// @f4 0x1424ab640
// BSTCommonStaticMessageQueue<NiPointer<NiAVObject>,256>::Pop   bstmessagequeue.h:298
namespace f4m_1424ab650 {
void BSTCommonStaticMessageQueue_TryPop();

void BSTCommonStaticMessageQueue_Pop(void)
{
    BSTCommonStaticMessageQueue_TryPop();
    return;
}
}   // namespace f4m_1424ab650

// @f4 0x1424ab650
// `anonymous namespace'::PathManagerServer::ProcessTask   bspathmanager.cpp:322
namespace f4m_1424ab660 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

// src: PC_PDB_2019 (BSNonReentrantSpinLock: one lock word; spins with Sleep(0), then Sleep(1) after 10000 tries)
class BSNonReentrantSpinLock
{
public:
    void Lock()
    {
        unsigned int uiSpinCount = 0;
        while (_InterlockedCompareExchange(&iLock, 1, 0) != 0)
        {
            if (uiSpinCount < 10000)
            {
                ++uiSpinCount;
                Sleep(0);
            }
            else
            {
                Sleep(1);
            }
        }
        _mm_mfence();
    }

    void Unlock()
    {
        _mm_mfence();
        _InterlockedExchange(&iLock, 0);
    }

    volatile long iLock;
};

// src: PC_PDB_2019 (BSIntrusiveRefCounted)
class BSIntrusiveRefCounted
{
public:
    void IncRef() { _InterlockedIncrement(&iRefCount); }

    volatile long iRefCount;   // 00
};

// src: PC_PDB_2019 (PathingTaskData, reduced to the members used here)
class PathingTaskData : public BSIntrusiveRefCounted
{
public:
    void Process();

    char unk04[0x1c];
    PathingTaskData* pNextTask;   // 20: link in the server's task queue
    char unk28[0x43];
    bool bRequeue;                // 6b: the task wants to run again
};

// src: PC_PDB_2019 (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class RefCount>
class BSTSmartPointer
{
public:
    T* operator->() const { return pPtr; }
    T* get() const { return pPtr; }

    T* pPtr;   // 00
};

namespace {

// src: PC_PDB_2019 (PathManagerServer, BSPathManager.cpp; reduced to the task queue)
class PathManagerServer
{
public:
    void ProcessTask(const BSTSmartPointer<PathingTaskData, BSTSmartPointerIntrusiveRefCount>& aspTask);

    void* unk00[11];
    PathingTaskData** ppTaskQueueTail;   // 58
    void* unk60[2];
    BSNonReentrantSpinLock kTaskQueueLock;   // 70
};

// src: PC_PDB_2019 0x1424ab660
// Runs a task; a task that asks to run again is appended to the queue, which keeps a reference to it.
void PathManagerServer::ProcessTask(const BSTSmartPointer<PathingTaskData, BSTSmartPointerIntrusiveRefCount>& aspTask)
{
    aspTask->Process();
    if (aspTask->bRequeue) {
        BSNonReentrantSpinLock* pLock = &kTaskQueueLock;
        pLock->Lock();
        aspTask->IncRef();
        aspTask->pNextTask = 0;
        aspTask->bRequeue = false;
        *ppTaskQueueTail = aspTask.get();
        ppTaskQueueTail = &aspTask->pNextTask;
        if (pLock)
            pLock->Unlock();
    }
}

}   // namespace
}   // namespace f4m_1424ab660

// @f4 0x1424ab730
// BSTCommonStaticMessageQueue<NiPointer<NiAVObject>,256>::Push   bstmessagequeue.h:270
namespace f4m_1424ab740 {
void BSTCommonStaticMessageQueue_TryPush();

void BSTCommonStaticMessageQueue_Push(void)
{
    BSTCommonStaticMessageQueue_TryPush();
    return;
}
}   // namespace f4m_1424ab740

// @f4 0x1424ab740
// BSTArray<BSPathingNode,BSScrapArrayAllocator>::QAllocSize   bstarray.inl:367
namespace f4m_1424ab750 {
struct Object_1424ab750
{
    uint8_t unk00[0x10];
    uint32_t value; // 0x10
};

// Returns the 32-bit field at offset 0x10.
uint32_t BSTArray_QAllocSize(const Object_1424ab750* object)
{
    return object->value;
}
}   // namespace f4m_1424ab750

// @f4 0x1424ab750
// PathingTaskData::QAttachFailed   bspathmanager.cpp:229
namespace f4m_1424ab760 {
struct UnkObject {
    uint64_t unk00;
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
    uint32_t unk68;
    uint8_t unk6C;
};

unsigned int PathingTaskData_QAttachFailed(UnkObject* self) {
    return self->unk6C;
}
}   // namespace f4m_1424ab760

// @f4 0x1424ab760
// BSTHashMapBase<BSTHashMapTraits<BSPathingRequest *,BSTSmartPointer<PathingTaskData,BSTSmartPointerIntrusiveRefCount>,BSTDefaultScatterTable<BSPathingRequest *,BSTSmartPointer<PathingTaskData,BSTSmartP   bsthashmap.h:216
namespace f4m_1424ab770 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_QContainsKeyImpl(void*);

void BSTHashMapBase_QContainsKey(Object* apArg1)
{
    BSTScatterTableBase_QContainsKeyImpl(&apArg1->m8);
}
}   // namespace f4m_1424ab770

// @f4 0x1424ab770
// BSTScatterTableKernel<BSTScatterTableTraits<BSPathingRequest *,BSTSmartPointer<PathingTaskData,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPath   bstscattertable.h:360
namespace f4m_1424ab780 {
struct HashEntry
{
    unsigned long long key;     // 00
    unsigned long long value;   // 08
    HashEntry* next;            // 10
};

struct HashTableHeader_1424ab780
{
    unsigned int pad00;         // 00
    unsigned int capacity;      // 04
    unsigned long long pad08;   // 08
    HashEntry* sentinel;        // 10
};

bool BSTScatterTableKernel_QContainsKey(HashTableHeader_1424ab780* table, HashEntry* entries, unsigned int hash, const unsigned long long* key)
{
    HashEntry* found = 0;
    if (entries) {
        HashEntry* entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry) {
                    break;
                }
            } while (entry != table->sentinel);
        }
    }
    return found ? true : false;
}
}   // namespace f4m_1424ab780

// @f4 0x1424ab7e0
// BSTScatterTableBase<BSTScatterTableTraits<BSPathingRequest *,BSTSmartPointer<PathingTaskData,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPathin   bstscattertable.h:1138
namespace f4m_1424ab7f0 {
extern "C" void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);

struct ScatterEntry_1424ab7f0 { uint64_t key; void* value; ScatterEntry_1424ab7f0* next; };

struct ScatterTable_1424ab7f0 {
    uint32_t pad0;
    uint32_t capacity;
    uint8_t pad8[8];
    ScatterEntry_1424ab7f0* sentinel;
    uint8_t pad18[8];
    ScatterEntry_1424ab7f0* entries;

    __forceinline ScatterEntry_1424ab7f0* find(const uint64_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, key, 0);
        ScatterEntry_1424ab7f0* result = 0;
        if (entries) {
            ScatterEntry_1424ab7f0* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

// src: reasoned name (hash-table membership test)
bool ScatterTableContains_1424ab7f0(ScatterTable_1424ab7f0* table, const uint64_t& key)
{
    return table->find(key) ? true : false;
}
}   // namespace f4m_1424ab7f0

// @f4 0x1424aba00
// BSTScatterTableBase<BSTScatterTableTraits<BSPathingRequest *,BSTSmartPointer<PathingTaskData,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPathin   bstscattertable.h:916
namespace f4m_1424aba10 {
struct MemoryManager
{
	uint8_t unk00[0x10];
};

struct ScatterEntry
{
	void* key;
	void* value;
	ScatterEntry* next;
};

struct ScatterTable
{
	uint32_t unk00;
	uint32_t capacity;
	uint32_t freeCount;
	uint32_t freeOffset;
	ScatterEntry* sentinel;
	void* unk18;
	ScatterEntry* entries;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
void BSTScatterTableKernel_SetAt_2(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void BSTScatterTableBase_Rehash(ScatterTable* table)
{
	uint32_t oldCapacity = table->capacity;
	ScatterEntry* oldEntries = table->entries;
	uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;
	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	ScatterEntry* entries = static_cast<ScatterEntry*>(
		MemoryManager_Allocate(&DAT_1438cc980, newCapacity * sizeof(ScatterEntry), 0, false));
	table->capacity = newCapacity;
	table->freeCount = newCapacity;
	table->entries = entries;
	table->freeOffset = newCapacity;
	if (entries)
	{
		ScatterEntry* slot = entries;
		for (uint32_t n = newCapacity; n != 0; --n)
		{
			slot->next = NULL;
			++slot;
		}
	}
	if (!oldEntries)
		return;
	ScatterEntry* entry = oldEntries;
	uint32_t remaining = oldCapacity;
	while (remaining)
	{
		--remaining;
		if (entry->next)
		{
			uint32_t hash;
			BSCRC32_GenerateCRC(&hash, entry->key, 0);
			BSTScatterTableKernel_SetAt_2(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	MemoryManager_Deallocate(&DAT_1438cc980, oldEntries, false);
}
}   // namespace f4m_1424aba10

// @f4 0x1424abb10
// BSTSmartPointerIntrusiveRefCount<PathingTaskData>::Release   bstsmartpointer.h:428
namespace f4m_1424abb20 {
class MemoryManager;

struct ReferencedResourceStorag1424abb20 {
    volatile long referenceCount;
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

void PathingTaskData_dtor(ReferencedResourceStorag1424abb20* resource);
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* storage, bool aligned);

// src: reasoned name from destroying and freeing the resource after its last reference.
void ReleaseReferencedResourceStorage_1424abb20(ReferencedResourceStorag1424abb20* resource)
{
    if (resource && _InterlockedDecrement(&resource->referenceCount) == 0) {
        PathingTaskData_dtor(resource);
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, resource, false);
    }
}
}   // namespace f4m_1424abb20

// @f4 0x1424abb60
// BSTArray<BSActorPathingMessage,BSTSmallArrayHeapAllocator<24> >::Remove   bstarray.inl:1040
namespace f4m_1424abb70 {
// BSTSmallArrayHeapAllocatorCore::<unnamed_type_Buffer>  // src: PDB 1.10.155
union SmallArrayBuffer {
    unsigned char InternalA[8];
    void* pExternal;
};

// BSTSmallArrayHeapAllocatorCore  // src: PDB 1.10.155
struct SmallArrayCore {
    uint32_t uiUsingInternalBuffer;
    SmallArrayBuffer Buffer;
};

// BSTArray<BSActorPathingMessage, BSTSmallArrayHeapAllocator<24>>  // src: PDB 1.10.155
struct BSTArray_BSActorPathingMessage {
    SmallArrayCore Core;
    char pad[0x10];
    BSTArrayBase Base;
};

extern "C" {
// BSTArray<BSActorPathingMessage, BSTSmallArrayHeapAllocator<24>>::DestructItems  // src: PDB 1.10.155
void BSTArray_DestructItems_2(BSTArray_BSActorPathingMessage* pThis, uint32_t aiIndex, uint32_t aiHowMany);
}

// BSTArray<BSActorPathingMessage, BSTSmallArrayHeapAllocator<24>>::Remove  // src: PDB 1.10.155
void BSTArray_Remove(BSTArray_BSActorPathingMessage* pThis, uint32_t aiIndex, uint32_t aiHowMany) {
    uint32_t iSize = pThis->Base.size;
    if (aiHowMany == iSize) {
        void* pBuffer;
        if (pThis->Core.uiUsingInternalBuffer & 0x80000000)
            pBuffer = (void*)&pThis->Core.Buffer;
        else
            pBuffer = pThis->Core.Buffer.pExternal;

        if (pBuffer != nullptr) {
            BSTArray_DestructItems_2(pThis, 0, iSize);
            pThis->Base.size = 0;
        }
    } else {
        BSTArray_DestructItems_2(pThis, aiIndex, aiHowMany);
        uint32_t count = pThis->Base.size - aiIndex - aiHowMany;
        unsigned __int64 pExternal;
        if (pThis->Core.uiUsingInternalBuffer & 0x80000000)
            pExternal = reinterpret_cast<unsigned __int64>(&pThis->Core.Buffer);
        else
            pExternal = reinterpret_cast<unsigned __int64>(pThis->Core.Buffer.pExternal);

        pThis->Base.MoveItems(reinterpret_cast<void*>(pExternal), aiIndex, aiIndex + aiHowMany, count, 0x18u);
        pThis->Base.size -= aiHowMany;
    }
}
}   // namespace f4m_1424abb70

// @f4 0x1424abc10
// BSTHashMapBase<BSTHashMapTraits<BSPathingRequest *,BSTSmartPointer<PathingTaskData,BSTSmartPointerIntrusiveRefCount>,BSTDefaultScatterTable<BSPathingRequest *,BSTSmartPointer<PathingTaskData,BSTSmartP   bsthashmap.h:238
namespace f4m_1424abc20 {
struct UnkTable_1424abc20
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner_1424abc20
{
    uint64_t unk00;
    UnkTable_1424abc20 table;
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_ConditionalRemoveAt(UnkTable_1424abc20* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove(UnkOwner_1424abc20* owner, uint64_t* key)
{
    UnkTable_1424abc20* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    BSTScatterTableKernel_ConditionalRemoveAt(table, table->unk20, hash, key, &result);
}
}   // namespace f4m_1424abc20

// @f4 0x1424abc60
// BSTScatterTableKernel<BSTScatterTableTraits<BSPathingRequest *,BSTSmartPointer<PathingTaskData,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPath   bstscattertable.h:691
namespace f4m_1424abc70 {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return BSTScatterTableKernel_ConditionalRemoveAt(self, a, b, c, scratch);
}
}   // namespace f4m_1424abc70

// @f4 0x1424abc80
// BSTObjectArena<BSTSmartPointer<PathingTaskData,BSTSmartPointerIntrusiveRefCount>,BSTObjectArenaScrapAlloc,32>::RemoveHeadPage   bstobjectarena.h:105
namespace f4m_1424abc90 {
struct QueueNode
{
	uint8_t unk00[0x100];
	QueueNode* next;
};

struct NodeQueue
{
	void* unk00;
	QueueNode* head;
	QueueNode** tailLink;
	QueueNode* tail;
	QueueNode* freeList;
	QueueNode* unk28;
	QueueNode* cursor;
};

void BSTObjectArenaScrapAlloc_Deallocate(NodeQueue* queue, QueueNode* node);

// Removes the head node; frees it, or keeps it on the free list for reuse.
void BSTObjectArena_RemoveHeadPage(NodeQueue* queue, bool release)
{
	QueueNode* node = queue->head;
	QueueNode* next = node->next;
	if (node == queue->tail)
	{
		queue->tailLink = &queue->head;
		queue->unk28 = NULL;
		queue->cursor = NULL;
		queue->tail = NULL;
	}
	else
	{
		queue->cursor = next;
	}
	if (release)
	{
		BSTObjectArenaScrapAlloc_Deallocate(queue, node);
		queue->head = next;
	}
	else
	{
		node->next = queue->freeList;
		QueueNode* reused = queue->head;
		queue->head = next;
		queue->freeList = reused;
	}
}
}   // namespace f4m_1424abc90

// @f4 0x1424abd00
// BSTScatterTableBase<BSTScatterTableTraits<BSPathingRequest *,BSTSmartPointer<PathingTaskData,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPathin   bstscattertable.h:1159
namespace f4m_1424abd10 {
struct HashMap_1424abd10
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	void* entries;   // 20
};

void BSCRC32_GenerateCRC(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt(HashMap_1424abd10* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool BSTScatterTableBase_RemoveImpl(HashMap_1424abd10* a_map, void** a_key)
{
	uint32_t hash;
	bool result;
	BSCRC32_GenerateCRC(&hash, *a_key, 0);
	return BSTScatterTableKernel_ConditionalRemoveAt(a_map, a_map->entries, hash, a_key, &result);
}
}   // namespace f4m_1424abd10

// @f4 0x1424abd50
// BSTObjectArena<BSTSmartPointer<PathingTaskData,BSTSmartPointerIntrusiveRefCount>,BSTObjectArenaScrapAlloc,32>::Reserve   bstobjectarena.h:72
namespace f4m_1424abd60 {
struct PoolBlock_1424abd60
{
    void* items[32];
    PoolBlock_1424abd60* next;
};

struct BlockPool_1424abd60
{
    uint64_t unk00;
    uint64_t unk08;
    PoolBlock_1424abd60** tailLink;
    PoolBlock_1424abd60* current;
    PoolBlock_1424abd60* freeList;
    void** cursor;
    PoolBlock_1424abd60* first;
    uint32_t count;
};

void* BSTObjectArenaScrapAlloc_Allocate(BlockPool_1424abd60* pool, size_t size);

void** BSTObjectArena_Reserve(BlockPool_1424abd60* pool)
{
    if (!pool->current || pool->cursor == pool->current->items + 32) {
        PoolBlock_1424abd60* block = pool->freeList;
        if (block) {
            pool->freeList = block->next;
        } else {
            block = (PoolBlock_1424abd60*)BSTObjectArenaScrapAlloc_Allocate(pool, sizeof(PoolBlock_1424abd60));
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
}   // namespace f4m_1424abd60

// @f4 0x1424abde0
// BSTArray<BSPathingNode,BSScrapArrayAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_1424abdf0 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void BSTArray_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_SetAllocSize(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 72);
}
}   // namespace f4m_1424abdf0

// @f4 0x1424abe30
// BSTScatterTableKernel<BSTScatterTableTraits<BSPathingRequest *,BSTSmartPointer<PathingTaskData,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPath   bstscattertable.h:370
namespace f4m_1424abe40 {
struct ScatterEntry
{
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_2(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_1424abe40

// @f4 0x1424abf80
// BSTScatterTableBase<BSTScatterTableTraits<BSPathingRequest *,BSTSmartPointer<PathingTaskData,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPathin   bstscattertable.h:1077
namespace f4m_1424abf90 {
struct HashMap_1424abf90
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_1424abf90* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash(HashMap_1424abf90* map);

void BSTScatterTableBase_SetAtImpl_2(HashMap_1424abf90* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash(map);
}
}   // namespace f4m_1424abf90

// @f4 0x1424ac010
// PathingTaskData::SetPathBuilder   bspathmanager.cpp:232
namespace f4m_1424ac020 {
// A reference-counted object released with a one-shot flag.  src: reasoned name
struct RefObject {
    virtual void Release(int flags);
};

// The owner of one such object.  src: reasoned name
struct RefOwner {
    char pad00[0x18];
    RefObject* object;  // +0x18
};

// Replaces the owner's object, releasing the old one.  src: reasoned name
void PathingTaskData_SetPathBuilder(RefOwner* self, RefObject* value)
{
    RefObject* old = self->object;
    if (old != NULL)
        old->Release(1);

    self->object = value;
}
}   // namespace f4m_1424ac020

// @f4 0x1424ac070
// BSPathManager::SetUpdateTime   bspathmanager.h:176
namespace f4m_1424ac080 {
struct Object;

struct Object
{
	char pad00[0x8];
	unsigned __int64 u8;
	unsigned __int64 u10;
};

extern float BSPrecisionTimer_fFrequencyMS;
unsigned __int64 BSPrecisionTimer_GetTimer();

void BSPathManager_SetUpdateTime(Object* apThis, float afArg1)
{
	unsigned __int64 r0 = BSPrecisionTimer_GetTimer();
	unsigned __int64 v0 = r0;
	apThis->u8 = v0;
	unsigned __int64 v1 = (__int64)(BSPrecisionTimer_fFrequencyMS * afArg1);
	float v2 = BSPrecisionTimer_fFrequencyMS * afArg1;
	apThis->u10 = v1;
}
}   // namespace f4m_1424ac080

// @f4 0x1424ac0f0
// `anonymous namespace'::PathManagerServer::Shutdown   bspathmanager.cpp:440
namespace f4m_1424ac100 {
struct Task
{
    uint8_t unknown000[0x60];
    void* event;
    void* waitObject;
    uint8_t unknown070[5];
    uint8_t state;
};

uint32_t PathManagerServer_Shutdown(Task* task)
{
    task->state = 1;
    SetEvent(task->event);
    return WaitForSingleObjectEx(task->waitObject, (uint32_t)-1, FALSE);
}
}   // namespace f4m_1424ac100

// @f4 0x1424ac410
// BSTCommonStaticMessageQueue<NiPointer<NiAVObject>,256>::TryPop   bstmessagequeue.h:279
namespace f4m_1424ac420 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    uint8_t pad0[0x2c80];
    Object2* m2c80;
};

struct Object2
{
    uint8_t pad0[0x800];
    unsigned char m800;
    uint8_t pad801[0x11ff];
    unsigned char m1a00;
};

struct Object3
{
    Object6* m0;
};

struct Object4
{
    Object5* m0;
};

struct Object5
{
    virtual void vf0();
    virtual void vf1();
    int m8;
};

struct Object6
{
    virtual void vf0();
    virtual void vf1();
    int m8;
};

void BSTLocklessQueue_PtrMultiProdCons_Add(void*, Object4*);
Object4* BSTLocklessQueue_PtrMultiProdCons_Next(void*, void*);

bool BSTCommonStaticMessageQueue_TryPop(Object* apArg1, Object3* apArg2)
{
    Object4* value2;
    if (apArg1->m2c80 != 0)
    {
        value2 = BSTLocklessQueue_PtrMultiProdCons_Next((uint8_t*)apArg1->m2c80 + 0x800, apArg2);
    }
    else
    {
        value2 = 0;
    }
    bool value3 = value2 != 0;
    if (value3)
    {
        Object6* oldValue = apArg2->m0;
        Object5* newValue = value2->m0;
        int refCount = -1;
        if (oldValue != (Object6*)newValue)
        {
            if (newValue != 0)
            {
                _InterlockedIncrement((long*)&newValue->m8);
            }
            apArg2->m0 = (Object6 *)(newValue);
            if (oldValue != 0)
            {
                int result = _InterlockedExchangeAdd((long*)&oldValue->m8, refCount);
                if (result - 1 == 0)
                {
                    oldValue->vf1();
                }
            }
        }
        if (value2->m0 != 0)
        {
            Object5* value9 = value2->m0;
            long count0 = _InterlockedDecrement((long*)&value2->m0->m8);
            if (count0 == 0)
            {
                value9->vf1();
            }
        }
        BSTLocklessQueue_PtrMultiProdCons_Add((uint8_t*)apArg1->m2c80 + 0x1a00, value2);
    }
    return value3;
}
}   // namespace f4m_1424ac420

// @f4 0x1424ac4d0
// BSTCommonStaticMessageQueue<NiPointer<NiAVObject>,256>::TryPush   bstmessagequeue.h:253
namespace f4m_1424ac4e0 {
extern "C" void* BSTLocklessQueue_PtrMultiProdCons_Next(void* self);
extern "C" void BSTLocklessQueue_PtrMultiProdCons_Add(void* self, void* ptr);

struct Cls_1424ac4e0 {
    uint8_t unk00[0x2c80];
    void* unk_2c80;
};

struct RefCounted_1424ac4e0 {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" bool BSTCommonStaticMessageQueue_TryPush(Cls_1424ac4e0* self, void** src)
{
    void* rax = BSTLocklessQueue_PtrMultiProdCons_Next(reinterpret_cast<uint8_t*>(self->unk_2c80) + 0x1a00);
    void* rdx = rax;
    bool bl = (rax != nullptr);
    if (bl) {
        if (rax != nullptr) {
            void* val = *src;
            *reinterpret_cast<void**>(rdx) = val;
            void* val2 = *src;
            if (val2 != nullptr) {
                _InterlockedIncrement(&reinterpret_cast<RefCounted_1424ac4e0*>(val2)->refCount);
            }
            *reinterpret_cast<void**>(rdx) = val2;
        } else {
            rdx = nullptr;
        }
        BSTLocklessQueue_PtrMultiProdCons_Add(reinterpret_cast<uint8_t*>(self->unk_2c80) + 0x800, rdx);
    }
    return bl;
}
}   // namespace f4m_1424ac4e0

// @f4 0x142b38d30
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142b38d40 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142b38d40

// @f4 0x142b38d50
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142b38d60 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142b38d60

// @f4 0x142b38e30
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142b38e40 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142b38e40

// @f4 0x142b38ec0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142b38ed0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142b38ed0

// @f4 0x142b38ee0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142b38ef0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142b38ef0
