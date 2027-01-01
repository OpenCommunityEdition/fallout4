#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <emmintrin.h>
#include "BSSpinLock.h"
#include "NiPoint3.h"
#include <string.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include <windows.h>
#include <stdint.h>

// @f4 0x1408076d0
// BGSFootIkRaycastInterfaceDB::BGSFootIkRaycastInterfaceDB   bgsfootikraycastinterfacedb.cpp:159
namespace f4m_1408076e0 {
extern "C" void* MemoryManager_Allocate(void* self, uint64_t size, uint32_t align, bool a4);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void BSTArrayHeapAllocator_ctor(void* self);
extern "C" void BSTArrayBase_ctor(void* self);
extern "C" void BSTArray_SetSize(void* self, uint32_t count);

extern "C" uint8_t DAT_142d05718[];
extern "C" uint8_t DAT_142d05738[];
extern "C" void* DAT_1459d7600;
extern "C" uint8_t DAT_14374b534[];
extern "C" uint32_t DAT_1438cc980;
extern "C" uint32_t DAT_1438cce00;

struct Cls_1408076e0 {
    void* vtable;
    uint8_t unk08[0x14];
    uint32_t unk1c;
    uint32_t unk20;
    uint32_t unk24;
    void* unk28;
    uint8_t unk30[8];
    void* unk38;
    uint8_t unk40[0x10];
    uint8_t unk50[0x10];
};

extern "C" Cls_1408076e0* BGSFootIkRaycastInterfaceDB_ctor(Cls_1408076e0* self)
{
    self->vtable = DAT_142d05718;
    void* p = &self->unk08;
    if (p != nullptr) {
        DAT_1459d7600 = reinterpret_cast<uint8_t*>(p) - 8;
    } else {
        DAT_1459d7600 = nullptr;
    }
    self->vtable = DAT_142d05738;
    uint32_t ebx = 1;
    int ecx = 0x1f;
    do {
        uint32_t eax = static_cast<uint32_t>(ecx);
        --ecx;
        if (eax == 0) {
            break;
        }
        ebx += ebx;
    } while (ebx < 0x32);
    self->unk1c = ebx;
    self->unk20 = ebx;
    self->unk28 = DAT_14374b534;
    self->unk24 = ebx;
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    uint64_t size = static_cast<uint64_t>(ebx) * 3 * 8;
    void* mem = MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
    self->unk38 = mem;
    if (mem != nullptr) {
        uint32_t count = self->unk1c;
        if (count != 0) {
            uint8_t* q = reinterpret_cast<uint8_t*>(mem) + 0x10;
            do {
                *reinterpret_cast<void**>(q) = nullptr;
                q += 0x18;
                --count;
            } while (count != 0);
        }
    }
    BSTArrayHeapAllocator_ctor(&self->unk40);
    BSTArrayBase_ctor(&self->unk50);
    BSTArray_SetSize(&self->unk40, 0x32);
    return self;
}
}   // namespace f4m_1408076e0

// @f4 0x1408077e0
// BGSFootIkRaycastInterfaceDB::RegisterFootIKData   bgsfootikraycastinterfacedb.cpp:199
namespace f4m_1408077f0 {
struct RecursiveLock
{
    volatile long owner;
    volatile long depth;

    void Leave() throw()
    {
        const long previous = depth;
        if (previous - 1 == 0)
        {
            owner = 0;
            _mm_mfence();
            _InterlockedCompareExchange(&depth, 0, previous);
        }
        else
        {
            _InterlockedDecrement(&depth);
        }
    }
};

struct RefCounted
{
    virtual ~RefCounted() throw();
    long references;
};

struct ObjectPtr
{
    RefCounted* object;

    ObjectPtr() throw() : object(0) {}

    void Release() throw()
    {
        RefCounted* current = object;
        if (current && _InterlockedDecrement(&current->references) == 0)
        {
            delete current;
        }
    }
};

struct Provider
{
    typedef bool (*GetObject)(Provider*, ObjectPtr&);
    const void* const* operations;


};

struct Request
{
    Provider& GetProvider() throw()
    {
        const size_t providerOffset = 0x48;
        return *reinterpret_cast<Provider*>(reinterpret_cast<char*>(this) + providerOffset);
    }
};

struct TargetList;
struct VisitContext
{
    TargetList* targets;
    Request* request;
};

struct TargetOwner
{
    TargetList* Targets() throw()
    {
        const size_t targetsOffset = 0x10;
        return reinterpret_cast<TargetList*>(reinterpret_cast<char*>(this) + targetsOffset);
    }

    void BGSFootIkRaycastInterfaceDB_RegisterFootIKData(Request* request);
};

extern RecursiveLock DAT_145a58808;
void BSSpinLock_Lock(RecursiveLock* lock, uint32_t spinCount) throw();
void BSAnimationGraphManager_ForEachAnimationGraph(RefCounted* object, VisitContext* const& context) throw();

void TargetOwner::BGSFootIkRaycastInterfaceDB_RegisterFootIKData(Request* request)
{
    BSSpinLock_Lock(&DAT_145a58808, 0);
    Provider& provider = request->GetProvider();
    const void* const* operations = provider.operations;
    ObjectPtr resolved;
    if (reinterpret_cast<Provider::GetObject>(operations[4])(&provider, resolved))
    {
        RefCounted* object = resolved.object;
        VisitContext context = { Targets(), request };
        VisitContext* visitor = &context;
        BSAnimationGraphManager_ForEachAnimationGraph(object, visitor);
    }
    resolved.Release();
    DAT_145a58808.Leave();
}
}   // namespace f4m_1408077f0

// @f4 0x1408078b0
// BGSFootIkRaycastInterfaceDB::ReleaseFootIKData   bgsfootikraycastinterfacedb.cpp:242
namespace f4m_1408078c0 {
extern BSSpinLock DAT_145a58808;

void BSAnimationGraphManager_ForEachAnimationGraph_2(void* arg, void* context);

struct Pair_1408078c0 {
    void* first;
    void* second;
};

void BGSFootIkRaycastInterfaceDB_ReleaseFootIKData(uint8_t* target, void** source)
{
    DAT_145a58808.Lock(0);

    if (*source != 0)
    {
        Pair_1408078c0 pair;
        pair.first = target + 0x10;
        pair.second = target + 0x40;
        void* context = &pair;
        BSAnimationGraphManager_ForEachAnimationGraph_2(*source, &context);
    }

    DAT_145a58808.Unlock();
}
}   // namespace f4m_1408078c0

// @f4 0x140807940
// BGSFootIkRaycastInterfaceDB::InitSDM   bgsfootikraycastinterfacedb.cpp:145
namespace f4m_140807950 {
extern void* DAT_1459d7600;
extern void* DAT_145a58830;
extern void* BSIFootIkRaycastInterfaceDB_pInstanceS;

void* BGSFootIkRaycastInterfaceDB_ctor(void* aManager);

void BGSFootIkRaycastInterfaceDB_InitSDM()
{
    if (DAT_1459d7600 == 0)
    {
        DAT_1459d7600 = BGSFootIkRaycastInterfaceDB_ctor(&DAT_145a58830);
    }
    BSIFootIkRaycastInterfaceDB_pInstanceS = DAT_1459d7600;
}
}   // namespace f4m_140807950

// @f4 0x140807980
// BGSFootIkRaycastInterfaceDB::KillSDM   bgsfootikraycastinterfacedb.cpp:152
namespace f4m_140807990 {
struct LazyStatic;
struct LazyResult;

// src: reasoned name. Any object with a virtual destructor in vtable slot 0.
struct VirtualDestructible {
    virtual ~VirtualDestructible();
};

extern LazyResult* DAT_1459d7600;  // the cached result
extern void* BSIFootIkRaycastInterfaceDB_pInstanceS;        // a pointer cleared with it

// src: reasoned name (one instance of a lazy-static teardown, the partner of the initializer that fills
// DAT_1459d7600). Clears the companion pointer, then destroys the cached result (without freeing it) and forgets it.
void BGSFootIkRaycastInterfaceDB_KillSDM()
{
    LazyResult* result = DAT_1459d7600;
    BSIFootIkRaycastInterfaceDB_pInstanceS = 0;
    if (result) {
        reinterpret_cast<VirtualDestructible*>(result)->~VirtualDestructible();
        DAT_1459d7600 = 0;
    }
}
}   // namespace f4m_140807990

// @f4 0x1408079c0
// BGSFootIkRaycastInterfaceDB::ExtractFootIKGraphVar   bgsfootikraycastinterfacedb.cpp:564
namespace f4m_1408079d0 {
extern "C" void BSSpinLock_Lock(void* lock, uint32_t flags);
extern "C" void BSAnimationGraphManager_ForEachAnimationGraph_3(void* self, void* arg);

extern "C" uint32_t DAT_145a58808;
extern "C" volatile long DAT_145a5880c;

struct Cls_1408079d0 {
    uint8_t unk00[0x10];
    uint8_t unk10[0x30];
    uint8_t unk40[0x08];
};

struct RefCounted_1408079d0 {
    uint8_t unk00[8];
    volatile long refCount;
};

struct VtblHolder_1408079d0 {
    uint8_t unk00[0x48];
    void* vtbl;
};

extern "C" void BGSFootIkRaycastInterfaceDB_ExtractFootIKGraphVar(Cls_1408079d0* self, VtblHolder_1408079d0* holder)
{
    BSSpinLock_Lock(&DAT_145a58808, 0);

    void* result = nullptr;
    void** vtbl = *reinterpret_cast<void***>(reinterpret_cast<uint8_t*>(holder) + 0x48);
    bool ok = reinterpret_cast<bool(*)(void*, void**)>(vtbl[4])(reinterpret_cast<uint8_t*>(holder) + 0x48, &result);
    if (ok) {
        uint8_t* ctx = reinterpret_cast<uint8_t*>(self) + 0x10;
        void* p1 = ctx;
        void* p2 = reinterpret_cast<uint8_t*>(self) + 0x40;
        void* p3 = holder;
        void* args[3];
        args[0] = p1;
        args[1] = p2;
        args[2] = p3;
        void* arg = args;
        BSAnimationGraphManager_ForEachAnimationGraph_3(result, &arg);
    }

    void* rc = result;
    if (rc != nullptr) {
        RefCounted_1408079d0* obj = reinterpret_cast<RefCounted_1408079d0*>(rc);
        if (_InterlockedDecrement(&obj->refCount) == 0) {
            void** v = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*, int)>(v[0])(rc, 1);
        }
    }

