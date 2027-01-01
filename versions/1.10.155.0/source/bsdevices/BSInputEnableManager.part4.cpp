#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include <cstdint>
#include "BSFixedString.h"
#include <stdint.h>
#include <stddef.h>
#include <emmintrin.h>

// @f4 0x141b20500
// BSInputEnableManager::BSInputEnableManager   bsinputenablemanager.cpp:70
namespace f4m_141b20510 {
struct BSInputEnableManager;
extern BSInputEnableManager *DAT_1458d0780;
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator *);
extern void BSTArrayBase_ctor(BSTArrayBase *);
extern bool BSTArrayBase_InitialReserve(BSTArrayBase *,
                          BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> &,
                          unsigned, unsigned);
extern __declspec(thread) unsigned etMemContextS;
struct Heap;
extern Heap DAT_1438cc980;
extern unsigned DAT_1438cce00;
extern void MemoryManager_UpdateInitState(Heap *, unsigned *);
extern void *MemoryManager_Allocate(Heap *, size_t, unsigned, bool);
extern void MemoryManager_Deallocate(Heap *, void *, bool);
extern void BSInputEnableManager_LayerFreed(BSInputEnableManager *, unsigned);
struct BSInputEnableLayer {
  unsigned id;
  long references;
  explicit BSInputEnableLayer(unsigned n) : id(n), references(0) {}
  void release() {
    long remaining = _InterlockedDecrement(&references);
    if (remaining == 1)
      BSInputEnableManager_LayerFreed(DAT_1458d0780, id);
    else if (!remaining) {
      if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
      MemoryManager_Deallocate(&DAT_1438cc980, this, false);
    }
  }
};
struct LayerHandle {
  BSInputEnableLayer *layer;
  LayerHandle() : layer(0) {}
  void set(BSInputEnableLayer *p) {
    BSInputEnableLayer *old = layer;
    if (p != old) {
      if (p)
        _InterlockedIncrement(&p->references);
      layer = p;
      if (old)
        old->release();
    }
  }
};

struct InputLock {
  volatile BSSpinLock lock;
  InputLock() {
    lock.owningThread = 0;
    lock.lockCount = 0;
  }
};
template <class T> struct InputArray {
  BSTArrayHeapAllocator storage;
  BSTArrayBase elements;
  InputArray() {
    BSTArrayHeapAllocator_ctor(&storage);
    BSTArrayBase_ctor(&elements);
  }
  explicit InputArray(unsigned count) {
    BSTArrayHeapAllocator_ctor(&storage);
    BSTArrayBase_ctor(&elements);
    elements.size = 0;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&storage);
    if (BSTArrayBase_InitialReserve(&elements, allocator, count, sizeof(T))) {
      T *dst = static_cast<T *>(storage.data);
      for (unsigned i = 0; i < count; ++i)
        new (dst + i) T();
      elements.size = count;
    }
  }
};
template <class Event> struct InputEventSource {
  InputLock lock;
  InputArray<void *> sinks, pendingRegisters, pendingUnregisters;
  bool notifying;
  InputEventSource() : notifying(false) {}
};
struct LayerFlags {
  unsigned userEvents, otherEvents;
  LayerFlags() : userEvents(0), otherEvents(0) {}
  LayerFlags(unsigned u, unsigned o) : userEvents(u), otherEvents(o) {}
};
struct SingletonTraits {};
struct SingletonStorage {};
struct InputSingleton : SingletonTraits, SingletonStorage {
  InputSingleton();
};
struct InputNames;
extern void BSTArray_InitialSetup(InputNames *, unsigned, unsigned);
struct InputNames : InputArray<const char *> {
  explicit InputNames(bool debug) {
    unsigned n = debug ? 100 : 0;
    BSTArray_InitialSetup(this, n, n);
  }
};
struct BSInputEnableManager
    : InputSingleton,
      InputEventSource<struct UserEventEnabledEvent>,
      InputEventSource<struct OtherEventEnabledEvent>,
      InputEventSource<struct InputEnableLayerDestroyedEvent> {
  InputLock cacheLock;
  LayerFlags cached, forced;
  InputLock layerLock;
  InputArray<LayerFlags> layers;
  InputArray<LayerHandle> wrappers;
  InputNames names;
  bool saving;
  BSInputEnableManager(bool debugNames);
};
inline InputSingleton::InputSingleton() {
  DAT_1458d0780 = static_cast<BSInputEnableManager *>(this);
}
struct MemoryContext {
  unsigned previous;
  MemoryContext(unsigned value) : previous(etMemContextS) {
    etMemContextS = value;
  }
  void restore() { etMemContextS = previous; }
};
// src: modding community, input enable manager layout
BSInputEnableManager::BSInputEnableManager(bool debugNames)
    : cached(~0u, ~0u), forced(0, 0), layers(100), wrappers(100),
      names(debugNames), saving(false) {
  MemoryContext context(86);
  for (unsigned i = 0; i < 100; ++i) {
    if (DAT_1438cce00 != 2)
      MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    void *memory =
        MemoryManager_Allocate(&DAT_1438cc980, sizeof(BSInputEnableLayer), 0, false);
    BSInputEnableLayer *layer = new (memory) BSInputEnableLayer(i);
    static_cast<LayerHandle *>(wrappers.storage.data)[i].set(layer);
  }
  context.restore();
}
}   // namespace f4m_141b20510

// @f4 0x141b20970
// BSInputEnableManager::UnregisterForOtherEventEnabled   bsinputenablemanager.cpp:108
namespace f4m_141b20980 {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

void BSTEventSource_UnregisterSink(void* member, void* arg);

struct Target_141b20980 {
	char pad[0x60];
	char member[1];

	void BSInputEnableManager_UnregisterForOtherEventEnabled(void* arg);
};

void Target_141b20980::BSInputEnableManager_UnregisterForOtherEventEnabled(void* arg)
{
	uint32_t saved = etMemContextS;
	etMemContextS = 0x56;
	BSTEventSource_UnregisterSink(member, arg);
	etMemContextS = saved;
}
}   // namespace f4m_141b20980

// @f4 0x141b209c0
// BSInputEnableManager::RegisterForLayerDestroyed   bsinputenablemanager.cpp:116
namespace f4m_141b209d0 {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

struct ScopedMemoryContext_141b209d0
{
    explicit ScopedMemoryContext_141b209d0(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext_141b209d0() throw() { etMemContextS = saved; }

    uint32_t saved;
};

struct Part_141b209d0
{
    void BSTEventSource_RegisterSink(void* a) throw();
};

struct Owner_141b209d0
{
    char pad00[0xb8];
    Part_141b209d0 part;            // 0xb8

    void BSInputEnableManager_RegisterForLayerDestroyed(void* a);
};

void Owner_141b209d0::BSInputEnableManager_RegisterForLayerDestroyed(void* a)
{
    ScopedMemoryContext_141b209d0 scope(0x56);
    part.BSTEventSource_RegisterSink(a);
}
}   // namespace f4m_141b209d0

// @f4 0x141b20a10
// BSInputEnableManager::UnregisterForLayerDestroyed   bsinputenablemanager.cpp:124
namespace f4m_141b20a20 {
// Thread-local dword at slot 0x9c0; the container updated below hangs off this + 0xb8.
extern __declspec(thread) uint32_t etMemContextS;

void BSTEventSource_UnregisterSink_2(void* array, void* item);

// Updates the container while the thread-local slot holds a fixed marker value.
void BSInputEnableManager_UnregisterForLayerDestroyed(char* self, void* item)
{
    uint32_t saved = etMemContextS;
    etMemContextS = 0x56;
    BSTEventSource_UnregisterSink_2(self + 0xb8, item);
    etMemContextS = saved;
}
}   // namespace f4m_141b20a20

// @f4 0x141b20a60
// BSInputEnableManager::AllocateNewLayer   bsinputenablemanager.cpp:134
namespace f4m_141b20a70 {
struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern __declspec(thread) int etMemContextS;
extern unsigned char DAT_142e0b660[];
void BSInputEnableManager_AllocateNewLayerImpl(void*, void*, void*);

void BSInputEnableManager_AllocateNewLayer(void* apArg1, void* apArg2, void* apArg3)
{
    StackObj20 tmp;
    void* tmp2;
    int value = etMemContextS;
    tmp2 = &apArg3;
    (&tmp.m0)[0] = DAT_142e0b660;
    (&tmp.m8)[0] = &tmp2;
    etMemContextS = 0x56;
    BSInputEnableManager_AllocateNewLayerImpl(apArg1, apArg2, &tmp);
    etMemContextS = value;
}
}   // namespace f4m_141b20a70

// @f4 0x141b20ad0
// BSInputEnableManager::IsLayerInUse   bsinputenablemanager.cpp:187
namespace f4m_141b20ae0 {
extern "C" void BSSpinLock_Lock(BSSpinLock* lock, uint8_t flag);

struct LockedEntry_141b20ae0
{
    uint32_t unk00;     
    uint32_t lockCount; 
};

struct ContainerWithLock_141b20ae0
{
    uint8_t unk000[0x128];       
    BSSpinLock lock;             
    uint8_t unk130[0x18];        
    LockedEntry_141b20ae0** entries; 
    uint8_t unk150[0x08];        
    uint32_t entryCount;         
};

bool BSInputEnableManager_IsLayerInUse(ContainerWithLock_141b20ae0* container, uint32_t index)
{
    BSSpinLock* lock = &container->lock;
    bool result = false;

    BSSpinLock_Lock(lock, 0);

    if (index < container->entryCount)
    {
        LockedEntry_141b20ae0* entry = container->entries[index];
        result = entry->lockCount > 1;
    }

    if (lock != 0)
    {
        uint32_t count = lock->lockCount;
        uint32_t next = count - 1;
        if (next == 0)
        {
            lock->owningThread = next;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, next, count);
        }
        else
        {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }

    return result;
}
}   // namespace f4m_141b20ae0

// @f4 0x141b20b60
// BSInputEnableManager::GetLayer   bsinputenablemanager.cpp:200
namespace f4m_141b20b70 {
// src: PC_PDB_2019 0x141b20b70

struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) { target->Lock(); }
    ~LockGuard() { if (target) target->Unlock(); }
    BSSpinLock* target;
};

