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