    long count = DAT_145a5880c;
    if (count - 1 == 0) {
        DAT_145a58808 = 0;
        _mm_mfence();
        _InterlockedCompareExchange(&DAT_145a5880c, 0, count);
    } else {
        _InterlockedDecrement(&DAT_145a5880c);
    }
}
}   // namespace f4m_1408079d0

// @f4 0x140807b90
// BGSFootIkRaycastInterfaceDB::ResetFootIKCastResults   bgsfootikraycastinterfacedb.cpp:629
namespace f4m_140807ba0 {
struct Entry_140807ba0
{
    uint8_t pad00[0x1d];
    uint8_t skip;       // 0x1d
    uint8_t pad1e;
    uint8_t pending;    // 0x1f
    uint8_t pad20[8];
};

struct Owner_140807ba0
{
    uint8_t pad00[0x40];
    Entry_140807ba0* data;  // 0x40
    uint32_t pad48;
    uint32_t pad4c;
    uint32_t size;          // 0x50

    Entry_140807ba0* begin() { return size == 0 ? 0 : data; }
    Entry_140807ba0* end() { return size == 0 ? 0 : data + size; }
};

void BGSFootIkRaycastInterfaceDB_ResetFootIKCastResults(Owner_140807ba0* self)
{
    Entry_140807ba0* it = self->begin();
    Entry_140807ba0* last = self->end();
    for (; it != last; ++it)
    {
        if (!it->skip)
            it->pending = 0;
    }
}
}   // namespace f4m_140807ba0

// @f4 0x140807be0
// BGSFootIkRaycastInterfaceDB::GetCastResults   bgsfootikraycastinterfacedb.cpp:641
namespace f4m_140807bf0 {
// src: PC_PDB_2019 0x140411410
template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t value; // src: reasoned from the handle comparison
};

template <class T, class Handle>
class BSPointerHandle
{
public:
    BSPointerHandle();

    Handle handle; // src: reasoned from the handle comparison
};

class TESObjectREFR
{
public:
    // src: PC_PDB_2019 0x140411410
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> GetHandle();
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> ObjectRefHandle;

// src: RTTI
class hkbSpatialQueryInterface
{
public:
    virtual ~hkbSpatialQueryInterface();
};

// src: PC_PDB_2019 0x14080a750, 0x14080a780
class CachedRaycastData : public hkbSpatialQueryInterface
{
public:
    ObjectRefHandle refr;
    float hitFraction; // src: reasoned from the castRay output parameters
    NiPoint3 hitNormal;
    bool castPending;
    bool graphCastResults;
    bool hasCastResults;
    bool hit;
    uint64_t unknownCastData;
};

static_assert(sizeof(CachedRaycastData) == 40, "Cached raycast entry size");

// src: PC_PDB_2019 0x140809610
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    const T& operator[](uint32_t index) const
    {
        return static_cast<const T*>(this->data)[index];
    }
};

class hkbCharacter;
struct BSTDefaultScatterTable;

// src: PC_PDB_2019 0x140807bf0
template <class First, class Second>
struct BSTTuple
{
    First first;
    Second second;
};

// src: modding community, scatter table layout
template <class Key, class Value, class ScatterTable>
class BSTHashMap
{
    struct Entry
    {
        BSTTuple<Key, Value> item;
        Entry* next;
    };

    uint64_t unknownTableState;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFree;
    const Entry* endSentinel;
    uint64_t unknownAllocatorState;
    Entry* entries;
};

// src: RTTI
class BSIFootIkRaycastInterfaceDB
{
public:
    virtual ~BSIFootIkRaycastInterfaceDB();
};

struct BSTSingletonSDMOpStaticBuffer;

// src: PC_PDB_2019 0x140807bf0
template <class T, class BufferPolicy>
struct BSTSingletonSDM
{
    bool initialized; // src: reasoned from singleton state
};

// src: PC_PDB_2019 0x140807bf0
class BGSFootIkRaycastInterfaceDB
    : public BSIFootIkRaycastInterfaceDB,
      public BSTSingletonSDM<BGSFootIkRaycastInterfaceDB, BSTSingletonSDMOpStaticBuffer>
{
public:
    bool GetCastResults(TESObjectREFR& arRefr, bool& arbHit) const;

private:
    BSTHashMap<const hkbCharacter*, BSTTuple<ObjectRefHandle, int>, BSTDefaultScatterTable> CharacterCastM;
    BSTArray<CachedRaycastData, BSTArrayHeapAllocator> CachedRaycastA;
};

static_assert(sizeof(BGSFootIkRaycastInterfaceDB) == 88, "Foot IK raycast database size");

// src: PC_PDB_2019 0x140807bf0
bool BGSFootIkRaycastInterfaceDB::GetCastResults(TESObjectREFR& arRefr, bool& arbHit) const
{
    bool found = false;
    for (uint32_t index = 0; index < CachedRaycastA.size && !found; ++index)
    {
        if (!CachedRaycastA[index].graphCastResults)
        {
            const ObjectRefHandle cachedRefr = CachedRaycastA[index].refr;
            if (cachedRefr.handle.value == arRefr.GetHandle().handle.value)
            {
                arbHit = CachedRaycastA[index].hit;
                found = true;
            }
        }
    }
    return found;
}
}   // namespace f4m_140807bf0

// @f4 0x140807ef0
// BGSFootIkRaycastInterfaceDB::GetPhysicsToAnimConversionImpl   bgsfootikraycastinterfacedb.cpp:521
namespace f4m_140807f00 {
extern float DAT_142c48d60;  // a float setting or constant

// src: reasoned name (one instance of a value getter). Returns the float.
float BGSFootIkRaycastInterfaceDB_GetPhysicsToAnimConversionImpl()
{
    return DAT_142c48d60;
}
}   // namespace f4m_140807f00

// @f4 0x140808240
// CachedRaycastData::castRay   bgsfootikraycastinterfacedb.cpp:280
namespace f4m_140808250 {
class Object;

class Object
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64);
};



unsigned __int64 CachedRaycastData_castRay(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, void*, unsigned __int64 auiArg5, unsigned __int64 auiArg6)
{
	apThis->V2(auiArg1, auiArg2, auiArg3, auiArg5, auiArg6);
	return auiArg1;
}
}   // namespace f4m_140808250

// @f4 0x140808510
// <lambda_439b5e83ef684173919e6da1f8f78aab>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140808520 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1438ccfd8;  // the host singleton