struct BSInputEnableLayer {
    uint32_t unk00;
    uint32_t refCount;
};

extern "C" void BSTSmartPointerIntrusiveRefCount_Release(BSInputEnableLayer* a_layer);

struct LayerPtr {
    BSInputEnableLayer* ptr;
    void Reset() {
        if (ptr) {
            BSInputEnableLayer* old = ptr;
            ptr = nullptr;
            BSTSmartPointerIntrusiveRefCount_Release(old);
        }
    }
    LayerPtr& operator=(const LayerPtr& a_rhs) {
        if (a_rhs.ptr != ptr) {
            BSInputEnableLayer* old = ptr;
            BSInputEnableLayer* rhs = a_rhs.ptr;
            if (rhs) {
                _InterlockedIncrement(reinterpret_cast<long*>(&rhs->refCount));
            }
            ptr = rhs;
            BSTSmartPointerIntrusiveRefCount_Release(old);
        }
        return *this;
    }
};

struct LayerArray {
    LayerPtr* data;
    uint32_t capacity;
    uint32_t unk0C;
    uint32_t size;
};

struct BSInputEnableManager {
    uint64_t unk00[0x128 / 8];
    BSSpinLock m_lock;
    uint64_t unk130[(0x148 - 0x130) / 8];
    LayerArray layers;

    bool GetLayer(uint32_t a_idx, LayerPtr& a_out);
};

bool BSInputEnableManager::GetLayer(uint32_t a_idx, LayerPtr& a_out) {
    a_out.Reset();
    LockGuard guard(&m_lock);
    if (a_idx < layers.size && layers.data[a_idx].ptr->refCount > 1) {
        a_out = layers.data[a_idx];
    }
    return a_out.ptr != nullptr;
}
}   // namespace f4m_141b20b70

// @f4 0x141b20c30
// BSInputEnableManager::GetLayerFromIDAlways   bsinputenablemanager.cpp:244
namespace f4m_141b20c40 {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

struct ScopedMemoryContext_141b20c40
{
    explicit ScopedMemoryContext_141b20c40(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext_141b20c40() throw() { etMemContextS = saved; }

    uint32_t saved;
};

struct Object_141b20c40;
void BSTSmartPointerIntrusiveRefCount_Release(Object_141b20c40* object) throw();      // release

struct Handle_141b20c40
{
    Object_141b20c40* object;
};

struct Manager_141b20c40;

// Search state handed to the lookup.
struct Request_141b20c40
{
    const uint32_t* key;
    Manager_141b20c40* manager;
    Handle_141b20c40* result;
};

void BSInputEnableManager_NotifyLayerChanged(Manager_141b20c40* manager, Request_141b20c40* request, void* arg) throw();

struct Manager_141b20c40
{
    bool BSInputEnableManager_GetLayerFromIDAlways(uint32_t key, Handle_141b20c40* result);
};

bool Manager_141b20c40::BSInputEnableManager_GetLayerFromIDAlways(uint32_t key, Handle_141b20c40* result)
{
    ScopedMemoryContext_141b20c40 scope(0x56);
    if (Object_141b20c40* old = result->object)
    {
        result->object = 0;
        BSTSmartPointerIntrusiveRefCount_Release(old);
    }
    Request_141b20c40 request = { &key, this, result };
    BSInputEnableManager_NotifyLayerChanged(this, &request, 0);
    return result->object != 0;
}
}   // namespace f4m_141b20c40

// @f4 0x141b20cd0
// BSInputEnableManager::UserEventEnabled   bsinputenablemanager.cpp:266
namespace f4m_141b20ce0 {
void BSSpinLock_Lock(BSSpinLock* lock, int unk);

struct FlagOwner_141b20ce0
{
    uint8_t unk000[0x110];
    BSSpinLock lock;
    uint8_t unk118[0x120 - 0x118 - 0x8 + 0x8];
};

bool BSInputEnableManager_UserEventEnabled(FlagOwner_141b20ce0* owner, uint32_t flags)
{
    BSSpinLock* lock = &owner->lock;
    BSSpinLock_Lock(lock, 0);

    bool result = (*(uint32_t*)((uint8_t*)owner + 0x120) & flags) != 0;
    if (!result)
    {
        uint32_t mask = *(uint32_t*)((uint8_t*)owner + 0x118);
        result = (mask & flags) == flags;
    }

    if (lock != nullptr)
    {
        uint32_t count = lock->lockCount;
        uint32_t next = count - 1;
        if (next == 0)
        {
            lock->owningThread = next;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, next, count);
        }
        else
        {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }

    return result;
}
}   // namespace f4m_141b20ce0

// @f4 0x141b20d60
// BSInputEnableManager::OtherEventEnabled   bsinputenablemanager.cpp:278
namespace f4m_141b20d70 {
struct FUN_141b20d70_Object {
    char unknown0[0x110];
    BSSpinLock lock;
    uint32_t unknown118;
    uint32_t allMask;
    uint32_t unknown120;
    uint32_t anyMask;
};

void BSSpinLock_Lock(BSSpinLock* lock, int spins);

// Tests the flags against the object's masks while holding its lock: true when any is set in the any-mask or all are set in the all-mask.
bool BSInputEnableManager_OtherEventEnabled(FUN_141b20d70_Object* object, uint32_t flags)
{
    BSSpinLock* lock = &object->lock;
    BSSpinLock_Lock(lock, 0);
    bool result = (object->anyMask & flags) != 0;
    if (!result) {
        result = (object->allMask & flags) == flags;
    }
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
    return result;
}
}   // namespace f4m_141b20d70

// @f4 0x141b20df0
// BSInputEnableManager::ForceUserEventEnabled   bsinputenablemanager.cpp:291
namespace f4m_141b20e00 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name) throw();     // BSSpinLock::Lock

struct BSAutoLock_141b20e00
{
    explicit BSAutoLock_141b20e00(BSSpinLock* lock) throw() : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoLock_141b20e00() throw()
    {
        if (lock)
        {
            uint32_t expected = lock->lockCount;
            uint32_t count = expected - 1;
            if (0 == count)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, count, expected);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

struct Object_141b20e00
{
    void BSInputEnableManager_ForceUserEventEnabled(uint32_t mask, bool set) throw();

    char pad00[0x110];
    BSSpinLock lock;            // 0x110
    char pad118[8];
    uint32_t flags;             // 0x120
};

void Object_141b20e00::BSInputEnableManager_ForceUserEventEnabled(uint32_t mask, bool set) throw()
{
    BSAutoLock_141b20e00 guard(&lock);
    if (set)
        flags |= mask;
    else
        flags &= ~mask;
}
}   // namespace f4m_141b20e00

// @f4 0x141b20e70
// BSInputEnableManager::ForceOtherEventEnabled   bsinputenablemanager.cpp:304
namespace f4m_141b20e80 {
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

struct Obj_141b20e80 {
    uint8_t unk00[0x110];
    BSSpinLock lock;
    uint8_t unk118[0xc];
    uint32_t flags124;
};

void BSInputEnableManager_ForceOtherEventEnabled(Obj_141b20e80* self, uint32_t mask, bool set) {
    LockGuard guard(&self->lock);
    if (set) {
        self->flags124 |= mask;
    } else {
        self->flags124 &= ~mask;
    }
}
}   // namespace f4m_141b20e80

// @f4 0x141b20ef0
// BSInputEnableManager::ClearForcedState   bsinputenablemanager.cpp:314
namespace f4m_141b20f00 {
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

struct Obj_141b20f00 {
    uint8_t unk00[0x110];
    BSSpinLock lock;
    uint8_t unk118[0x8];
    uint64_t val120;
};

void BSInputEnableManager_ClearForcedState(Obj_141b20f00* self) {
    LockGuard guard(&self->lock);
    self->val120 = 0;
}
}   // namespace f4m_141b20f00

// @f4 0x141b20f50
// BSInputEnableManager::StartSaveLoad   bsinputenablemanager.cpp:322
namespace f4m_141b20f60 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name) throw();     // BSSpinLock::Lock

struct BSAutoLock_141b20f60
{
    explicit BSAutoLock_141b20f60(BSSpinLock* lock) throw() : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoLock_141b20f60() throw()
    {
        if (lock)
        {
            uint32_t expected = lock->lockCount;
            uint32_t count = expected - 1;
            if (count == 0)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, count, expected);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

class Object_141b20f60
{
public:
    void BSInputEnableManager_StartSaveLoad() throw();

    char pad00[0x128];
    BSSpinLock lock;                // 0x128
    char pad130[0x178 - 0x130];
    bool flag;                      // 0x178
};

void Object_141b20f60::BSInputEnableManager_StartSaveLoad() throw()
{
    BSAutoLock_141b20f60 guard(&lock);
    flag = true;
}
}   // namespace f4m_141b20f60

// @f4 0x141b20fb0
// BSInputEnableManager::EndSaveLoad   bsinputenablemanager.cpp:330
namespace f4m_141b20fc0 {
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

struct Obj_141b20fc0 {
    uint8_t unk00[0x128];
    BSSpinLock lock;
    uint8_t unk130[0x48];
    uint8_t flag178;
};

void BSInputEnableManager_EndSaveLoad(Obj_141b20fc0* self) {
    LockGuard guard(&self->lock);
    self->flag178 = 0;
}
}   // namespace f4m_141b20fc0

// @f4 0x141b21cc0
// BSInputEnableManager::UserEventFlagsToStrings   bsinputenablemanager.cpp:513
namespace f4m_141b21cd0 {
struct Local20;

struct Local20
{
	char pad00[0x8];
};

extern __declspec(thread) unsigned int etMemContextS;
void ConvertFlagsToStrings_f(unsigned __int64, unsigned __int64, void*, unsigned __int64);

void BSInputEnableManager_UserEventFlagsToStrings(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2)
{
	Local20 kLocal20;
	unsigned int v0 = etMemContextS;
	etMemContextS = 0x56;
	ConvertFlagsToStrings_f(auiArg0, auiArg1, &kLocal20, auiArg2);
	etMemContextS = v0;
}
}   // namespace f4m_141b21cd0

// @f4 0x141b21d10
// BSInputEnableManager::OtherEventFlagsToStrings   bsinputenablemanager.cpp:527
namespace f4m_141b21d20 {
struct Local20;

struct Local20
{
	char pad00[0x8];
};

extern __declspec(thread) unsigned int etMemContextS;
void ConvertFlagsToStrings_2(unsigned __int64, unsigned __int64, void*, unsigned __int64);

void BSInputEnableManager_OtherEventFlagsToStrings(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2)
{
	Local20 kLocal20;
	unsigned int v0 = etMemContextS;
	etMemContextS = 0x56;
	ConvertFlagsToStrings_2(auiArg0, auiArg1, &kLocal20, auiArg2);
	etMemContextS = v0;
}
}   // namespace f4m_141b21d20

// @f4 0x141b21df0
// BSInputEnableManager::UserEventEnabled   bsinputenablemanager.cpp:593
namespace f4m_141b21e00 {
struct QueueLock
{
    long owner;
    long count;
};

void BSSpinLock_Lock(QueueLock* lock, uint32_t spinCount);

struct QueueGuard
{
    QueueLock* lock;

    void Enter(QueueLock* queueLock)
    {
        lock = queueLock;
        BSSpinLock_Lock(lock, 0);
    }

    void Leave()
    {
        if (lock)
        {
            long current = lock->count;
            long remaining = current - 1;
            if (!remaining)
            {
                lock->owner = remaining;
                _mm_mfence();
                _InterlockedCompareExchange(&lock->count, remaining, current);
            }
            else
            {
                _InterlockedDecrement(&lock->count);
            }
        }
    }
};

struct FlagEntry
{
    uint32_t flags;
    uint32_t value;
};

struct FlagTable
{
    QueueLock lock;
    FlagEntry* entries;
    uint32_t capacity;
    uint32_t allocatorState;
    uint32_t count;
};

struct FlagOwner
{
    FlagTable& GetFlags()
    {
        const size_t flagsOffset = 0x128;
        return *reinterpret_cast<FlagTable*>(reinterpret_cast<char*>(this) + flagsOffset);
    }
};

bool BSInputEnableManager_UserEventEnabled_2(FlagOwner* owner, uint32_t index, uint32_t mask)
{
    bool hasFlags = false;
    QueueGuard guard;
    guard.Enter(&owner->GetFlags().lock);
    if (index < owner->GetFlags().count)
        hasFlags = (owner->GetFlags().entries[index].flags & mask) == mask;
    guard.Leave();
    return hasFlags;
}
}   // namespace f4m_141b21e00

// @f4 0x141b21e90
// BSInputEnableManager::EnableUserEvent   bsinputenablemanager.cpp:607
namespace f4m_141b21ea0 {
// The thread's current memory context id (a field of the thread-local block).
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for a scope.  Reasoned name.
struct MemoryContextScope141b21ea0
{
    MemoryContextScope141b21ea0(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope141b21ea0() { etMemContextS = saved; }

    uint32_t saved;
};

namespace UserEvents
{
    enum SENDER_ID
    {
    };
}

class BSInputEnableManager;

// The original passes a lambda capturing these by reference; the same captures as a named functor.
struct EnableUserEventFunctor
{
    unsigned int* puiLayer;
    BSInputEnableManager* pManager;
    unsigned int* puiUserEventFlags;
    bool* pbEnable;
};

class BSInputEnableManager
{
public:
    void EnableUserEvent(unsigned int auiLayer, unsigned int auiUserEventFlags, bool abEnable, UserEvents::SENDER_ID aeSenderID);

    // BSInputEnableManager::NotifyLayerChanged<lambda>
    void BSInputEnableManager_NotifyLayerChanged_2(const EnableUserEventFunctor& arFunctor, UserEvents::SENDER_ID aeSenderID) throw();
};

// src: PC_PDB_2019 0x141b21ea0
void BSInputEnableManager::EnableUserEvent(unsigned int auiLayer, unsigned int auiUserEventFlags, bool abEnable, UserEvents::SENDER_ID aeSenderID)
{
    MemoryContextScope141b21ea0 scope(0x56);
    EnableUserEventFunctor functor = { &auiLayer, this, &auiUserEventFlags, &abEnable };
    BSInputEnableManager_NotifyLayerChanged_2(functor, aeSenderID);
}
}   // namespace f4m_141b21ea0

// @f4 0x141b21f10
// BSInputEnableManager::OtherEventEnabled   bsinputenablemanager.cpp:624
namespace f4m_141b21f20 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name) throw();     // BSSpinLock::Lock

struct BSAutoLock_141b21f20
{
    explicit BSAutoLock_141b21f20(BSSpinLock* lock) throw() : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoLock_141b21f20() throw()
    {
        if (lock)
        {
            uint32_t expected = lock->lockCount;
            uint32_t count = expected - 1;
            if (count == 0)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, count, expected);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

struct Entry_141b21f20
{
    uint32_t key;
    uint32_t flags;
};

struct Table_141b21f20
{
    char pad00[0x128];
    BSSpinLock lock;            // 0x128
    Entry_141b21f20* entries;   // 0x130
    uint32_t capacity;          // 0x138
    uint32_t pad13c;
    uint32_t count;             // 0x140

    bool BSInputEnableManager_OtherEventEnabled_2(uint32_t index, uint32_t mask);
};

bool Table_141b21f20::BSInputEnableManager_OtherEventEnabled_2(uint32_t index, uint32_t mask)
{
    bool result = false;
    BSAutoLock_141b21f20 guard(&lock);
    if (index < count)
        result = (entries[index].flags & mask) == mask;
    return result;
}
}   // namespace f4m_141b21f20

// @f4 0x141b21fb0
// BSInputEnableManager::EnableOtherEvent   bsinputenablemanager.cpp:638
namespace f4m_141b21fc0 {
// Thread-local scratch value used while reporting an error through the message helper.
extern "C" __declspec(thread) int etMemContextS;

extern "C" void BSInputEnableManager_NotifyLayerChanged_3(void* a1, void** args, int argCount);

void BSInputEnableManager_EnableOtherEvent(void* a1, int a2, int a3, bool a4, int a5)
{
    int saved = etMemContextS;
    etMemContextS = 0x56;
    void* args[4] = { &a2, a1, &a3, &a4 };
    BSInputEnableManager_NotifyLayerChanged_3(a1, args, a5);
    etMemContextS = saved;
}
}   // namespace f4m_141b21fc0

// @f4 0x141b22030
// BSInputEnableManager::ResetLayer   bsinputenablemanager.cpp:653
namespace f4m_141b22040 {
// With the thread's context value temporarily set to 86, runs the walk with a functor that carries the value and the
// target object.

extern __declspec(thread) int32_t etMemContextS;

struct WalkTarget141b22040;

struct WalkFunctor141b22040
{
	uint32_t* value;               // 00
	WalkTarget141b22040* target;  // 08
};

struct WalkTarget141b22040
{
	void BSInputEnableManager_NotifyLayerChanged_4(WalkFunctor141b22040* a_functor, uint32_t a_flags);
	void BSInputEnableManager_ResetLayer(uint32_t a_value);