void BSResource_Streamer_RescheduleEntry_3(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_439b5e83_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd8->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_140808520

// @f4 0x140808670
// <lambda_0341bdb5f4d56b1818e05075bed07ff9>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140808680 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_0341bdb5_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140808680

// @f4 0x140808690
// <lambda_0341bdb5f4d56b1818e05075bed07ff9>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1408086a0 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_0341bdb5(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1408086a0

// @f4 0x1408087f0
// BSAnimationGraphManager::ForEachAnimationGraph<AnimationSystemUtils::VisithkbGraphFunctor<`anonymous namespace'::ExtractFootIKGraphVarFunctor> >   bsanimationgraphmanager.h:157
namespace f4m_140808800 {
// Under memory context 0x73 and the owner's lock: walks the owner's small
// array and hands each element whose object has the wanted exact type to the
// visitor, stopping once the visitor asks to stop.

extern __declspec(thread) uint32_t etMemContextS;
extern void* BShkbAnimationGraph_GraphTypeName;

void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void** BShkbAnimationGraph_GetGraphTypeImpl(void* element);
int ExtractFootIKGraphVarFunctor_op_call(void* visitor, void* element);

struct ContextSave_FUN_140808800
{
    explicit ContextSave_FUN_140808800(uint32_t context) : old(etMemContextS) { etMemContextS = context; }
    void Restore() { etMemContextS = old; }
    uint32_t old;
};

struct LockGuard_FUN_140808800
{
    explicit LockGuard_FUN_140808800(BSSpinLock* l) : lock(l) { BSSpinLock_Lock(lock, 0); }
    void Release()
    {
        if (lock)
        {
            lock->Unlock();
        }
    }
    BSSpinLock* lock;
};

struct Owner_FUN_140808800
{
    char pad00[0x40];
    uint32_t arrayFlags;   // 40: high bit set = elements stored inline
    void* arrayData;       // 48: inline storage or heap pointer
    uint32_t arraySize;    // 50
    char pad54[0xc8 - 0x54];
    BSSpinLock lock;       // c8
};

void BSAnimationGraphManager_ForEachAnimationGraph_3(Owner_FUN_140808800* owner, void** visitor)
{
    ContextSave_FUN_140808800 save(0x73);
    LockGuard_FUN_140808800 guard(&owner->lock);
    int result = 1;
    for (uint32_t i = 0; i < owner->arraySize; ++i)
    {
        if (result != 1)
            break;
        void** data = (owner->arrayFlags & 0x80000000) ? (void**)&owner->arrayData : (void**)owner->arrayData;
        void** slot = &data[i];
        result = 1;
        if (*slot && *BShkbAnimationGraph_GetGraphTypeImpl(*slot) == BShkbAnimationGraph_GraphTypeName)
            result = ExtractFootIKGraphVarFunctor_op_call(*visitor, *slot);
    }
    guard.Release();
    save.Restore();
}
}   // namespace f4m_140808800

// @f4 0x140808910
// BSAnimationGraphManager::ForEachAnimationGraph<AnimationSystemUtils::VisithkbGraphFunctor<`anonymous namespace'::QueryFootIKGraphVarFunctor> >   bsanimationgraphmanager.h:157
namespace f4m_140808920 {
// Under memory context 0x73 and the owner's lock: walks the owner's small
// array and hands each element whose object has the wanted exact type to the
// visitor, stopping once the visitor asks to stop.

extern __declspec(thread) uint32_t etMemContextS;
extern void* BShkbAnimationGraph_GraphTypeName;

void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void** BShkbAnimationGraph_GetGraphTypeImpl(void* element);
int QueryFootIKGraphVarFunctor_op_call(void* visitor, void* element);

struct ContextSave_FUN_140808920
{
    explicit ContextSave_FUN_140808920(uint32_t context) : old(etMemContextS) { etMemContextS = context; }
    void Restore() { etMemContextS = old; }
    uint32_t old;
};

struct LockGuard_FUN_140808920
{
    explicit LockGuard_FUN_140808920(BSSpinLock* l) : lock(l) { BSSpinLock_Lock(lock, 0); }
    void Release()
    {
        if (lock)
        {
            lock->Unlock();
        }
    }
    BSSpinLock* lock;
};

struct Owner_FUN_140808920
{
    char pad00[0x40];
    uint32_t arrayFlags;   // 40: high bit set = elements stored inline
    void* arrayData;       // 48: inline storage or heap pointer
    uint32_t arraySize;    // 50
    char pad54[0xc8 - 0x54];
    BSSpinLock lock;       // c8
};

void BSAnimationGraphManager_ForEachAnimationGraph_4(Owner_FUN_140808920* owner, void** visitor)
{
    ContextSave_FUN_140808920 save(0x73);
    LockGuard_FUN_140808920 guard(&owner->lock);
    int result = 1;
    for (uint32_t i = 0; i < owner->arraySize; ++i)
    {
        if (result != 1)
            break;
        void** data = (owner->arrayFlags & 0x80000000) ? (void**)&owner->arrayData : (void**)owner->arrayData;
        void** slot = &data[i];
        result = 1;
        if (*slot && *BShkbAnimationGraph_GetGraphTypeImpl(*slot) == BShkbAnimationGraph_GraphTypeName)
            result = QueryFootIKGraphVarFunctor_op_call(*visitor, *slot);
    }
    guard.Release();
    save.Restore();
}
}   // namespace f4m_140808920

// @f4 0x140808a30
// BSAnimationGraphManager::ForEachAnimationGraph<AnimationSystemUtils::VisithkbGraphFunctor<`anonymous namespace'::RegisterFootIKDataFunctor> >   bsanimationgraphmanager.h:157
namespace f4m_140808a40 {
// Under memory context 0x73 and the owner's lock: walks the owner's small
// array and hands each element whose object has the wanted exact type to the
// visitor, stopping once the visitor asks to stop.

extern __declspec(thread) uint32_t etMemContextS;
extern void* BShkbAnimationGraph_GraphTypeName;

void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void** BShkbAnimationGraph_GetGraphTypeImpl(void* element);
int RegisterFootIKDataFunctor_op_call(void* visitor, void* element);

struct ContextSave_FUN_140808a40
{
    explicit ContextSave_FUN_140808a40(uint32_t context) : old(etMemContextS) { etMemContextS = context; }
    void Restore() { etMemContextS = old; }
    uint32_t old;
};

struct LockGuard_FUN_140808a40
{
    explicit LockGuard_FUN_140808a40(BSSpinLock* l) : lock(l) { BSSpinLock_Lock(lock, 0); }
    void Release()
    {
        if (lock)
        {
            lock->Unlock();
        }
    }
    BSSpinLock* lock;
};

struct Owner_FUN_140808a40
{
    char pad00[0x40];
    uint32_t arrayFlags;   // 40: high bit set = elements stored inline
    void* arrayData;       // 48: inline storage or heap pointer
    uint32_t arraySize;    // 50
    char pad54[0xc8 - 0x54];
    BSSpinLock lock;       // c8
};

void BSAnimationGraphManager_ForEachAnimationGraph(Owner_FUN_140808a40* owner, void** visitor)
{
    ContextSave_FUN_140808a40 save(0x73);
    LockGuard_FUN_140808a40 guard(&owner->lock);
    int result = 1;
    for (uint32_t i = 0; i < owner->arraySize; ++i)
    {
        if (result != 1)
            break;
        void** data = (owner->arrayFlags & 0x80000000) ? (void**)&owner->arrayData : (void**)owner->arrayData;
        void** slot = &data[i];
        result = 1;
        if (*slot && *BShkbAnimationGraph_GetGraphTypeImpl(*slot) == BShkbAnimationGraph_GraphTypeName)
            result = RegisterFootIKDataFunctor_op_call(*visitor, *slot);
    }
    guard.Release();
    save.Restore();
}
}   // namespace f4m_140808a40

// @f4 0x140808b50
// BSAnimationGraphManager::ForEachAnimationGraph<AnimationSystemUtils::VisithkbGraphFunctor<`anonymous namespace'::ReleaseFootIKDataFunctor> >   bsanimationgraphmanager.h:157
namespace f4m_140808b60 {
// Under memory context 0x73 and the owner's lock: walks the owner's small
// array and hands each element whose object has the wanted exact type to the
// visitor, stopping once the visitor asks to stop.

extern __declspec(thread) uint32_t etMemContextS;
extern void* BShkbAnimationGraph_GraphTypeName;

void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void** BShkbAnimationGraph_GetGraphTypeImpl(void* element);
int ReleaseFootIKDataFunctor_op_call(void* visitor, void* element);

struct ContextSave_FUN_140808b60
{
    explicit ContextSave_FUN_140808b60(uint32_t context) : old(etMemContextS) { etMemContextS = context; }
    void Restore() { etMemContextS = old; }
    uint32_t old;
};

struct LockGuard_FUN_140808b60
{
    explicit LockGuard_FUN_140808b60(BSSpinLock* l) : lock(l) { BSSpinLock_Lock(lock, 0); }
    void Release()
    {
        if (lock)
        {
            lock->Unlock();
        }
    }
    BSSpinLock* lock;
};

struct Owner_FUN_140808b60
{
    char pad00[0x40];
    uint32_t arrayFlags;   // 40: high bit set = elements stored inline
    void* arrayData;       // 48: inline storage or heap pointer
    uint32_t arraySize;    // 50
    char pad54[0xc8 - 0x54];
    BSSpinLock lock;       // c8
};

void BSAnimationGraphManager_ForEachAnimationGraph_2(Owner_FUN_140808b60* owner, void** visitor)
{
    ContextSave_FUN_140808b60 save(0x73);
    LockGuard_FUN_140808b60 guard(&owner->lock);
    int result = 1;
    for (uint32_t i = 0; i < owner->arraySize; ++i)
    {
        if (result != 1)
            break;
        void** data = (owner->arrayFlags & 0x80000000) ? (void**)&owner->arrayData : (void**)owner->arrayData;
        void** slot = &data[i];
        result = 1;
        if (*slot && *BShkbAnimationGraph_GetGraphTypeImpl(*slot) == BShkbAnimationGraph_GraphTypeName)
            result = ReleaseFootIKDataFunctor_op_call(*visitor, *slot);
    }
    guard.Release();
    save.Restore();
}
}   // namespace f4m_140808b60

// @f4 0x1408093a0
// bhkPickData::bhkPickData   bhkworld.h:694
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatTwo")
namespace f4m_1408093b0 {
#define g_vectorfConstants g_vectorfConstants_f
#define hkSse_floatTwo hkMath_hkSse_floatTwo

struct hkcdRay {
    hkVector4f m_origin, m_direction, m_invDirection;
    void setEndPoints(const hkVector4f& start, const hkVector4f& end) {

        hkVector4f delta;
        delta.setSub(end, start);
        setOriginDirection(start,delta,hkSimdFloat32::getConstant<HK_QUADREAL_1>());
    }
    void setOriginDirection(const hkVector4f& start, const hkVector4f& direction, const hkSimdFloat32& fraction) {
        hkVector4f dir;
        dir.setXYZ_W(direction,fraction);
        dir.zeroIfTrue(dir.equalZero());
        hkVector4f inv;
        inv.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_MAX>(dir);
        inv.setInt24W(int(dir.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>()));
        m_direction = dir;
        m_invDirection = inv;
        m_origin = start;
    }
};
class hknpCollisionFilter;
struct hknpQueryFilterData {
    hkHandle<unsigned short,0xffff,struct MaterialTag> m_materialId;
    hkPadSpu<unsigned> m_collisionFilterInfo;
    hkPadSpu<hkUlong> m_userData;
    hknpQueryFilterData() : m_materialId(hkHandle<unsigned short,0xffff,struct MaterialTag>::invalid()), m_collisionFilterInfo(0), m_userData(0) {}
};
struct hknpCollisionQuery {
    hkPadSpu<hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    hkUint8 m_levelOfDetail;
    hknpCollisionQuery() { m_filter=0; m_levelOfDetail=0; }
};
struct hknpCollisionResult
{
    struct BodyInfo
    {
        hkHandle<unsigned, 0x7fffffff, struct BodyTag> m_bodyId;
        hkHandle<unsigned short, 0xffff, struct MaterialTag> m_shapeMaterialId;
        hkPadSpu<unsigned> m_shapeKey;
        hkPadSpu<unsigned> m_shapeCollisionFilterInfo;
        hkPadSpu<hkUlong> m_shapeUserData;
        void reset() {
            m_bodyId = m_bodyId.invalid(); m_shapeKey = ~0u; m_shapeMaterialId = m_shapeMaterialId.invalid();
            m_shapeCollisionFilterInfo = 0; m_shapeUserData = 0;
        }
    };
    hkVector4f m_position;
    hkVector4f m_normal;
    float m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    unsigned m_queryType;
    unsigned m_hitResult;
    hknpCollisionResult() { reset(); }
    void reset() {
        m_queryType = 0; m_hitResult = 0;
        m_position.setZero(); m_normal.setZero();
        m_fraction = 3.40282e38f;
        m_queryBodyInfo.reset(); m_hitBodyInfo.reset();
    }
};

struct hknpRayCastQueryResult : hknpCollisionResult {};
struct hknpRayCastQuery : hknpCollisionQuery {
    hkcdRay m_ray;
    unsigned m_flags;
    hknpRayCastQuery() : m_flags(0) {}
};
class hknpBSWorld : public hkReferencedObject {};
class hknpCollisionQueryCollector;
class CFilter {
public:
    unsigned uiFilter;
};
class bhkPickData {
public:
    hknpRayCastQuery npCastQuery;
    hknpRayCastQueryResult npResult;
    hkRefPtr<const hknpBSWorld> spCastWorld;
    unsigned __int64 CustomCollideLayers;
    hknpCollisionQueryCollector* pnpCollector;
    unsigned eCollectorType;
    bool IncrementPickTime, AllowFailedPicks, bPickFailed;
    bhkPickData(CFilter aiFilter, const hkVector4f& arFrom, const hkVector4f& arTo);
};

// src: PC_PDB_2019 0x1408093b0
bhkPickData::bhkPickData(CFilter aiFilter, const hkVector4f& arFrom, const hkVector4f& arTo) : CustomCollideLayers(0), pnpCollector(0), eCollectorType(3),
        IncrementPickTime(true), AllowFailedPicks(true), bPickFailed(false) {
        npCastQuery.m_filterData.m_collisionFilterInfo = aiFilter.uiFilter;
        npCastQuery.m_ray.setEndPoints(arFrom, arTo);
    }
}   // namespace f4m_1408093b0
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x140809800
// BGSFootIkRaycastInterfaceDB::~BGSFootIkRaycastInterfaceDB
namespace f4m_140809810 {
struct Object;

struct Member18_Object
{
	char data[0x28];
};

struct Member40_Object
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x10];
	Member18_Object k18;
	Member40_Object k40;
};