	uint64_t unk00;  // 00
};

void WalkTarget141b22040::BSInputEnableManager_ResetLayer(uint32_t a_value)
{
	int32_t saved = etMemContextS;
	etMemContextS = 86;
	WalkFunctor141b22040 functor;
	functor.value = &a_value;
	functor.target = this;
	BSInputEnableManager_NotifyLayerChanged_4(&functor, 0);
	etMemContextS = saved;
}
}   // namespace f4m_141b22040

// @f4 0x141b220a0
// BSInputEnableManager::GetLayerDebugName   bsinputenablemanager.cpp:669
namespace f4m_141b220b0 {
extern "C" uint32_t DAT_1458d4178;
extern "C" char DAT_142c4bb83[];
extern "C" uint8_t QEmptyString_2_destroy_empty;

struct String_141b220b0 {
    void* unk00;                       
};

extern "C" String_141b220b0 DAT_1458d4170;

extern "C" void BSFixedString_ctor(String_141b220b0* self, const char* text);
extern "C" void atexit_f(void* arg);
extern "C" void BSFixedString_op_assign(String_141b220b0* dest, String_141b220b0* src);

struct Container_141b220b0 {
    uint8_t unk000[0x128];             
    BSSpinLock lock;                   
    uint8_t unk130[0x30];              
    String_141b220b0* entries;         
    uint8_t unk168[0x08];              
    uint32_t entryCount;               
};

void BSInputEnableManager_GetLayerDebugName(Container_141b220b0* container, uint32_t index, String_141b220b0* str)
{
    uint32_t guard = DAT_1458d4178;
    if ((guard & 1) == 0) {
        uint32_t newGuard = guard | 1;
        const char* text = DAT_142c4bb83;
        String_141b220b0* staticStr = &DAT_1458d4170;
        DAT_1458d4178 = newGuard;
        BSFixedString_ctor(staticStr, text);
        atexit_f(&QEmptyString_2_destroy_empty);
    }

    BSFixedString_op_assign(str, &DAT_1458d4170);

    BSSpinLock* lock = &container->lock;
    lock->Lock();

    if (index < container->entryCount)
        BSFixedString_op_assign(str, &container->entries[index]);

    if (lock != 0)
        lock->Unlock();
}
}   // namespace f4m_141b220b0

// @f4 0x141b22170
// BSInputEnableManager::AllocateNewLayerImpl   bsinputenablemanager.cpp:150
namespace f4m_141b22180 {
// src: PC_PDB_2019
class BSInputEnableLayer {
public:
    unsigned int uiLayerID;    // 0x0
    unsigned int uiRefCount;   // 0x4
};

// src: PC_PDB_2019
struct BSTSmartPointerIntrusiveRefCount {
};

// src: PC_PDB_2019
template <class T, class RefPolicy>
class BSTSmartPointer {
public:
    T* pPtr;   // 0x0
};

// The heap block of a BSTArray<T,BSTArrayHeapAllocator>: the allocator's buffer, then the element count.  src: PC_PDB_2019
template <class T>
struct BSTArrayHeap {
    T* pBuffer;                   // 0x0
    unsigned __int64 uiReserved;  // 0x8 capacity and its padding
    unsigned int iSize;           // 0x10
};

// The thread's work marker.  src: PDB 1.10.155
extern __declspec(thread) int etMemContextS;

// BSTSmartPointerIntrusiveRefCount<BSInputEnableLayer>::Release  // src: PC_PDB_2019
void BSTSmartPointerIntrusiveRefCount_Release(BSInputEnableLayer* apLayer);

// Drops the wrappers that hold the last reference to a layer.  src: PC_PDB_2019
class LayerSearch {
public:
    explicit LayerSearch(BSTSmartPointer<BSInputEnableLayer, BSTSmartPointerIntrusiveRefCount>* apNewLayer)
        : pNewLayer(apNewLayer) {}

    void operator()(BSTSmartPointer<BSInputEnableLayer, BSTSmartPointerIntrusiveRefCount>& arLayer) const;

    BSTSmartPointer<BSInputEnableLayer, BSTSmartPointerIntrusiveRefCount>* pNewLayer;   // 0x0
};

// BSTArray<BSTSmartPointer<BSInputEnableLayer,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::ForEach
// src: PC_PDB_2019
void BSTArray_ForEach(BSTArrayHeap<BSTSmartPointer<BSInputEnableLayer, BSTSmartPointerIntrusiveRefCount> >* apWrappers,
                   LayerSearch const* apSearch);

// src: PC_PDB_2019 (384 bytes; the three BSTEventSource bases and the cached flags lead up to the layer lock)
class BSInputEnableManager {
public:
    // src: PC_PDB_2019
    class IDebugNameFunctor {
    public:
        virtual void operator()(BSFixedString* apDebugName) const = 0;
    };

    // src: PC_PDB_2019
    struct EnableLayer {
        unsigned int uiInputUserEvents;
        unsigned int uiOtherInputEvents;
    };

private:
    bool AllocateNewLayerImpl(BSTSmartPointer<BSInputEnableLayer, BSTSmartPointerIntrusiveRefCount>& arpNewLayer,
                              IDebugNameFunctor const& arDebugNameFunctor);

    char cEventSources[0x128];       // 0x000 event sources and cached input flags
    BSSpinLock kLayerLock;           // 0x128
    BSTArrayHeap<EnableLayer> kLayers;                      // 0x130
    BSTArrayHeap<BSTSmartPointer<BSInputEnableLayer, BSTSmartPointerIntrusiveRefCount> > kLayerWrappers;  // 0x148
    BSTArrayHeap<BSFixedString> kDebugNames;                // 0x160
    bool IsCurrentlyInSaveLoad;      // 0x178
};

// Saves the thread's work marker on construction; the function restores it when done.  src: reasoned
struct Marker {
    int iSavedValue;
    Marker()
        : iSavedValue(etMemContextS)
    {
        etMemContextS = 0x56;
    }
};

// Holds the layer lock for the length of the call.  src: reasoned
struct LockHolder {
    BSSpinLock* pLock;
    explicit LockHolder(BSSpinLock* apLock)
        : pLock(apLock) {}
};

// src: PC_PDB_2019 0x141b22180
bool BSInputEnableManager::AllocateNewLayerImpl(BSTSmartPointer<BSInputEnableLayer, BSTSmartPointerIntrusiveRefCount>& arpNewLayer,
                                                IDebugNameFunctor const& arDebugNameFunctor)
{
    Marker marker;

    BSInputEnableLayer* pOldLayer = arpNewLayer.pPtr;
    if (pOldLayer != nullptr)
    {
        arpNewLayer.pPtr = nullptr;
        BSTSmartPointerIntrusiveRefCount_Release(pOldLayer);
    }

    LockHolder holder(&kLayerLock);
    holder.pLock->Lock();

    if (!IsCurrentlyInSaveLoad)
    {
        LayerSearch search(&arpNewLayer);
        BSTArray_ForEach(&kLayerWrappers, &search);
    }

    const bool bAllocated = arpNewLayer.pPtr != nullptr;
    if (bAllocated)
    {
        memset(&kLayers.pBuffer[arpNewLayer.pPtr->uiLayerID], 0xFF, sizeof(EnableLayer));

        if (arpNewLayer.pPtr->uiLayerID < kDebugNames.iSize)
            arDebugNameFunctor.operator()(&kDebugNames.pBuffer[arpNewLayer.pPtr->uiLayerID]);
    }

    if (holder.pLock != nullptr)
        holder.pLock->Unlock();
    etMemContextS = marker.iSavedValue;
    return bAllocated;
}
}   // namespace f4m_141b22180

// @f4 0x141b22290
// BSInputEnableManager::UpdateCachedResults   bsinputenablemanager.cpp:679
namespace f4m_141b222a0 {
// Recomputes the combined mask pair: starts from all bits set and ANDs in the mask pair of every entry whose object
// has a count above one.

struct MaskPair
{
	uint32_t low;   // 00
	uint32_t high;  // 04

	void operator&=(const MaskPair& a_other)
	{
		low &= a_other.low;
		high &= a_other.high;
	}
};

struct MaskEntry
{
	uint32_t unk00;  // 00
	uint32_t count;  // 04
};

struct MaskSet
{
	void BSInputEnableManager_UpdateCachedResults();

	uint64_t unk000;  // 000
	uint64_t unk008;  // 008
	uint64_t unk010;  // 010
	uint64_t unk018;  // 018
	uint64_t unk020;  // 020
	uint64_t unk028;  // 028
	uint64_t unk030;  // 030
	uint64_t unk038;  // 038
	uint64_t unk040;  // 040
	uint64_t unk048;  // 048
	uint64_t unk050;  // 050
	uint64_t unk058;  // 058
	uint64_t unk060;  // 060
	uint64_t unk068;  // 068
	uint64_t unk070;  // 070
	uint64_t unk078;  // 078
	uint64_t unk080;  // 080
	uint64_t unk088;  // 088
	uint64_t unk090;  // 090
	uint64_t unk098;  // 098
	uint64_t unk0A0;  // 0A0
	uint64_t unk0A8;  // 0A8
	uint64_t unk0B0;  // 0B0
	uint64_t unk0B8;  // 0B8
	uint64_t unk0C0;  // 0C0
	uint64_t unk0C8;  // 0C8
	uint64_t unk0D0;  // 0D0
	uint64_t unk0D8;  // 0D8
	uint64_t unk0E0;  // 0E0
	uint64_t unk0E8;  // 0E8
	uint64_t unk0F0;  // 0F0
	uint64_t unk0F8;  // 0F8
	uint64_t unk100;  // 100
	uint64_t unk108;  // 108
	uint64_t unk110;  // 110
	MaskPair combined;      // 118
	uint64_t unk120;        // 120
	uint64_t unk128;        // 128
	MaskPair* masks;        // 130
	uint64_t unk138;        // 138
	uint32_t entryCount;    // 140
	uint32_t unk144;        // 144
	MaskEntry** entries;    // 148
};

void MaskSet::BSInputEnableManager_UpdateCachedResults()
{
	combined.low = 0xFFFFFFFF;
	combined.high = 0xFFFFFFFF;
	for (uint32_t i = 0; i < entryCount; ++i) {
		if (entries[i]->count > 1) {
			combined &= masks[i];
		}
	}
}
}   // namespace f4m_141b222a0

// @f4 0x141b22300
// BSInputEnableManager::EnableLayer::Save   bsinputenablemanager.cpp:697
namespace f4m_141b22310 {
struct StreamBuffer {
    char* begin;
    char* end;
    char* cursor;
};

struct BinaryOutput;
extern int BSStorage_PrepareStreamBuffer(BinaryOutput*, unsigned);

struct OutputMethods {
    void (*operations[5])();
    int (*write)(BinaryOutput*, unsigned, const void*);
};

struct BinaryOutput {
    OutputMethods* methods;
    void* source;
    StreamBuffer* buffer;
    bool buffered;