extern unsigned __int64 DAT_1459d7600;
extern void* DAT_142d05718[];
void BSTArray_dtor(void*);
void BSTScatterTableBase_dtor(void*);

void BGSFootIkRaycastInterfaceDB_dtor(Object* apThis)
{
	BSTArray_dtor(&apThis->k40);
	BSTScatterTableBase_dtor(&apThis->k18);
	DAT_1459d7600 = 0;
	apThis->pVtable = DAT_142d05718;
}
}   // namespace f4m_140809810

// @f4 0x1408098a0
// CachedRaycastData::operator delete   bgsfootikraycastinterfacedb.cpp:58
namespace f4m_1408098b0 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void CachedRaycastData_op_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x28);
    }
}
}   // namespace f4m_1408098b0

// @f4 0x1408099e0
// AnimationSystemUtils::VisithkbGraphFunctor<`anonymous namespace'::ExtractFootIKGraphVarFunctor>::operator()   animationsystemutils_visitor.h:28
namespace f4m_1408099f0 {
struct UnkTyped_1408099f0
{
    void* type;  // 00
};

struct UnkOwner_1408099f0
{
    void* handler;  // 00
};

extern void* BShkbAnimationGraph_GraphTypeName;

UnkTyped_1408099f0* BShkbAnimationGraph_GetGraphTypeImpl(void* object);
int ExtractFootIKGraphVarFunctor_op_call(void* handler, void* object, UnkTyped_1408099f0* typed);
int AnimationSystemUtils_VisithkbGraphFunctor_op_call(UnkOwner_1408099f0* owner, void** object)
{
    int result = 1;
    if (*object)
    {
        UnkTyped_1408099f0* typed = BShkbAnimationGraph_GetGraphTypeImpl(*object);
        if (typed->type == BShkbAnimationGraph_GraphTypeName)
        {
            result = ExtractFootIKGraphVarFunctor_op_call(owner->handler, *object, typed);
        }
    }
    return result;
}
}   // namespace f4m_1408099f0

// @f4 0x140809a40
// AnimationSystemUtils::VisithkbGraphFunctor<`anonymous namespace'::QueryFootIKGraphVarFunctor>::operator()   animationsystemutils_visitor.h:28
namespace f4m_140809a50 {
struct UnkTyped_140809a50
{
    void* type;  // 00
};

struct UnkOwner_140809a50
{
    void* handler;  // 00
};

extern void* BShkbAnimationGraph_GraphTypeName;

UnkTyped_140809a50* BShkbAnimationGraph_GetGraphTypeImpl(void* object);
int QueryFootIKGraphVarFunctor_op_call(void* handler, void* object, UnkTyped_140809a50* typed);
int AnimationSystemUtils_VisithkbGraphFunctor_op_call_2(UnkOwner_140809a50* owner, void** object)
{
    int result = 1;
    if (*object)
    {
        UnkTyped_140809a50* typed = BShkbAnimationGraph_GetGraphTypeImpl(*object);
        if (typed->type == BShkbAnimationGraph_GraphTypeName)
        {
            result = QueryFootIKGraphVarFunctor_op_call(owner->handler, *object, typed);
        }
    }
    return result;
}
}   // namespace f4m_140809a50

// @f4 0x140809aa0
// AnimationSystemUtils::VisithkbGraphFunctor<`anonymous namespace'::RegisterFootIKDataFunctor>::operator()   animationsystemutils_visitor.h:28
namespace f4m_140809ab0 {
struct UnkTyped_140809ab0
{
    void* type;  // 00
};

struct UnkOwner_140809ab0
{
    void* handler;  // 00
};

extern void* BShkbAnimationGraph_GraphTypeName;

UnkTyped_140809ab0* BShkbAnimationGraph_GetGraphTypeImpl(void* object);
int RegisterFootIKDataFunctor_op_call(void* handler, void* object, UnkTyped_140809ab0* typed);
int AnimationSystemUtils_VisithkbGraphFunctor_op_call_3(UnkOwner_140809ab0* owner, void** object)
{
    int result = 1;
    if (*object)
    {
        UnkTyped_140809ab0* typed = BShkbAnimationGraph_GetGraphTypeImpl(*object);
        if (typed->type == BShkbAnimationGraph_GraphTypeName)
        {
            result = RegisterFootIKDataFunctor_op_call(owner->handler, *object, typed);
        }
    }
    return result;
}
}   // namespace f4m_140809ab0

// @f4 0x140809b00
// AnimationSystemUtils::VisithkbGraphFunctor<`anonymous namespace'::ReleaseFootIKDataFunctor>::operator()   animationsystemutils_visitor.h:28
namespace f4m_140809b10 {
struct Context;
struct TargetObject;

// Interned engine string (one pointer into the string pool); equal strings share the pointer.
struct FixedString
{
    const char* data;

    bool operator==(const FixedString& other) const { return data == other.data; }
};

extern FixedString BShkbAnimationGraph_GraphTypeName;

const FixedString* BShkbAnimationGraph_GetGraphTypeImpl(TargetObject* object);
int ReleaseFootIKDataFunctor_op_call(Context* context, TargetObject* object);

// Runs the check only for objects carrying the matching name; anything else passes.
int AnimationSystemUtils_VisithkbGraphFunctor_op_call_4(Context** context, TargetObject** object)
{
    int result = 1;
    if (*object && *BShkbAnimationGraph_GetGraphTypeImpl(*object) == BShkbAnimationGraph_GraphTypeName)
        result = ReleaseFootIKDataFunctor_op_call(*context, *object);
    return result;
}
}   // namespace f4m_140809b10

// @f4 0x140809b80
// `anonymous namespace'::ExtractFootIKGraphVarFunctor::operator()   bgsfootikraycastinterfacedb.cpp:536
namespace f4m_140809b90 {
// (anonymous namespace)::ExtractFootIKGraphVarFunctor::operator() (0x140809b90): copies a graph's foot IK variables
// into the cast interface slot filed for its character.

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

template <class T1, class T2>
struct BSTTuple
{
    BSTTuple& operator=(const BSTTuple& arRhs)
    {
        if (&arRhs != this)
        {
            first = arRhs.first;
            second = arRhs.second;
        }
        return *this;
    }

    T1 first;
    T2 second;
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)kKey, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key kKey;
    Value kValue;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

    class const_iterator
    {
    public:
        const_iterator(entry_type* apData, unsigned int auiCapacity) : pEntry(0), pEnd(0)
        {
            if (apData)
            {
                pEnd = apData + auiCapacity;
                pEntry = apData;
                while (!Done())
                    ++pEntry;
            }
        }
        // The end position.
        explicit const_iterator(entry_type* apEntry) : pEntry(apEntry), pEnd(apEntry) {}
        bool Done() const { return pEntry >= pEnd || pEntry->pNext; }
        const_iterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const const_iterator& rhs) const { return pEntry != rhs.pEntry; }
        entry_type& operator*() const { return *pEntry; }
        entry_type* operator->() const { return pEntry; }
        entry_type* pEntry;
        entry_type* pEnd;
    };
    const_iterator begin() const { return const_iterator(pEntries, uiCapacity); }
    const_iterator end() const { return const_iterator(pEntries ? pEntries + uiCapacity : 0); }
    unsigned int QSize() const { return uiCapacity - uiFree; }

protected:
    template <class> friend class BSTScatterTableKernel;

    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

    // Visit every value until the functor stops.
    template <class F>
    void ForEachImpl(F& aFunctor) const
    {
        const_iterator it = begin();
        const_iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = aFunctor(it->kKey, it->kValue);
    }

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, uiHash);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

private:
    void Rehash();

protected:
    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}


template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    struct NoOpPreviousValueFunctor
    {
    };

    entry_type* GetNewEntry(entry_type* apEntries);

    template <class F>
    bool SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, const value_type& akValue, F& arFunctor);

    __forceinline void SetAt(const key_type& akKey, const value_type& akValue)
    {
        unsigned int uiHash = typename Traits::hash_policy()(akKey);
        NoOpPreviousValueFunctor kFunctor;
        while (!SetAt(this->pEntries, uiHash, akKey, akValue, kFunctor))
            this->Rehash();
    }
};


// Stores the value under the key; false when the table must grow first.
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, const value_type& akValue, F& arFunctor)
{
    if (!apEntries)
        return false;
    entry_type* pBucket = &apEntries[auiHash & (this->uiCapacity - 1)];
    if (!pBucket->pNext)
    {
        pBucket->kKey = akKey;
        pBucket->kValue = akValue;
        pBucket->pNext = this->pSentinel;
        --this->uiFree;
        return true;
    }
    entry_type* pEntry = pBucket;
    do
    {
        if (pEntry->kKey == akKey)
        {
            pEntry->kValue = akValue;
            return true;
        }
        pEntry = pEntry->pNext;
    } while (pEntry != this->pSentinel);

    entry_type* pFree = GetNewEntry(apEntries);
    if (!pFree)
        return false;
    entry_type* pHome = &apEntries[typename Traits::hash_policy()(pBucket->kKey) & (this->uiCapacity - 1)];
    if (pBucket == pHome)
    {
        pFree->kKey = akKey;
        pFree->kValue = akValue;
        pFree->pNext = pBucket->pNext;
        pBucket->pNext = pFree;
    }
    else
    {
        entry_type* pPrev = pHome;
        while (pPrev->pNext != pBucket)
            pPrev = pPrev->pNext;
        memcpy_s(pFree, sizeof(entry_type), pBucket, sizeof(entry_type));
        pPrev->pNext = pFree;
        pBucket->pNext = this->pSentinel;
        pBucket->kKey = akKey;
        pBucket->kValue = akValue;
    }
    return true;
}

template <class Key, class Value>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableKernel<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                      BSTScatterTableDefaultHashPolicy<Key>,
                                                                      BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                      8> >
{
};

template <unsigned int IndexBits, unsigned int AgeCountBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : uiHandle(0) {}

    unsigned int uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
    virtual void V08();
    virtual void V10();
    virtual void V18();
    virtual void V20();
    virtual void V28();
    virtual void V30();
    virtual void V38();
    virtual void V40();
    virtual void V48();
    virtual void V50();
    virtual void V58();
    virtual void V60();
    virtual void V68();
    virtual void V70();
    virtual void V78();
    virtual void V80();
    virtual void V88();
    virtual void V90();
    virtual void V98();
    virtual void VA0();
    virtual bool GetGraphVariableImplBool(const BSFixedString& arVariable, bool& arbValue) const;  // a8
};

class TESObjectREFR
{
public:
    char cPad00[0x48];
    IAnimationGraphManagerHolder AnimGraphHolder;   // 48
};

class hkbCharacter
{
public:
    char cPad00[0x10];
};

class BShkbAnimationGraph
{
public:
    char cPad000[0x1c8];
    hkbCharacter CharacterInstance;     // 1c8
    char cPad1d8[0x3c9 - 0x1d8];
    bool bFootIKEnabled;                // 3c9
};

// One reference's foot IK cast interface.
struct FootIKCastInterface
{
    char cPad00[0x1e];
    void SetGraphVars(bool abFootIKEnabled, bool abLegCastResults, bool abIsSynced)
    {
        bFootIKEnabledInGraph = abFootIKEnabled;
        bLegCastResults = abLegCastResults;
        bIsSynced = abIsSynced;
    }

    bool bFootIKEnabledInGraph; // 1e
    bool bLegCastResults;       // 1f
    bool bIsSynced;             // 20
    char cPad21[0x7];
};

template <class T>
class CastInterfaceArray
{
public:
    T& operator[](unsigned int auiIndex) { return pData[auiIndex]; }

    T* pData;
};

// the graph variables read
extern const BSFixedString IsSyncedNameSC_f;
extern const BSFixedString FootIKEnabledNameSC_f;
extern const BSFixedString LegCastResultsSC_f;

namespace
{
    // Copies each graph's foot IK variables into the reference's cast interface.
    class ExtractFootIKGraphVarFunctor
    {
    public:
        BSContainer::ForEachResult operator()(BShkbAnimationGraph& arhkbGraph);

        BSTHashMap<const hkbCharacter*, BSTTuple<BSPointerHandle<TESObjectREFR>, int> >* pFootIKData;  // 00
        CastInterfaceArray<FootIKCastInterface>* pCastInterfaces;                                    // 08
        TESObjectREFR* pRef;                                                                         // 10
    };
}

// src: PC_PDB_2019 0x140809b90
BSContainer::ForEachResult ExtractFootIKGraphVarFunctor::operator()(BShkbAnimationGraph& arhkbGraph)
{
    BSTTuple<BSPointerHandle<TESObjectREFR>, int> refrAndCastInterfIdx;
    if (pFootIKData->GetValue(&arhkbGraph.CharacterInstance, refrAndCastInterfIdx) && refrAndCastInterfIdx.second != -1)
    {
        bool bfootIKEnabledInGraph = false;
        bool blegCastResults = false;
        bool bisSynced = false;
        pRef->AnimGraphHolder.GetGraphVariableImplBool(IsSyncedNameSC_f, bfootIKEnabledInGraph);
        if (arhkbGraph.bFootIKEnabled)
            pRef->AnimGraphHolder.GetGraphVariableImplBool(FootIKEnabledNameSC_f, blegCastResults);
        pRef->AnimGraphHolder.GetGraphVariableImplBool(LegCastResultsSC_f, bisSynced);
        (*pCastInterfaces)[refrAndCastInterfIdx.second].SetGraphVars(bfootIKEnabledInGraph, blegCastResults, bisSynced);
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_140809b90

// @f4 0x140809cd0
// `anonymous namespace'::QueryFootIKGraphVarFunctor::operator()   bgsfootikraycastinterfacedb.cpp:589
namespace f4m_140809ce0 {
class BShkbAnimationGraph {
public:
	char pad[0x1c8];
	int characterInstance;
};

// BSCRC32::GenerateCRC  // src: PC_PDB_2019 0x141b10830
void BSCRC32_GenerateCRC(unsigned int& out, unsigned __int64 key, unsigned int init);

struct GraphVarValue {
	int tag;
	unsigned int index;
	GraphVarValue& operator=(const GraphVarValue& other)
	{
		if (&other != this)
			index = other.index;
		return *this;
	}
};

struct GraphVarEntry {
	unsigned __int64 key;
	GraphVarValue value;
	GraphVarEntry* next;
};

struct GraphVarMap {
	char p0[0xc];
	unsigned int size;
	char p1[8];
	GraphVarEntry* sentinel;
	char p2[8];
	GraphVarEntry* table;
	bool get(unsigned int hash, unsigned __int64 key, GraphVarValue& out)
	{
		GraphVarEntry* found = 0;
		if (table) {
			GraphVarEntry* e = &table[hash & (size - 1)];
			if (e && e->next) {
				do {
					if (e->key == key) {
						found = e;
						break;
					}
					e = e->next;
				} while (e && e != sentinel);
			}
		}
		bool hit = found != 0;
		if (hit)
			out = found->value;
		return hit;
	}
};

struct RaycastInterface {
	char p[0x1e];
	unsigned char a, b, c;
	char q[7];
};

struct RaycastInterfaceArray { RaycastInterface* data; };

struct QueryFootIKGraphVarFunctor {
	GraphVarMap& map;
	RaycastInterfaceArray* array;
	unsigned char& outA;
	unsigned char& outC;
	unsigned char& outB;
	int operator()(BShkbAnimationGraph& graph);
};

// src: PC_PDB_2019 0x140809ce0  (anonymous namespace QueryFootIKGraphVarFunctor::operator())
int QueryFootIKGraphVarFunctor::operator()(BShkbAnimationGraph& graph)
{
	GraphVarMap& table = map;
	unsigned int hash;
	BSCRC32_GenerateCRC(hash, (unsigned __int64)&graph.characterInstance, 0);
	GraphVarValue refrAndCastInterfIdx;
	if (table.get(hash, (unsigned __int64)&graph.characterInstance, refrAndCastInterfIdx)) {
		unsigned int idx = refrAndCastInterfIdx.index;
		if (idx != 0xFFFFFFFFu) {
			unsigned char& dstC = outC;
			unsigned char& dstB = outB;
			RaycastInterface* r = &array->data[idx];
			outA = r->a;
			dstB = r->b;
			dstC = r->c;
		}
	}
	return 1;
}
}   // namespace f4m_140809ce0

// @f4 0x140809db0
// `anonymous namespace'::RegisterFootIKDataFunctor::operator()   bgsfootikraycastinterfacedb.cpp:173
namespace f4m_140809dc0 {
// (anonymous namespace)::RegisterFootIKDataFunctor::operator() (0x140809dc0): files a graph's character under the
// reference that owns it, unless it is filed already.

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)kKey, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key kKey;
    Value kValue;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

    class const_iterator
    {
    public:
        const_iterator(entry_type* apData, unsigned int auiCapacity) : pEntry(0), pEnd(0)
        {
            if (apData)
            {
                pEnd = apData + auiCapacity;
                pEntry = apData;
                while (!Done())
                    ++pEntry;
            }
        }
        // The end position.
        explicit const_iterator(entry_type* apEntry) : pEntry(apEntry), pEnd(apEntry) {}
        bool Done() const { return pEntry >= pEnd || pEntry->pNext; }
        const_iterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const const_iterator& rhs) const { return pEntry != rhs.pEntry; }
        entry_type& operator*() const { return *pEntry; }
        entry_type* operator->() const { return pEntry; }
        entry_type* pEntry;
        entry_type* pEnd;
    };
    const_iterator begin() const { return const_iterator(pEntries, uiCapacity); }
    const_iterator end() const { return const_iterator(pEntries ? pEntries + uiCapacity : 0); }
    unsigned int QSize() const { return uiCapacity - uiFree; }

protected:
    template <class> friend class BSTScatterTableKernel;

    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

    // Visit every value until the functor stops.
    template <class F>
    void ForEachImpl(F& aFunctor) const
    {
        const_iterator it = begin();
        const_iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = aFunctor(it->kKey, it->kValue);
    }

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, uiHash);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