    template <class T>
    int put(T& value) {
        int error;
        if (buffered && buffer) {
            error = BSStorage_PrepareStreamBuffer(this, sizeof(T));
            if (!error) {
                StreamBuffer* active = buffer;
                *reinterpret_cast<T*>(active->cursor) = value;
                active->cursor += sizeof(T);
            }
        } else {
            error = methods->write(this, sizeof(T), &value);
        }
        return error;
    }
};

struct Pair_141b22310 {
    unsigned first;
    unsigned second;
};

bool BSInputEnableManager_EnableLayer_Save(const Pair_141b22310* pair, BinaryOutput* stream) {
    {
        unsigned first = pair->first;
        if (stream->put(first)) goto failed;
    }
    {
        unsigned second = pair->second;
        if (stream->put(second)) goto failed;
    }
    return true;
failed:
    return false;
}
}   // namespace f4m_141b22310

// @f4 0x141b223e0
// BSInputEnableManager::EnableLayer::Load   bsinputenablemanager.cpp:706
namespace f4m_141b223f0 {
class DispatchInterface141b223f0_20 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual uint64_t Invoke(uint32_t, uint64_t) = 0;
};
class DispatchInterface141b223f0_3d {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual uint64_t Invoke(uint32_t, uint64_t) = 0;
};

uint8_t BSInputEnableManager_EnableLayer_Load(uint64_t arg1, uint64_t arg2)
{
    uint32_t outputValue1;
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface141b223f0_20*>(arg2)->Invoke(4, reinterpret_cast<uintptr_t>(&outputValue1));
    if (!(static_cast<uint32_t>(callResult1) != 0)) {
        const uint32_t value3 = outputValue1;
        *reinterpret_cast<uint32_t*>(arg1) = value3;
        const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg2);
        const uint64_t callResult2 = reinterpret_cast<DispatchInterface141b223f0_3d*>(arg2)->Invoke(4, reinterpret_cast<uintptr_t>(&outputValue1));
        if (!(static_cast<uint32_t>(callResult2) != 0)) {
            const uint32_t value7 = outputValue1;
            *reinterpret_cast<uint32_t*>(arg1 + 0x4) = value7;
            return 1;
        }
        return 0;
    }
    return 0;
}
}   // namespace f4m_141b223f0

// @f4 0x141b22450
// BSInputEnableLayer::DecRef   bsinputenablemanager.cpp:50
namespace f4m_141b22460 {
extern void* DAT_1458d0780;

void BSInputEnableManager_LayerFreed(void* table, unsigned int id);

struct Entry_141b22460 {
    unsigned int id;          // 00
    volatile long refCount;   // 04
};

// src: reasoned; drops a reference and tells the global table (BSInputEnableManager_LayerFreed) when only its own reference remains. Name unknown.
long BSInputEnableLayer_DecRef(Entry_141b22460* entry)
{
    long count = _InterlockedDecrement(&entry->refCount);
    if (count == 1) {
        BSInputEnableManager_LayerFreed(DAT_1458d0780, entry->id);
    }
    return count;
}
}   // namespace f4m_141b22460

// @f4 0x141b224a0
// <lambda_51898d9d154d5883d1389df7da840cbf>::operator()   bsinputenablemanager.cpp:137
namespace f4m_141b224b0 {
extern "C" {

// Lazily initialised global fixed string and its initialisation guard.
extern unsigned char DAT_1458d4170[8];
extern unsigned int DAT_1458d4178;
extern char DAT_142c4bb83;
extern char QEmptyString_2_destroy_empty;

void BSFixedString_ctor(void* str, const char* text);   // BSFixedString::BSFixedString(const char*)
void BSFixedString_op_shift_left(void* str, const char* text);   // BSFixedString::operator=(const char*)
void BSFixedString_op_assign(void* dst, const void* str);    // BSFixedString::operator=(const BSFixedString&)
void atexit_f(void* cleanup);

struct Inner {
    const char* text;
};

struct Holder {
    Inner* inner;
};

void lambda_51898d9d_op_call(Holder* self, void* out) {
    const char* text = self->inner->text;
    if (text) {
        BSFixedString_op_shift_left(out, text);
        return;
    }
    unsigned int flags = DAT_1458d4178;
    if (!(flags & 1)) {
        DAT_1458d4178 = flags | 1;
        BSFixedString_ctor(&DAT_1458d4170, &DAT_142c4bb83);
        atexit_f(&QEmptyString_2_destroy_empty);
    }
    BSFixedString_op_assign(out, &DAT_1458d4170);
}

} // extern "C"
}   // namespace f4m_141b224b0

// @f4 0x141b22520
// <lambda_0f518b3e0ef6b254e04ff3be5fd23ae1>::operator()   bsinputenablemanager.cpp:165
namespace f4m_141b22530 {
struct Ref { char pad000[0x04]; long m_refCount; };
struct Holder { Ref* m_p0; };
struct Self { Holder* m_p0; };
extern "C" void BSTSmartPointerIntrusiveRefCount_Release(Ref* aOld, Holder* aHolder);

bool lambda_0f518b3e_op_call(Self* self, Ref** a2)
{
    Ref* n = *a2;
    if ((unsigned long)n->m_refCount <= 1)
    {
        Holder* h = self->m_p0;
        Ref* old = h->m_p0;
        if (n != old)
        {
            Ref* p = *a2;
            if (p != NULL)
                _InterlockedIncrement(&p->m_refCount);
            h->m_p0 = p;
            BSTSmartPointerIntrusiveRefCount_Release(old, h);
        }
    }
    return self->m_p0->m_p0 == NULL;
}
}   // namespace f4m_141b22530

// @f4 0x141b22590
// <lambda_614d467d93273529dda589942502acda>::operator()   bsinputenablemanager.cpp:248
namespace f4m_141b225a0 {
struct Object_141b225a0;
struct Object2_141b225a0;
struct Object3_141b225a0;
struct Object4_141b225a0;
struct Object5_141b225a0;
struct Object6_141b225a0;

struct Object_141b225a0
{
    Object2_141b225a0* m0; 
    Object3_141b225a0* m8; 
    Object5_141b225a0* m10; 
};

struct Object2_141b225a0
{
    unsigned int m0; 
};

struct Object3_141b225a0
{
    uint8_t pad0[0x148];
    void* m148; 
    uint8_t pad150[0x8];
    unsigned int m158; 
};

struct Object4_141b225a0
{
    Object6_141b225a0* m0; 
};

struct Object5_141b225a0
{
    void* m0; 
};

struct Object6_141b225a0
{
    uint8_t pad0[0x4];
    unsigned int m4; 
};


void* BSTSmartPointerIntrusiveRefCount_Release(void*, void*, Object4_141b225a0*);

bool lambda_614d467d_op_call(Object_141b225a0* apArg1)
{
    if (apArg1->m0->m0 < apArg1->m8->m158)
    {
        Object4_141b225a0* sub = (Object4_141b225a0*)((uint8_t*)apArg1->m8->m148 + ((unsigned __int64)(unsigned int)apArg1->m0->m0) * 8);
        bool value11 = (sub->m0->m4 <= 1);
        if ((void*)sub->m0 != (void*)apArg1->m10->m0)
        {
            bool value6 = (sub->m0->m4 <= 1);
            void* value7 = sub->m0;
            Object5_141b225a0* value8 = apArg1->m10;
            void* value9 = apArg1->m10->m0;
            if (sub->m0 != 0)
            {
                void* value2 = sub->m0;
                void* value3 = apArg1->m10;
                void* value4 = apArg1->m10->m0;
                bool value5 = (sub->m0->m4 <= 1);
                _InterlockedIncrement((long*)&sub->m0->m4);
                value6 = value5;
                value7 = value2;
                value8 = (Object5_141b225a0*)value3;
                value9 = value4;
            }
            value8->m0 = value7;
            BSTSmartPointerIntrusiveRefCount_Release(value9, value8, sub);
            value11 = value6;
        }
        return value11;
    }
    return false;
}
}   // namespace f4m_141b225a0

// @f4 0x141b22790
// <lambda_6bafdd8240735051c835d825c7a7dc06>::operator()   bsinputenablemanager.cpp:573
namespace f4m_141b227a0 {
extern "C" void* BSFixedString_QEmptyString();
extern "C" void BSFixedString_op_assign(void* a, void* b);

struct Cls_141b227a0 {
    uint8_t* unk00;
    uint32_t* unk08;
    uint8_t* unk10;
};

extern "C" uint8_t lambda_6bafdd82_op_call(Cls_141b227a0* self)
{
    uint8_t* p10 = self->unk10;
    uint32_t* p08 = self->unk08;
    uint32_t eax = *reinterpret_cast<uint32_t*>(p10 + 0x140);
    *self->unk00 = (*p08 < eax) ? 1 : 0;
    if (*self->unk00 != 0) {
        uint32_t edx = *self->unk08;
        uint8_t* rax = self->unk10;
        uint64_t* rcx = *reinterpret_cast<uint64_t**>(rax + 0x130);
        rcx[edx] = 0xffffffffffffffffULL;
        uint32_t* rax2 = self->unk08;
        uint8_t* rdx2 = self->unk10;
        uint32_t ecx = *rax2;
        if (ecx < *reinterpret_cast<uint32_t*>(rdx2 + 0x170)) {
            uint8_t* rax3 = *reinterpret_cast<uint8_t**>(rdx2 + 0x160);
            uint64_t* rbx = reinterpret_cast<uint64_t*>(rax3 + static_cast<uint64_t>(ecx) * 8);
            void* r = BSFixedString_QEmptyString();
            BSFixedString_op_assign(rbx, r);
        }
    }
    return *self->unk00;
}
}   // namespace f4m_141b227a0

// @f4 0x141b22950
// BSInputEnableManager::AllocateNewLayer<<lambda_51898d9d154d5883d1389df7da840cbf> >   bsinputenablemanager.h:157
namespace f4m_141b22960 {
extern void* DAT_142e0b660[];

// Reasoned: BSInputEnableManager::DebugNameFunctor<lambda> object: vtable plus the captured name.
struct FUN_141b22960_Functor
{
    void** vtable;  // 0x00
    void*  capture; // 0x08
};

void BSInputEnableManager_AllocateNewLayerImpl(void* a, void* b, FUN_141b22960_Functor* functor);

// Reasoned: forwards with a debug-name functor that captures the third argument.
void BSInputEnableManager_AllocateNewLayer_2(void* a, void* b, void* name)
{
    FUN_141b22960_Functor functor;
    functor.vtable = DAT_142e0b660;
    functor.capture = name;
    BSInputEnableManager_AllocateNewLayerImpl(a, b, &functor);
}
}   // namespace f4m_141b22960

// @f4 0x141b22a10
// `anonymous namespace'::ConvertFlagsToStrings<<lambda_20b522635e85ef57888b2828b0c62992> >   bsinputenablemanager.cpp:28
namespace f4m_141b22a20 {
extern "C" void BSFixedString_ctor_2(void* self);
extern "C" bool UserEvents_FlagToString(uint32_t bit, void* str);
extern "C" void* BSTObjectArena_Reserve(void* self);
extern "C" void BSFixedString_ctor_3(void* self, const void* other);
extern "C" void BSFixedString_dtor(void* self);

struct BSFixedString_141b22a20 {
    void* data;
};

extern "C" void ConvertFlagsToStrings_f(uint32_t mask, uint8_t wantSet, void* unused, void* container)
{
    uint8_t bit = 0;
    do {
        uint32_t flag = 1U << bit;
        bool match;
        if (wantSet != 0) {
            match = (mask & flag) != 0;
        } else {
            match = (mask & flag) == 0;
        }
        if (match) {
            BSFixedString_141b22a20 str;
            BSFixedString_ctor_2(&str);
            if (UserEvents_FlagToString(flag, &str)) {
                void* obj = BSTObjectArena_Reserve(container);
                if (obj != nullptr) {
                    BSFixedString_ctor_3(obj, &str);
                }
            }
            BSFixedString_dtor(&str);
        }
        ++bit;
    } while (bit < 0x20);
}
}   // namespace f4m_141b22a20

// @f4 0x141b22ad0
// `anonymous namespace'::ConvertFlagsToStrings<<lambda_3abba1c13f9f91d46194611d18626470> >   bsinputenablemanager.cpp:28
namespace f4m_141b22ae0 {
#pragma warning(disable: 4291)

struct BSFixedString {
    BSFixedString(const char* text);
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    void* data;
    uint32_t length;
};

struct BSFixedStringStorage {
    uint64_t unk00;
    uint64_t unk08;
};

struct FlagNameEntry {
    uint32_t mask;
    uint32_t unk04;
    const char* name;
};

extern FlagNameEntry kFlagReferenceMapC[];
extern BSFixedString sUnknownFlagC_f;
extern uint32_t DAT_145b5bdb0;
extern uint8_t operator_9_destroy_sUnknownFlagC;

void BSFixedString_ctor_2(BSFixedString* str);
void BSFixedString_op_assign(BSFixedString* dest, const BSFixedString* src);
void atexit_f(void* arg);
void* BSTObjectArena_Reserve(void* arg);

// Raw-symbol declarations for the two BSFixedString methods the target calls
// by address. Declaring them extern "C" makes the relocation bind to the
// exact symbol names carried by the original object.
extern "C" void BSFixedString_op_shift_left(BSFixedString* dest, const char* text);
extern "C" void BSFixedString_ctor_3(BSFixedString* dest, const BSFixedString* src);

inline void* operator new(size_t, void* ptr) throw() { return ptr; }

void ConvertFlagsToStrings_2(uint32_t bits, bool invert, void* unused, void* output)
{
    BSFixedStringStorage storage;
    BSFixedString* name = (BSFixedString*)&storage;

    for (uint8_t index = 0; index < 32; ++index)
    {
        uint32_t mask = 1u << index;
        uint8_t cond = invert ? (bits & mask) != 0 : (bits & mask) == 0;
        if (cond)
        {
            BSFixedString_ctor_2(name);

            uint32_t flags = DAT_145b5bdb0;
            if ((flags & 1) == 0)
            {
                DAT_145b5bdb0 = flags | 1;
                new (&sUnknownFlagC_f) BSFixedString("<UNKNOWN>");
                atexit_f(&operator_9_destroy_sUnknownFlagC);
            }

            BSFixedString_op_assign(name, &sUnknownFlagC_f);

            uint8_t found = 0;
            uint32_t entryIndex = 0;
            do
            {
                if (entryIndex >= 11)
                    break;
                found = (kFlagReferenceMapC[entryIndex].mask == mask);
                if (found)
                    BSFixedString_op_shift_left(name, kFlagReferenceMapC[entryIndex].name);
                ++entryIndex;
            } while (!found);

            if (found)
            {
                void* slot = BSTObjectArena_Reserve(output);
                if (slot != 0)
                    BSFixedString_ctor_3((BSFixedString*)slot, name);
            }

            name->~BSFixedString();
        }
    }
}
}   // namespace f4m_141b22ae0

// @f4 0x141b23180
// BSInputEnableManager::NotifyLayerChanged<<lambda_43246aca35d69f630a1b5ed7c435e238> >   bsinputenablemanager.cpp:213
namespace f4m_141b23190 {
struct SpinLock_141b23190 {
    volatile uint32_t owningThread;
    volatile long lockCount;
};

struct LayerEntry_141b23190 {
    uint32_t userFlags;
    uint32_t otherFlags;
};

struct EventData_141b23190 {
    uint32_t newFlags;
    uint32_t oldFlags;
    uint32_t sender;
    __forceinline EventData_141b23190(uint32_t n, uint32_t o, uint32_t s) : newFlags(n), oldFlags(o), sender(s) {}
};

struct BSInputEnableManager_141b23190 {
    uint8_t pad00[0x08];
    uint8_t userSource[0x58];
    uint8_t otherSource[0xb0];
    SpinLock_141b23190 cacheLock;
    uint32_t cachedUser;
    uint32_t cachedOther;
    uint8_t pad120[0x08];
    SpinLock_141b23190 layerLock;
    LayerEntry_141b23190* layers;
    uint8_t pad138[0x08];
    uint32_t layerCount;
};

struct LayerCtx_141b23190 {
    const uint32_t* index;
    BSInputEnableManager_141b23190* mgr;
};

extern "C" {
void BSSpinLock_Lock(SpinLock_141b23190* lock, const char* name);
void BSInputEnableManager_UpdateCachedResults(BSInputEnableManager_141b23190* mgr);
void BSTEventSource_Notify(void* source, const EventData_141b23190& ev);
void BSTEventSource_Notify_2(void* source, const EventData_141b23190& ev);
}

struct SpinLockGuard_141b23190 {
    SpinLock_141b23190* lock;
    __forceinline SpinLockGuard_141b23190(SpinLock_141b23190& lk) : lock(&lk) {
        BSSpinLock_Lock(lock, nullptr);
    }
    __forceinline ~SpinLockGuard_141b23190() {
        if (lock) {
            long cur = lock->lockCount;
            if (cur - 1 == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange(&lock->lockCount, 0, cur);
            } else {
                _InterlockedDecrement(&lock->lockCount);
            }
        }
    }
};

static __forceinline bool ApplyLayerOp_141b23190(const LayerCtx_141b23190* ctx) {
    uint32_t idx = *ctx->index;
    BSInputEnableManager_141b23190* mgr = ctx->mgr;
    bool ok = (idx < mgr->layerCount);
    if (ok) {
        *reinterpret_cast<uint64_t*>(&mgr->layers[idx]) = 0xffffffffffffffffULL;
    }
    return ok;
}

// Resets input enable layer flags under lock, refreshes cached results, and notifies listeners.
// src: PC_PDB_2019 0x141b23190
void ResetInputLayerFlags_141b23190(BSInputEnableManager_141b23190* self, const LayerCtx_141b23190* ctx, uint32_t sender) {
    uint32_t oldUser = 0;
    uint32_t newUser = 0;
    uint32_t oldOther = 0;
    uint32_t newOther = 0;
    {
        SpinLockGuard_141b23190 g1(self->layerLock);
        if (ApplyLayerOp_141b23190(ctx)) {
            SpinLockGuard_141b23190 g2(self->cacheLock);
            oldUser = self->cachedUser;
            oldOther = self->cachedOther;
            BSInputEnableManager_UpdateCachedResults(self);
            newUser = self->cachedUser;
            newOther = self->cachedOther;
        }
    }
    if (oldUser != newUser) {
        BSTEventSource_Notify(self->userSource, EventData_141b23190(newUser, oldUser, sender));
    }
    if (oldOther != newOther) {
        BSTEventSource_Notify_2(self->otherSource, EventData_141b23190(newOther, oldOther, sender));
    }
}
}   // namespace f4m_141b23190