private:
    void Rehash();

protected:
    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}


template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    struct NoOpPreviousValueFunctor
    {
    };

    entry_type* GetNewEntry(entry_type* apEntries);

    template <class F>
    bool SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, const value_type& akValue, F& arFunctor);

    __forceinline void SetAt(const key_type& akKey, const value_type& akValue)
    {
        unsigned int uiHash = typename Traits::hash_policy()(akKey);
        NoOpPreviousValueFunctor kFunctor;
        while (!SetAt(this->pEntries, uiHash, akKey, akValue, kFunctor))
            this->Rehash();
    }
};


// Stores the value under the key; false when the table must grow first.
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, const value_type& akValue, F& arFunctor)
{
    if (!apEntries)
        return false;
    entry_type* pBucket = &apEntries[auiHash & (this->uiCapacity - 1)];
    if (!pBucket->pNext)
    {
        pBucket->kKey = akKey;
        pBucket->kValue = akValue;
        pBucket->pNext = this->pSentinel;
        --this->uiFree;
        return true;
    }
    entry_type* pEntry = pBucket;
    do
    {
        if (pEntry->kKey == akKey)
        {
            pEntry->kValue = akValue;
            return true;
        }
        pEntry = pEntry->pNext;
    } while (pEntry != this->pSentinel);

    entry_type* pFree = GetNewEntry(apEntries);
    if (!pFree)
        return false;
    entry_type* pHome = &apEntries[typename Traits::hash_policy()(pBucket->kKey) & (this->uiCapacity - 1)];
    if (pBucket == pHome)
    {
        pFree->kKey = akKey;
        pFree->kValue = akValue;
        pFree->pNext = pBucket->pNext;
        pBucket->pNext = pFree;
    }
    else
    {
        entry_type* pPrev = pHome;
        while (pPrev->pNext != pBucket)
            pPrev = pPrev->pNext;
        memcpy_s(pFree, sizeof(entry_type), pBucket, sizeof(entry_type));
        pPrev->pNext = pFree;
        pBucket->pNext = this->pSentinel;
        pBucket->kKey = akKey;
        pBucket->kValue = akValue;
    }
    return true;
}

template <class Key, class Value>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableKernel<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                      BSTScatterTableDefaultHashPolicy<Key>,
                                                                      BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                      8> >
{
};

template <unsigned int IndexBits, unsigned int AgeCountBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : uiHandle(0) {}

    unsigned int uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

class TESObjectREFR
{
public:
    BSPointerHandle<TESObjectREFR> GetHandle();
};

class hkbCharacter
{
public:
    char cPad00[0x10];
};

class BShkbAnimationGraph
{
public:
    char cPad000[0x1c8];
    hkbCharacter Character;     // 1c8
};

namespace
{
    // Files each graph's character with its owner's handle, for the foot IK update.
    class RegisterFootIKDataFunctor
    {
    public:
        BSContainer::ForEachResult operator()(BShkbAnimationGraph& arhkbGraph);

        BSTHashMap<const hkbCharacter*, BSTTuple<BSPointerHandle<TESObjectREFR>, int> >* pFootIKData;    // 00
        TESObjectREFR* pOwner;                                                                          // 08
    };
}

// src: PC_PDB_2019 0x140809dc0
BSContainer::ForEachResult RegisterFootIKDataFunctor::operator()(BShkbAnimationGraph& arhkbGraph)
{
    const hkbCharacter* pCharacter = &arhkbGraph.Character;
    BSTTuple<BSPointerHandle<TESObjectREFR>, int> kData;
    if (!pFootIKData->GetValue(pCharacter, kData))
    {
        kData.first = pOwner->GetHandle();
        kData.second = -1;
        pFootIKData->SetAt(pCharacter, kData);
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_140809dc0

// @f4 0x140809ef0
// `anonymous namespace'::ReleaseFootIKDataFunctor::operator()   bgsfootikraycastinterfacedb.cpp:220
namespace f4m_140809f00 {
extern uint32_t BSUntypedPointerHandle_hNull;
void BSCRC32_GenerateCRC(uint32_t*, uint64_t, uint32_t);

struct AudioGraph_140809f00
{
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
    uint64_t unk68;    
    uint64_t unk70;    
    uint64_t unk78;    
    uint64_t unk80;    
    uint64_t unk88;    
    uint64_t unk90;    
    uint64_t unk98;    
    uint64_t unka0;    
    uint64_t unka8;    
    uint64_t unkb0;    
    uint64_t unkb8;    
    uint64_t unkc0;    
    uint64_t unkc8;    
    uint64_t unkd0;    
    uint64_t unkd8;    
    uint64_t unke0;    
    uint64_t unke8;    
    uint64_t unkf0;    
    uint64_t unkf8;    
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
    uint64_t unk1a0;   
    uint64_t unk1a8;   
    uint64_t unk1b0;   
    uint64_t unk1b8;   
    uint64_t unk1c0;   
    uint64_t hashKey;  
};

struct RefAndCast_140809f00
{
    uint32_t unk00;                  
    uint32_t refrAndCastInterfIdx;   

    RefAndCast_140809f00& operator=(const RefAndCast_140809f00& other)
    {
        if (&other != this)
        {
            unk00 = other.unk00;
            refrAndCastInterfIdx = other.refrAndCastInterfIdx;
        }
        return *this;
    }
};

struct FootIKNode_140809f00
{
    void* key;                       
    RefAndCast_140809f00 pair;       
    FootIKNode_140809f00* next;      
};

struct FootIKManager_140809f00
{
    uint64_t unk00;                  
    uint32_t unk08;                  
    uint32_t bucketCount;            
    uint32_t elementCount;           
    uint32_t unk14;                  
    FootIKNode_140809f00* sentinel;  
    uint64_t unk20;                  
    FootIKNode_140809f00* buckets;   
};

struct CastInterfElement_140809f00
{
    uint64_t unk00;      
    uint32_t field08;    
    uint32_t unk0c;      
    uint64_t field10;    
    uint32_t field18;    
    uint8_t field1c;     
    uint8_t field1d;     
    uint16_t unk1e;      
    uint64_t unk20;      
};

struct CastInterfArray_140809f00
{
    CastInterfElement_140809f00* elements;  
};

struct FootIKState_140809f00
{
    FootIKManager_140809f00* manager;        
    CastInterfArray_140809f00* array;        
};

// src: PC_PDB_2019 0x140809f00
int ReleaseFootIKDataFunctor_op_call(FootIKState_140809f00* self, AudioGraph_140809f00* graph)
{
    FootIKManager_140809f00* manager = self->manager;
    uint64_t key = (uint64_t)&graph->hashKey;
    uint32_t crc;
    BSCRC32_GenerateCRC(reinterpret_cast<uint32_t*>(&(crc)), key, 0);

    FootIKNode_140809f00* buckets = manager->buckets;
    if (buckets == 0)
        return 1;

    uint32_t index = (manager->bucketCount - 1) & crc;
    FootIKNode_140809f00* node = &buckets[index];
    if (node->next == 0)
        return 1;

    FootIKNode_140809f00* previous = 0;
    do
    {
        if (node->key == (void*)key)
            goto found;
        previous = node;
        node = node->next;
    } while (node != manager->sentinel);
    goto done;

found:
    {
        RefAndCast_140809f00 savedPair;
        savedPair = node->pair;
        uint32_t refrAndCastInterfIdx = savedPair.refrAndCastInterfIdx;

        FootIKNode_140809f00* next = node->next;
        if (next == manager->sentinel)
        {
            if (previous != 0)
                previous->next = manager->sentinel;
            node->next = 0;
        }
        else
        {
            node->next = 0;
            memcpy_s(node, sizeof(FootIKNode_140809f00), next, sizeof(FootIKNode_140809f00));
            next->next = 0;
        }
        ++manager->elementCount;

        if (refrAndCastInterfIdx == 0xFFFFFFFF)
            goto done;

        CastInterfElement_140809f00* element = &self->array->elements[refrAndCastInterfIdx];
        element->field1c = 1;
        element->field1d = 1;
        uint32_t interfId = BSUntypedPointerHandle_hNull;
        (&element->field08)[0] = interfId;
        element->field10 = 0;
        element->field18 = 0;
    }

done:
    return 1;
}
}   // namespace f4m_140809f00

// @f4 0x14080a050
// BGSFootIkRaycastInterfaceDB::`scalar deleting destructor'
namespace f4m_14080a060 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    unsigned char m18; // +0x18
    uint8_t pad19[0x27];
    unsigned char m40; // +0x40
};

extern int DAT_1438cce00;
extern unsigned char DAT_142d05718[];
extern unsigned char DAT_1438cc980[];
extern void* DAT_1459d7600;
void* BSTArray_dtor(void*, int);
void* BSTScatterTableBase_dtor(void*);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* BGSFootIkRaycastInterfaceDB_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    BSTArray_dtor(&apArg1->m40, apArg2);
    BSTScatterTableBase_dtor(&apArg1->m18);
    DAT_1459d7600 = 0;
    apArg1->m0 = DAT_142d05718;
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
}   // namespace f4m_14080a060

// @f4 0x14080a0d0
// BSIFootIkRaycastInterfaceDB::`scalar deleting destructor'
namespace f4m_14080a0e0 {
extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(uint8_t* heap, uint32_t* state);
void MemoryManager_Deallocate(uint8_t* heap, void* block, bool flag);

class BSIFootIkRaycastInterfaceDB {
public:
    virtual ~BSIFootIkRaycastInterfaceDB() {}

    static void operator delete(void* block) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, block, false);
    }
};

void* BSIFootIkRaycastInterfaceDB_scalar_deleting_destructor(BSIFootIkRaycastInterfaceDB* self, uint8_t flags) {
    self->BSIFootIkRaycastInterfaceDB::~BSIFootIkRaycastInterfaceDB();
    if (flags & 1) {
        BSIFootIkRaycastInterfaceDB::operator delete(self);
    }
    return self;
}
}   // namespace f4m_14080a0e0

// @f4 0x14080a120
// CachedRaycastData::`scalar deleting destructor'
namespace f4m_14080a130 {
extern const void* const DAT_142d056f8[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI CachedRaycastData; REASONED destroys the object and conditionally releases its storage.
void* DeleteCachedRaycastData(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142d056f8;
    if (flags & 1) {
        const uint32_t size = 40;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_14080a130

// @f4 0x14080a160
// hkaRaycastInterface::`scalar deleting destructor'
namespace f4m_14080a170 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t DAT_142d056f8[];
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

uint64_t * hkaRaycastInterface_scalar_deleting_destructor(uint64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  *argument1 = reinterpret_cast<uint64_t>(DAT_142d056f8);
  if ((argument2 & 1) != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(8));
  }
  return argument1;
}
}   // namespace f4m_14080a170

// @f4 0x14080a1a0
// hkbSpatialQueryInterface::`scalar deleting destructor'
namespace f4m_14080a1b0 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t DAT_142d056f8[];
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

uint64_t * hkbSpatialQueryInterface_scalar_deleting_destructor(uint64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  *argument1 = reinterpret_cast<uint64_t>(DAT_142d056f8);
  if ((argument2 & 1) != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(8));
  }
  return argument1;
}
}   // namespace f4m_14080a1b0

// @f4 0x14080a1e0
// `anonymous namespace'::hknpBSFootIKCollector::`scalar deleting destructor'
namespace f4m_14080a1f0 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t DAT_142c4a7c0[];
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

uint64_t * hknpBSFootIKCollector_scalar_deleting_destructor(uint64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  *argument1 = reinterpret_cast<uint64_t>(DAT_142c4a7c0);
  if ((argument2 & 1) != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x90));
  }
  return argument1;
}
}   // namespace f4m_14080a1f0

// @f4 0x14080a2e0
// BSTArray<CachedRaycastData,BSTArrayHeapAllocator>::ConstructDefaultItems   bstarray.inl:1313
namespace f4m_14080a2f0 {
extern uint8_t DAT_142d057c0[];
extern uint32_t BSUntypedPointerHandle_hNull;

void BSTArray_ConstructDefaultItems(int64_t *argument1,uint64_t argument2,uint32_t argument3)
{
  uint64_t *value1;
  uint64_t value2;

  value1 = (uint64_t *)(*argument1 + (argument2 & 0xffffffff) * 0x28);
  if (argument3 != 0) {
    value2 = (uint64_t)argument3;
    do {
      if (value1 != (uint64_t *)0x0) {
        *value1 = reinterpret_cast<uint64_t>(DAT_142d057c0);
        *(uint32_t *)(value1 + 1) = BSUntypedPointerHandle_hNull;
        value1[2] = 0;
        *(uint32_t *)(value1 + 3) = 0;
        *(uint32_t *)((int64_t)value1 + 0x1c) = 0x101;
        *(uint8_t *)(value1 + 4) = 0;
      }
      value1 = value1 + 5;
      value2 = value2 - 1;
    } while (value2 != 0);
  }
  return;
}
}   // namespace f4m_14080a2f0

// @f4 0x14080a730
// CachedRaycastData::QFree   bgsfootikraycastinterfacedb.cpp:80
namespace f4m_14080a740 {
struct Obj_14080a740
{
    char pad[29];
    unsigned char f;
};

unsigned char CachedRaycastData_QFree(Obj_14080a740* p)
{
    return p->f;
}
}   // namespace f4m_14080a740

// @f4 0x14080a740
// CachedRaycastData::QGraphCastResults   bgsfootikraycastinterfacedb.cpp:86
namespace f4m_14080a750 {
// src: PC_PDB_2019 0x14080a750
class CachedRaycastData {
public:
    bool QGraphCastResults() const;
};

bool CachedRaycastData::QGraphCastResults() const
{
    return *reinterpret_cast<const bool*>(reinterpret_cast<const char*>(this) + 0x1f);
}
}   // namespace f4m_14080a750

// @f4 0x14080a770
// CachedRaycastData::QRefr   bgsfootikraycastinterfacedb.cpp:90
namespace f4m_14080a780 {
class TESObjectREFR;
class bhkWorld;

// Handle to an object in the handle table: 21 index bits, 5 age bits.
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    unsigned int iBits;
};

template <class T, class HANDLE>
class BSPointerHandle : public HANDLE
{
};

class hkbSpatialQueryInterface
{
public:
    virtual ~hkbSpatialQueryInterface();
};

class CachedRaycastData : public hkbSpatialQueryInterface
{
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > QRefr() const;

    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRefr;
    bhkWorld*    pWorld;
    unsigned int uiGroup;
    bool         bUseWorldRaycast;
    bool         bFree;
    bool         bGraphSynced;
    bool         bGraphCastResults;
    bool         bGraphFootIKEnable;
};

// src: PC_PDB_2019 0x14080a780
// Returns the handle of the reference the raycast data belongs to.
BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > CachedRaycastData::QRefr() const
{
    return hRefr;
}
}   // namespace f4m_14080a780

// @f4 0x14080ad40
// `anonymous namespace'::hknpBSFootIKCollector::addHit   bgsfootikraycastinterfacedb.cpp:292
namespace f4m_14080ad50 {
// src: PC_PDB_2019 0x14080ad50
// Shared/Animation/BGSFootIkRaycastInterfaceDB.cpp: the foot IK ray collector keeps the closest hit, but
// skips bodies flagged 0x10 in the world's body array.

// src: PC_PDB_2019 (hknpBodyId)
struct hknpBodyId
{
    uint32_t m_serialAndIndex;
    uint32_t value() const { return m_serialAndIndex; }
};

// src: Havok (thread safety check of a world, read access bracket)
class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess() throw();
    void releaseReadAccess() throw();
};

// src: Havok (scoped read access on a thread safety check)
class hknpReadAccessScope
{
public:
    hknpReadAccessScope(hknpThreadSafetyCheck& check) : m_check(check) { m_check.acquireReadAccess(); }
    ~hknpReadAccessScope() { m_check.releaseReadAccess(); }

    hknpThreadSafetyCheck& m_check;
};

// src: PC_PDB_2019 (hknpBody, reduced)
struct hknpBody
{
    char m_pad[0x40];
    uint32_t m_flags;               // 0x40
    char m_pad2[0x4c];
};