// @f4 0x141b232d0
// BSInputEnableManager::NotifyLayerChanged<<lambda_449cd4b7df89cc7f6496ec7873bc3b6e> >   bsinputenablemanager.cpp:213
namespace f4m_141b232e0 {
struct SpinLock_141b232e0 {
    volatile uint32_t owningThread;
    volatile long lockCount;
};

struct LayerEntry_141b232e0 {
    uint32_t userFlags;
    uint32_t otherFlags;
};

struct EventData_141b232e0 {
    uint32_t newFlags;
    uint32_t oldFlags;
    uint32_t sender;
    __forceinline EventData_141b232e0(uint32_t n, uint32_t o, uint32_t s) : newFlags(n), oldFlags(o), sender(s) {}
};

struct BSInputEnableManager_141b232e0 {
    uint8_t pad00[0x08];
    uint8_t userSource[0x58];
    uint8_t otherSource[0xb0];
    SpinLock_141b232e0 cacheLock;
    uint32_t cachedUser;
    uint32_t cachedOther;
    uint8_t pad120[0x08];
    SpinLock_141b232e0 layerLock;
    LayerEntry_141b232e0* layers;
    uint8_t pad138[0x08];
    uint32_t layerCount;
};

struct LayerCtx_141b232e0 {
    const uint32_t* index;
    BSInputEnableManager_141b232e0* mgr;
    const uint32_t* mask;
    const bool* enable;
};

extern "C" {
void BSSpinLock_Lock(SpinLock_141b232e0* lock, const char* name);
void BSInputEnableManager_UpdateCachedResults(BSInputEnableManager_141b232e0* mgr);
void BSTEventSource_Notify(void* source, const EventData_141b232e0& ev);
void BSTEventSource_Notify_2(void* source, const EventData_141b232e0& ev);
}

struct SpinLockGuard_141b232e0 {
    SpinLock_141b232e0* lock;
    __forceinline SpinLockGuard_141b232e0(SpinLock_141b232e0& lk) : lock(&lk) {
        BSSpinLock_Lock(lock, nullptr);
    }
    __forceinline ~SpinLockGuard_141b232e0() {
        if (lock) {
            long cur = lock->lockCount;
            if (cur - 1 == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange(&lock->lockCount, 0, cur);
            } else {
                _InterlockedDecrement(&lock->lockCount);
            }
        }
    }
};

static __forceinline bool ApplyLayerOp_141b232e0(const LayerCtx_141b232e0* ctx) {
    uint32_t idx = *ctx->index;
    BSInputEnableManager_141b232e0* mgr = ctx->mgr;
    bool ok = (idx < mgr->layerCount);
    if (ok) {
        uint32_t mask = *ctx->mask;
        LayerEntry_141b232e0* entry = &mgr->layers[idx];
        if (*ctx->enable) {
            entry->userFlags |= mask;
        } else {
            entry->userFlags &= ~mask;
        }
    }
    return ok;
}

// Updates user input enable layer flags under lock, refreshes cached results, and notifies listeners.
// src: PC_PDB_2019 0x141b232e0
void UpdateInputLayerUserFlags_141b232e0(BSInputEnableManager_141b232e0* self, const LayerCtx_141b232e0* ctx, uint32_t sender) {
    uint32_t oldUser = 0;
    uint32_t newUser = 0;
    uint32_t oldOther = 0;
    uint32_t newOther = 0;
    {
        SpinLockGuard_141b232e0 g1(self->layerLock);
        if (ApplyLayerOp_141b232e0(ctx)) {
            SpinLockGuard_141b232e0 g2(self->cacheLock);
            oldUser = self->cachedUser;
            oldOther = self->cachedOther;
            BSInputEnableManager_UpdateCachedResults(self);
            newUser = self->cachedUser;
            newOther = self->cachedOther;
        }
    }
    if (oldUser != newUser) {
        BSTEventSource_Notify(self->userSource, EventData_141b232e0(newUser, oldUser, sender));
    }
    if (oldOther != newOther) {
        BSTEventSource_Notify_2(self->otherSource, EventData_141b232e0(newOther, oldOther, sender));
    }
}
}   // namespace f4m_141b232e0

// @f4 0x141b236d0
// BSInputEnableManager::NotifyLayerChanged<<lambda_b89fe1275dcf450683a7fbba3e93dfef> >   bsinputenablemanager.cpp:213
namespace f4m_141b236e0 {
struct SpinLock_141b236e0 {
    volatile uint32_t owningThread;
    volatile long lockCount;
};

struct LayerEntry_141b236e0 {
    uint32_t userFlags;
    uint32_t otherFlags;
};

struct EventData_141b236e0 {
    uint32_t newFlags;
    uint32_t oldFlags;
    uint32_t sender;
    __forceinline EventData_141b236e0(uint32_t n, uint32_t o, uint32_t s) : newFlags(n), oldFlags(o), sender(s) {}
};

struct BSInputEnableManager_141b236e0 {
    uint8_t pad00[0x08];
    uint8_t userSource[0x58];
    uint8_t otherSource[0xb0];
    SpinLock_141b236e0 cacheLock;
    uint32_t cachedUser;
    uint32_t cachedOther;
    uint8_t pad120[0x08];
    SpinLock_141b236e0 layerLock;
    LayerEntry_141b236e0* layers;
    uint8_t pad138[0x08];
    uint32_t layerCount;
};

struct LayerCtx_141b236e0 {
    const uint32_t* index;
    BSInputEnableManager_141b236e0* mgr;
    const uint32_t* mask;
    const bool* enable;
};

extern "C" {
void BSSpinLock_Lock(SpinLock_141b236e0* lock, const char* name);
void BSInputEnableManager_UpdateCachedResults(BSInputEnableManager_141b236e0* mgr);
void BSTEventSource_Notify(void* source, const EventData_141b236e0& ev);
void BSTEventSource_Notify_2(void* source, const EventData_141b236e0& ev);
}

struct SpinLockGuard_141b236e0 {
    SpinLock_141b236e0* lock;
    __forceinline SpinLockGuard_141b236e0(SpinLock_141b236e0& lk) : lock(&lk) {
        BSSpinLock_Lock(lock, nullptr);
    }
    __forceinline ~SpinLockGuard_141b236e0() {
        if (lock) {
            long cur = lock->lockCount;
            if (cur - 1 == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange(&lock->lockCount, 0, cur);
            } else {
                _InterlockedDecrement(&lock->lockCount);
            }
        }
    }
};

static __forceinline bool ApplyLayerOp_141b236e0(const LayerCtx_141b236e0* ctx) {
    uint32_t idx = *ctx->index;
    BSInputEnableManager_141b236e0* mgr = ctx->mgr;
    bool ok = (idx < mgr->layerCount);
    if (ok) {
        uint32_t mask = *ctx->mask;
        LayerEntry_141b236e0* entry = &mgr->layers[idx];
        if (*ctx->enable) {
            entry->otherFlags |= mask;
        } else {
            entry->otherFlags &= ~mask;
        }
    }
    return ok;
}

// Updates other input enable layer flags under lock, refreshes cached results, and notifies listeners.
// src: PC_PDB_2019 0x141b236e0
void UpdateInputLayerOtherFlags_141b236e0(BSInputEnableManager_141b236e0* self, const LayerCtx_141b236e0* ctx, uint32_t sender) {
    uint32_t oldUser = 0;
    uint32_t newUser = 0;
    uint32_t oldOther = 0;
    uint32_t newOther = 0;
    {
        SpinLockGuard_141b236e0 g1(self->layerLock);
        if (ApplyLayerOp_141b236e0(ctx)) {
            SpinLockGuard_141b236e0 g2(self->cacheLock);
            oldUser = self->cachedUser;
            oldOther = self->cachedOther;
            BSInputEnableManager_UpdateCachedResults(self);
            newUser = self->cachedUser;
            newOther = self->cachedOther;
        }
    }
    if (oldUser != newUser) {
        BSTEventSource_Notify(self->userSource, EventData_141b236e0(newUser, oldUser, sender));
    }
    if (oldOther != newOther) {
        BSTEventSource_Notify_2(self->otherSource, EventData_141b236e0(newOther, oldOther, sender));
    }
}
}   // namespace f4m_141b236e0

// @f4 0x141b23bf0
// BSInputEnableManager::ActiveDisableLayerInfo::ActiveDisableLayerInfo   bsinputenablemanager.h:191
namespace f4m_141b23c00 {
extern "C" void BSFixedString_ctor_3(void* self, const void* other);

struct Cls_141b23c00 {
    uint32_t unk00;
    uint32_t pad04;
    void* unk08;
    uint32_t unk10;
    uint32_t unk14;
};

extern "C" Cls_141b23c00* BSInputEnableManager_ActiveDisableLayerInfo_ctor_2(Cls_141b23c00* self, uint32_t value, const void* other, uint32_t arg4, uint32_t arg5)
{
    self->unk00 = value;
    BSFixedString_ctor_3(&self->unk08, other);
    self->unk10 = arg4;
    self->unk14 = arg5;
    return self;
}
}   // namespace f4m_141b23c00