// src: Havok (hkArray, reduced)
template <typename T>
class hkArray
{
public:
    T& operator[](int i) { return m_data[i]; }
    const T& operator[](int i) const { return m_data[i]; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: PC_PDB_2019 (hknpWorld, reduced)
class hknpWorld
{
public:
    const hknpBody& getBody(hknpBodyId bodyId) const
    {
        hknpReadAccessScope scope(m_threadSafetyCheck);
        return m_bodies[bodyId.value()];
    }

    char m_pad[0x20];
    hkArray<hknpBody> m_bodies;                         // 0x020
    char m_pad2[0x660];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;  // 0x690
};

// src: PC_PDB_2019 (bhkWorld, reduced)
class bhkWorld
{
public:
    char m_pad[0x60];
    hknpWorld* m_pWorld;            // 0x60
};

// src: PC_PDB_2019 (hknpCollisionResult::BodyInfo)
struct hknpCollisionResultBodyInfo
{
    hknpBodyId m_bodyId;
    char m_pad[0x14];
};

// src: PC_PDB_2019 (hknpCollisionResult, reduced)
struct hknpCollisionResult
{
    char m_pad[0x28];
    hknpCollisionResultBodyInfo m_queryBodyInfo;    // 0x28
    hknpCollisionResultBodyInfo m_hitBodyInfo;      // 0x40
};

// src: PC_PDB_2019 (hknpClosestHitCollector, reduced)
class hknpClosestHitCollector
{
public:
    virtual ~hknpClosestHitCollector();
    virtual void reset();
    virtual void hasHit();
    virtual void addHit(const hknpCollisionResult& arHit);

    char m_pad[0x88];
};

namespace
{
    // src: PC_PDB_2019 (`anonymous namespace'::hknpBSFootIKCollector)
    class hknpBSFootIKCollector : public hknpClosestHitCollector
    {
    public:
        virtual void addHit(const hknpCollisionResult& arHit);

        bhkWorld* pWorld;           // 0x90
    };

    void hknpBSFootIKCollector::addHit(const hknpCollisionResult& arHit)
    {
        const hknpBody& body = pWorld->m_pWorld->getBody(arHit.m_hitBodyInfo.m_bodyId);
        if ((body.m_flags & 0x10) == 0)
        {
            hknpClosestHitCollector::addHit(arHit);
        }
    }
}
}   // namespace f4m_14080ad50

// @f4 0x14080ae10
// CachedRaycastData::getNearbyRigidBodies   bgsfootikraycastinterfacedb.cpp:103
namespace f4m_14080ae20 {
// Does nothing (an empty override or callback).
void CachedRaycastData_getNearbyRigidBodies()
{
}
}   // namespace f4m_14080ae20

// @f4 0x14080ae20
// CachedRaycastData::lock   bgsfootikraycastinterfacedb.cpp:105
namespace f4m_14080ae30 {
// Does nothing (an empty override or callback).
void CachedRaycastData_lock()
{
}
}   // namespace f4m_14080ae30

// @f4 0x14080ae30
// CachedRaycastData::unlock   bgsfootikraycastinterfacedb.cpp:106
namespace f4m_14080ae40 {
// Does nothing (an empty override or callback).
void CachedRaycastData_unlock()
{
}
}   // namespace f4m_14080ae40

// @f4 0x142a6c310
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a6c320 {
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
}   // namespace f4m_142a6c320

// @f4 0x142a6c340
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a6c350 {
extern uint8_t BSPointerHandleManager_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_HandleManagerLock(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a6c350

// @f4 0x142a6c370
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a6c380 {
extern uint8_t destroy_MaxKeyValue_3;
void* atexit_f(void*);

void* init_MaxKeyValue_3(void) {
    return atexit_f(&destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a6c380

// @f4 0x142a6c380
// `anonymous namespace'::`dynamic initializer for 'CachedCharacterMapLockS''   bgsfootikraycastinterfacedb.cpp:46
namespace f4m_142a6c390 {
extern uint32_t DAT_145a5880c;

void init_CachedCharacterMapLockS()
{
    DAT_145a5880c = 0;
}
}   // namespace f4m_142a6c390

// @f4 0x142a6c3e0
// `anonymous namespace'::`dynamic initializer for 'FootIKEnabledNameSC''   bgsfootikraycastinterfacedb.cpp:42
namespace f4m_142a6c3f0 {
struct BSFixedString;
extern BSFixedString FootIKEnabledNameSC_f;
void BSFixedString_ctor(BSFixedString* string, const char* text);
void destroy_FootIKEnabledNameSC();
int atexit_f(void (*function)());

// Builds the global "FootIKEnable" string and schedules its release.  src: STRING "FootIKEnable"
int init_FootIKEnabledNameSC()
{
    BSFixedString_ctor(&FootIKEnabledNameSC_f, "FootIKEnable");
    return atexit_f(destroy_FootIKEnabledNameSC);
}
}   // namespace f4m_142a6c3f0

// @f4 0x142a6c410
// `anonymous namespace'::`dynamic initializer for 'IsSyncedNameSC''   bgsfootikraycastinterfacedb.cpp:41
namespace f4m_142a6c420 {
struct BSFixedString;
extern BSFixedString IsSyncedNameSC_f;
void BSFixedString_ctor(BSFixedString* string, const char* text);
void destroy_IsSyncedNameSC();
int atexit_f(void (*function)());

// Builds the global "bIsSynced" string and schedules its release.  src: STRING "bIsSynced"
int init_IsSyncedNameSC()
{
    BSFixedString_ctor(&IsSyncedNameSC_f, "bIsSynced");
    return atexit_f(destroy_IsSyncedNameSC);
}
}   // namespace f4m_142a6c420

// @f4 0x142a6c440
// `anonymous namespace'::`dynamic initializer for 'LegCastResultsSC''   bgsfootikraycastinterfacedb.cpp:43
namespace f4m_142a6c450 {
struct BSFixedString;
extern BSFixedString LegCastResultsSC_f;
void BSFixedString_ctor(BSFixedString* string, const char* text);
void destroy_LegCastResultsSC();
int atexit_f(void (*function)());

// Builds the global "bLegCastResults" string and schedules its release.  src: STRING "bLegCastResults"
int init_LegCastResultsSC()
{
    BSFixedString_ctor(&LegCastResultsSC_f, "bLegCastResults");
    return atexit_f(destroy_LegCastResultsSC);
}
}   // namespace f4m_142a6c450

// @f4 0x142a6c470
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a6c480 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a6c480

// @f4 0x142a6c4f0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a6c500 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a58824;
extern float DAT_145a58828;

// Fills three global settings from one at startup.
void bhkConvert_init_vBS2HkScaleSC()
{
    vBS2HkScaleSC_f = fBS2HkScaleSC_f;
    DAT_145a58824 = fBS2HkScaleSC_f;
    DAT_145a58828 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a6c500

// @f4 0x142a6c520
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a6c530 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a58814;
extern float DAT_145a58818;

// Fills three global settings from one at startup.
void bhkConvert_init_vHk2BSScaleSC()
{
    vHk2BSScaleSC_f = fHk2BSScaleSC;
    DAT_145a58814 = fHk2BSScaleSC;
    DAT_145a58818 = fHk2BSScaleSC;
}
}   // namespace f4m_142a6c530

// @f4 0x142bc2780
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bc2790 {
// Object whose reference count is kept in the low ten bits of a flags word.
struct CountedObject
{
    virtual ~CountedObject();
    virtual void DeleteThis();

    long refCountAndFlags;  // 0x08

    void DecRef()
    {
        if (((_InterlockedExchangeAdd(&refCountAndFlags, -1) - 1) & 0x3ff) == 0)
            DeleteThis();
    }
};

// One slot of the global table.
struct TableSlot
{
    CountedObject* object;
    uint64_t data;

    ~TableSlot()
    {
        if (object)
            object->DecRef();
    }
};

extern TableSlot DAT_1438cd038[0x200000];

// Releases the global table's slots at exit, last to first.
void destroy_HandleEntries()
{
    int i = 0x1fffff;
    TableSlot* slot = DAT_1438cd038 + 0x200000;
    for (; i >= 0; --i)
    {
        --slot;
        slot->~TableSlot();
    }
}
}   // namespace f4m_142bc2790

// @f4 0x142bc2800
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bc2810 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142bc2810

// @f4 0x142bc2810
// `anonymous namespace'::`dynamic atexit destructor for 'FootIKEnabledNameSC''
namespace f4m_142bc2820 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FootIKEnabledNameSC_f;
void BSFixedString_dtor(void *object);

void destroy_FootIKEnabledNameSC() { BSFixedString_dtor(&FootIKEnabledNameSC_f); }
}   // namespace f4m_142bc2820

// @f4 0x142bc2820
// `anonymous namespace'::`dynamic atexit destructor for 'IsSyncedNameSC''
namespace f4m_142bc2830 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char IsSyncedNameSC_f;
void BSFixedString_dtor(void *object);

void destroy_IsSyncedNameSC() { BSFixedString_dtor(&IsSyncedNameSC_f); }
}   // namespace f4m_142bc2830

// @f4 0x142bc2830
// `anonymous namespace'::`dynamic atexit destructor for 'LegCastResultsSC''
namespace f4m_142bc2840 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char LegCastResultsSC_f;
void BSFixedString_dtor(void *object);

void destroy_LegCastResultsSC() { BSFixedString_dtor(&LegCastResultsSC_f); }
}   // namespace f4m_142bc2840