// @f4 0x141b23ea0
// BSInputEnableManager::DebugNameFunctor<<lambda_51898d9d154d5883d1389df7da840cbf> >::operator()   bsinputenablemanager.h:148
namespace f4m_141b23eb0 {
struct StringLeaf_141b23eb0 {
    char* text;                          
};

struct StringMid_141b23eb0 {
    StringLeaf_141b23eb0* leaf;          
};

struct RootObject_141b23eb0 {
    void* unk00;                         
    StringMid_141b23eb0* mid;            
};

struct FixedStringData_141b23eb0 {
    void* unk00;                         
};

extern int DAT_1458d4178;
extern FixedStringData_141b23eb0 DAT_1458d4170;
extern char DAT_142c4bb83[];
extern uint8_t QEmptyString_2_destroy_empty;

extern void BSFixedString_ctor(FixedStringData_141b23eb0* self, const char* str);
extern FixedStringData_141b23eb0& BSFixedString_op_shift_left(FixedStringData_141b23eb0* self, const char* str);
extern FixedStringData_141b23eb0& BSFixedString_op_assign(FixedStringData_141b23eb0* self, const FixedStringData_141b23eb0& other);
extern void atexit_f(void* target);

FixedStringData_141b23eb0& BSInputEnableManager_DebugNameFunctor_op_call(RootObject_141b23eb0* root, FixedStringData_141b23eb0& dest)
{
    char* text = root->mid->leaf->text;
    if (text != 0)
        return BSFixedString_op_shift_left(&dest, text);

    int flags = DAT_1458d4178;
    if ((flags & 1) == 0) {
        DAT_1458d4178 = flags | 1;
        BSFixedString_ctor(&DAT_1458d4170, DAT_142c4bb83);
        atexit_f(&QEmptyString_2_destroy_empty);
    }
    return BSFixedString_op_assign(&dest, DAT_1458d4170);
}
}   // namespace f4m_141b23eb0

// @f4 0x141b23f10
// BSInputEnableManager::DebugNameFunctor<<lambda_51898d9d154d5883d1389df7da840cbf> >::`scalar deleting destructor'
namespace f4m_141b23f20 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142e0b660[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* BSInputEnableManager_DebugNameFunctor_scalar_deleting_destructor(void** self, uint32_t flags) {
    *self = DAT_142e0b660;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_141b23f20

// @f4 0x141b243a0
// BSTArray<BSInputEnableManager::EnableLayer,BSTArrayHeapAllocator>::InitialSetup   bstarray.inl:1495
namespace f4m_141b243b0 {
// src: PDB 1.10.155

extern "C" void* DAT_142c4a948[];
extern "C" bool BSTArrayBase_InitialReserve(void* arrBase, BSTArrayBase::IAllocatorFunctor& func, uint32_t cap, uint32_t itemSize);

struct LocalFunc_141b243b0 {
    void* vftable;
    void* allocator;
};

struct Elem_141b243b0 {
    uint64_t val;
    Elem_141b243b0() : val(0) {}
};

struct Arr_141b243b0 {
    Elem_141b243b0* pData;
    uint32_t uiCapacity;
    uint32_t unk0c;
    uint32_t uiSize;

    bool InitialSetup_141b243b0(uint32_t initCap, uint32_t initSize);
};

bool Arr_141b243b0::InitialSetup_141b243b0(uint32_t initCap, uint32_t initSize) {
    uiSize = 0;
    uint32_t allocCap = (initCap > initSize) ? initCap : initSize;
    LocalFunc_141b243b0 func;
    func.vftable = DAT_142c4a948;
    func.allocator = this;
    bool ok = BSTArrayBase_InitialReserve(&uiSize, *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&func), allocCap, sizeof(Elem_141b243b0));
    if (ok && initSize) {
        Elem_141b243b0* p = pData;
        for (uint32_t i = 0; i < initSize; ++i) {
            ::new (&p[i]) Elem_141b243b0();
        }
        uiSize = initSize;
    }
    return ok;
}
}   // namespace f4m_141b243b0

// @f4 0x141b254e0
// BSTArray<BSTSmartPointer<BSInputEnableLayer,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::SetSize   bstarray.inl:380
namespace f4m_141b254f0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern char DAT_1438cc980[];
void __fastcall MemoryManager_UpdateInitState(char*, uint32_t*);
void __fastcall MemoryManager_Deallocate(void*, void*, bool);
extern void* DAT_1458d0780;
void __fastcall BSInputEnableManager_LayerFreed(void*, uint32_t);
bool __fastcall BSTArrayHeapAllocator_Allocate(void*, uint32_t, uint32_t);
bool __fastcall BSTArrayHeapAllocator_Reallocate(void*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
void __fastcall BSTArray_DestructItems(void*, uint32_t, uint32_t);
}

struct RefObj {
    uint32_t index;
    volatile long refCount;
};

struct SmartPtr {
    RefObj* ptr;
    __forceinline SmartPtr() : ptr(0) {}
    __forceinline ~SmartPtr() {
        RefObj* p = ptr;
        if (p) {
            long rc = _InterlockedDecrement(&p->refCount);
            if (rc == 1) {
                BSInputEnableManager_LayerFreed(DAT_1458d0780, p->index);
            } else if (rc == 0) {
                if (DAT_1438cce00 != 2) {
                    MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
                }
                MemoryManager_Deallocate(DAT_1438cc980, p, false);
            }
        }
    }
};

struct SmartPtrHeapAlloc {
    SmartPtr* data;
    uint32_t capacity;
    uint32_t pad;
};

struct SmartPtrArray : public SmartPtrHeapAlloc {
    uint32_t size;

    __forceinline void ConstructItems(uint32_t start, uint32_t count) {
        SmartPtr* p = &data[start];
        if (count != 0) {
            size_t i = count;
            do {
                new (p) SmartPtr();
                ++p;
            } while (--i);
        }
    }

    __forceinline void Clear() {
        if (data) {
            SmartPtr* p = data;
            uint32_t count = size;
            if (count != 0) {
                size_t i = count;
                do {
                    p->~SmartPtr();
                    ++p;
                } while (--i);
            }
            size = 0;
        }
    }

    // src: PC_PDB_2019 0x141b254f0
    bool BSTArray_SetSize(uint32_t newSize);
};

bool SmartPtrArray::BSTArray_SetSize(uint32_t newSize) {
    bool ok = true;
    if (newSize == 0) {
        Clear();
    } else if (newSize == size) {
        ok = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            ok = BSTArrayHeapAllocator_Allocate(this, newSize, sizeof(SmartPtr));
        } else {
            ok = BSTArrayHeapAllocator_Reallocate(this, newSize, size, 0, 0, sizeof(SmartPtr));
        }
        if (ok) {
            ConstructItems(size, newSize - size);
        }
    } else if (newSize < size) {
        BSTArray_DestructItems(this, newSize, size - newSize);
    } else {
        ConstructItems(size, newSize - size);
    }
    if (ok) {
        size = newSize;
    }
    return ok;
}
}   // namespace f4m_141b254f0

// @f4 0x141b25660
// BSTArray<BSInputEnableManager::EnableLayer,BSTArrayHeapAllocator>::SetSize   bstarray.inl:380
namespace f4m_141b25670 {
struct Array_141b25670 : BSTArrayHeapAllocator, BSTArrayBase {
    void clear() {
        if (data) {
            size = 0;
        }
    }

    // src: reasoned name
    bool __fastcall Resize(uint32_t a_newSize);
};

extern "C" {
    bool __fastcall BSTArrayHeapAllocator_Allocate(void* a_alloc, uint32_t a_cap, uint32_t a_elemSz);
    bool __fastcall BSTArrayHeapAllocator_Reallocate(void* a_alloc, uint32_t a_cap, uint32_t a_oldSize, uint32_t a_copyIdx, uint32_t a_zero, uint32_t a_elemSz);
}

static __forceinline void ConstructRange_141b25670(uint64_t* a_start, uint32_t a_count) {
    if (a_count != 0) {
        size_t i = a_count;
        do {
            new (a_start) uint64_t();
            ++a_start;
        } while (--i);
    }
}

bool __fastcall Array_141b25670::Resize(uint32_t a_newSize) {
    bool ok = true;
    if (a_newSize == 0) {
        clear();
    } else if (a_newSize == size) {
        ok = true;
    } else if (a_newSize > capacity) {
        if (capacity == 0) {
            ok = BSTArrayHeapAllocator_Allocate(this, a_newSize, sizeof(uint64_t));
        } else {
            ok = BSTArrayHeapAllocator_Reallocate(this, a_newSize, size, 0, 0, sizeof(uint64_t));
        }
        if (ok) {
            ConstructRange_141b25670(reinterpret_cast<uint64_t*>(data) + size, a_newSize - size);
        }
    } else if (a_newSize >= size) {
        ConstructRange_141b25670(reinterpret_cast<uint64_t*>(data) + size, a_newSize - size);
    }
    if (ok) {
        size = a_newSize;
    }
    return ok;
}
}   // namespace f4m_141b25670

// @f4 0x142bfd400
// `<lambda_3abba1c13f9f91d46194611d18626470>::operator()'::`9'::`dynamic atexit destructor for 'sUnknownFlagC''
namespace f4m_142bfd410 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUnknownFlagC_f;
void BSFixedString_dtor(void *object);

void operator_9_destroy_sUnknownFlagC_2() { BSFixedString_dtor(&sUnknownFlagC_f); }
}   // namespace f4m_142bfd410
