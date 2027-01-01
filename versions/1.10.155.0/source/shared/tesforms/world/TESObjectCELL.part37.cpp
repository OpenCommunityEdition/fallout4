#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <float.h>
#include "MemoryManager.h"
#include "Actor.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include <emmintrin.h>
#include <stddef.h>
#include <atomic>
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "ENUM_FORM_ID.h"
#include "CHUNK_ID.h"
#include "BSSimpleList.h"
#include "NiMatrix3.h"
#include <xmmintrin.h>
#include <string.h>
#include <pshpack1.h>
#include <poppack.h>
#include "Setting.h"
#include "hkPlanarPrelude.h"
#include "BSHandleRefObject.h"
#include "NiTransform.h"
#include "BSPointerHandle.h"
#include "NiObject.h"
#include <new>
#include <type_traits>
#include <utility>
#include "BSScrapArray.h"

// @f4 0x1403cd170
// BSTObjectArena<NiPointer<Actor>,BSTObjectArenaScrapAlloc,64>::Add<Actor *>   bstobjectarena.h:195
namespace f4m_1403cd180 {
// The reference-counted value that is installed.  src: reasoned name
struct RefValue
{
    void* m_pVtable;           // +0x00
    char pad08[0x20];
    volatile long m_refCount;  // +0x28
};

// The owner of the slot.  src: reasoned name
struct SlotOwner
{
    char pad0[0x38];
    int m_iField38;  // +0x38
};

RefValue** BSTObjectArena_Reserve_4(SlotOwner* aOwner, RefValue* aValue);

// Installs the value in the owner's slot.  src: reasoned name
int BSTObjectArena_Add_3(SlotOwner* self, RefValue* aValue)
{
    RefValue** slot = BSTObjectArena_Reserve_4(self, aValue);
    if (slot)
    {
        *slot = aValue;
        if (aValue)
            _InterlockedIncrement(&aValue->m_refCount);
    }
    return self->m_iField38 - 1;
}
}   // namespace f4m_1403cd180

// @f4 0x1403cd1b0
// BSTObjectArena<NiPointer<BSLeafAnimNode>,BSTObjectArenaScrapAlloc,32>::Add<BSLeafAnimNode *>   bstobjectarena.h:195
namespace f4m_1403cd1c0 {
extern "C" void* BSTObjectArena_Reserve_5(void* self);

struct FUN_14029e400_Struct {
    uint8_t unk00[0x38];
    uint32_t unk38;
};

struct FUN_14029e400_Ref {
    void* unk00;
    volatile long refCount;
};

extern "C" uint32_t BSTObjectArena_Add_2(FUN_14029e400_Struct* self, void* value)
{
    void** slot = reinterpret_cast<void**>(BSTObjectArena_Reserve_5(self));
    if (slot != nullptr) {
        *slot = value;
        if (value != nullptr) {
            _InterlockedIncrement(&reinterpret_cast<FUN_14029e400_Ref*>(value)->refCount);
        }
    }
    return self->unk38 - 1;
}
}   // namespace f4m_1403cd1c0

// @f4 0x1403cd1f0
// BSTObjectArena<NiPointer<BSTriShape>,BSTObjectArenaScrapAlloc,32>::Add<BSTriShape *>   bstobjectarena.h:195
namespace f4m_1403cd200 {
extern "C" void* BSTObjectArena_Reserve_2(void* self);

struct FUN_14029e400_Struct {
    uint8_t unk00[0x38];
    uint32_t unk38;
};

struct FUN_14029e400_Ref {
    void* unk00;
    volatile long refCount;
};

extern "C" uint32_t BSTObjectArena_Add_4(FUN_14029e400_Struct* self, void* value)
{
    void** slot = reinterpret_cast<void**>(BSTObjectArena_Reserve_2(self));
    if (slot != nullptr) {
        *slot = value;
        if (value != nullptr) {
            _InterlockedIncrement(&reinterpret_cast<FUN_14029e400_Ref*>(value)->refCount);
        }
    }
    return self->unk38 - 1;
}
}   // namespace f4m_1403cd200

// @f4 0x1403cd230
// BSTArray<NiPointer<NiNode>,BSTArrayHeapAllocator>::Add<NiNode *>   bstarray.inl:629
namespace f4m_1403cd240 {
struct RefCounted {
    void* field_00;
    unsigned int refCount;
};

struct RefPointer {
    RefPointer(RefCounted* source) : object(source)
    {
        if (object) {
            _InterlockedIncrement(reinterpret_cast<long*>(&object->refCount));
        }
    }
    RefCounted* object;
};

struct RefArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends a reference-counted pointer to an array, taking a reference, and returns its index.
unsigned int BSTArray_Add(RefArray* array, RefCounted* item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    unsigned int index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        new (&static_cast<RefPointer*>(array->allocator.data)[index]) RefPointer(item);
    }
    return index;
}
}   // namespace f4m_1403cd240

// @f4 0x1403cd2a0
// BSTObjectArena<NiPointer<TESObjectREFR>,BSTObjectArenaScrapAlloc,64>::Add<TESObjectREFR *>   bstobjectarena.h:195
namespace f4m_1403cd2b0 {
uint64_t BSTObjectArena_Reserve();
struct InterlockedWord4At28 {
    uint8_t precedingFields[40];
    volatile long value;
};

uint32_t BSTObjectArena_Add_5(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult161 = BSTObjectArena_Reserve();
    if (!(callResult161 == 0)) {
        *reinterpret_cast<uint64_t*>(callResult161) = arg2;
        if (!(arg2 == 0)) {
            _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At28*>(arg2)->value);
        }
    }
    const uint32_t value381 = *reinterpret_cast<const uint32_t*>(arg1 + 0x38);
    return (value381 - 1);
}
}   // namespace f4m_1403cd2b0

// @f4 0x1403cd2e0
// BSTArray<NiPointer<TESObjectREFR>,BSScrapArrayAllocator>::Add<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR,HandleManager> > >   bstarray.inl:629
namespace f4m_1403cd2f0 {
// addr: 0x140354cd0
// src: RTTI BSTArrayAllocatorFunctor<BSScrapArrayAllocator> vtable, reasoned from disassembly

class BSScrapArrayAllocator;

struct BSHandleRefObject140354cd0
{
    virtual void slot0();
    virtual void DeleteThis();
    unsigned int m_uiRefCount;  // 0x08
};

struct TESForm140354cd0
{
    virtual void slot0();
    unsigned char pad08[0x18];
};

struct Projectile140354cd0 : public TESForm140354cd0, public BSHandleRefObject140354cd0
{
};

struct ProjectileSmartPtr140354cd0
{
    Projectile140354cd0* m_pObject;
};

struct ProjectileArray140354cd0
{
    void* heap;                 // 0x00
    void* data;                 // 0x08
    uint32_t capacity;          // 0x10
    uint32_t pad14;             // 0x14
    BSTArrayBase base;          // 0x18
};

// BSTArray<NiPointer<Projectile>,BSScrapArrayAllocator>::Add<BSPointerHandleSmartPointer<...> >
uint32_t BSTArray_Add_2(ProjectileArray140354cd0* arr, ProjectileSmartPtr140354cd0* item)
{
    uint32_t capacity = arr->capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(reinterpret_cast<BSScrapArrayAllocator*>(arr));
    uint32_t index = arr->base.AddUninitialized(functor, capacity, 8);
    if (index != 0xffffffff)
    {
        Projectile140354cd0* tmp = item->m_pObject;
        if (tmp)
            _InterlockedIncrement(reinterpret_cast<long*>(&static_cast<BSHandleRefObject140354cd0*>(tmp)->m_uiRefCount));
        Projectile140354cd0** element = reinterpret_cast<Projectile140354cd0**>(arr->data) + index;
        if (element)
        {
            *element = tmp;
            if (tmp)
                _InterlockedIncrement(reinterpret_cast<long*>(&static_cast<BSHandleRefObject140354cd0*>(tmp)->m_uiRefCount));
            *element = tmp;
        }
        if (tmp)
        {
            BSHandleRefObject140354cd0* ref = tmp;
            if ((_InterlockedDecrement(reinterpret_cast<long*>(&ref->m_uiRefCount)) & 0x3ff) == 0)
                ref->DeleteThis();
        }
    }
    if (item->m_pObject)
    {
        BSHandleRefObject140354cd0* ref = item->m_pObject;
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&ref->m_uiRefCount)) & 0x3ff) == 0)
            ref->DeleteThis();
    }
    return index;
}
}   // namespace f4m_1403cd2f0

// @f4 0x1403cd470
// BSTArray<TESObjectREFR *,BSScrapArrayAllocator>::Add<NiPointer<TESObjectREFR> >   bstarray.inl:629
namespace f4m_1403cd480 {
struct RefCount_1403cd480 {
    void** methods;
    volatile long references;

    void Release() {
        if (((_InterlockedExchangeAdd(&references, -1) - 1) & 0x3ff) == 0) {
            typedef void (*Destroy)(void*);
            reinterpret_cast<Destroy>(methods[1])(this);
        }
    }
};

struct Ref_1403cd480 {
    char pad[0x20];
    RefCount_1403cd480 count;

    void AddRef() { _InterlockedIncrement(&count.references); }
    void Release() { count.Release(); }
};

class BSScrapArrayAllocator
{
public:
    void* heap;
    Ref_1403cd480** data;
    uint32_t capacity;
};

class ScrapArray_1403cd480 : public BSScrapArrayAllocator
{
public:
    BSTArrayBase base;
};

struct RefPtr_1403cd480 { Ref_1403cd480* p; };

uint32_t BSTArray_Add_3(ScrapArray_1403cd480* array, RefPtr_1403cd480* item)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
    uint32_t index = array->base.AddUninitialized(functor, capacity, sizeof(void*));
    if (index != 0xffffffff)
    {
        Ref_1403cd480* p = item->p;
        if (p)
            p->AddRef();
        Ref_1403cd480** slot = &array->data[index];
        if (slot)
            *slot = p;
        if (p)
            p->Release();
    }
    if (item->p)
        item->p->Release();
    return index;
}
}   // namespace f4m_1403cd480

// @f4 0x1403cd530
// BSTObjectArena<TESObjectREFR *,BSTObjectArenaScrapAlloc,32>::Add<NiPointer<TESObjectREFR> >   bstobjectarena.h:195
namespace f4m_1403cd540 {
extern "C" void* BSTObjectArena_Reserve_6(void* self);

struct Cls_1403cd540 {
    uint8_t unk00[0x38];
    uint32_t unk38;
};

struct RefCounted_1403cd540 {
    void* vtable;
    volatile long refCount;
};

extern "C" uint32_t BSTObjectArena_Add(Cls_1403cd540* self, void** out)
{
    void* rax = BSTObjectArena_Reserve_6(self);
    if (rax != nullptr) {
        *static_cast<void**>(rax) = *out;
    }
    uint32_t ebx = self->unk38 - 1;
    RefCounted_1403cd540* rcx = static_cast<RefCounted_1403cd540*>(*out);
    if (rcx != nullptr) {
        rcx = reinterpret_cast<RefCounted_1403cd540*>(reinterpret_cast<uint8_t*>(rcx) + 0x20);
        long edx = _InterlockedExchangeAdd(&rcx->refCount, -1);
        if (((edx - 1) & 0x3ff) == 0) {
            void** vt = static_cast<void**>(rcx->vtable);
            typedef void (*Fn)(RefCounted_1403cd540*);
            Fn fn = reinterpret_cast<Fn>(vt[1]);
            fn(rcx);
        }
    }
    return ebx;
}
}   // namespace f4m_1403cd540

// @f4 0x1403cd5f0
// BSCRC32::CRC<NiNode *>   bscrc32.h:107
namespace f4m_1403cd600 {
extern "C" {
void BSCRC32_GenerateCRC_2(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *value, seed);
    return hash;
}
}   // namespace f4m_1403cd600

// @f4 0x1403cd610
// BSCRC32::CRC<NiNode *>   bscrc32.h:96
namespace f4m_1403cd620 {
void BSCRC32_GenerateCRC_2(uint32_t*, uint64_t, uint32_t);

// Scales the value the source points at and returns the result.
uint32_t BSCRC32_CRC_2(uint64_t* source, uint32_t scale, uint32_t count)
{
    uint32_t value;
    BSCRC32_GenerateCRC_2(&value, *source, scale);
    return value;
}
}   // namespace f4m_1403cd620

// @f4 0x1403cd630
// BSCRC32::CRC<bhkPhysicsSystem *>   bscrc32.h:107
namespace f4m_1403cd640 {
extern "C" {
void BSCRC32_GenerateCRC_2(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC_3: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC_3(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *value, seed);
    return hash;
}
}   // namespace f4m_1403cd640

// @f4 0x1403cd650
// BSCRC32::CRC<bhkPhysicsSystem *>   bscrc32.h:96
namespace f4m_1403cd660 {
void BSCRC32_GenerateCRC_2(uint32_t*, uint64_t, uint32_t);

uint32_t BSCRC32_CRC_4(uint64_t* source, uint32_t scale, uint32_t count)
{
    uint32_t value;
    BSCRC32_GenerateCRC_2(&value, *source, scale);
    return value;
}
}   // namespace f4m_1403cd660

// @f4 0x1403cd670
// BSCRC32::CRC<BSTSmartPointer<BGSWaterCollisionManager::BGSWaterUpdateI,BSTSmartPointerIntrusiveRefCount> >   bscrc32.h:107
namespace f4m_1403cd680 {
extern "C" {
void BSCRC32_GenerateCRC_2(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC_5: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC_5(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *value, seed);
    return hash;
}
}   // namespace f4m_1403cd680

// @f4 0x1403cd690
// BSCRC32::CRC<BSTSmartPointer<BGSWaterCollisionManager::BGSWaterUpdateI,BSTSmartPointerIntrusiveRefCount> >   bscrc32.h:96
namespace f4m_1403cd6a0 {
void BSCRC32_GenerateCRC_2(uint32_t*, uint64_t, uint32_t);

uint32_t BSCRC32_CRC_6(uint64_t* source, uint32_t scale, uint32_t count)
{
    uint32_t value;
    BSCRC32_GenerateCRC_2(&value, *source, scale);
    return value;
}
}   // namespace f4m_1403cd6a0

// @f4 0x1403cdef0
// BSTScatterTableKernel<BSTScatterTableTraits<BSTSmartPointer<BGSWaterCollisionManager::BGSWaterUpdateI,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<BGSWaterCollisionManager::BGSWaterUpdateI,BSTSma   bstscattertable.h:606
namespace f4m_1403cdf00 {
struct RefObj_1403cdf00 {
    virtual ~RefObj_1403cdf00();
    volatile long refCount;
};

struct SmartPtr_1403cdf00 {
    RefObj_1403cdf00* ptr;
    __forceinline ~SmartPtr_1403cdf00() {
        RefObj_1403cdf00* p = ptr;
        if (p && (_InterlockedExchangeAdd(&p->refCount, -1) - 1) == 0) {
            delete p;
        }
    }
};

struct ScatterEntry_1403cdf00 {
    SmartPtr_1403cdf00 key;
    ScatterEntry_1403cdf00* next;
    __forceinline ~ScatterEntry_1403cdf00() { next = 0; }
};

struct AlwaysMatch_1403cdf00 {};

struct ScatterTable_1403cdf00 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1403cdf00* sentinel;
    bool ConditionalRemoveAt(ScatterEntry_1403cdf00* entries, uint32_t hash, const SmartPtr_1403cdf00* key, AlwaysMatch_1403cdf00* pred);
};

// src: PC_PDB_2019 0x1403cdf00
bool ScatterTable_1403cdf00::ConditionalRemoveAt(ScatterEntry_1403cdf00* entries, uint32_t hash, const SmartPtr_1403cdf00* key, AlwaysMatch_1403cdf00* pred) {
    bool removed = false;
    if (entries) {
        ScatterEntry_1403cdf00* cur = &entries[hash & (capacity - 1)];
        if (cur->next) {
            ScatterEntry_1403cdf00* prev = 0;
            do {
                if (cur->key.ptr == key->ptr) {
                    ScatterEntry_1403cdf00* next = cur->next;
                    removed = true;
                    if (next == sentinel) {
                        if (prev) prev->next = sentinel;
                        cur->~ScatterEntry_1403cdf00();
                    } else {
                        cur->~ScatterEntry_1403cdf00();
                        memcpy_s(cur, sizeof(ScatterEntry_1403cdf00), next, sizeof(ScatterEntry_1403cdf00));
                        next->next = 0;
                    }
                    ++freeCount;
                } else {
                    prev = cur;
                    cur = cur->next;
                }
            } while (!removed && cur != sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_1403cdf00

// @f4 0x1403ce0c0
// BSTArray<NiPoint3,BSScrapArrayAllocator>::ConstructItems<NiPoint3 const &>   bstarray.inl:1352
namespace f4m_1403ce0d0 {
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3(const NiPoint3& point) : x(point.x), y(point.y), z(point.z) {}
};

class ScrapHeap;
class BSScrapArrayAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* data;
    unsigned capacity;
};

template <class T, class A>
class BSTArray : public A, public BSTArrayBase {
    template <class P>
    void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0);
};

template <> template <>
// src: PC_PDB_2019 0x1403ce0d0
void BSTArray<NiPoint3, BSScrapArrayAllocator>::ConstructItems<const NiPoint3&>(unsigned aiStartIndex, unsigned aiCount, const NiPoint3& aP0)
{
    NiPoint3* next = static_cast<NiPoint3*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) NiPoint3(aP0);
}
}   // namespace f4m_1403ce0d0

// @f4 0x1403ce4d0
// Find<NiPointer<TESObjectREFR>,ArrayEqualFunctor<NiPointer<TESObjectREFR>,TESObjectREFR *>,BSTArrayHeapAllocator,TESObjectREFR *>   bstarrayalg.h:197
namespace f4m_1403ce4e0 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_f(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1403ce4e0

// @f4 0x1403d0310
// BSTScatterTableKernel<BSTScatterTableTraits<NiNode *,TESObjectREFR *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiNode *>,BSTScatterTableScrapAllocator<BSTScatterTableEntry<NiNod   bstscattertable.h:342
namespace f4m_1403d0320 {
struct Node {
    uint64_t key;
    uint64_t val;
    Node* next;
};

struct Map {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    Node* end;

    bool BSTScatterTableKernel_GetAt(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal);
};

bool Map::BSTScatterTableKernel_GetAt(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal) {
    Node* found = 0;
    if (buckets) {
        Node* nd = &buckets[(capacity - 1) & hash];
        if (nd && nd->next) {
            do {
                if (nd->key == *key) {
                    found = nd;
                    break;
                }
                nd = nd->next;
            } while (nd && nd != end);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *outVal = found->val;
    }
    return ok;
}
}   // namespace f4m_1403d0320

// @f4 0x1403d0380
// BSTScatterTableKernel<BSTScatterTableTraits<bhkPhysicsSystem *,bhkPhysicsSystem *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<bhkPhysicsSystem *>,BSTScatterTableScrapAllocator<BST   bstscattertable.h:342
namespace f4m_1403d0390 {
struct BucketNode {
    unsigned long long key;                   // +0x00
    unsigned long long value;                 // +0x08
    BucketNode* next;                         // +0x10
};

struct HashMapCtl {
    unsigned int f0;                          // +0x00
    unsigned int bucketCount;                 // +0x04
    unsigned int pad0;                        // +0x08
    unsigned int pad1;                        // +0x0c
    BucketNode* end;                          // +0x10
};

bool BSTScatterTableKernel_GetAt_2(HashMapCtl* map, BucketNode** table, unsigned int want,
                   const unsigned long long* keyp, unsigned long long* outValue)
{
    BucketNode* hit = NULL;
    if (table != NULL) {
        unsigned int m = map->bucketCount - 1;
        unsigned long long idx = (unsigned long long)(m & want);
        BucketNode* nd = (BucketNode*)((unsigned char*)table + idx * 3ULL * 8ULL);
        if (nd != NULL && nd->next != NULL) {
            unsigned long long key = *keyp;
            do {
                if (nd->key == key) {
                    hit = nd;
                    break;
                }
                nd = nd->next;
            } while (nd != NULL && nd != map->end);
        }
    }
    bool found = (hit != NULL);
    if (found) {
        *outValue = hit->value;
    }
    return found;
}
}   // namespace f4m_1403d0390

// @f4 0x1403d03f0
// BSTScatterTableKernel<BSTScatterTableTraits<BSGeometry *,NiPointer<BSFadeNode>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSGeometry *>,BSTScatterTableHeapAllocator<BSTScatterTab   bstscattertable.h:342
namespace f4m_1403d0400 {
struct Reference;

struct ReferenceVtable
{
    void (*destroy)(Reference* reference);
    void (*deleteThis)(Reference* reference);
};

struct Reference
{
    const ReferenceVtable* vtable;
    volatile long refCount;
};

struct ReferencePtr
{
    Reference* value;

    void Assign(Reference* next)
    {
        Reference* previous = value;
        if (previous != next)
        {
            if (next)
                _InterlockedIncrement(&next->refCount);
            value = next;
            if (previous && _InterlockedDecrement(&previous->refCount) == 0)
                previous->vtable->deleteThis(previous);
        }
    }
};

struct TableKey;
struct Entry
{
    const TableKey* key;
    ReferencePtr reference;
    Entry* next;
};

struct ReferenceTable
{
    uint32_t growthPolicy;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    Entry* chainEnd;

    const Entry* Find(Entry* entries, uint32_t hash, const TableKey* const& key) const
    {
        const Entry* found = 0;
        if (entries)
        {
            Entry* entry = entries + ((capacity - 1) & hash);
            if (entry && entry->next)
            {
                do
                {
                    if (entry->key == key)
                    {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != chainEnd);
            }
        }
        return found;
    }
};

bool BSTScatterTableKernel_GetAt_3(const ReferenceTable* table, Entry* entries, uint32_t hash,
                   const TableKey* const& key, ReferencePtr& output)
{
    const Entry* entry = table->Find(entries, hash, key);
    const bool found = entry ? true : false;
    if (found)
        output.Assign(entry->reference.value);
    return found;
}
}   // namespace f4m_1403d0400

// @f4 0x1403d0490
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,NiPointer<BSMultiBoundNode>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BS   bstscattertable.h:342
namespace f4m_1403d04a0 {
struct Object_1403d04a0 {
    virtual void unk00();
    virtual void unk08();

    uint32_t field08;
};

struct HashEntry_1403d04a0 {
    uint32_t key;             
    uint32_t unk04;           
    Object_1403d04a0* value;  
    HashEntry_1403d04a0* next;          
};

struct HashTable_1403d04a0 {
    uint32_t unk00;           
    uint32_t mask;            
    uint64_t field08;           
    HashEntry_1403d04a0* end;           
    uint64_t unk18;           
    HashEntry_1403d04a0* buckets;       
};

bool BSTScatterTableKernel_GetAt_4(HashTable_1403d04a0* table, HashEntry_1403d04a0* buckets, uint32_t hash, const uint32_t* key, Object_1403d04a0** out)
{
    HashEntry_1403d04a0* found = 0;
    if (buckets) {
        HashEntry_1403d04a0* entry = &buckets[(table->mask - 1) & hash];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry)
                    break;
            } while (entry != table->end);
        }
    }

    bool result = found != 0;
    if (result) {
        Object_1403d04a0* incoming = found->value;
        Object_1403d04a0* current = *out;
        if (current != incoming) {
            if (incoming)
                _InterlockedIncrement((long*)&incoming->field08);
            *out = incoming;
            if (current && _InterlockedDecrement((long*)&current->field08) == 0)
                current->unk08();
        }
    }

    return result;
}
}   // namespace f4m_1403d04a0

// @f4 0x1403d0530
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,NiPointer<NiNode>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEn   bstscattertable.h:342
namespace f4m_1403d0540 {
struct Object_1403d0540 {
    virtual void unk00();
    virtual void unk08();

    uint32_t field08;
};

struct HashEntry_1403d0540 {
    uint32_t key;             
    uint32_t unk04;           
    Object_1403d0540* value;  
    HashEntry_1403d0540* next;          
};

struct HashTable_1403d0540 {
    uint32_t unk00;           
    uint32_t mask;            
    uint64_t field08;           
    HashEntry_1403d0540* end;           
    uint64_t unk18;           
    HashEntry_1403d0540* buckets;       
};

bool BSTScatterTableKernel_GetAt_5(HashTable_1403d0540* table, HashEntry_1403d0540* buckets, uint32_t hash, const uint32_t* key, Object_1403d0540** out)
{
    HashEntry_1403d0540* found = 0;
    if (buckets) {
        HashEntry_1403d0540* entry = &buckets[(table->mask - 1) & hash];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry)
                    break;
            } while (entry != table->end);
        }
    }

    bool result = found != 0;
    if (result) {
        Object_1403d0540* incoming = found->value;
        Object_1403d0540* current = *out;
        if (current != incoming) {
            if (incoming)
                _InterlockedIncrement((long*)&incoming->field08);
            *out = incoming;
            if (current && _InterlockedDecrement((long*)&current->field08) == 0)
                current->unk08();
        }
    }

    return result;
}
}   // namespace f4m_1403d0540

// @f4 0x1403d0800
// TESForm::InitItemTT<BGSLightingTemplate,TESForm::DefaultFormIDResolver<BGSLightingTemplate> >   tesform.h:1165
#pragma push_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma push_macro("F4_FORM_REFERENCE_BGSLightingTemplate_DEFINED")
namespace f4m_1403d0810 {
class TESFile;
#ifndef F4_FORM_REFERENCE_BASE_DEFINED
#define F4_FORM_REFERENCE_BASE_DEFINED
template <class T>
union FormReference {
    uint32_t id;
    T* form;
};
#endif

#ifndef F4_FORM_REFERENCE_BGSLightingTemplate_DEFINED
#define F4_FORM_REFERENCE_BGSLightingTemplate_DEFINED
class BGSLightingTemplate : public TESForm {};
#endif

extern TESFile* TESForm_GetFile(TESForm* owner, int index);
extern void TESForm_AddCompileIndex(uint32_t& id, TESFile* file);
extern TESForm* TESForm_GetFormByNumericID(uint32_t id);

bool TESForm_InitItemTT(FormReference<BGSLightingTemplate>& reference, uint32_t& id, TESForm* owner)
{
    bool resolved = true;
    id = reference.id;
    if (id && owner) {
        TESForm_AddCompileIndex(id, TESForm_GetFile(owner, -1));
        TESForm* form = TESForm_GetFormByNumericID(id);
        reference.form = dynamic_cast<BGSLightingTemplate*>(form);
        resolved = reference.form != 0;
    }
    return resolved;
}
}   // namespace f4m_1403d0810
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_BGSLightingTemplate_DEFINED")

// @f4 0x1403d0fd0
// BSTScatterTableBase<BSTScatterTableTraits<BSMultiBoundNode *,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSMultiBoundN   bstscattertable.h:962
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_1403d0fe0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

void BSTScatterTableBase_KillTable(unsigned char* table, void (*destroy)(void* key, void* value), bool releaseStorage)
{
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    unsigned char*& entries = *reinterpret_cast<unsigned char**>(table + 32);
    if (entries) {
        unsigned char* entry = entries;
        for (uint32_t remaining = counts.capacity; remaining--; entry += 24) {
            void*& next = *reinterpret_cast<void**>(entry + 16);
            if (next) {
                destroy(entry, entry + 8);
                next = nullptr;
            }
        }
        if (releaseStorage) {
            unsigned char* storage = entries;
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(DAT_1438cc980, storage, false);
            counts.capacity = 0;
            entries = nullptr;
        }
    } else {
        counts.capacity = 0;
    }
    counts.freeCount = counts.capacity;
    counts.freeOffset = counts.capacity;
}
}   // namespace f4m_1403d0fe0
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x1403d1090
// BSTScatterTableBase<BSTScatterTableTraits<NiNode *,TESObjectREFR *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiNode *>,BSTScatterTableScrapAllocator<BSTScatterTableEntry<NiNode    bstscattertable.h:962
namespace f4m_1403d10a0 {
extern "C" void ScrapHeap_Deallocate(void* alloc, void* ptr);
struct Entry {
    uint64_t key;
    uint64_t val;
    Entry* next;
};
struct Map {
    uint32_t u0;
    uint32_t cap;
    uint32_t freeCount;
    uint32_t cursor;
    uint64_t u10;
    void* alloc;
    Entry* entries;
};
typedef void (*DestroyFn)(void*, void*);
void BSTScatterTableBase_KillTable_2(Map* m, DestroyFn fn, bool freeMem) {
    Entry* e = m->entries;
    if (e) {
        uint32_t n = m->cap;
        while (n) {
            --n;
            if (e->next) {
                fn(&e->key, &e->val);
                e->next = 0;
            }
            ++e;
        }
        if (freeMem) {
            ScrapHeap_Deallocate(m->alloc, m->entries);
            m->cap = 0;
            m->entries = 0;
        }
    } else {
        m->cap = 0;
    }
    m->freeCount = m->cap;
    m->cursor = m->cap;
}
}   // namespace f4m_1403d10a0

// @f4 0x1403d1130
// BSTScatterTableBase<BSTScatterTableTraits<bhkPhysicsSystem *,bhkPhysicsSystem *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<bhkPhysicsSystem *>,BSTScatterTableScrapAllocator<BSTSc   bstscattertable.h:962
namespace f4m_1403d1140 {
extern "C" void ScrapHeap_Deallocate(void* alloc, void* ptr);
struct Entry {
    uint64_t key;
    uint64_t val;
    Entry* next;
};
struct Map {
    uint32_t u0;
    uint32_t cap;
    uint32_t freeCount;
    uint32_t cursor;
    uint64_t u10;
    void* alloc;
    Entry* entries;
};
typedef void (*DestroyFn)(void*, void*);
void BSTScatterTableBase_KillTable_3(Map* m, DestroyFn fn, bool freeMem) {
    Entry* e = m->entries;
    if (e) {
        uint32_t n = m->cap;
        while (n) {
            --n;
            if (e->next) {
                fn(&e->key, &e->val);
                e->next = 0;
            }
            ++e;
        }
        if (freeMem) {
            ScrapHeap_Deallocate(m->alloc, m->entries);
            m->cap = 0;
            m->entries = 0;
        }
    } else {
        m->cap = 0;
    }
    m->freeCount = m->cap;
    m->cursor = m->cap;
}
}   // namespace f4m_1403d1140

// @f4 0x1403d11d0
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,NiNode *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObje   bstscattertable.h:962
namespace f4m_1403d11e0 {
struct Entry {
    uint32_t key;
    uint32_t field_04;
    uint64_t value;
    void* occupied;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t field_10;
    uint64_t field_18;
    Entry* entries;
};

extern char DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, bool flag);

// Visits every occupied entry with a callback, optionally releases the storage, and resets the counters.
void BSTScatterTableBase_KillTable_4(Table* table, void (*callback)(uint32_t* key, void* value), bool releaseStorage)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->occupied) {
                    uint32_t key = entry->key;
                    callback(&key, &entry->value);
                    entry->occupied = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (releaseStorage) {
            Entry* storage = table->entries;
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, storage, false);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace f4m_1403d11e0

// @f4 0x1403d1290
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,TESForm *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObj   bstscattertable.h:962
namespace f4m_1403d12a0 {
struct Entry {
    uint32_t key;
    uint32_t field_04;
    uint64_t value;
    void* occupied;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t field_10;
    uint64_t field_18;
    Entry* entries;
};

extern char DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, bool flag);

// Visits every occupied entry with a callback, optionally releases the storage, and resets the counters.
void BSTScatterTableBase_KillTable_5(Table* table, void (*callback)(uint32_t* key, void* value), bool releaseStorage)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->occupied) {
                    uint32_t key = entry->key;
                    callback(&key, &entry->value);
                    entry->occupied = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (releaseStorage) {
            Entry* storage = table->entries;
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, storage, false);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace f4m_1403d12a0

// @f4 0x1403d1350
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,NiPointer<BSMultiBoundNode>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPo   bstscattertable.h:962
namespace f4m_1403d1360 {
struct RefCounted_1403d1360
{
    virtual void unk00();
    virtual void unk08();
    long refCount;              
};

struct HashEntry_1403d1360
{
    uint32_t key;               
    uint32_t unk04;
    RefCounted_1403d1360* value; 
    RefCounted_1403d1360* unk10; 
};

struct HashTable_1403d1360
{
    int unk00;
    uint32_t count;      
    uint32_t limit;      
    uint32_t unk0C;      
    void* end;           
    int unk18;
    HashEntry_1403d1360* buckets;   
};

typedef void (*ReleaseEntryFn_1403d1360)(uint32_t* key, RefCounted_1403d1360** value);

extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void*, int*);
void MemoryManager_Deallocate(uint64_t*, void*, int);

void BSTScatterTableBase_KillTable_6(HashTable_1403d1360* table, ReleaseEntryFn_1403d1360 release, bool freeBuckets)
{
    HashEntry_1403d1360* entry = table->buckets;
    if (entry != 0)
    {
        uint32_t remaining = table->count;
        while (remaining != 0)
        {
            --remaining;
            if (entry->unk10 != 0)
            {
                uint32_t key = entry->key;
                release(&key, &entry->value);
                RefCounted_1403d1360* value = entry->value;
                entry->unk10 = 0;
                if (value != 0 && _InterlockedDecrement(&value->refCount) == 0)
                    value->unk08();
            }
            ++entry;
        }
        if (freeBuckets)
        {
            HashEntry_1403d1360* block = table->buckets;
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(reinterpret_cast<uint64_t*>(&DAT_1438cc980), &DAT_1438cce00);
            MemoryManager_Deallocate(reinterpret_cast<uint64_t*>(&DAT_1438cc980), block, 0);
            table->count = 0;
            table->buckets = 0;
        }
    }
    else
    {
        table->count = 0;
    }
    table->limit = table->count;
    table->unk0C = table->count;
}
}   // namespace f4m_1403d1360

// @f4 0x1403d1430
// BSTScatterTableBase<BSTScatterTableTraits<BSTSmartPointer<BGSWaterCollisionManager::BGSWaterUpdateI,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<BGSWaterCollisionManager::BGSWaterUpdateI,BSTSmart   bstscattertable.h:962
namespace f4m_1403d1440 {
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

// Returns the memory manager, initialising it on first use.
inline MemoryManager* GetMemoryManager() {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

class TableValue {
public:
    virtual ~TableValue();

    volatile long refCount;
};

struct TableEntry {
    TableValue* value;
    TableEntry* next;
};

typedef void (*EntryCallback)(TableEntry* entry, TableEntry* same);

struct ScatterTable {
    void BSTScatterTableBase_KillTable_7(EntryCallback callback, bool release);

    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t unk0c;
    uint64_t unk10;
    uint64_t unk18;
    TableEntry* entries;
};

// Clears every entry (optionally freeing the storage).
void ScatterTable::BSTScatterTableBase_KillTable_7(EntryCallback callback, bool release) {
    TableEntry* entry = entries;
    if (entry) {
        uint32_t remaining = capacity;
        while (remaining) {
            --remaining;
            if (entry->next) {
                callback(entry, entry);
                TableValue* value = entry->value;
                entry->next = 0;
                if (value && _InterlockedDecrement(&value->refCount) == 0) {
                    delete value;
                }
            }
            ++entry;
        }
        if (release) {
            TableEntry* block = entries;
            GetMemoryManager()->Deallocate(block, false);
            capacity = 0;
            entries = 0;
        }
    } else {
        capacity = 0;
    }
    uint32_t size = capacity;
    free = size;
    unk0c = size;
}
}   // namespace f4m_1403d1440

// @f4 0x1403d1540
// RemoveFirstEqual<NiPointer<TESObjectREFR>,ArrayEqualFunctor<NiPointer<TESObjectREFR>,TESObjectREFR *>,BSTArrayHeapAllocator,TESObjectREFR *>   bstarrayalg.h:409
namespace f4m_1403d1550 {
// Removes the first element equal to *item from a BSTArray of pointers; returns whether one was found.

struct PointerArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

void BSTArray_Remove(PointerArray* array, uint32_t index, uint32_t count);

bool RemoveFirstEqual_f(PointerArray* array, void* const* item)
{
    uint32_t found = 0xFFFFFFFF;
    uint32_t count = array->base.size;
    for (uint32_t i = 0; i < count && found == 0xFFFFFFFF; ++i) {
        if (static_cast<void**>(array->heap.data)[i] == *item) {
            found = i;
        }
    }
    if (found != 0xFFFFFFFF) {
        BSTArray_Remove(array, found, 1);
    }
    return found != 0xFFFFFFFF;
}
}   // namespace f4m_1403d1550

// @f4 0x1403d15b0
// RemoveFirstEqual<NiPointer<TESObjectREFR>,BSTArrayHeapAllocator,TESObjectREFR *>   bstarrayalg.h:417
namespace f4m_1403d15c0 {
// Removes the first element equal to *item from a BSTArray of pointers; returns whether one was found.

struct PointerArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

void BSTArray_Remove(PointerArray* array, uint32_t index, uint32_t count);

bool RemoveFirstEqual_2(PointerArray* array, void* const* item)
{
    uint32_t found = 0xFFFFFFFF;
    uint32_t count = array->base.size;
    for (uint32_t i = 0; i < count && found == 0xFFFFFFFF; ++i) {
        if (static_cast<void**>(array->heap.data)[i] == *item) {
            found = i;
        }
    }
    if (found != 0xFFFFFFFF) {
        BSTArray_Remove(array, found, 1);
    }
    return found != 0xFFFFFFFF;
}
}   // namespace f4m_1403d15c0

// @f4 0x1403d16c0
// BSTBTreePolicy<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTScrapSet<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandl   bstbtree.h:966
namespace f4m_1403d16d0 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev
// permuter: matched under flags: /O2 /GS- /MD /GR /fp:fast

// A node of a B-tree keyed by unsigned 32-bit hashes.
struct BTreeNode
{
    uint32_t keys[8];        // 0x00
    BTreeNode* children[9];  // 0x20
    uint32_t count;          // 0x68

    bool BSTBTreePolicy_Search_2(const uint32_t* key);
};

// Looks a key up in a B-tree, descending through the child at the lower bound.
bool BTreeNode::BSTBTreePolicy_Search_2(const uint32_t* key)
{
    BTreeNode* node = this;
    do
    {
        uint32_t count = node->count;
        uint32_t low = 0;
        uint32_t index = node->count;
        if (count != 0)
        {
            uint32_t target = *key;
            while (low < index)
            {
                uint32_t mid = (low + index) / 2;
                if (target <= node->keys[mid])
                    index = mid;
                else
                    low = mid + 1;
            }
            if (index < count && node->keys[index] == target)
                return true;
        }
        node = node->children[index];
    } while (node);
    return false;
}
}   // namespace f4m_1403d16d0

// @f4 0x1403d1750
// BSTScatterTableKernel<BSTScatterTableTraits<NiNode *,TESObjectREFR *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiNode *>,BSTScatterTableScrapAllocator<BSTScatterTableEntry<NiNod   bstscattertable.h:438
namespace f4m_1403d1760 {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
struct ScatterTableEntry {
    uint64_t           key;
    uint64_t           value;
    ScatterTableEntry* next;

    void Set(const uint64_t& newKey, const uint64_t& newValue, ScatterTableEntry* nextEntry) {
        key   = newKey;
        value = newValue;
        next  = nextEntry;
    }
};

struct BSTScatterTable;

extern "C" ScatterTableEntry* BSTScatterTableKernel_GetNewEntry(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               BSCRC32_GenerateCRC_2(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::BSTScatterTableKernel_SetAt(
    ScatterTableEntry* entries,
    uint32_t           hash,
    const uint64_t*    key,
    const uint64_t*    value) {
    bool result = false;
    if (entries) {
        ScatterTableEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterTableEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result     = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterTableEntry* freeEntry = BSTScatterTableKernel_GetNewEntry(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_2(&existingHash, entry->key, 0);
                    ScatterTableEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(
                            freeEntry,
                            sizeof(ScatterTableEntry),
                            entry,
                            sizeof(ScatterTableEntry));
                        home->next = freeEntry;
                        entry->Set(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1403d1760

// @f4 0x1403d18c0
// BSTScatterTableKernel<BSTScatterTableTraits<bhkPhysicsSystem *,bhkPhysicsSystem *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<bhkPhysicsSystem *>,BSTScatterTableScrapAllocator<BST   bstscattertable.h:438
namespace f4m_1403d18d0 {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
struct ScatterTableEntry {
    uint64_t           key;
    uint64_t           value;
    ScatterTableEntry* next;

    void Set(const uint64_t& newKey, const uint64_t& newValue, ScatterTableEntry* nextEntry) {
        key   = newKey;
        value = newValue;
        next  = nextEntry;
    }
};

struct BSTScatterTable;

extern "C" ScatterTableEntry* BSTScatterTableKernel_GetNewEntry_2(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               BSCRC32_GenerateCRC_2(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_2(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::BSTScatterTableKernel_SetAt_2(
    ScatterTableEntry* entries,
    uint32_t           hash,
    const uint64_t*    key,
    const uint64_t*    value) {
    bool result = false;
    if (entries) {
        ScatterTableEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterTableEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result     = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterTableEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_2(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_2(&existingHash, entry->key, 0);
                    ScatterTableEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(
                            freeEntry,
                            sizeof(ScatterTableEntry),
                            entry,
                            sizeof(ScatterTableEntry));
                        home->next = freeEntry;
                        entry->Set(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1403d18d0

// @f4 0x1403d1a30
// BSTScatterTableKernel<BSTScatterTableTraits<BSTSmartPointer<BGSWaterCollisionManager::BGSWaterUpdateI,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<BGSWaterCollisionManager::BGSWaterUpdateI,BSTSma   bstscattertable.h:438
namespace f4m_1403d1a40 {
namespace BSCRC32 {
void GenerateCRC(unsigned int& arCRC, unsigned __int64 auiKey, unsigned int auiSeed);
}

struct WaterUpdate {
    void* vftable;
    volatile long refCount;
};
struct WaterUpdatePtr {
    WaterUpdate* pPtr;
    WaterUpdatePtr(const WaterUpdatePtr& arOther) : pPtr(arOther.pPtr) {
        if (arOther.pPtr)
            _InterlockedIncrement(&arOther.pPtr->refCount);
    }
    WaterUpdatePtr& operator=(const WaterUpdatePtr& arOther) {
        pPtr = arOther.pPtr;
        if (arOther.pPtr)
            _InterlockedIncrement(&arOther.pPtr->refCount);
        return *this;
    }
};
struct HandleEntry {
    WaterUpdatePtr key;
    HandleEntry* next;
};
struct NoOpFunctor {};

class HandleKernel {
public:
    char pad00[4];
    unsigned int uiCapacity;
    unsigned int uiFreeCount;
    unsigned int uiFreeIndex;
    HandleEntry* pSentinel;

    HandleEntry* BSTScatterTableKernel_GetNewEntry_3(HandleEntry* apEntries);
    bool BSTScatterTableKernel_SetAt_3(HandleEntry* apTable, unsigned int auiHashValue, const WaterUpdatePtr& aKey, NoOpFunctor& arFunctor);
};

// src: PC_PDB_2019 0x1403d1a40
bool HandleKernel::BSTScatterTableKernel_SetAt_3(HandleEntry* apTable, unsigned int auiHashValue, const WaterUpdatePtr& aKey, NoOpFunctor&)
{
    bool bResult = false;
    if (apTable) {
        HandleEntry* pEntry = &apTable[auiHashValue & (uiCapacity - 1)];
        if (!pEntry->next) {
            HandleEntry* pSent = pSentinel;
            new (&pEntry->key) WaterUpdatePtr(aKey);
            pEntry->next = pSent;
            --uiFreeCount;
            bResult = true;
        } else {
            HandleEntry* pIter = pEntry;
            bool bFound = false;
            do {
                if (pIter->key.pPtr == aKey.pPtr) {
                    bFound = true;
                    break;
                }
                pIter = pIter->next;
            } while (pIter != pSentinel);
            if (bFound) {
                bResult = true;
            } else {
                HandleEntry* pFree = BSTScatterTableKernel_GetNewEntry_3(apTable);
                if (pFree) {
                    unsigned int uiHash;
                    BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(pEntry->key.pPtr), 0);
                    HandleEntry* pHome = &apTable[uiHash & (uiCapacity - 1)];
                    if (pEntry == pHome) {
                        HandleEntry* pNext = pEntry->next;
                        new (&pFree->key) WaterUpdatePtr(aKey);
                        pFree->next = pNext;
                        pEntry->next = pFree;
                    } else {
                        HandleEntry* pPrev = pHome;
                        while (pPrev->next != pEntry)
                            pPrev = pPrev->next;
                        memcpy_s(pFree, sizeof(HandleEntry), pEntry, sizeof(HandleEntry));
                        pPrev->next = pFree;
                        HandleEntry* pSent = pSentinel;
                        new (&pEntry->key) WaterUpdatePtr(aKey);
                                    pEntry->next = pSent;
                    }
                    bResult = true;
                }
            }
        }
    }
    return bResult;
}
}   // namespace f4m_1403d1a40

// @f4 0x1403d1bb0
// BSTBTreePolicy<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTScrapSet<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandl   bstbtree.h:251
namespace f4m_1403d1bc0 {
struct Arg;
void BSTBTreePolicy_InsertEntryAtRoot_2(Arg* a, Arg* b, Arg* c, Arg* d, bool flag);

// Forwards the call with the flag off.
void BSTBTreePolicy_SetAtImpl_3(Arg* a, Arg* b, Arg* c, Arg* d)
{
    BSTBTreePolicy_InsertEntryAtRoot_2(a, b, c, d, false);
}
}   // namespace f4m_1403d1bc0

// @f4 0x1403d1bd0
// BSTScatterTableBase<BSTScatterTableTraits<NiNode *,TESObjectREFR *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiNode *>,BSTScatterTableScrapAllocator<BSTScatterTableEntry<NiNode    bstscattertable.h:1058
namespace f4m_1403d1be0 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash(ScatterTable* table);
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash(table);
    }
}
}   // namespace f4m_1403d1be0

// @f4 0x1403d1c60
// BSTScatterTableBase<BSTScatterTableTraits<bhkPhysicsSystem *,bhkPhysicsSystem *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<bhkPhysicsSystem *>,BSTScatterTableScrapAllocator<BSTSc   bstscattertable.h:1058
namespace f4m_1403d1c70 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_2(ScatterTable* table);
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_2(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_2(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_2(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_2(table);
    }
}
}   // namespace f4m_1403d1c70

// @f4 0x1403d1cf0
// BSTScatterTableBase<BSTScatterTableTraits<BSTSmartPointer<BGSWaterCollisionManager::BGSWaterUpdateI,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<BGSWaterCollisionManager::BGSWaterUpdateI,BSTSmart   bstscattertable.h:1058
namespace f4m_1403d1d00 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_3(ScatterTable* table);
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_3(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_3(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_3(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_3(table);
    }
}
}   // namespace f4m_1403d1d00

// @f4 0x1403d2640
// BSScrapArray<Actor *>::BSScrapArray<Actor *>   bsscraparray.inl:23
namespace f4m_1403d2650 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls1403d2650 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls1403d2650* BSScrapArray_ctor();
};

extern void BSTArrayBase_ctor(void*);

Cls1403d2650* Cls1403d2650::BSScrapArray_ctor()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace f4m_1403d2650

// @f4 0x1403d2670
// BSScrapArray<BSTTuple<NiPointer<bhkNPCollisionObjectBase>,unsigned int> >::BSScrapArray<BSTTuple<NiPointer<bhkNPCollisionObjectBase>,unsigned int> >   bsscraparray.inl:23
namespace f4m_1403d2680 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls1403d2680 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls1403d2680* BSScrapArray_ctor_2();
};

extern void BSTArrayBase_ctor(void*);

Cls1403d2680* Cls1403d2680::BSScrapArray_ctor_2()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace f4m_1403d2680

// @f4 0x1403d26f0
// BSTArray<Actor *,BSScrapArrayAllocator>::BSTArray<Actor *,BSScrapArrayAllocator>   bstarray.inl:43
namespace f4m_1403d2700 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls1403d2700 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls1403d2700* BSTArray_ctor();
};

extern void BSTArrayBase_ctor(void*);

Cls1403d2700* Cls1403d2700::BSTArray_ctor()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace f4m_1403d2700

// @f4 0x1403d2720
// BSTArray<BSTTuple<NiPointer<bhkNPCollisionObjectBase>,unsigned int>,BSScrapArrayAllocator>::BSTArray<BSTTuple<NiPointer<bhkNPCollisionObjectBase>,unsigned int>,BSScrapArrayAllocator>   bstarray.inl:43
namespace f4m_1403d2730 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls1403d2730 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls1403d2730* BSTArray_ctor_2();
};

extern void BSTArrayBase_ctor(void*);

Cls1403d2730* Cls1403d2730::BSTArray_ctor_2()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace f4m_1403d2730

// @f4 0x1403d2750
// BSTArray<CELLJobs::AnimatedRefJobData,BSTArrayHeapAllocator>::BSTArray<CELLJobs::AnimatedRefJobData,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1403d2760 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_3(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_1403d2760

// @f4 0x1403d2770
// BSTArray<LOADED_CELL_DATA::AnimatedRefObject,BSTArrayHeapAllocator>::BSTArray<LOADED_CELL_DATA::AnimatedRefObject,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1403d2780 {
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
}   // namespace f4m_1403d2780

// @f4 0x1403d27c0
// BSTArray<NiPointer<NiNode>,BSTArrayHeapAllocator>::BSTArray<NiPointer<NiNode>,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1403d27d0 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_6(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_1403d27d0

// @f4 0x1403d27e0
// BSTArray<NiPointer<TESObjectREFR>,BSTArrayHeapAllocator>::BSTArray<NiPointer<TESObjectREFR>,BSTArrayHeapAllocator>   bstarray.inl:56
namespace f4m_1403d27f0 {
// One element of the pointer array: a single word.  src: reasoned name
struct PointerEntry
{
    void* value;
};

// BSTArray<PointerEntry, BSTArrayHeapAllocator>
struct PointerEntryArray : BSTArrayHeapAllocator
{
    BSTArrayBase count;
};

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* count);
bool BSTArrayBase_InitialReserve(BSTArrayBase* count, BSTArrayBase::IAllocatorFunctor* reserve,
                   uint32_t capacity, uint32_t elementSize);

// Builds an empty array of pointers with room for capacity elements.
PointerEntryArray* BSTArray_ctor_7(PointerEntryArray* array, uint32_t capacity)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor(&array->count);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(array);
    BSTArrayBase_InitialReserve(&array->count, &reserve, capacity, sizeof(PointerEntry));
    return array;
}
}   // namespace f4m_1403d27f0

// @f4 0x1403d2840
// BSTArray<NiPointer<TESObjectREFR>,BSTArrayHeapAllocator>::BSTArray<NiPointer<TESObjectREFR>,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1403d2850 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_8(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_1403d2850

// @f4 0x1403d2940
// BSTBTree<unsigned int,unsigned int,BSTScrapSet<unsigned int>::Entry,BSTObjectArenaScrapAlloc,128,0>::BSTBTree<unsigned int,unsigned int,BSTScrapSet<unsigned int>::Entry,BSTObjectArenaScrapAlloc,128,0>   bstbtree.h:1214
namespace f4m_1403d2950 {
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
}   // namespace f4m_1403d2950

// @f4 0x1403d29f0
// BSTBTreePolicy<unsigned int,unsigned int,BSTScrapSet<unsigned int>::Entry,BSTObjectArenaScrapAlloc,128,0>::BSTBTreePolicy<unsigned int,unsigned int,BSTScrapSet<unsigned int>::Entry,BSTObjectArenaScrap   bstbtree.h:227
namespace f4m_1403d2a00 {
struct ScrapHeap;

struct PoolBlock
{
    PoolBlock*& Next()
    {
        const size_t nextOffset = 0x20;
        return *reinterpret_cast<PoolBlock**>(
            reinterpret_cast<char*>(this) + nextOffset);
    }

    uint32_t& UsedCount()
    {
        const size_t usedCountOffset = 0x68;
        return *reinterpret_cast<uint32_t*>(
            reinterpret_cast<char*>(this) + usedCountOffset);
    }
};

struct BlockPool
{
    ScrapHeap* heap;
    uint32_t count;
    uint32_t blockCapacity;
    PoolBlock* firstBlock;
    PoolBlock* spareBlock;
};

void BSTObjectArenaScrapAllocBase_ctor(BlockPool* pool);
PoolBlock* BSTObjectArenaScrapAlloc_Allocate(BlockPool* pool, uint32_t bytes);

BlockPool* BSTBTreePolicy_ctor(BlockPool* pool)
{
    BSTObjectArenaScrapAllocBase_ctor(pool);
    pool->blockCapacity = 8;
    pool->count = 0;
    pool->firstBlock = 0;
    pool->spareBlock = 0;
    const uint32_t blockSize = 128;
    PoolBlock* block = BSTObjectArenaScrapAlloc_Allocate(pool, blockSize);
    block->UsedCount() = 0;
    block->Next() = 0;
    pool->firstBlock = block;
    return pool;
}
}   // namespace f4m_1403d2a00

// @f4 0x1403d2b20
// BSTDefaultScrapScatterTable<NiNode *,TESObjectREFR *>::BSTDefaultScrapScatterTable<NiNode *,TESObjectREFR *>   bstscraphashmap.h:63
namespace f4m_1403d2b30 {
void BSTScatterTableBase_ctor(void* apThis);

void* BSTDefaultScrapScatterTable_ctor(void* apThis)
{
	BSTScatterTableBase_ctor(apThis);
	return apThis;
}
}   // namespace f4m_1403d2b30

// @f4 0x1403d2b40
// BSTDefaultScrapScatterTable<bhkPhysicsSystem *,bhkPhysicsSystem *>::BSTDefaultScrapScatterTable<bhkPhysicsSystem *,bhkPhysicsSystem *>   bstscraphashmap.h:61
namespace f4m_1403d2b50 {
extern const char DAT_1436e9e14[];
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void MemoryManager_UpdateInitState(char* storage, int* flag);
uint64_t MemoryManager_GetThreadScrapHeap(char* storage);

struct Handle {
    uint64_t value;
    uint64_t extra;
};

struct Entry {
    int field_00;
    uint32_t field_04;
    uint32_t field_08;
    uint32_t field_0c;
    const void* field_10;
    Handle handle;
};

Entry* BSTDefaultScrapScatterTable_ctor_2(Entry* entry)
{
    entry->field_10 = DAT_1436e9e14;
    entry->field_04 = 0;
    entry->field_08 = 0;
    entry->field_0c = 0;
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    Handle handle = {MemoryManager_GetThreadScrapHeap(DAT_1438cc980), 0};
    entry->handle = handle;
    return entry;
}
}   // namespace f4m_1403d2b50

// @f4 0x1403d2c30
// BSTHashMapBase<BSTHashMapTraits<unsigned int,unsigned int,BSTBTreePolicy<unsigned int,unsigned int,BSTScrapSet<unsigned int>::Entry,BSTObjectArenaScrapAlloc,128,0> > >::BSTHashMapBase<BSTHashMapTraits   bsthashmap.h:153
namespace f4m_1403d2c40 {
struct AllocNode {
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    int unk10;
    int unk14;
    int unk18;
    int unk1C;
    void* unk20;
    int unk28;
    int unk2C;
    int unk30;
    int unk34;
    int unk38;
    int unk3C;
    int unk40;
    int unk44;
    int unk48;
    int unk4C;
    int unk50;
    int unk54;
    int unk58;
    int unk5C;
    int unk60;
    int unk64;
    int unk68;
};

struct Target {
    void* unk00;
    int unk08;
    int unk0C;
    AllocNode* unk10;
    void* unk18;
};

void BSTObjectArenaScrapAllocBase_ctor(Target* p);
AllocNode* BSTObjectArenaScrapAlloc_Allocate(Target* p, uint32_t count);

Target* BSTHashMapBase_ctor(Target* p) {
    BSTObjectArenaScrapAllocBase_ctor(p);
    p->unk08 = 0;
    p->unk0C = 8;
    p->unk10 = 0;
    p->unk18 = 0;
    AllocNode* node = BSTObjectArenaScrapAlloc_Allocate(p, 0x80);
    node->unk68 = 0;
    node->unk20 = 0;
    p->unk10 = node;
    return p;
}
}   // namespace f4m_1403d2c40

// @f4 0x1403d2d00
// BSTHashMapBase<BSTHashMapTraits<NiNode *,TESObjectREFR *,BSTDefaultScrapScatterTable<NiNode *,TESObjectREFR *> > >::BSTHashMapBase<BSTHashMapTraits<NiNode *,TESObjectREFR *,BSTDefaultScrapScatterTable   bsthashmap.h:153
namespace f4m_1403d2d10 {
void BSTScatterTableBase_ctor(void*);

void* BSTHashMapBase_ctor_3(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor(ptr);
    return apArg1;
}
}   // namespace f4m_1403d2d10

// @f4 0x1403d2d20
// BSTHashMapBase<BSTHashMapTraits<bhkPhysicsSystem *,bhkPhysicsSystem *,BSTDefaultScrapScatterTable<bhkPhysicsSystem *,bhkPhysicsSystem *> > >::BSTHashMapBase<BSTHashMapTraits<bhkPhysicsSystem *,bhkPhys   bsthashmap.h:151
namespace f4m_1403d2d30 {
extern unsigned char DAT_1436e9e14[];
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

extern "C" void MemoryManager_UpdateInitState(void*, unsigned*);
extern "C" void* MemoryManager_GetThreadScrapHeap(void*);

struct TableTail
{
    void* pThreadScrapHeap;
    void* pTable;
};

struct PhysicsHashMap
{
    char m_gap0[0xc];
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    void* pTerminator;
    TableTail m_tail;

    PhysicsHashMap* BSTHashMapBase_ctor_4();
};

PhysicsHashMap* PhysicsHashMap::BSTHashMapBase_ctor_4()
{
    pTerminator = DAT_1436e9e14;
    uiSize = 0;
    uiFree = 0;
    uiLastFree = 0;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    TableTail tail = { MemoryManager_GetThreadScrapHeap(DAT_1438cc980), nullptr };
    m_tail = tail;
    return this;
}
}   // namespace f4m_1403d2d30

// @f4 0x1403d2ea0
// BSTObjectArena<NiPointer<Actor>,BSTObjectArenaScrapAlloc,64>::BSTObjectArena<NiPointer<Actor>,BSTObjectArenaScrapAlloc,64>   bstobjectarena.h:145
namespace f4m_1403d2eb0 {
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

void* BSTObjectArena_ctor_4(void* apArg1)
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
}   // namespace f4m_1403d2eb0

// @f4 0x1403d2ee0
// BSTObjectArena<NiPointer<BSLeafAnimNode>,BSTObjectArenaScrapAlloc,32>::BSTObjectArena<NiPointer<BSLeafAnimNode>,BSTObjectArenaScrapAlloc,32>   bstobjectarena.h:145
namespace f4m_1403d2ef0 {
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

void* BSTObjectArena_ctor_5(void* apArg1)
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
}   // namespace f4m_1403d2ef0

// @f4 0x1403d2f20
// BSTObjectArena<NiPointer<BSTriShape>,BSTObjectArenaScrapAlloc,32>::BSTObjectArena<NiPointer<BSTriShape>,BSTObjectArenaScrapAlloc,32>   bstobjectarena.h:145
namespace f4m_1403d2f30 {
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

void* BSTObjectArena_ctor_6(void* apArg1)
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
}   // namespace f4m_1403d2f30

// @f4 0x1403d2fa0
// BSTObjectArena<NiPointer<TESObjectREFR>,BSTObjectArenaScrapAlloc,64>::BSTObjectArena<NiPointer<TESObjectREFR>,BSTObjectArenaScrapAlloc,64>   bstobjectarena.h:145
namespace f4m_1403d2fb0 {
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

void* BSTObjectArena_ctor_8(void* apArg1)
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
}   // namespace f4m_1403d2fb0

// @f4 0x1403d30a0
// BSTScatterTableBase<BSTScatterTableTraits<NiNode *,TESObjectREFR *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiNode *>,BSTScatterTableScrapAllocator<BSTScatterTableEntry<NiNode    bstscattertable.h:1012
namespace f4m_1403d30b0 {
// The per-thread scrap heap.  src: RTTI (class key from GetThreadScrapHeap's mangled name)
class ScrapHeap
{
public:
	void* ScrapHeap_Allocate(size_t a_size, uint32_t a_alignment);  // allocates a block
};

// The engine's memory manager.  src: modding community (GetThreadScrapHeap is bound in the shared symbol map)
class MemoryManager
{
public:
	ScrapHeap* GetThreadScrapHeap();
};

extern MemoryManager DAT_1438cc980;  // the memory manager
extern int DAT_1438cce00;            // its initialisation state (2 once set up)
void MemoryManager_UpdateInitState(MemoryManager* a_manager, int* a_state);

// The memory manager, set up on first use.
inline MemoryManager& GetMemoryManager_1403d30b0()
{
	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	return DAT_1438cc980;
}

// The end-of-chain marker of a hash map's entries (filled with 0xDEADBEEF).
extern int DAT_1436e9e10;

// One entry of the hash map: key, value, next entry in its chain.
struct ScrapHashMapEntry_1403d30b0
{
	void* m_key;                               // 00
	void* m_value;                             // 08
	ScrapHashMapEntry_1403d30b0* m_next;       // 10
};

// A hash map whose entries live on the thread's scrap heap.
struct ScrapHashMap_1403d30b0
{
	uint32_t m_unk00;                          // 00
	uint32_t m_capacity;                       // 04
	uint32_t m_free;                           // 08
	uint32_t m_good;                           // 0C
	const void* m_sentinel;                    // 10
	ScrapHeap* m_allocator;                    // 18
	ScrapHashMapEntry_1403d30b0* m_entries;    // 20

	ScrapHashMap_1403d30b0* BSTScatterTableBase_ctor(uint32_t a_count);
};

// Sets the map up for a_count entries: the capacity is a_count rounded up to a power of two, the entries come from
// the thread's scrap heap with every chain link cleared; returns the map.
ScrapHashMap_1403d30b0* ScrapHashMap_1403d30b0::BSTScatterTableBase_ctor(uint32_t a_count)
{
	uint32_t capacity;
	if (a_count)
	{
		capacity = 1;
		int shifts = 31;
		while (capacity < a_count)
		{
			if (shifts-- == 0)
				break;
			capacity += capacity;
		}
	}
	else
		capacity = 0;
	m_capacity = capacity;
	m_free = capacity;
	m_good = capacity;
	m_sentinel = &DAT_1436e9e10;
	m_allocator = GetMemoryManager_1403d30b0().GetThreadScrapHeap();
	ScrapHashMapEntry_1403d30b0* entries = a_count ? static_cast<ScrapHashMapEntry_1403d30b0*>(m_allocator->ScrapHeap_Allocate(m_capacity * sizeof(ScrapHashMapEntry_1403d30b0), 16)) : 0;
	m_entries = entries;
	if (a_count && entries)
	{
		for (uint32_t count = m_capacity; count; --count, ++entries)
			entries->m_next = 0;
	}
	return this;
}
}   // namespace f4m_1403d30b0

// @f4 0x1403d3190
// BSTScatterTableBase<BSTScatterTableTraits<bhkPhysicsSystem *,bhkPhysicsSystem *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<bhkPhysicsSystem *>,BSTScatterTableScrapAllocator<BSTSc   bstscattertable.h:1004
namespace f4m_1403d31a0 {
extern const char DAT_1436e9e14[];
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void MemoryManager_UpdateInitState(char* storage, int* flag);
uint64_t MemoryManager_GetThreadScrapHeap(char* storage);

struct Handle {
    uint64_t value;
    uint64_t extra;
};

struct Entry {
    int field_00;
    uint32_t field_04;
    uint32_t field_08;
    uint32_t field_0c;
    const void* field_10;
    Handle handle;
};

Entry* BSTScatterTableBase_ctor_2(Entry* entry)
{
    entry->field_10 = DAT_1436e9e14;
    entry->field_04 = 0;
    entry->field_08 = 0;
    entry->field_0c = 0;
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    Handle handle = {MemoryManager_GetThreadScrapHeap(DAT_1438cc980), 0};
    entry->handle = handle;
    return entry;
}
}   // namespace f4m_1403d31a0

// @f4 0x1403d34b0
// BSTScatterTableScrapAllocator<BSTScatterTableEntry<NiNode *,TESObjectREFR *,BSTScatterTableDefaultKVStorage> >::BSTScatterTableScrapAllocator<BSTScatterTableEntry<NiNode *,TESObjectREFR *,BSTScatterTa   bstscraphashmap.h:32
namespace f4m_1403d34c0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* MemoryManager_GetThreadScrapHeap(void*);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScatterTableScrapAllocator_ctor(void* apArg1)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result = MemoryManager_GetThreadScrapHeap(DAT_1438cc980);
    *reinterpret_cast<void**>(apArg1) = result;
    return apArg1;
}
}   // namespace f4m_1403d34c0

// @f4 0x1403d34f0
// BSTScatterTableScrapAllocator<BSTScatterTableEntry<bhkPhysicsSystem *,bhkPhysicsSystem *,BSTScatterTableDefaultKVStorage> >::BSTScatterTableScrapAllocator<BSTScatterTableEntry<bhkPhysicsSystem *,bhkPh   bstscraphashmap.h:32
namespace f4m_1403d3500 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* MemoryManager_GetThreadScrapHeap(void*);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScatterTableScrapAllocator_ctor_2(void* apArg1)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result = MemoryManager_GetThreadScrapHeap(DAT_1438cc980);
    *reinterpret_cast<void**>(apArg1) = result;
    return apArg1;
}
}   // namespace f4m_1403d3500

// @f4 0x1403d3530
// BSTScrapHashMap<NiNode *,TESObjectREFR *>::BSTScrapHashMap<NiNode *,TESObjectREFR *>   bstscraphashmap.h:83
namespace f4m_1403d3540 {
void BSTScatterTableBase_ctor(void*);

void* BSTScrapHashMap_ctor(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor(ptr);
    return apArg1;
}
}   // namespace f4m_1403d3540

// @f4 0x1403d3550
// BSTScrapHashMap<bhkPhysicsSystem *,bhkPhysicsSystem *>::BSTScrapHashMap<bhkPhysicsSystem *,bhkPhysicsSystem *>   bstscraphashmap.h:81
namespace f4m_1403d3560 {
// The two handles the object takes from the database.
struct DatabaseHandles
{
    uint64_t handle;  // 0x00
    uint64_t unk08;   // 0x08
};

// The object under construction: a vtable word, counters and two handles.
struct InitObject
{
    uint32_t unk00;          // 0x00
    uint32_t unk04;          // 0x04
    uint32_t unk08;          // 0x08
    uint32_t unk0c;          // 0x0c
    uint32_t unk10;          // 0x10
    uint32_t unk14;          // 0x14
    void* vtable;            // 0x18
    DatabaseHandles handles; // 0x20
};

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern uint8_t DAT_1436e9e14;

void MemoryManager_UpdateInitState(void*, int*);
uint64_t MemoryManager_GetThreadScrapHeap(void*);

// Initializes the object and takes its database handle.
InitObject* BSTScrapHashMap_ctor_2(InitObject* self)
{
    self->vtable = &DAT_1436e9e14;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    DatabaseHandles handles;
    handles.handle = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace f4m_1403d3560

// @f4 0x1403d35b0
// BSTScrapSet<unsigned int>::BSTScrapSet<unsigned int>   bstscrapset.h:49
namespace f4m_1403d35c0 {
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
}   // namespace f4m_1403d35c0

// @f4 0x1403d36b0
// ConcreteFormFactory<TESObjectCELL,63>::ConcreteFormFactory<TESObjectCELL,63>   tesform.h:206
namespace f4m_1403d36c0 {
class TESForm;
class TESObjectCELL;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_RegisterFormFactory(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_UnregisterFormFactory(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void IFormFactory_dtor(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<TESObjectCELL, 63>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    IFormFactory_RegisterFormFactory(63, this);
}
}   // namespace f4m_1403d36c0

// @f4 0x1403d4000
// BSTArray<Actor *,BSScrapArrayAllocator>::~BSTArray<Actor *,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_1403d4010 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_dtor_3();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor_3()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_1403d4010

// @f4 0x1403d4030
// BSTArray<BSTTuple<NiPointer<bhkNPCollisionObjectBase>,unsigned int>,BSScrapArrayAllocator>::~BSTArray<BSTTuple<NiPointer<bhkNPCollisionObjectBase>,unsigned int>,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_1403d4040 {
// The base of the engine's reference-counted objects.  src: PC_PDB_2019 (class name)
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(&refCount);
        if (newRefCount == 0) {
            DeleteThis();
        }
    }

    long refCount;
};

// A counted reference to an object.  src: PC_PDB_2019 (class name)
template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        if (object) {
            object->DecRefCount();
        }
    }

    T* object;
};

// src: PC_PDB_2019 (class name)
class bhkNPCollisionObjectBase : public NiRefObject
{
};

// A pair of values.  src: PC_PDB_2019 (class name)
template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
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
// src: PC_PDB_2019 0x1403d4040
template <class T, class Allocator>
BSTArray<T, Allocator>::~BSTArray()
{
    Clear(true);
    BSTArrayBase_dtor(this);
}

template BSTArray<BSTTuple<NiPointer<bhkNPCollisionObjectBase>, uint32_t>, BSScrapArrayAllocator>::~BSTArray();
}   // namespace f4m_1403d4040

// @f4 0x1403d40a0
// BSTArray<CELLJobs::AnimatedRefJobData,BSTArrayHeapAllocator>::~BSTArray<CELLJobs::AnimatedRefJobData,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1403d40b0 {
struct RefBase_1403d40b0 {
    virtual void Delete0();
    virtual void Destroy();
    volatile long refCount;

    void DecRefCount() {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            Destroy();
        }
    }
};

struct Elem_1403d40b0 { RefBase_1403d40b0* obj; uint64_t unk08; uint64_t unk10; };

struct ScrapArr_1403d40b0 {
    Elem_1403d40b0* data;
    uint64_t cap;
    uint32_t size;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArrayHeapAllocator_dtor();
    void BSTArray_dtor_4();
};

void BSTArrayBase_dtor(uint32_t* pSize);

// src: reasoned name (clear refcounted scrap array and release allocator)
void ScrapArr_1403d40b0::BSTArray_dtor_4() {
    Elem_1403d40b0* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        BSTArrayHeapAllocator_Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(&size);
    BSTArrayHeapAllocator_dtor();
}
}   // namespace f4m_1403d40b0

// @f4 0x1403d4110
// BSTArray<LOADED_CELL_DATA::AnimatedRefObject,BSTArrayHeapAllocator>::~BSTArray<LOADED_CELL_DATA::AnimatedRefObject,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1403d4120 {
struct LOADED_CELL_DATA_AnimatedRefObject;  // LOADED_CELL_DATA::AnimatedRefObject
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<LOADED_CELL_DATA::AnimatedRefObject, BSTArrayHeapAllocator>
struct LOADED_CELL_DATA_AnimatedRefObjectArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_5();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void LOADED_CELL_DATA_AnimatedRefObjectArray::BSTArray_dtor_5()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_1403d4120

// @f4 0x1403d4180
// BSTArray<NiPointer<NiNode>,BSTArrayHeapAllocator>::~BSTArray<NiPointer<NiNode>,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1403d4190 {
struct RefBase_1403d4190 {
    virtual void Delete0();
    virtual void Destroy();
    volatile long refCount;

    void DecRefCount() {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            Destroy();
        }
    }
};

struct Elem_1403d4190 { RefBase_1403d4190* obj; };

struct ScrapArr_1403d4190 {
    Elem_1403d4190* data;
    uint64_t cap;
    uint32_t size;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArrayHeapAllocator_dtor();
    void BSTArray_dtor_7();
};

void BSTArrayBase_dtor(uint32_t* pSize);

// src: reasoned name (clear refcounted scrap array and release allocator)
void ScrapArr_1403d4190::BSTArray_dtor_7() {
    Elem_1403d4190* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        BSTArrayHeapAllocator_Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(&size);
    BSTArrayHeapAllocator_dtor();
}
}   // namespace f4m_1403d4190

// @f4 0x1403d41f0
// BSTArray<NiPointer<TESObjectREFR>,BSTArrayHeapAllocator>::~BSTArray<NiPointer<TESObjectREFR>,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1403d4200 {
struct HandleRefObject
{
    virtual ~HandleRefObject();
    virtual void DeleteThis();

    long packedRefCount;

    void Release()
    {
        if ((_InterlockedDecrement(&packedRefCount) & 0x3ff) == 0)
        {
            DeleteThis();
        }
    }
};

struct ObjectReference
{
    void* formVtable;
    void* formOwner;
    uint32_t formFlags;
    uint32_t formId;
    uint16_t formType;
    HandleRefObject handleRef;
};

struct ReferenceArray
{
    ObjectReference** entries;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t size;
};

void BSTArrayHeapAllocator_Deallocate(ReferenceArray* array);
void BSTArrayBase_dtor(uint32_t* size);
void BSTArrayHeapAllocator_dtor(ReferenceArray* array);

void BSTArray_dtor_8(ReferenceArray* array)
{
    ObjectReference** entry = array->entries;
    if (entry)
    {
        if (uint32_t count = array->size)
        {
            size_t remaining = count;
            do
            {
                ObjectReference* reference = *entry;
                if (reference)
                {
                    reference->handleRef.Release();
                }
                ++entry;
            } while (--remaining);
        }
        BSTArrayHeapAllocator_Deallocate(array);
        array->size = 0;
    }

    BSTArrayBase_dtor(&array->size);
    BSTArrayHeapAllocator_dtor(array);
}
}   // namespace f4m_1403d4200

// @f4 0x1403d44c0
// BSTObjectArena<bhkNPCollisionObject *,BSTObjectArenaScrapAlloc,64>::~BSTObjectArena<bhkNPCollisionObject *,BSTObjectArenaScrapAlloc,64>   bstobjectarena.h:149
namespace f4m_1403d44d0 {
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(void* q);

struct Page_1403d44d0 {
    uint64_t items[64];
    Page_1403d44d0* next;
};

struct ChunkQueue_1403d44d0 {
    uint64_t unk00;
    Page_1403d44d0* head;
    Page_1403d44d0** tailNext;
    Page_1403d44d0* tail;
    Page_1403d44d0* freeList;
    uint64_t* headPtr;
    uint64_t* curItem;
    uint32_t count;

    void PopFrontPage(Page_1403d44d0* cur, Page_1403d44d0* next) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        BSTObjectArenaScrapAlloc_Deallocate(this, cur);
        head = next;
    }

    ~ChunkQueue_1403d44d0();
};

// Drains remaining uint64 items and releases active and free-list pages.
// src: reasoned name
ChunkQueue_1403d44d0::~ChunkQueue_1403d44d0() {
    while (count != 0) {
        Page_1403d44d0* cur = head;
        ++curItem;
        if (curItem >= &cur->items[64]) {
            PopFrontPage(cur, cur->next);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    while (freeList != NULL) {
        Page_1403d44d0* next = freeList->next;
        BSTObjectArenaScrapAlloc_Deallocate(this, freeList);
        freeList = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace f4m_1403d44d0

// @f4 0x1403d4720
// BSTObjectArena<hknpBodyCinfo,BSTObjectArenaScrapAlignAlloc<16>,32>::~BSTObjectArena<hknpBodyCinfo,BSTObjectArenaScrapAlignAlloc<16>,32>   bstobjectarena.h:149
namespace f4m_1403d4730 {
// BSTObjectArena<hknpBodyCinfo,BSTObjectArenaScrapAlignAlloc<16>,32>::~BSTObjectArena  // src: PDB 1.10.155

extern "C" void hkStringPtr_dtor(void* aString);                    // hkStringPtr::~hkStringPtr // src: PDB 1.10.155
extern "C" void ScrapHeap_Deallocate(void* aHeap, void* aBlock);        // ScrapHeap::Deallocate // src: PDB 1.10.155
extern "C" void BSTObjectArenaScrapAllocBase_dtor(void* aArena);                     // BSTObjectArenaScrapAllocBase::~BSTObjectArenaScrapAllocBase // src: PDB 1.10.155

struct ArenaPage
{
    char cBuffer[0xC00];
    ArenaPage* pNext;
};

struct RefCountedObject
{
    void** pVTable;  // 0x00
    union {
        volatile long m_memSizeAndRefCount;  // 0x08
        struct {
            unsigned short m_refCount;  // 0x08
            unsigned short m_memSize;   // 0x0a
        };
    };
};

struct ArenaElement
{
    char _pad00[0x20];
    char m_stringPtr[8];  // hkStringPtr // src: PDB 1.10.155
    char _pad28[0x30];
    RefCountedObject* m_refObject;  // 0x58
};

struct BodyCinfoArena
{
    void* pScrapHeap;             // 0x00 BSTObjectArenaScrapAlignAlloc<16>
    ArenaPage* pHead;             // 0x08
    ArenaPage** ppTail;           // 0x10
    void* pCurr;                  // 0x18
    ArenaPage* pAvail;            // 0x20
    char* pCurrAddPos;            // 0x28
    char* pCurrHeadPos;           // 0x30
    unsigned int Size;            // 0x38

    void Deallocate(ArenaPage* page)
    {
        ScrapHeap_Deallocate(this->pScrapHeap, page);
    }
};

void BSTObjectArena_dtor_5(BodyCinfoArena* aArena)
{
    if (aArena->Size != 0)
    {
        ArenaPage** p_pHead = &aArena->pHead;
        do
        {
            ArenaElement* pElement = (ArenaElement*)aArena->pCurrHeadPos;
            RefCountedObject* pRefObject = pElement->m_refObject;
            if (pRefObject != nullptr && pRefObject->m_memSize != 0)
            {
                long previous;
                long updated;
                do
                {
                    previous = pRefObject->m_memSizeAndRefCount;
                    updated = previous ^ (((previous - 1) ^ previous) & 0xffff);
                } while (_InterlockedCompareExchange(&pRefObject->m_memSizeAndRefCount, updated, previous) != previous);
                if ((unsigned short)updated == 0)
                {
                    ((void(__fastcall**)(RefCountedObject*))pRefObject->pVTable)[3](pRefObject);
                }
            }
            pElement->m_refObject = nullptr;
            hkStringPtr_dtor(pElement->m_stringPtr);
            ArenaPage* v6 = *p_pHead;
            aArena->pCurrHeadPos += sizeof(ArenaElement);
            if (aArena->pCurrHeadPos >= (char*)&v6->pNext)
            {
                ArenaPage* pNextPage = v6->pNext;
                if (v6 == aArena->pCurr)
                {
                    aArena->pCurrAddPos = nullptr;
                    aArena->pCurrHeadPos = nullptr;
                    aArena->ppTail = p_pHead;
                    aArena->pCurr = nullptr;
                }
                else
                {
                    aArena->pCurrHeadPos = (char*)pNextPage;
                }
                aArena->Deallocate(v6);
                *p_pHead = pNextPage;
            }
        } while (--aArena->Size != 0);
    }

    ArenaPage** v9 = &aArena->pHead;
    while (aArena->pHead != nullptr)
    {
        ArenaPage* pNextPage = aArena->pHead->pNext;
        if (aArena->pHead == aArena->pCurr)
        {
            aArena->pCurrAddPos = nullptr;
            aArena->pCurrHeadPos = nullptr;
            aArena->ppTail = v9;
            aArena->pCurr = nullptr;
        }
        else
        {
            aArena->pCurrHeadPos = (char*)pNextPage;
        }
        aArena->Deallocate(aArena->pHead);
        aArena->pHead = pNextPage;
    }

    aArena->pCurr = nullptr;
    aArena->pCurrAddPos = nullptr;
    aArena->pCurrHeadPos = nullptr;
    aArena->ppTail = v9;
    if (aArena->pAvail != nullptr)
    {
        ArenaPage* pNext;
        do
        {
            pNext = aArena->pAvail->pNext;
            aArena->Deallocate(aArena->pAvail);
            aArena->pAvail = pNext;
        } while (aArena->pAvail != nullptr);
    }
    BSTObjectArenaScrapAllocBase_dtor(aArena);
}
}   // namespace f4m_1403d4730

// @f4 0x1403d48a0
// BSTObjectArena<NiPointer<Actor>,BSTObjectArenaScrapAlloc,64>::~BSTObjectArena<NiPointer<Actor>,BSTObjectArenaScrapAlloc,64>   bstobjectarena.h:149
namespace f4m_1403d48b0 {
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(void* q);

struct PadBase_1403d48b0 {
    virtual void Dummy() = 0;
    uint64_t pad[3];
};

struct RefBase_1403d48b0 {
    virtual void Unused() = 0;
    virtual void ReleaseThis() = 0;
    volatile long refCount;
};

struct RefObj_1403d48b0 : PadBase_1403d48b0, RefBase_1403d48b0 {
    uint32_t DecRef() {
        RefBase_1403d48b0* b = static_cast<RefBase_1403d48b0*>(this);
        uint32_t r = (uint32_t)_InterlockedDecrement(&b->refCount);
        if ((r & 0x3ff) == 0) {
            b->ReleaseThis();
        }
        return r;
    }
};

struct Item_1403d48b0 {
    RefObj_1403d48b0* ptr;

    ~Item_1403d48b0() {
        RefObj_1403d48b0* p = ptr;
        if (p) {
            p->DecRef();
        }
    }
};

struct Page_1403d48b0 {
    Item_1403d48b0 items[64];
    Page_1403d48b0* next;
};

struct ChunkQueue_1403d48b0 {
    uint64_t unk00;
    Page_1403d48b0* head;
    Page_1403d48b0** tailNext;
    Page_1403d48b0* tail;
    Page_1403d48b0* freeList;
    Item_1403d48b0* headPtr;
    Item_1403d48b0* curItem;
    uint32_t count;

    void PopFrontPage(Page_1403d48b0* cur, Page_1403d48b0* next) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        BSTObjectArenaScrapAlloc_Deallocate(this, cur);
        head = next;
    }

    ~ChunkQueue_1403d48b0();
};

// Releases queued 10-bit refcounted smart pointers and frees active and free-list pages.
// src: reasoned name
ChunkQueue_1403d48b0::~ChunkQueue_1403d48b0() {
    while (count != 0) {
        curItem->~Item_1403d48b0();
        Page_1403d48b0* cur = head;
        ++curItem;
        if (curItem >= &cur->items[64]) {
            PopFrontPage(cur, cur->next);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    while (freeList != NULL) {
        Page_1403d48b0* next = freeList->next;
        BSTObjectArenaScrapAlloc_Deallocate(this, freeList);
        freeList = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace f4m_1403d48b0

// @f4 0x1403d49e0
// BSTObjectArena<NiPointer<BSLeafAnimNode>,BSTObjectArenaScrapAlloc,32>::~BSTObjectArena<NiPointer<BSLeafAnimNode>,BSTObjectArenaScrapAlloc,32>   bstobjectarena.h:149
namespace f4m_1403d49f0 {
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(void* q);

struct RefObj_1403d49f0 {
    virtual void Unused() {}
    virtual void ReleaseThis() = 0;
    long refCount;
    uint32_t DecRef() {
        uint32_t r = (uint32_t)_InterlockedDecrement(&refCount);
        if (r == 0) ReleaseThis();
        return r;
    }
};
struct SmartPtr_1403d49f0 {
    RefObj_1403d49f0* ptr;
    ~SmartPtr_1403d49f0() {
        if (ptr) ptr->DecRef();
    }
};
struct Page_1403d49f0 { SmartPtr_1403d49f0 items[32]; Page_1403d49f0* next; };
struct ChunkQueue_1403d49f0 {
    uint64_t unk00; Page_1403d49f0* head; Page_1403d49f0** tailNext; Page_1403d49f0* tail;
    Page_1403d49f0* freeList; SmartPtr_1403d49f0* headPtr; SmartPtr_1403d49f0* curItem; uint32_t count;
    void PopFront() {
        Page_1403d49f0* next = head->next;
        if (head == tail) { headPtr = NULL; curItem = NULL; tailNext = &head; tail = NULL; }
        else { curItem = next->items; }
        BSTObjectArenaScrapAlloc_Deallocate(this, head);
        head = next;
    }
    ~ChunkQueue_1403d49f0();
};

// Releases remaining smart pointers and frees active and free-list pages.
// src: reasoned name
ChunkQueue_1403d49f0::~ChunkQueue_1403d49f0() {
    while (count != 0) { curItem->~SmartPtr_1403d49f0(); ++curItem; if (curItem >= &head->items[32]) PopFront(); --count; }
    while (head != NULL) { PopFront(); }
    tail = NULL; headPtr = NULL; curItem = NULL; tailNext = &head;
    while (freeList != NULL) { Page_1403d49f0* next = freeList->next; BSTObjectArenaScrapAlloc_Deallocate(this, freeList); freeList = next; }
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace f4m_1403d49f0

// @f4 0x1403d4c40
// BSTObjectArena<NiPointer<TESObjectREFR>,BSTObjectArenaScrapAlloc,32>::~BSTObjectArena<NiPointer<TESObjectREFR>,BSTObjectArenaScrapAlloc,32>   bstobjectarena.h:149
namespace f4m_1403d4c50 {
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(void* q);

struct RefBase_1403d4c50 {
    virtual ~RefBase_1403d4c50();
    virtual void DeleteThis();
    volatile long refCount;

    void DecRef() {
        if ((_InterlockedDecrement(&refCount) & 0x3FF) == 0) {
            DeleteThis();
        }
    }
};

struct TargetObj_1403d4c50 {
    uint8_t pad[0x20];
    RefBase_1403d4c50 ref;
};

struct Item_1403d4c50 {
    TargetObj_1403d4c50* ptr;

    ~Item_1403d4c50() {
        TargetObj_1403d4c50* p = ptr;
        if (p) {
            p->ref.DecRef();
        }
    }
};

struct Page_1403d4c50 {
    Item_1403d4c50 items[32];
    Page_1403d4c50* next;
};

struct ChunkQueue_1403d4c50 {
    uint64_t unk00;
    Page_1403d4c50* head;
    Page_1403d4c50** tailNext;
    Page_1403d4c50* tail;
    Page_1403d4c50* freeList;
    Item_1403d4c50* headPtr;
    Item_1403d4c50* curItem;
    uint32_t count;

    void PopFrontPage(Page_1403d4c50* cur, Page_1403d4c50* next) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        BSTObjectArenaScrapAlloc_Deallocate(this, cur);
        head = next;
    }

    ~ChunkQueue_1403d4c50();
};

// Releases remaining handle-ref items and frees active and free-list pages.
// src: reasoned name
ChunkQueue_1403d4c50::~ChunkQueue_1403d4c50() {
    while (count != 0) {
        curItem->~Item_1403d4c50();
        Page_1403d4c50* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
            PopFrontPage(cur, cur->next);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    while (freeList != NULL) {
        Page_1403d4c50* next = freeList->next;
        BSTObjectArenaScrapAlloc_Deallocate(this, freeList);
        freeList = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace f4m_1403d4c50

// @f4 0x1403d4d80
// BSTObjectArena<NiPointer<TESObjectREFR>,BSTObjectArenaScrapAlloc,64>::~BSTObjectArena<NiPointer<TESObjectREFR>,BSTObjectArenaScrapAlloc,64>   bstobjectarena.h:149
namespace f4m_1403d4d90 {
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(void* q);

struct PadBase_1403d4d90 {
    virtual void Dummy() = 0;
    uint64_t pad[3];
};

struct RefBase_1403d4d90 {
    virtual void Unused() = 0;
    virtual void ReleaseThis() = 0;
    volatile long refCount;
};

struct RefObj_1403d4d90 : PadBase_1403d4d90, RefBase_1403d4d90 {
    uint32_t DecRef() {
        RefBase_1403d4d90* b = static_cast<RefBase_1403d4d90*>(this);
        uint32_t r = (uint32_t)_InterlockedDecrement(&b->refCount);
        if ((r & 0x3ff) == 0) {
            b->ReleaseThis();
        }
        return r;
    }
};

struct Item_1403d4d90 {
    RefObj_1403d4d90* ptr;

    ~Item_1403d4d90() {
        RefObj_1403d4d90* p = ptr;
        if (p) {
            p->DecRef();
        }
    }
};

struct Page_1403d4d90 {
    Item_1403d4d90 items[64];
    Page_1403d4d90* next;
};

struct ChunkQueue_1403d4d90 {
    uint64_t unk00;
    Page_1403d4d90* head;
    Page_1403d4d90** tailNext;
    Page_1403d4d90* tail;
    Page_1403d4d90* freeList;
    Item_1403d4d90* headPtr;
    Item_1403d4d90* curItem;
    uint32_t count;

    void PopFrontPage(Page_1403d4d90* cur, Page_1403d4d90* next) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        BSTObjectArenaScrapAlloc_Deallocate(this, cur);
        head = next;
    }

    ~ChunkQueue_1403d4d90();
};

// Releases queued 10-bit refcounted smart pointers and frees active and free-list pages.
// src: reasoned name
ChunkQueue_1403d4d90::~ChunkQueue_1403d4d90() {
    while (count != 0) {
        curItem->~Item_1403d4d90();
        Page_1403d4d90* cur = head;
        ++curItem;
        if (curItem >= &cur->items[64]) {
            PopFrontPage(cur, cur->next);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    while (freeList != NULL) {
        Page_1403d4d90* next = freeList->next;
        BSTObjectArenaScrapAlloc_Deallocate(this, freeList);
        freeList = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace f4m_1403d4d90

// @f4 0x1403d4f10
// BSTScatterTableBase<BSTScatterTableTraits<BSMultiBoundNode *,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSMultiBoundN   bstscattertable.h:1024
namespace f4m_1403d4f20 {
// BSTScatterTableBase_dtor: clears a hash map. Every occupied entry is destroyed and unlinked, the entry
// block goes back to the pool, and the map is left empty.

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

struct MapEntry
{
    void* key;
    void* value;
    MapEntry* next;
};

void BSTScatterTableKernel_NoOpFunctor_2(MapEntry* a_entry, void** a_value);

struct EntryMap
{
    unsigned int unk00;
    unsigned int capacity;
    unsigned int free;
    unsigned int good;
    void* sentinel;
    void* unk18;
    MapEntry* entries;
};

void BSTScatterTableBase_dtor(EntryMap* a_map)
{
    MapEntry* entry = a_map->entries;
    if (entry) {
        unsigned int remaining = a_map->capacity;
        while (remaining) {
            --remaining;
            if (entry->next) {
                BSTScatterTableKernel_NoOpFunctor_2(entry, &entry->value);
                entry->next = 0;
            }
            ++entry;
        }
        MapEntry* block = a_map->entries;
        if (DAT_1438cce00.state != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, block, 0);
        a_map->capacity = 0;
        a_map->free = 0;
        a_map->entries = 0;
        a_map->good = 0;
    } else {
        a_map->capacity = 0;
        a_map->free = 0;
        a_map->good = 0;
    }
}
}   // namespace f4m_1403d4f20

// @f4 0x1403d4fd0
// BSTScatterTableBase<BSTScatterTableTraits<NiNode *,TESObjectREFR *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiNode *>,BSTScatterTableScrapAllocator<BSTScatterTableEntry<NiNode    bstscattertable.h:1024
namespace f4m_1403d4fe0 {
struct Entry {
    void* field_00;
    void* field_08;
    void* field_10;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* allocator;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_3(void* entry, void* field);
void ScrapHeap_Deallocate(void* allocator, void* memory);

// Generic: releases the entries of a table and its storage, then clears the table.
void BSTScatterTableBase_dtor_2(Table* table)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->field_10) {
                    BSTScatterTableKernel_NoOpFunctor_3(entry, &entry->field_08);
                    entry->field_10 = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        ScrapHeap_Deallocate(table->allocator, table->entries);
        table->count = 0;
        table->field_08 = 0;
        table->entries = 0;
        table->field_0c = 0;
        return;
    }
    table->count = 0;
    table->field_08 = 0;
    table->field_0c = 0;
}
}   // namespace f4m_1403d4fe0

// @f4 0x1403d5070
// BSTScatterTableBase<BSTScatterTableTraits<bhkPhysicsSystem *,bhkPhysicsSystem *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<bhkPhysicsSystem *>,BSTScatterTableScrapAllocator<BSTSc   bstscattertable.h:1024
namespace f4m_1403d5080 {
struct Entry {
    void* field_00;
    void* field_08;
    void* field_10;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* allocator;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_4(void* entry, void* field);
void ScrapHeap_Deallocate(void* allocator, void* memory);

// Generic: releases the entries of a table and its storage, then clears the table.
void BSTScatterTableBase_dtor_3(Table* table)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->field_10) {
                    BSTScatterTableKernel_NoOpFunctor_4(entry, &entry->field_08);
                    entry->field_10 = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        ScrapHeap_Deallocate(table->allocator, table->entries);
        table->count = 0;
        table->field_08 = 0;
        table->entries = 0;
        table->field_0c = 0;
        return;
    }
    table->count = 0;
    table->field_08 = 0;
    table->field_0c = 0;
}
}   // namespace f4m_1403d5080

// @f4 0x1403d5110
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,NiNode *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObje   bstscattertable.h:1024
namespace f4m_1403d5120 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

inline void FreeAllocation(void* allocation)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, allocation, false);
}

struct EntryValue
{
    void* resource;
};

struct Entry
{
    uint32_t key;
    EntryValue value;
    Entry* next;
};

struct ScatterTable
{
    uint32_t allocationCount;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeSlotHint;
    Entry* chainEnd;
    void* allocator;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_5(const uint32_t* key, EntryValue* value);

void BSTScatterTableBase_dtor_4(ScatterTable* table)
{
    Entry* entry = table->entries;
    if (entry)
    {
        for (uint32_t remaining = table->capacity; remaining != 0; ++entry)
        {
            --remaining;
            if (entry->next)
            {
                const uint32_t key = entry->key;
                BSTScatterTableKernel_NoOpFunctor_5(&key, &entry->value);
                entry->next = 0;
            }
        }
        FreeAllocation(table->entries);
        table->capacity = 0;
        table->freeCount = 0;
        table->entries = 0;
        table->freeSlotHint = 0;
    }
    else
    {
        table->capacity = 0;
        table->freeCount = 0;
        table->freeSlotHint = 0;
    }
}
}   // namespace f4m_1403d5120

// @f4 0x1403d51e0
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,TESForm *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObj   bstscattertable.h:1024
namespace f4m_1403d51f0 {
struct Entry {
    uint32_t key;
    uint32_t field_04;
    uint64_t value;
    void* owned;
};

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint8_t field_10[0x10];
    Entry* entries;
};

extern char DAT_1438cc980;
extern int DAT_1438cce00;
void BSTScatterTableKernel_NoOpFunctor_6(uint32_t* key, uint64_t* value);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);
void MemoryManager_UpdateInitState(void* heap, void* flag);

// Releases the owned pointer of every entry, frees the entry block and resets the table.
void BSTScatterTableBase_dtor_5(EntryTable* table)
{
    Entry* entries = table->entries;
    if (entries) {
        uint32_t remaining = table->count;
        while (remaining != 0) {
            --remaining;
            if (entries->owned) {
                uint32_t key = entries->key;
                BSTScatterTableKernel_NoOpFunctor_6(&key, &entries->value);
                entries->owned = 0;
            }
            ++entries;
        }
        void* block = table->entries;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, 0);
        table->count = 0;
        table->field_08 = 0;
        table->entries = 0;
        table->field_0c = 0;
    } else {
        table->count = 0;
        table->field_08 = 0;
        table->field_0c = 0;
    }
}
}   // namespace f4m_1403d51f0

// @f4 0x1403d52b0
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,NiPointer<BSMultiBoundNode>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPo   bstscattertable.h:1024
namespace f4m_1403d52c0 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

inline void FreeAllocation(void* allocation)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, allocation, false);
}

struct Resource
{
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long referenceCount;
};

struct EntryValue
{
    Resource* resource;
};

struct Entry
{
    uint32_t key;
    EntryValue value;
    Entry* next;
};

struct ScatterTable
{
    uint32_t allocationCount;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeSlotHint;
    Entry* chainEnd;
    void* allocator;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_7(const uint32_t* key, EntryValue* value);

void BSTScatterTableBase_dtor_6(ScatterTable* table)
{
    Entry* entry = table->entries;
    if (entry)
    {
        for (uint32_t remaining = table->capacity; remaining != 0; ++entry)
        {
            --remaining;
            if (entry->next)
            {
                const uint32_t key = entry->key;
                BSTScatterTableKernel_NoOpFunctor_7(&key, &entry->value);
                Resource* resource = entry->value.resource;
                entry->next = 0;
                if (resource && _InterlockedDecrement(&resource->referenceCount) == 0)
                    resource->DeleteThis();
            }
        }
        FreeAllocation(table->entries);
        table->capacity = 0;
        table->freeCount = 0;
        table->entries = 0;
        table->freeSlotHint = 0;
    }
    else
    {
        table->capacity = 0;
        table->freeCount = 0;
        table->freeSlotHint = 0;
    }
}
}   // namespace f4m_1403d52c0

// @f4 0x1403d5380
// BSTScatterTableBase<BSTScatterTableTraits<BSTSmartPointer<BGSWaterCollisionManager::BGSWaterUpdateI,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<BGSWaterCollisionManager::BGSWaterUpdateI,BSTSmart   bstscattertable.h:1024
namespace f4m_1403d5390 {
struct RefObject_1403d5390
{
    virtual void unk00(int flags) = 0;
    long refCount;                             
};

struct Object_1403d5390
{
    RefObject_1403d5390* object;               
    Object_1403d5390* next;                     
};

struct Table_1403d5390
{
    uint32_t unk00;                            
    uint32_t count;                            
    uint32_t unk08;                            
    uint32_t unk0c;                            
    uint64_t unk10;                            
    uint64_t unk18;                            
    Object_1403d5390* buckets;                  
};

extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;

void BSTScatterTableKernel_NoOpFunctor(Object_1403d5390* entry, Object_1403d5390* context);
void MemoryManager_UpdateInitState(void*,int*);
void MemoryManager_Deallocate(uint64_t*,void*,int);

void BSTScatterTableBase_dtor_7(Table_1403d5390* table)
{
    Object_1403d5390* entry = table->buckets;
    if (entry != 0) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->next != 0) {
                    BSTScatterTableKernel_NoOpFunctor(entry, entry);
                    RefObject_1403d5390* object = entry->object;
                    entry->next = 0;
                    if (object != 0 && _InterlockedDecrement(&object->refCount) == 0)
                        object->unk00(1);
                }
                ++entry;
            } while (remaining != 0);
        }
        entry = table->buckets;
        if ((*reinterpret_cast<uint32_t*>(&DAT_1438cce00)) != 2)
            MemoryManager_UpdateInitState(reinterpret_cast<uint8_t*>(&DAT_1438cc980), (int*)(reinterpret_cast<uint32_t*>(&DAT_1438cce00)));
        MemoryManager_Deallocate((uint64_t*)(reinterpret_cast<uint8_t*>(&DAT_1438cc980)), entry, false);
        table->count = 0;
        table->unk08 = 0;
        table->buckets = 0;
        table->unk0c = 0;
    } else {
        table->count = 0;
        table->unk08 = 0;
        table->unk0c = 0;
    }
}
}   // namespace f4m_1403d5390

// @f4 0x1403d5700
// ConcreteFormFactory<TESObjectCELL,63>::~ConcreteFormFactory<TESObjectCELL,63>   tesform.h:207
namespace f4m_1403d5710 {
class TESForm;
class TESObjectCELL;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_RegisterFormFactory(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_UnregisterFormFactory(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void IFormFactory_dtor(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<TESObjectCELL, 63>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(63);
    IFormFactory_dtor(this);
}
}   // namespace f4m_1403d5710

// @f4 0x1403d5e10
// BSTSmartPointer<BGSWaterCollisionManager::AutoWater,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:175
namespace f4m_1403d5e20 {
// A reference-counted object with a virtual destructor; the count lives at +0x8.  src: modding community (BSIntrusiveRefCounted)
struct RefObject {
    virtual ~RefObject();
    volatile long refCount;
};

// A counted pointer.  src: modding community (BSTSmartPointer)
struct RefPtr {
    RefObject* object;

    RefPtr* BSTSmartPointer_op_assign_2(RefObject* other);
};

// Takes a reference to the new object and releases the old one.
RefPtr* RefPtr::BSTSmartPointer_op_assign_2(RefObject* other)
{
    RefObject* old = object;
    if (other != old) {
        if (other)
            _InterlockedIncrement(&other->refCount);
        object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }
    return this;
}
}   // namespace f4m_1403d5e20

// @f4 0x1403d5e50
// BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:194
namespace f4m_1403d5e60 {
struct Counted {
    uint32_t refCount;
};

struct Handle {
    Counted* pointer;
};

extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;

void BSPrecomputedVisibility_CellVisibilityData_dtor(Counted* object);
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

// Reference-counted handle assignment: shares the other handle's object and releases the old one.
Handle* BSTSmartPointer_op_assign(Handle* handle, Handle* other)
{
    Counted* incoming = other->pointer;
    Counted* previous = handle->pointer;
    if (incoming != previous) {
        if (incoming)
            _InterlockedIncrement(reinterpret_cast<long*>(&incoming->refCount));
        handle->pointer = incoming;
        if (previous && _InterlockedDecrement(reinterpret_cast<long*>(&previous->refCount)) == 0) {
            BSPrecomputedVisibility_CellVisibilityData_dtor(previous);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            DAT_1438cc980.Deallocate(previous, false);
        }
    }
    return handle;
}
}   // namespace f4m_1403d5e60

// @f4 0x1403d5f10
// NiPointer<BSPortalGraph>::operator=   nismartpointer.h:155
namespace f4m_1403d5f20 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_op_assign_2(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace f4m_1403d5f20

// @f4 0x1403d5f60
// BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSPrecomputedVisibility::BSVisDB::DBTr   bsresourceentrydb.h:353
namespace f4m_1403d5f70 {
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class R> class BSTSmartPointer {
public:
    T* pObject;
};

namespace BSPrecomputedVisibility {
    class CellVisibilityData;
    namespace BSVisDB {
        struct DBTraits {};
    }
}

namespace BSResource {
    struct EntryBase;

    template <class T, class A> class Entry {};

    template <class D> class EntryDB;

    template <class D, class DB> struct EntryDBTraits {
        struct CArgs {};
    };

    struct EntryDBBaseUtil {
        static bool ReleaseEntryAction(EntryBase* apEntry);
    };

    template <class T> class EntryQueue {
    public:
        void* pHead;
        void* pTail;
        uint32_t uiCount;
        void Push(T* apEntry);
    };

    template <class T, uint32_t N> class EntryBucketQueue {
    public:
        EntryQueue<T> Buckets[N];
        uint32_t uiStep;

        // Puts the entry in the bucket before the current step.
        void Push(T* apEntry) {
            const uint32_t& ruiPrev = uiStep + (N - 1);
            Buckets[ruiPrev & (N - 1)].Push(apEntry);
        }
    };

    template <class T, class DB> class RHandleType {
    public:
        T* pEntry;
        RHandleType& operator=(T* apRhs);
    };
}

typedef BSResource::EntryDB<BSPrecomputedVisibility::BSVisDB::DBTraits> VisDB;
typedef BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData, BSTSmartPointerIntrusiveRefCount>, BSResource::EntryDBTraits<BSPrecomputedVisibility::BSVisDB::DBTraits, VisDB>::CArgs> VisEntry;

namespace BSResource {
    template <> class EntryDB<BSPrecomputedVisibility::BSVisDB::DBTraits> {
    public:
        uint8_t unk000[0x2700];
        EntryBucketQueue<VisEntry, 32> ReleaseQueue;
    };
}

extern "C" VisDB* DAT_145975e20;

// src: PC_PDB_2019 0x1403d5f70
template <>
BSResource::RHandleType<VisEntry, VisDB>& BSResource::RHandleType<VisEntry, VisDB>::operator=(VisEntry* apRhs) {
    VisEntry* pOld = pEntry;
    if (apRhs != pOld) {
        pEntry = apRhs;
        if (pOld) {
            VisDB* pDB = DAT_145975e20;
            if (BSResource::EntryDBBaseUtil::ReleaseEntryAction((BSResource::EntryBase*)pOld))
                pDB->ReleaseQueue.Push(pOld);
        }
    }
    return *this;
}
}   // namespace f4m_1403d5f70

// @f4 0x1403d5fe0
// SettingT<GameSettingCollection>::operator=   setting.h:1058
namespace f4m_1403d5ff0 {
struct FloatHolder_1403d5ff0 {
    void* unk00;   
    float value;   
};

void SettingHandlerMap_SettingUpdated(FloatHolder_1403d5ff0* self);

FloatHolder_1403d5ff0* SettingT_op_assign(FloatHolder_1403d5ff0* self, float value)
{
    self->value = value;
    SettingHandlerMap_SettingUpdated(self);
    return self;
}
}   // namespace f4m_1403d5ff0

// @f4 0x1403d67e0
// TESForm::DefaultFormIDResolver<BGSLightingTemplate>::operator()   tesform.h:1147
namespace f4m_1403d67f0 {
// src: RTTI
class BGSLightingTemplate : public TESForm {
};

struct Context;
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Looks the form id up and returns it only if it is a BGSLightingTemplate.
BGSLightingTemplate* TESForm_DefaultFormIDResolver_op_call(Context* context, const uint32_t* formID)
{
    return dynamic_cast<BGSLightingTemplate*>(TESForm_GetFormByNumericID(*formID));
}
}   // namespace f4m_1403d67f0

// @f4 0x1403d6f70
// BSTEventSink<TESCellReadyToApplyDecalsEvent>::`scalar deleting destructor'
namespace f4m_1403d6f80 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c87340;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BSTEventSink_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c87340;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }

        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1403d6f80

// @f4 0x1403d6fc0
// BSTScatterTableEntry<BSMultiBoundNode *,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_1403d6fd0 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Deallocate  // src: modding community (Buffout 4 PDB)
    void MemoryManager_Deallocate(void* block, bool aligned);
};

extern MemoryManager g_1438cc980;  // the MemoryManager singleton
extern uint32_t g_1438cce00;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (g_1438cce00 != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&g_1438cc980), &g_1438cce00);
    }
    return g_1438cc980;
}

// BSTScatterTableEntry<BSMultiBoundNode*, BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>>: one slot of the hash table.
struct BSMultiBoundNodeBSPointerHandleTESObjectREFRBSUntypedPointerHandle215Entry {
    void* key;
    uint32_t value;
    BSMultiBoundNodeBSPointerHandleTESObjectREFRBSUntypedPointerHandle215Entry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    BSMultiBoundNodeBSPointerHandleTESObjectREFRBSUntypedPointerHandle215Entry* BSTScatterTableEntry_scalar_deleting_destructor(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
BSMultiBoundNodeBSPointerHandleTESObjectREFRBSUntypedPointerHandle215Entry* BSMultiBoundNodeBSPointerHandleTESObjectREFRBSUntypedPointerHandle215Entry::BSTScatterTableEntry_scalar_deleting_destructor(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().MemoryManager_Deallocate(this, false);
    }
    return this;
}
}   // namespace f4m_1403d6fd0

// @f4 0x1403d7010
// BSTScatterTableEntry<NiNode *,TESObjectREFR *,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_1403d7020 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Deallocate  // src: modding community (Buffout 4 PDB)
    void MemoryManager_Deallocate(void* block, bool aligned);
};

extern MemoryManager g_1438cc980;  // the MemoryManager singleton
extern uint32_t g_1438cce00;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (g_1438cce00 != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&g_1438cc980), &g_1438cce00);
    }
    return g_1438cc980;
}

// BSTScatterTableEntry<NiNode*, TESObjectREFR*>: one slot of the hash table.
struct NiNodeTESObjectREFREntry {
    void* key;
    void* value;
    NiNodeTESObjectREFREntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    NiNodeTESObjectREFREntry* BSTScatterTableEntry_scalar_deleting_destructor_2(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
NiNodeTESObjectREFREntry* NiNodeTESObjectREFREntry::BSTScatterTableEntry_scalar_deleting_destructor_2(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().MemoryManager_Deallocate(this, false);
    }
    return this;
}
}   // namespace f4m_1403d7020

// @f4 0x1403d7060
// BSTScatterTableEntry<bhkPhysicsSystem *,bhkPhysicsSystem *,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_1403d7070 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Deallocate  // src: modding community (Buffout 4 PDB)
    void MemoryManager_Deallocate(void* block, bool aligned);
};

extern MemoryManager g_1438cc980;  // the MemoryManager singleton
extern uint32_t g_1438cce00;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (g_1438cce00 != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&g_1438cc980), &g_1438cce00);
    }
    return g_1438cc980;
}

// BSTScatterTableEntry<bhkPhysicsSystem*, bhkPhysicsSystem*>: one slot of the hash table.
struct BhkPhysicsSystemBhkPhysicsSystemEntry {
    void* key;
    void* value;
    BhkPhysicsSystemBhkPhysicsSystemEntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    BhkPhysicsSystemBhkPhysicsSystemEntry* BSTScatterTableEntry_scalar_deleting_destructor_3(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
BhkPhysicsSystemBhkPhysicsSystemEntry* BhkPhysicsSystemBhkPhysicsSystemEntry::BSTScatterTableEntry_scalar_deleting_destructor_3(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().MemoryManager_Deallocate(this, false);
    }
    return this;
}
}   // namespace f4m_1403d7070

// @f4 0x1403d70b0
// BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,NiNode *,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_1403d70c0 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Deallocate  // src: modding community (Buffout 4 PDB)
    void MemoryManager_Deallocate(void* block, bool aligned);
};

extern MemoryManager g_1438cc980;  // the MemoryManager singleton
extern uint32_t g_1438cce00;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (g_1438cce00 != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&g_1438cc980), &g_1438cce00);
    }
    return g_1438cc980;
}

// BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>, NiNode*>: one slot of the hash table.
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiNodeEntry {
    uint32_t key;
    void* value;
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiNodeEntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiNodeEntry* BSTScatterTableEntry_scalar_deleting_destructor_4(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiNodeEntry* BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiNodeEntry::BSTScatterTableEntry_scalar_deleting_destructor_4(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().MemoryManager_Deallocate(this, false);
    }
    return this;
}
}   // namespace f4m_1403d70c0

// @f4 0x1403d7100
// BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,TESForm *,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_1403d7110 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Deallocate  // src: modding community (Buffout 4 PDB)
    void MemoryManager_Deallocate(void* block, bool aligned);
};

extern MemoryManager g_1438cc980;  // the MemoryManager singleton
extern uint32_t g_1438cce00;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (g_1438cce00 != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&g_1438cc980), &g_1438cce00);
    }
    return g_1438cc980;
}

// BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>, TESForm*>: one slot of the hash table.
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215TESFormEntry {
    uint32_t key;
    void* value;
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215TESFormEntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215TESFormEntry* BSTScatterTableEntry_scalar_deleting_destructor_5(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
BSPointerHandleTESObjectREFRBSUntypedPointerHandle215TESFormEntry* BSPointerHandleTESObjectREFRBSUntypedPointerHandle215TESFormEntry::BSTScatterTableEntry_scalar_deleting_destructor_5(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().MemoryManager_Deallocate(this, false);
    }
    return this;
}
}   // namespace f4m_1403d7110

// @f4 0x1403d7150
// BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,NiPointer<BSMultiBoundNode>,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_1403d7160 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_destructor_6(void** self, uint32_t flags) {
    self[2] = nullptr;
    void** ref = static_cast<void**>(self[1]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*);
        reinterpret_cast<ReleaseFn*>(ref[0])[1](ref);
    }
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1403d7160

// @f4 0x1403d71c0
// BSTScatterTableEntry<BSTSmartPointer<BGSWaterCollisionManager::BGSWaterUpdateI,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<BGSWaterCollisionManager::BGSWaterUpdateI,BSTSmartPointerIntrusiveRefCo
namespace f4m_1403d71d0 {
struct HeapManager;
extern HeapManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(HeapManager* heap, int* state);
void MemoryManager_Deallocate(HeapManager* heap, void* block, bool aligned);

// Reference-counted object released by the holder (deleting destructor in slot 0).
struct RefCountedObject {
    virtual ~RefCountedObject();

    long refCount;
};

// Holder of one counted reference and a second pointer that is cleared on destruction.
struct RefHolder {
    RefCountedObject* object;
    void* unk08;

    RefHolder* BSTScatterTableEntry_scalar_deleting_destructor_7(uint32_t flags);
};

// Scalar deleting destructor: clears the second pointer, drops the reference and frees the block when asked.
RefHolder* RefHolder::BSTScatterTableEntry_scalar_deleting_destructor_7(uint32_t flags)
{
    unk08 = 0;
    RefCountedObject* current = object;
    if (current && _InterlockedDecrement(&current->refCount) == 0)
        delete current;
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1403d71d0

// @f4 0x1403d7240
// BSTTuple<NiPointer<bhkNPCollisionObjectBase>,unsigned int>::`scalar deleting destructor'
#pragma push_macro("NI_REF_OBJECT_DECLARED")
namespace f4m_1403d7250 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef NI_REF_OBJECT_DECLARED
#define NI_REF_OBJECT_DECLARED
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long refCount;
};
#endif

NiRefObject** BSTTuple_scalar_deleting_destructor(NiRefObject** object, unsigned int flags)
{
    NiRefObject* referenced = *object;
    if (referenced && _InterlockedDecrement(&referenced->refCount) == 0) {
        referenced->DeleteThis();
    }
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1403d7250
#pragma pop_macro("NI_REF_OBJECT_DECLARED")

// @f4 0x1403d72b0
// ConcreteFormFactory<TESObjectCELL,63>::`scalar deleting destructor'
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_1403d72c0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class TESObjectCELL;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        IFormFactory_UnregisterFormFactory(FormType);
        IFormFactory_dtor(this);
    }
};
#endif

ConcreteFormFactory<TESObjectCELL, 63>* ConcreteFormFactory_scalar_deleting_destructor(ConcreteFormFactory<TESObjectCELL, 63>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESObjectCELL, 63>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1403d72c0
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1403d7360
// NiPointer<Actor>::`scalar deleting destructor'
namespace f4m_1403d7370 {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" int DAT_1438cce00;
extern "C" char DAT_1438cc980;

typedef void (*FUN_VTABLE_DTOR_140108ae0)(void*);

struct RefCounted_140108ae0 {
    void** vtable;
    volatile long refCount;
};

struct FUN_140108ae0_Struct {
    RefCounted_140108ae0* ptr;
};

extern "C" FUN_140108ae0_Struct* NiPointer_scalar_deleting_destructor(FUN_140108ae0_Struct* self, int flags)
{
    RefCounted_140108ae0* obj = self->ptr;
    if (obj != nullptr) {
        RefCounted_140108ae0* base = reinterpret_cast<RefCounted_140108ae0*>(
            reinterpret_cast<uint8_t*>(obj) + 0x20);
        long prev = _InterlockedExchangeAdd(&base->refCount, -1);
        if (((prev - 1) & 0x3ff) == 0) {
            FUN_VTABLE_DTOR_140108ae0 dtor =
                reinterpret_cast<FUN_VTABLE_DTOR_140108ae0>(base->vtable[1]);
            dtor(base);
        }
    }
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_1403d7370

// @f4 0x1403d73e0
// NiPointer<BSLeafAnimNode>::`scalar deleting destructor'
#pragma push_macro("NI_REF_OBJECT_DECLARED")
namespace f4m_1403d73f0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef NI_REF_OBJECT_DECLARED
#define NI_REF_OBJECT_DECLARED
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long refCount;
};
#endif

NiRefObject** NiPointer_scalar_deleting_destructor_2(NiRefObject** object, unsigned int flags)
{
    NiRefObject* referenced = *object;
    if (referenced && _InterlockedDecrement(&referenced->refCount) == 0) {
        referenced->DeleteThis();
    }
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1403d73f0
#pragma pop_macro("NI_REF_OBJECT_DECLARED")

// @f4 0x1403d7450
// CELLJobs::AnimatedRefJobData::`scalar deleting destructor'
#pragma push_macro("NI_REF_OBJECT_DECLARED")
namespace f4m_1403d7460 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef NI_REF_OBJECT_DECLARED
#define NI_REF_OBJECT_DECLARED
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long refCount;
};
#endif

NiRefObject** CELLJobs_AnimatedRefJobData_scalar_deleting_destructor(NiRefObject** object, unsigned int flags)
{
    NiRefObject* referenced = *object;
    if (referenced && _InterlockedDecrement(&referenced->refCount) == 0) {
        referenced->DeleteThis();
    }
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1403d7460
#pragma pop_macro("NI_REF_OBJECT_DECLARED")

// @f4 0x1403d79c0
// BSTArray<Actor *,BSScrapArrayAllocator>::Add   bstarray.inl:584
namespace f4m_1403d79d0 {
struct ArrayItem;
struct ScrapAllocatorVTable;

struct ScrapArray
{
    void* scratchHeap;
    ArrayItem** entries;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t count;
};

extern const ScrapAllocatorVTable DAT_142c49db8;

struct ArrayGrowth
{
    const ScrapAllocatorVTable* vtable;
    ScrapArray* array;

    explicit ArrayGrowth(ScrapArray* owner) : vtable(&DAT_142c49db8), array(owner) {}
};

uint32_t BSTArrayBase_AddUninitialized(uint32_t* count, ArrayGrowth* allocator, uint32_t capacity, uint32_t elementSize);

uint32_t BSTArray_Add_4(ScrapArray* array, ArrayItem* const& item)
{
    ArrayGrowth allocator(array);
    const uint32_t index = BSTArrayBase_AddUninitialized(&array->count, &allocator, array->capacity, sizeof(ArrayItem*));
    if (index != uint32_t(-1))
    {
        new (array->entries + index) ArrayItem*(item);
    }
    return index;
}
}   // namespace f4m_1403d79d0

// @f4 0x1403d7a20
// BSTArray<CELLJobs::AnimatedRefJobData,BSTArrayHeapAllocator>::Add   bstarray.inl:602
namespace f4m_1403d7a30 {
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
	unsigned int uc;
	unsigned int u10;
	unsigned char u14;
};

struct Elem2_0
{
	Type3_0* p0;
	unsigned int u8;
	unsigned int uc;
	unsigned int u10;
	unsigned char u14;
	char pad15[0x3];
};

struct Type3_0
{
	char pad00[0x8];
	volatile long u8;
};



unsigned int BSTArray_Add_5(Object* apThis, Arg1* apArg1)
{
	unsigned int v0 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kLocalm18(&apThis->k0);
	unsigned int r0 = apThis->k10.AddUninitialized(kLocalm18, v0, 0x18);
	unsigned int v1 = (unsigned int)r0;
	Elem2_0* v2 = (Elem2_0*)&((Elem2_0*)apThis->k0.data)[(unsigned __int64)(v1)];
	if (v2)
	{
	v2->p0 = apArg1->p0;
	Type3_0* v3 = (Type3_0*)apArg1->p0;
	if (v3)
	{
	_InterlockedIncrement(&v3->u8);
	}
	v2->p0 = v3;
	v2->u8 = apArg1->u8;
	v2->uc = apArg1->uc;
	v2->u10 = apArg1->u10;
	v2->u14 = (unsigned char)apArg1->u14;
	}
	return v1;
}
}   // namespace f4m_1403d7a30

// @f4 0x1403d7b10
// BSTArray<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSScrapArrayAllocator>::Add   bstarray.inl:602
namespace f4m_1403d7b20 {
// Scrap heap allocator block.  src: RTTI (vtable name of the scrap allocator functor)
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* dataBlock;
    uint32_t blockCapacity;
    uint32_t pad;

    uint32_t* data() { return static_cast<uint32_t*>(dataBlock); }
    uint32_t getCapacity() { return blockCapacity; }
};

// 32-bit value array using the scrap allocator.  src: reasoned name (field offsets from the target)
class ScrapU32Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    uint32_t BSTArray_Add_6(uint32_t* value);
};

// Append a value, growing the backing block through the scrap allocator.
uint32_t ScrapU32Array::BSTArray_Add_6(uint32_t* value) {
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    uint32_t index = BSTArrayBase::AddUninitialized(functor, getCapacity(), 4);
    uint32_t* dst = data() + index;
    if (dst != nullptr)
        *dst = *value;
    return index;
}
}   // namespace f4m_1403d7b20

// @f4 0x1403d7b70
// BSTArray<NiPointer<NiNode>,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_1403d7b80 {
// The base of reference-counted engine objects.  src: RTTI
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&refCount); }

    long refCount;
};

// src: RTTI (class key)
class NiNode : public NiRefObject {
};

// A counted reference to a NiRefObject.  src: modding community (Buffout 4 PDB)
template <class T>
class NiPointer {
public:
    NiPointer(const NiPointer& other) : object(other.object)
    {
        T* pointer = other.object;
        if (pointer) {
            pointer->IncRefCount();
        }
        object = pointer;
    }

    T* object;
};

// BSTArray<NiPointer<NiNode>, BSTArrayHeapAllocator>
struct NiNodeNiPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const NiPointer<NiNode>& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item (one more reference) at the end; returns its index, or -1 when the block could not grow.
uint32_t NiNodeNiPtrArray::Add(const NiPointer<NiNode>& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(NiPointer<NiNode>));
    if (index != (uint32_t)-1) {
        new (&static_cast<NiPointer<NiNode>*>(data)[index]) NiPointer<NiNode>(item);
    }
    return index;
}
}   // namespace f4m_1403d7b80

// @f4 0x1403d7be0
// BSTArray<NiPointer<TESObjectREFR>,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_1403d7bf0 {
// A reference-counted engine object stored by pointer.  Only the reference
// count is touched here; it sits at 0x28 in the engine's layout.
struct RefObject {
    void* vtable;              // 0x00
    uint8_t unk08[0x20];       // 0x08
    long refCount;             // 0x28
};

// An engine array of RefObject pointers: the heap allocator first, then the
// element count.  src: reasoned from the shared BSTArray base types.
class RefArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// Appends a reference and takes its own reference on it, returning the new
// element's index (or -1).  src: reasoned name
uint32_t BSTArray_Add_7(RefArray* array, RefObject* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    uint32_t index = array->AddUninitialized(functor, array->capacity, sizeof(RefObject*));
    if (index != static_cast<uint32_t>(-1)) {
        RefObject** slot = reinterpret_cast<RefObject**>(array->data) + index;
        if (slot) {
            *slot = item;
            RefObject* object = item;
            if (object) {
                _InterlockedIncrement(&object->refCount);
            }
            *slot = object;
        }
    }
    return index;
}
}   // namespace f4m_1403d7bf0

// @f4 0x1403d7c50
// BSTArray<NiPoint3,BSScrapArrayAllocator>::Add   bstarray.inl:584
namespace f4m_1403d7c60 {
// NiPoint3
struct NiPoint3 {
    NiPoint3(const NiPoint3& other)
    {
        value0 = other.value0;
        value1 = other.value1;
        value2 = other.value2;
    }

    uint32_t value0;
    uint32_t value1;
    uint32_t value2;
};
class ScrapHeap;

// BSTArray<NiPoint3, BSScrapArrayAllocator>
struct NiPoint3ArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t Add(const NiPoint3& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t NiPoint3ArrayScrap::Add(const NiPoint3& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(NiPoint3));
    if (index != (uint32_t)-1) {
        new (&static_cast<NiPoint3*>(data)[index]) NiPoint3(item);
    }
    return index;
}
}   // namespace f4m_1403d7c60

// @f4 0x1403d7cd0
// BSTObjectArena<TESObjectCELL *,BSTObjectArenaScrapAlloc,32>::Add   bstobjectarena.h:176
namespace f4m_1403d7ce0 {
// A block pool that counts its slots at +0x38.  src: reasoned name (PointerBlockPool)
struct PointerBlockPool {
    char unknown000[0x38];
    uint32_t count;
};

void** BSTObjectArena_Reserve_7(PointerBlockPool* pool);

// Stores the pointer in a fresh slot and returns the slot's index.
uint32_t BSTObjectArena_Add_6(PointerBlockPool* pool, void* const* value)
{
    void** slot = BSTObjectArena_Reserve_7(pool);
    if (slot)
        *slot = *value;
    return pool->count - 1;
}
}   // namespace f4m_1403d7ce0

// @f4 0x1403d7d00
// BSTObjectArena<bhkNPCollisionObject *,BSTObjectArenaScrapAlloc,64>::Add   bstobjectarena.h:176
namespace f4m_1403d7d10 {
// A block pool that counts its slots at +0x38.  src: reasoned name (PointerBlockPool)
struct PointerBlockPool {
    char unknown000[0x38];
    uint32_t count;
};

void** BSTObjectArena_Reserve_3(PointerBlockPool* pool);

// Stores the pointer in a fresh slot and returns the slot's index.
uint32_t BSTObjectArena_Add_7(PointerBlockPool* pool, void* const* value)
{
    void** slot = BSTObjectArena_Reserve_3(pool);
    if (slot)
        *slot = *value;
    return pool->count - 1;
}
}   // namespace f4m_1403d7d10

// @f4 0x1403d7d30
// BSTObjectArena<NiPointer<TESObjectREFR>,BSTObjectArenaScrapAlloc,32>::Add   bstobjectarena.h:176
namespace f4m_1403d7d40 {
struct RefCounted
{
    uint8_t unknown000[0x28];
    long refCount;
};

struct TargetObject
{
    uint8_t unknown000[0x38];
    uint32_t unknown038;
};

struct Wrapper
{
    RefCounted* unknown000;
};

Wrapper* BSTObjectArena_Reserve_8();

uint32_t BSTObjectArena_Add_8(TargetObject* object, RefCounted** source)
{
    Wrapper* wrapper = BSTObjectArena_Reserve_8();
    if (wrapper != NULL)
    {
        wrapper->unknown000 = *source;
        RefCounted* value = *source;
        if (value != NULL)
            _InterlockedIncrement(&value->refCount);
        wrapper->unknown000 = value;
    }
    return object->unknown038 - 1;
}
}   // namespace f4m_1403d7d40

// @f4 0x1403d7d70
// BSTObjectArena<NiPointer<TESObjectREFR>,BSTObjectArenaScrapAlloc,64>::Add   bstobjectarena.h:176
namespace f4m_1403d7d80 {
struct RefCounted
{
    uint8_t unknown000[0x28];
    long refCount;
};

struct TargetObject
{
    uint8_t unknown000[0x38];
    uint32_t unknown038;
};

struct Wrapper
{
    RefCounted* unknown000;
};

Wrapper* BSTObjectArena_Reserve();

uint32_t BSTObjectArena_Add_9(TargetObject* object, RefCounted** source)
{
    Wrapper* wrapper = BSTObjectArena_Reserve();
    if (wrapper != NULL)
    {
        wrapper->unknown000 = *source;
        RefCounted* value = *source;
        if (value != NULL)
            _InterlockedIncrement(&value->refCount);
        wrapper->unknown000 = value;
    }
    return object->unknown038 - 1;
}
}   // namespace f4m_1403d7d80

// @f4 0x1403d7ea0
// BSSimpleList<TESObjectCELL::RENDER_FAILURE_DATA *>::AddTail   bssimplelist.inl:237
namespace f4m_1403d7eb0 {
// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, int* state);
void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool aligned);

// BSSimpleList<T*> node: the item and the next node.
struct ListNode1403d7eb0 {
    explicit ListNode1403d7eb0(void* const& value)
    {
        void* copy = value;
        next = NULL;
        item = copy;
    }

    void* item;               // 00
    ListNode1403d7eb0* next;  // 08

    void BSSimpleList_AddTail(void* const& value, ListNode1403d7eb0* (*createNode)(void* value, void* context), void* context);
};

// BSSimpleList::push_back: store `value` in the empty head, or append a node (from `createNode` when given).
void ListNode1403d7eb0::BSSimpleList_AddTail(void* const& value, ListNode1403d7eb0* (*createNode)(void* value, void* context), void* context)
{
    if (value == NULL)
    {
        return;
    }
    ListNode1403d7eb0* node = this;
    while (node->next != NULL)
    {
        node = node->next;
    }
    if (node->item != NULL)
    {
        if (createNode != NULL)
        {
            node->next = createNode(value, context);
            return;
        }
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        void* memory = MemoryManager_Allocate(DAT_1438cc980, sizeof(ListNode1403d7eb0), 0, false);
        node->next = memory ? new (memory) ListNode1403d7eb0(value) : NULL;
        return;
    }
    node->item = value;
}
}   // namespace f4m_1403d7eb0

// @f4 0x1403d7f70
// NiTPointerListBase<DFALL<NiTListItem<TESObjectCELL *> >,TESObjectCELL *>::AddTail   nitpointerlistbase.inl:220
namespace f4m_1403d7f80 {
extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

struct ListEntry_1403d7f80
{
    ListEntry_1403d7f80* next;   
    ListEntry_1403d7f80* prev;   
    void* value;                 
};

struct List_1403d7f80
{
    ListEntry_1403d7f80* head;   
    ListEntry_1403d7f80* tail;   
    uint32_t count;              
    uint32_t unk14;
};

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void* MemoryManager_Allocate(uint64_t* heap, size_t size, int alignment, int flags);

void NiTPointerListBase_AddTail(List_1403d7f80* list, void** value)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ListEntry_1403d7f80* entry = (ListEntry_1403d7f80*)MemoryManager_Allocate(&DAT_1438cc980, 0x18, 0, 0);

    entry->value = *value;
    entry->next = 0;
    entry->prev = list->tail;

    if (list->tail)
    {
        list->tail->next = entry;
        ++list->count;
        list->tail = entry;
    }
    else
    {
        ++list->count;
        list->head = entry;
        list->tail = entry;
    }
}
}   // namespace f4m_1403d7f80

// @f4 0x1403d8000
// BSTArray<Actor *,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1403d8010 {
struct Actor;  // Actor
class ScrapHeap;

// BSTArray<Actor*, BSScrapArrayAllocator>
struct ActorPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t ActorPtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(Actor*));
}
}   // namespace f4m_1403d8010

// @f4 0x1403d8040
// BSTArray<CELLJobs::AnimatedRefJobData,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1403d8050 {
struct CELLJobs_AnimatedRefJobData;  // CELLJobs::AnimatedRefJobData

// BSTArray<CELLJobs::AnimatedRefJobData, BSTArrayHeapAllocator>
struct CELLJobs_AnimatedRefJobDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t CELLJobs_AnimatedRefJobDataArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 24  /* sizeof(CELLJobs::AnimatedRefJobData) */);
}
}   // namespace f4m_1403d8050

// @f4 0x1403d80c0
// BSTArray<NiPointer<NiNode>,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1403d80d0 {
struct NiPointerNiNode;  // NiPointer<NiNode>

// BSTArray<NiPointer<NiNode>, BSTArrayHeapAllocator>
struct NiPointerNiNodeArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiPointerNiNodeArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(NiPointer<NiNode>) */);
}
}   // namespace f4m_1403d80d0

// @f4 0x1403d8100
// BSTArray<NiPointer<TESObjectREFR>,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1403d8110 {
struct NiPointerTESObjectREFR;  // NiPointer<TESObjectREFR>

// BSTArray<NiPointer<TESObjectREFR>, BSTArrayHeapAllocator>
struct NiPointerTESObjectREFRArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiPointerTESObjectREFRArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(NiPointer<TESObjectREFR>) */);
}
}   // namespace f4m_1403d8110

// @f4 0x1403d8140
// BSTArray<NiPoint3,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1403d8150 {
struct NiPoint3;  // NiPoint3
class ScrapHeap;

// BSTArray<NiPoint3, BSScrapArrayAllocator>
struct NiPoint3ArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiPoint3ArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 12  /* sizeof(NiPoint3) */);
}
}   // namespace f4m_1403d8150

// @f4 0x1403d81d0
// BSTListScrapAllocator<NiPointer<TESObjectREFR> >::Allocate   bsscraplist.h:51
namespace f4m_1403d81e0 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initializationState);
class ScrapHeap;
ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
void* ScrapHeap_Allocate(ScrapHeap* heap, size_t size, size_t alignment);

// src: thread scrap heap allocation with a fixed size and alignment.
void* Allocate24ByteScrapBlock()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    return ScrapHeap_Allocate(heap, 24, 8);
}
}   // namespace f4m_1403d81e0

// @f4 0x1403d8240
// BSTObjectArena<hknpBodyCinfo,BSTObjectArenaScrapAlignAlloc<16>,32>::Allocate   bstobjectarena.h:160
namespace f4m_1403d8250 {
void* BSTObjectArena_Reserve_10(void);
void hknpBodyCinfo_ctor(void*);

void BSTObjectArena_Allocate_2(void)
{
    void* result = BSTObjectArena_Reserve_10();
    if (result != 0)
    {
        hknpBodyCinfo_ctor(result);
    }
}
}   // namespace f4m_1403d8250

// @f4 0x1403d8260
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSTSmartPointer<BGSWaterCollisionManager::BGSWaterUpdateI,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<BGSWaterCollisionManager::BGSWaterUpdateI,   bstscattertable.h:1665
namespace f4m_1403d8270 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate(void*, uint32_t count)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    return MemoryManager_Allocate(DAT_1438cc980, static_cast<uint64_t>(count) * 16, 0, false);
}
}   // namespace f4m_1403d8270

// @f4 0x1403d82f0
// DFALL<NiTListItem<TESObjectCELL *> >::Allocate   nitdefaultallocator.h:30
namespace f4m_1403d8300 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* DFALL_Allocate()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    return MemoryManager_Allocate(&DAT_1438cc980, 24, 0, false);
}
}   // namespace f4m_1403d8300

// @f4 0x1403d8400
// BSTObjectArena<bhkNPCollisionObject *,BSTObjectArenaScrapAlloc,64>::Begin   bstobjectarena.h:554
namespace f4m_1403d8410 {
// Returns a pair of pointers taken from the object's cursor fields.
struct CursorPair {
    void* first;
    void* second;

    CursorPair() {}
    CursorPair(void* firstValue, void* secondValue) : first(firstValue), second(secondValue) {}
};

struct CursorRange {
    void* field_00;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
    void* field_28;
    void* field_30;

    CursorPair BSTObjectArena_Begin();
};

inline CursorPair CursorBeginPair(CursorRange* range) {
    void* cursor = range->field_28;
    if (range->field_18 != nullptr) {
        void* limit = static_cast<char*>(range->field_18) + 0x200;
        if (cursor >= limit) {
            void* link = *static_cast<void**>(limit);
            if (link != nullptr) {
                cursor = link;
            }
        }
    }
    return CursorPair(cursor, nullptr);
}

inline CursorPair CursorLinkPair(CursorRange* range) {
    void* first = range->field_08 != nullptr ? range->field_30 : nullptr;
    return CursorPair(first, range->field_08);
}

CursorPair CursorRange::BSTObjectArena_Begin() {
    return field_30 == field_28 ? CursorBeginPair(this) : CursorLinkPair(this);
}
}   // namespace f4m_1403d8410

// @f4 0x1403d8470
// BSTObjectArena<hknpBodyCinfo,BSTObjectArenaScrapAlignAlloc<16>,32>::Begin   bstobjectarena.h:554
namespace f4m_1403d8480 {
// src: REASONED constructs the iterator state, following a next chunk at the end of the current one.
uint64_t* BuildChunkIteratorAtBoundaryC00_1403d8480(const uintptr_t* fields, uint64_t* result) {
    const uintptr_t end = fields[6];
    uintptr_t current = fields[5];
    uint64_t empty[2];
    uint64_t occupied[2];
    const uint64_t* selected;
    if (end == current) {
        const uintptr_t chunk = fields[3];
        if (chunk && current >= chunk + 0xc00) {
            const uintptr_t next = *reinterpret_cast<const uintptr_t*>(chunk + 0xc00);
            current = next ? next : current;
        }
        empty[0] = current;
        empty[1] = 0;
        selected = empty;
    } else {
        occupied[1] = fields[1];
        occupied[0] = occupied[1] ? end : 0;
        selected = occupied;
    }
    result[0] = selected[0];
    result[1] = selected[1];
    return result;
}
}   // namespace f4m_1403d8480

// @f4 0x1403d84e0
// BSTObjectArena<NiPointer<Actor>,BSTObjectArenaScrapAlloc,64>::Begin   bstobjectarena.h:554
namespace f4m_1403d84f0 {
struct StreamChunk
{
    uint8_t payload[512];
    uint8_t* nextPayload;
};

struct StreamIterator
{
    uint8_t* position;
    StreamChunk* chunk;

    StreamIterator(uint8_t* position, StreamChunk* chunk) : position(position), chunk(chunk) {}
    StreamIterator(const StreamIterator& other) : position(other.position), chunk(other.chunk) {}
};

struct ChunkStream
{
    size_t length;
    StreamChunk* firstChunk;
    StreamChunk* lastChunk;
    StreamChunk* writeChunk;
    size_t capacity;
    uint8_t* readPosition;
    uint8_t* writePosition;

    StreamIterator BSTObjectArena_Begin_2() const;
};

inline uint8_t* NextReadablePosition(uint8_t* position, StreamChunk* chunk)
{
    if (chunk && position >= chunk->payload + sizeof(chunk->payload))
    {
        uint8_t* next = chunk->nextPayload;
        if (next)
            position = next;
    }
    return position;
}

StreamIterator ChunkStream::BSTObjectArena_Begin_2() const
{
    uint8_t* end = writePosition;
    uint8_t* position = readPosition;
    return end == position
        ? StreamIterator(NextReadablePosition(position, writeChunk), 0)
        : StreamIterator(firstChunk ? end : 0, firstChunk);
}
}   // namespace f4m_1403d84f0

// @f4 0x1403d8550
// BSTObjectArena<NiPointer<BSLeafAnimNode>,BSTObjectArenaScrapAlloc,32>::Begin   bstobjectarena.h:554
namespace f4m_1403d8560 {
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
Cursor* BSTObjectArena_Begin_3(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace f4m_1403d8560

// @f4 0x1403d85c0
// BSTObjectArena<NiPointer<BSTriShape>,BSTObjectArenaScrapAlloc,32>::Begin   bstobjectarena.h:554
namespace f4m_1403d85d0 {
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
Cursor* BSTObjectArena_Begin_4(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace f4m_1403d85d0

// @f4 0x1403d8630
// BSTObjectArena<NiPointer<NiAVObject>,BSTObjectArenaScrapAlloc,32>::Begin   bstobjectarena.h:554
namespace f4m_1403d8640 {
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
Cursor* BSTObjectArena_Begin_5(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace f4m_1403d8640

// @f4 0x1403d86a0
// BSTObjectArena<NiPointer<TESObjectREFR>,BSTObjectArenaScrapAlloc,32>::Begin   bstobjectarena.h:554
namespace f4m_1403d86b0 {
struct QueueRecord
{
    void* payload;
};

struct QueuePage
{
    QueueRecord records[32];
    QueuePage* next;
};

struct QueueIterator
{
    QueueRecord* record;
    QueuePage* page;

    QueueIterator(QueueRecord* position, QueuePage* owner)
        : record(owner ? position : 0), page(owner) {}

    explicit QueueIterator(QueueRecord* finish) : record(finish), page(0) {}
};

struct PagedQueue
{
    QueuePage** appendLink;
    QueuePage* firstPage;
    QueuePage* freePages;
    QueuePage* lastPage;
    QueuePage* recycledPages;
    QueueRecord* writeCursor;
    QueueRecord* readCursor;

    QueueRecord* EndPosition(QueueRecord* finish) const
    {
        if (lastPage && finish >= lastPage->records + 32 && lastPage->next)
        {
            finish = lastPage->next->records;
        }
        return finish;
    }

    QueueIterator BSTObjectArena_Begin_6() const;
};

QueueIterator PagedQueue::BSTObjectArena_Begin_6() const
{
    QueueRecord* position = readCursor;
    QueueRecord* finish = writeCursor;
    const QueueIterator& iterator = position == finish
        ? QueueIterator(EndPosition(finish))
        : QueueIterator(position, firstPage);
    return iterator;
}
}   // namespace f4m_1403d86b0

// @f4 0x1403d8710
// BSTObjectArena<NiPointer<TESObjectREFR>,BSTObjectArenaScrapAlloc,64>::Begin   bstobjectarena.h:554
namespace f4m_1403d8720 {
// Returns a pair of pointers taken from the object's cursor fields.
struct CursorPair {
    void* first;
    void* second;

    CursorPair() {}
    CursorPair(void* firstValue, void* secondValue) : first(firstValue), second(secondValue) {}
};

struct CursorRange {
    void* field_00;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
    void* field_28;
    void* field_30;

    CursorPair BSTObjectArena_Begin_7();
};

inline CursorPair CursorBeginPair(CursorRange* range) {
    void* cursor = range->field_28;
    if (range->field_18 != nullptr) {
        void* limit = static_cast<char*>(range->field_18) + 0x200;
        if (cursor >= limit) {
            void* link = *static_cast<void**>(limit);
            if (link != nullptr) {
                cursor = link;
            }
        }
    }
    return CursorPair(cursor, nullptr);
}

inline CursorPair CursorLinkPair(CursorRange* range) {
    void* first = range->field_08 != nullptr ? range->field_30 : nullptr;
    return CursorPair(first, range->field_08);
}

CursorPair CursorRange::BSTObjectArena_Begin_7() {
    return field_30 == field_28 ? CursorBeginPair(this) : CursorLinkPair(this);
}
}   // namespace f4m_1403d8720

// @f4 0x1403d89b0
// BSTArray<Actor *,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_1403d89c0 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear(bool enable);
};

void NiCamera::BSTArray_Clear(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_1403d89c0

// @f4 0x1403d89e0
// BSTArray<BSTTuple<NiPointer<bhkNPCollisionObjectBase>,unsigned int>,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_1403d89f0 {
// Reference-counted collision object: vtable at offset 0, intrusive count at offset 8 // src: PDB 1.10.155
struct bhkNPCollisionObjectBase
{
    virtual void FirstVirtual() {}
    virtual void ReleaseRef() {}
    long uiRefCount;
};

// NiPointer<bhkNPCollisionObjectBase> is a raw pointer // src: PDB 1.10.155
// BSTuple<NiPointer<bhkNPCollisionObjectBase>,unsigned int> is 16 bytes
struct BSTTuple_NiPointer_bhkNPCollisionObjectBase_uint
{
    bhkNPCollisionObjectBase* pPtr;
    unsigned int value;
};

// BSTArray<BSTTuple<NiPointer<bhkNPCollisionObjectBase>,unsigned int>,BSScrapArrayAllocator> // src: PDB 1.10.155
struct BSTArray_Tuple
{
    void* allocator;
    BSTTuple_NiPointer_bhkNPCollisionObjectBase_uint* pBuffer;
    unsigned __int64 reserved;
    unsigned int iSize;
};

// BSScrapArrayAllocator::Deallocate // src: PDB 1.10.155
void BSScrapArrayAllocator_Deallocate(BSTArray_Tuple* apArray);

// BSTArray<BSTTuple<NiPointer<bhkNPCollisionObjectBase>,unsigned int>,BSScrapArrayAllocator>::Clear // src: PDB 1.10.155
void BSTArray_Clear_2(BSTArray_Tuple* this_, bool abFreeMemory)
{
    BSTTuple_NiPointer_bhkNPCollisionObjectBase_uint* pBuffer = this_->pBuffer;
    if (pBuffer != nullptr)
    {
        if (this_->iSize != 0)
        {
            unsigned __int64 i = this_->iSize;
            do
            {
                bhkNPCollisionObjectBase* pObject = pBuffer->pPtr;
                if (pObject != nullptr)
                {
                    long oldCount = _InterlockedDecrement(&pObject->uiRefCount);
                    if (oldCount == 0)
                        pObject->ReleaseRef();
                }
                ++pBuffer;
            } while (--i != 0);
        }
        if (abFreeMemory)
            BSScrapArrayAllocator_Deallocate(this_);
        this_->iSize = 0;
    }
}
}   // namespace f4m_1403d89f0

// @f4 0x1403d8a60
// BSTArray<CELLJobs::AnimatedRefJobData,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1403d8a70 {
struct RefBase_1403d8a70 {
    virtual void Delete0();
    virtual void Destroy();
    volatile long refCount;

    void DecRefCount() {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            Destroy();
        }
    }
};

struct Elem24_1403d8a70 {
    RefBase_1403d8a70* obj;
    uint64_t unk08;
    uint64_t unk10;
};

struct ScrapArr_1403d8a70 {
    Elem24_1403d8a70* data;
    uint64_t cap;
    uint32_t size;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArray_Clear_3(bool freeMem);
};

// src: reasoned name (clear 24-byte refcounted scrap array, optionally freeing buffer)
void ScrapArr_1403d8a70::BSTArray_Clear_3(bool freeMem) {
    Elem24_1403d8a70* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        if (freeMem) {
            BSTArrayHeapAllocator_Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1403d8a70

// @f4 0x1403d8ae0
// BSTArray<LOADED_CELL_DATA::AnimatedRefObject,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1403d8af0 {
struct LOADED_CELL_DATA_AnimatedRefObject;  // LOADED_CELL_DATA::AnimatedRefObject

// BSTArray<LOADED_CELL_DATA::AnimatedRefObject, BSTArrayHeapAllocator>
struct LOADED_CELL_DATA_AnimatedRefObjectArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void LOADED_CELL_DATA_AnimatedRefObjectArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1403d8af0

// @f4 0x1403d8b40
// BSTArray<NiPointer<NiNode>,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1403d8b50 {
struct RefBase_1403d8b50 {
    virtual void Delete0();
    virtual void Destroy();
    volatile long refCount;

    void DecRefCount() {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            Destroy();
        }
    }
};

struct Elem8_1403d8b50 {
    RefBase_1403d8b50* obj;
};
struct Elem16_1403d8b50 {
    RefBase_1403d8b50* obj;
    uint64_t unk08;
};

struct ScrapArr_1403d8b50 {
    Elem8_1403d8b50* data;
    uint64_t cap;
    uint32_t size;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArray_Clear_5(bool freeMem);
};

// src: reasoned name (clear 24-byte refcounted scrap array, optionally freeing buffer)
void ScrapArr_1403d8b50::BSTArray_Clear_5(bool freeMem) {
    Elem8_1403d8b50* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        if (freeMem) {
            BSTArrayHeapAllocator_Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1403d8b50

// @f4 0x1403d8bc0
// BSTArray<NiPointer<TESObjectREFR>,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1403d8bd0 {
// A handle-counted object: the low ten bits of the count at +8 are the references.
struct HandleRefObject
{
	virtual ~HandleRefObject();
	virtual void DeleteThis();

	volatile long refCount;

	void DecRef()
	{
		if ((_InterlockedDecrement(&refCount) & 0x3FF) == 0)
			DeleteThis();
	}
};

// The object the array points at; its handle-counted base sits at +0x20.
struct FormBase
{
	virtual ~FormBase();

	void* unk08;
	void* unk10;
	void* unk18;
};

struct Reference : FormBase, HandleRefObject
{
};

// A counted pointer to a reference.
struct ReferencePtr
{
	~ReferencePtr()
	{
		if (object)
			object->DecRef();
	}

	Reference* object;
};

// An array of counted pointers (the allocator's block at +0, the count at +0x10).
struct ReferencePtrArray_1403d8bd0
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	void BSTArray_Clear_6(bool a_freeMemory);
};

// Drops every element and empties the array; frees the block too when asked.
void ReferencePtrArray_1403d8bd0::BSTArray_Clear_6(bool a_freeMemory)
{
	ReferencePtr* items = static_cast<ReferencePtr*>(allocator.data);
	if (items)
	{
		uint32_t count = base.size;
		for (uint32_t i = 0; i < count; ++i)
			items[i].~ReferencePtr();
		if (a_freeMemory)
			allocator.Deallocate();
		base.size = 0;
	}
}
}   // namespace f4m_1403d8bd0

// @f4 0x1403d8c50
// BSTObjectArena<bhkNPCollisionObject *,BSTObjectArenaScrapAlloc,64>::Clear   bstobjectarena.h:367
namespace f4m_1403d8c60 {
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* arena, void* page);

// BSTObjectArena<T>::Clear  // src: modding community
class BSTObjectArena {
public:
    struct Elem {
        uint8_t data[8];
    };

    struct Page {
        Elem items[64];
        Page* next;
    };

    void* vftable;
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    Elem* cur;
    Elem* end;
    uint32_t count;

    void BSTObjectArena_Clear(bool freePages);
};

void BSTObjectArena::BSTObjectArena_Clear(bool freePages) {
    while (count != 0) {
        ++end;
        Page* h = head;
        if (end >= h->items + 64) {
            Page* nextPage = h->next;
            if (h == tail) {
                cur = nullptr;
                end = nullptr;
                tailNext = &head;
                tail = nullptr;
            } else {
                end = nextPage->items;
            }
            if (freePages) {
                BSTObjectArenaScrapAlloc_Deallocate(this, h);
            } else {
                h->next = freeList;
                freeList = head;
            }
            head = nextPage;
        }
        --count;
    }

    while (head != nullptr) {
        Page* nextPage = head->next;
        if (head == tail) {
            cur = nullptr;
            end = nullptr;
            tailNext = &head;
            tail = nullptr;
        } else {
            end = nextPage->items;
        }
        if (freePages) {
            BSTObjectArenaScrapAlloc_Deallocate(this, head);
        } else {
            head->next = freeList;
            freeList = head;
        }
        head = nextPage;
    }

    tail = nullptr;
    cur = nullptr;
    end = nullptr;
    tailNext = &head;

    if (freePages) {
        while (freeList != nullptr) {
            Page* nextFree = freeList->next;
            BSTObjectArenaScrapAlloc_Deallocate(this, freeList);
            freeList = nextFree;
        }
    }
}
}   // namespace f4m_1403d8c60

// @f4 0x1403d8f10
// BSTObjectArena<hknpBodyCinfo,BSTObjectArenaScrapAlignAlloc<16>,32>::Clear   bstobjectarena.h:367
namespace f4m_1403d8f20 {
// The scrap heap: a fast per-thread heap for short-lived blocks.  src: RTTI
class ScrapHeap {
public:
    // ScrapHeap::Deallocate  // src: PC_PDB_2019 0x141b14580
    void Deallocate(void* block);
};

// The page allocator of an object arena: aligned pages from the scrap heap.  src: PC_PDB_2019 (class name)
template <uint32_t ALIGN>
struct BSTObjectArenaScrapAlignAlloc {
    void Deallocate(void* block) { heap->Deallocate(block); }

    ScrapHeap* heap;  // src: reasoned (the pointer the free call is made on)
};

// A Havok body's construction info (0x60 bytes, read from the page size).  src: PC_PDB_2019 (class name); layout src: reasoned
struct hknpBodyCinfo {
    uint8_t bytes[0x60];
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

    // BSTObjectArena::ClearFront  // src: PC_PDB_2019 0x1403d9870
    void ClearFront(bool freePage);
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

// Removes every item and page; with freePages, also frees the pages kept for reuse.  src: PC_PDB_2019 0x1403d8f20
template <>
void BSTObjectArena<hknpBodyCinfo, BSTObjectArenaScrapAlignAlloc<16>, 32>::Clear(bool freePages)
{
    while (size) {
        ClearFront(freePages);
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
}   // namespace f4m_1403d8f20

// @f4 0x1403d9010
// BSTObjectArena<NiPointer<Actor>,BSTObjectArenaScrapAlloc,64>::Clear   bstobjectarena.h:367
namespace f4m_1403d9020 {
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);

struct PadBase_1403d9020 {
    virtual void Dummy() = 0;
    uint64_t pad[3];
};

struct RefBase_1403d9020 {
    virtual void Unused() = 0;
    virtual void ReleaseThis() = 0;
    volatile long refCount;
};

struct RefObj_1403d9020 : PadBase_1403d9020, RefBase_1403d9020 {
    uint32_t DecRef() {
        RefBase_1403d9020* b = static_cast<RefBase_1403d9020*>(this);
        uint32_t r = (uint32_t)_InterlockedDecrement(&b->refCount);
        if ((r & 0x3ff) == 0) {
            b->ReleaseThis();
        }
        return r;
    }
};

struct Item_1403d9020 {
    RefObj_1403d9020* ptr;

    ~Item_1403d9020() {
        RefObj_1403d9020* p = ptr;
        if (p) {
            p->DecRef();
        }
    }
};

struct Page_1403d9020 {
    Item_1403d9020 items[64];
    Page_1403d9020* next;
};

struct ChunkQueue_1403d9020 {
    uint64_t unk00;
    Page_1403d9020* head;
    Page_1403d9020** tailNext;
    Page_1403d9020* tail;
    Page_1403d9020* freeList;
    Item_1403d9020* headPtr;
    Item_1403d9020* curItem;
    uint32_t count;

    void PopFrontPage(Page_1403d9020* cur, Page_1403d9020* next, bool freePages) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        if (freePages) {
            BSTObjectArenaScrapAlloc_Deallocate(this, cur);
        } else {
            cur->next = freeList;
            freeList = head;
        }
        head = next;
    }

    void Clear(bool freePages);
};

// Releases queued 10-bit refcounted smart pointers and optionally frees active and free-list pages.
// src: reasoned name
void ChunkQueue_1403d9020::Clear(bool freePages) {
    while (count != 0) {
        curItem->~Item_1403d9020();
        Page_1403d9020* cur = head;
        ++curItem;
        if (curItem >= &cur->items[64]) {
            PopFrontPage(cur, cur->next, freePages);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next, freePages);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    if (freePages) {
        while (freeList != NULL) {
            Page_1403d9020* next = freeList->next;
            BSTObjectArenaScrapAlloc_Deallocate(this, freeList);
            freeList = next;
        }
    }
}
}   // namespace f4m_1403d9020

// @f4 0x1403d9180
// BSTObjectArena<NiPointer<BSLeafAnimNode>,BSTObjectArenaScrapAlloc,32>::Clear   bstobjectarena.h:367
namespace f4m_1403d9190 {
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);

struct RefObj_1403d9190 {
    virtual void Unused() {}
    virtual void ReleaseThis() = 0;
    long refCount;
    uint32_t DecRef() {
        uint32_t r = (uint32_t)_InterlockedDecrement(&refCount);
        if (r == 0) ReleaseThis();
        return r;
    }
};
struct SmartPtr_1403d9190 {
    RefObj_1403d9190* ptr;
    ~SmartPtr_1403d9190() {
        if (ptr) ptr->DecRef();
    }
};
struct Page_1403d9190 { SmartPtr_1403d9190 items[32]; Page_1403d9190* next; };
struct ChunkQueue_1403d9190 {
    uint64_t unk00; Page_1403d9190* head; Page_1403d9190** tailNext; Page_1403d9190* tail;
    Page_1403d9190* freeList; SmartPtr_1403d9190* headPtr; SmartPtr_1403d9190* curItem; uint32_t count;
    void PopFront(bool freePages) {
        Page_1403d9190* next = head->next;
        if (head == tail) { headPtr = NULL; curItem = NULL; tailNext = &head; tail = NULL; }
        else { curItem = next->items; }
        if (freePages) { BSTObjectArenaScrapAlloc_Deallocate(this, head); }
        else { head->next = freeList; freeList = head; }
        head = next;
    }
    void Clear(bool freePages);
};

// Releases remaining smart pointers and recycles or frees active pages.
// src: reasoned name
void ChunkQueue_1403d9190::Clear(bool freePages) {
    while (count != 0) { curItem->~SmartPtr_1403d9190(); ++curItem; if (curItem >= &head->items[32]) PopFront(freePages); --count; }
    while (head != NULL) { PopFront(freePages); }
    tail = NULL; headPtr = NULL; curItem = NULL; tailNext = &head;
    if (freePages) {
        while (freeList != NULL) { Page_1403d9190* next = freeList->next; BSTObjectArenaScrapAlloc_Deallocate(this, freeList); freeList = next; }
    }
}
}   // namespace f4m_1403d9190

// @f4 0x1403d92e0
// BSTObjectArena<NiPointer<BSTriShape>,BSTObjectArenaScrapAlloc,32>::Clear   bstobjectarena.h:367
namespace f4m_1403d92f0 {
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);

struct RefObj_1403d92f0 {
    virtual void Unused() = 0;
    virtual void ReleaseThis() = 0;
    volatile long refCount;

    uint32_t DecRef() {
        uint32_t r = (uint32_t)_InterlockedDecrement(&refCount);
        if (r == 0) {
            ReleaseThis();
        }
        return r;
    }
};

struct Item_1403d92f0 {
    RefObj_1403d92f0* ptr;

    ~Item_1403d92f0() {
        RefObj_1403d92f0* p = ptr;
        if (p) {
            p->DecRef();
        }
    }
};

struct Page_1403d92f0 {
    Item_1403d92f0 items[32];
    Page_1403d92f0* next;
};

struct ChunkQueue_1403d92f0 {
    uint64_t unk00;
    Page_1403d92f0* head;
    Page_1403d92f0** tailNext;
    Page_1403d92f0* tail;
    Page_1403d92f0* freeList;
    Item_1403d92f0* headPtr;
    Item_1403d92f0* curItem;
    uint32_t count;

    void PopFrontPage(Page_1403d92f0* cur, Page_1403d92f0* next, bool freePages) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        if (freePages) {
            BSTObjectArenaScrapAlloc_Deallocate(this, cur);
        } else {
            cur->next = freeList;
            freeList = head;
        }
        head = next;
    }

    void Clear(bool freePages);
};

// Releases queued reference-counted entries and optionally frees active and free-list pages.
// src: reasoned name
void ChunkQueue_1403d92f0::Clear(bool freePages) {
    while (count != 0) {
        curItem->~Item_1403d92f0();
        Page_1403d92f0* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
            PopFrontPage(cur, cur->next, freePages);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next, freePages);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    if (freePages) {
        while (freeList != NULL) {
            Page_1403d92f0* next = freeList->next;
            BSTObjectArenaScrapAlloc_Deallocate(this, freeList);
            freeList = next;
        }
    }
}
}   // namespace f4m_1403d92f0

// @f4 0x1403d9440
// BSTObjectArena<NiPointer<TESObjectREFR>,BSTObjectArenaScrapAlloc,32>::Clear   bstobjectarena.h:367
namespace f4m_1403d9450 {
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);

struct RefBase_1403d9450 {
    virtual ~RefBase_1403d9450();
    virtual void DeleteThis();
    volatile long refCount;

    void DecRef() {
        if ((_InterlockedDecrement(&refCount) & 0x3FF) == 0) {
            DeleteThis();
        }
    }
};

struct TargetObj_1403d9450 {
    uint8_t pad[0x20];
    RefBase_1403d9450 ref;
};

struct Item_1403d9450 {
    TargetObj_1403d9450* ptr;

    ~Item_1403d9450() {
        TargetObj_1403d9450* p = ptr;
        if (p) {
            p->ref.DecRef();
        }
    }
};

struct Page_1403d9450 {
    Item_1403d9450 items[32];
    Page_1403d9450* next;
};

struct ChunkQueue_1403d9450 {
    uint64_t unk00;
    Page_1403d9450* head;
    Page_1403d9450** tailNext;
    Page_1403d9450* tail;
    Page_1403d9450* freeList;
    Item_1403d9450* headPtr;
    Item_1403d9450* curItem;
    uint32_t count;

    void PopFrontPage(Page_1403d9450* cur, Page_1403d9450* next, bool freePages) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        if (freePages) {
            BSTObjectArenaScrapAlloc_Deallocate(this, cur);
        } else {
            cur->next = freeList;
            freeList = head;
        }
        head = next;
    }

    void Clear(bool freePages);
};

// Releases remaining handle-ref items and clears or frees backing queue pages.
// src: reasoned name
void ChunkQueue_1403d9450::Clear(bool freePages) {
    while (count != 0) {
        curItem->~Item_1403d9450();
        Page_1403d9450* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
            PopFrontPage(cur, cur->next, freePages);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next, freePages);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    if (freePages) {
        while (freeList != NULL) {
            Page_1403d9450* next = freeList->next;
            BSTObjectArenaScrapAlloc_Deallocate(this, freeList);
            freeList = next;
        }
    }
}
}   // namespace f4m_1403d9450

// @f4 0x1403d95b0
// BSTObjectArena<NiPointer<TESObjectREFR>,BSTObjectArenaScrapAlloc,64>::Clear   bstobjectarena.h:367
namespace f4m_1403d95c0 {
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);

struct PadBase_1403d95c0 {
    virtual void Dummy() = 0;
    uint64_t pad[3];
};

struct RefBase_1403d95c0 {
    virtual void Unused() = 0;
    virtual void ReleaseThis() = 0;
    volatile long refCount;
};

struct RefObj_1403d95c0 : PadBase_1403d95c0, RefBase_1403d95c0 {
    uint32_t DecRef() {
        RefBase_1403d95c0* b = static_cast<RefBase_1403d95c0*>(this);
        uint32_t r = (uint32_t)_InterlockedDecrement(&b->refCount);
        if ((r & 0x3ff) == 0) {
            b->ReleaseThis();
        }
        return r;
    }
};

struct Item_1403d95c0 {
    RefObj_1403d95c0* ptr;

    ~Item_1403d95c0() {
        RefObj_1403d95c0* p = ptr;
        if (p) {
            p->DecRef();
        }
    }
};

struct Page_1403d95c0 {
    Item_1403d95c0 items[64];
    Page_1403d95c0* next;
};

struct ChunkQueue_1403d95c0 {
    uint64_t unk00;
    Page_1403d95c0* head;
    Page_1403d95c0** tailNext;
    Page_1403d95c0* tail;
    Page_1403d95c0* freeList;
    Item_1403d95c0* headPtr;
    Item_1403d95c0* curItem;
    uint32_t count;

    void PopFrontPage(Page_1403d95c0* cur, Page_1403d95c0* next, bool freePages) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        if (freePages) {
            BSTObjectArenaScrapAlloc_Deallocate(this, cur);
        } else {
            cur->next = freeList;
            freeList = head;
        }
        head = next;
    }

    void Clear(bool freePages);
};

// Releases queued 10-bit refcounted smart pointers and optionally frees active and free-list pages.
// src: reasoned name
void ChunkQueue_1403d95c0::Clear(bool freePages) {
    while (count != 0) {
        curItem->~Item_1403d95c0();
        Page_1403d95c0* cur = head;
        ++curItem;
        if (curItem >= &cur->items[64]) {
            PopFrontPage(cur, cur->next, freePages);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next, freePages);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    if (freePages) {
        while (freeList != NULL) {
            Page_1403d95c0* next = freeList->next;
            BSTObjectArenaScrapAlloc_Deallocate(this, freeList);
            freeList = next;
        }
    }
}
}   // namespace f4m_1403d95c0

// @f4 0x1403d9860
// BSTObjectArena<hknpBodyCinfo,BSTObjectArenaScrapAlignAlloc<16>,32>::ClearFront   bstobjectarena.h:346
namespace f4m_1403d9870 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x8];
    Object3* m8; // +0x8
    uint8_t pad10[0x20];
    Object2* m30; // +0x30
    int m38; // +0x38
};

struct Object2
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
    uint8_t pad21[0x37];
    void* m58; // +0x58
};

struct Object3
{
    uint8_t pad0[0xc00];
    unsigned char mc00; // +0xc00
};


void* BSTObjectArena_RemoveHeadPage_2(Object*, int);
void* hkStringPtr_dtor(void*);

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void BSTObjectArena_ClearFront_2(Object* apArg1, unsigned char apArg2)
{
    Object2* value2 = apArg1->m30;
    if (apArg1->m30->m58 != 0)
    {
        void* value = apArg1->m30;
        HkRemoveReference(apArg1->m30->m58);
        value2 = (Object2*)value;
    }
    value2->m58 = 0;
    hkStringPtr_dtor(&value2->m20);
    Object3* value4 = apArg1->m8;
    (*(__int64*)&apArg1->m30) += 0x60;
    if ((void*)apArg1->m30 >= (void*)&value4->mc00)
    {
        BSTObjectArena_RemoveHeadPage_2(apArg1, apArg2);
    }
    --apArg1->m38;
}
}   // namespace f4m_1403d9870

// @f4 0x1403d9900
// BSTObjectArena<NiPointer<Actor>,BSTObjectArenaScrapAlloc,64>::ClearFront   bstobjectarena.h:346
namespace f4m_1403d9910 {
extern "C" void BSTObjectArena_RemoveHeadPage_3(void* self, uint8_t flag);

// The reference counted part of an entry.
// src: reasoned name
struct RefCounted {
    virtual void DeleteThis(uint32_t flags);  // slot 0
    virtual void Release();                   // slot 1
    volatile long refCount;                   // +0x08
};

// An entry with its counted payload at +0x20.
// src: reasoned name
struct Entry {
    char pad0[0x20];
    RefCounted counted;  // +0x20
};

// A cursor walking an array of entry pointers.
// src: reasoned name
struct Cursor {
    char pad0[8];
    void* base;        // +0x08
    char pad10[0x20];
    Entry** current;   // +0x30
    uint32_t counter;  // +0x38
};

// Releases the current entry, advances the cursor and refills when the block is done.
// src: reasoned name
void AdvanceCursor(Cursor* self, bool flag)
{
    Entry* entry = *self->current;
    if (entry) {
        RefCounted* counted = &entry->counted;
        long count = _InterlockedDecrement(&counted->refCount);
        if ((count & 0x3ff) == 0)
            counted->Release();
    }
    self->current = reinterpret_cast<Entry**>(reinterpret_cast<char*>(self->current) + 8);
    if (reinterpret_cast<char*>(self->current) >= reinterpret_cast<char*>(self->base) + 0x200)
        BSTObjectArena_RemoveHeadPage_3(self, flag);
    --self->counter;
}
}   // namespace f4m_1403d9910

// @f4 0x1403d9970
// BSTObjectArena<NiPointer<BSLeafAnimNode>,BSTObjectArenaScrapAlloc,32>::ClearFront   bstobjectarena.h:346
namespace f4m_1403d9980 {
// A reference-counted object; the second virtual slot is its release.  src: reasoned name
struct ReferencedObject {
    virtual void Destroy();
    virtual void Release();
    int32_t refCount;  // +0x08
};

// One 0x100-byte block of entry pointers; the next block follows the entries.
// src: reasoned name
struct EntryBlock {
    ReferencedObject* entries[0x20];  // +0x000
    EntryBlock* next;                 // +0x100
};

// A list of entry blocks walked by a cursor.  src: reasoned name
struct EntryList {
    char pad00[8];           // +0x00
    EntryBlock* block;       // +0x08
    char pad10[0x20];        // +0x10
    ReferencedObject** cursor;  // +0x30
    uint32_t count;          // +0x38
};

extern "C" void BSTObjectArena_RemoveHeadPage_4(EntryList* self, bool trim);

// Releases the entry under the cursor, then advances and trims the block when
// it is exhausted.  src: reasoned name
void PopEntry(EntryList* self, bool trim)
{
    ReferencedObject* object = *self->cursor;
    if (object != NULL) {
        long count = _InterlockedDecrement((long*)&object->refCount);
        if (count == 0)
            object->Release();
    }

    ++self->cursor;
    if (self->cursor >= (ReferencedObject**)((char*)self->block + 0x100))
        BSTObjectArena_RemoveHeadPage_4(self, trim);

    --self->count;
}
}   // namespace f4m_1403d9980

// @f4 0x1403d99d0
// BSTObjectArena<NiPointer<BSTriShape>,BSTObjectArenaScrapAlloc,32>::ClearFront   bstobjectarena.h:346
namespace f4m_1403d99e0 {
// NiRefObject (reasoned name: the engine base of reference-counted objects): the count at +8, deleted through its second virtual when the count reaches zero.
struct NiRefObject
{
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0)
			DeleteThis();
		return count;
	}

	volatile long m_refCount;
};

struct SmartPointerQueue;
void BSTObjectArena_RemoveHeadPage_5(SmartPointerQueue* a_queue, bool a_flag);

// A queue of smart pointers kept in blocks of 32 entries; the read cursor at +0x30, the count at +0x38.
struct SmartPointerQueue
{
	void* m_unk00;
	NiRefObject** m_block;
	void* m_unk10;
	void* m_unk18;
	void* m_unk20;
	void* m_unk28;
	NiRefObject** m_cursor;
	int m_count;

	void BSTObjectArena_ClearFront_3(bool a_flag);
};

// Pops the front entry: releases the object it holds, advances the cursor (moving to the next block when this one is
// used up) and lowers the count.
void SmartPointerQueue::BSTObjectArena_ClearFront_3(bool a_flag)
{
	NiRefObject* object = *m_cursor;
	if (object)
		object->DecRefCount();

	++m_cursor;
	if (m_cursor >= m_block + 32)
		BSTObjectArena_RemoveHeadPage_5(this, a_flag);
	--m_count;
}
}   // namespace f4m_1403d99e0

// @f4 0x1403d9a30
// BSTObjectArena<NiPointer<TESObjectREFR>,BSTObjectArenaScrapAlloc,32>::ClearFront   bstobjectarena.h:346
namespace f4m_1403d9a40 {
// BSTObjectArena_ClearFront_4: drops the front entry of a block-based queue of handle-counted objects. The
// entry's reference is released, the cursor steps to the next slot, and a_flag is passed on when
// the cursor runs off the end of its 32-slot block.

class HandleRefCounted
{
public:
    virtual ~HandleRefCounted();
    virtual void DeleteThis();

    volatile long refCountAndFlags;
};

class QueueObjectBase
{
public:
    virtual ~QueueObjectBase();

    unsigned char pad08[0x18];
};

class QueueObject : public QueueObjectBase, public HandleRefCounted
{
};

struct ObjectQueue
{
    void* unk00;
    QueueObject** block;
    unsigned char pad10[0x20];
    QueueObject** front;
    int count;
};

void BSTObjectArena_RemoveHeadPage_6(ObjectQueue* a_queue, bool a_flag);

void BSTObjectArena_ClearFront_4(ObjectQueue* a_queue, bool a_flag)
{
    QueueObject* object = *a_queue->front;
    if (object) {
        HandleRefCounted* counted = object;
        if ((_InterlockedDecrement(&counted->refCountAndFlags) & 0x3ff) == 0) {
            counted->DeleteThis();
        }
    }
    ++a_queue->front;
    if (a_queue->front >= a_queue->block + 32) {
        BSTObjectArena_RemoveHeadPage_6(a_queue, a_flag);
    }
    --a_queue->count;
}
}   // namespace f4m_1403d9a40

// @f4 0x1403d9aa0
// BSTObjectArena<NiPointer<TESObjectREFR>,BSTObjectArenaScrapAlloc,64>::ClearFront   bstobjectarena.h:346
namespace f4m_1403d9ab0 {
struct ReferenceCount
{
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long packedCount;
};

struct QueuedReference
{
    uint8_t referenceState[0x20];
    ReferenceCount counted;
};

struct ReferenceQueue
{
    void* blocks;
    QueuedReference** frontBlock;
    uint8_t blockState[0x20];
    QueuedReference** front;
    uint32_t count;

    void BSTObjectArena_ClearFront_5(bool releaseBlock);
};

void BSTObjectArena_RemoveHeadPage_7(ReferenceQueue* queue, bool releaseBlock);

void ReferenceQueue::BSTObjectArena_ClearFront_5(bool releaseBlock)
{
    QueuedReference* reference = *front;
    if (reference)
    {
        ReferenceCount* counted = &reference->counted;
        const long remaining = _InterlockedExchangeAdd(&counted->packedCount, -1) - 1;
        if ((remaining & 0x3ff) == 0)
            counted->DeleteThis();
    }

    ++front;
    if (front >= frontBlock + 64)
        BSTObjectArena_RemoveHeadPage_7(this, releaseBlock);
    --count;
}
}   // namespace f4m_1403d9ab0

// @f4 0x1403d9c40
// ConcreteFormFactory<TESObjectCELL,63>::Create   tesform.h:210
namespace f4m_1403d9c50 {
class MemoryManager;
class TESObjectCELL;
enum class ENUM_FORM_ID : int;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern TESObjectCELL* TESObjectCELL_ctor(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<TESObjectCELL, static_cast<ENUM_FORM_ID>(63)> {
public:
    virtual ~ConcreteFormFactory();
    virtual TESObjectCELL* DoCreate();
};

// src: RTTI identifies the factory specialization. The modding community names slot 1 DoCreate.
TESObjectCELL* ConcreteFormFactory<TESObjectCELL, static_cast<ENUM_FORM_ID>(63)>::DoCreate()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t formSize = 0xf0;
    void* storage = MemoryManager_Allocate(&DAT_1438cc980, formSize, 0, false);
    if (storage) {
        return TESObjectCELL_ctor(storage);
    }
    return nullptr;
}
}   // namespace f4m_1403d9c50

// @f4 0x1403d9c90
// BSTList<NiPointer<TESObjectREFR>,BSTListScrapAllocator>::CreateList   bstlist.inl:1057
namespace f4m_1403d9ca0 {
extern "C" void MemoryManager_UpdateInitState(void* self, void* name);
extern "C" void* MemoryManager_GetThreadScrapHeap(void* self);
extern "C" void* ScrapHeap_Allocate(void* heap, uint32_t size, uint32_t align);

extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct List_1403d9ca0 {
    void* head;
};

extern "C" bool BSTList_CreateList(List_1403d9ca0* self)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    void* node = ScrapHeap_Allocate(heap, 0x18, 8);
    self->head = node;
    if (node != nullptr) {
        *(void**)node = node;
        void* head = self->head;
        *(void**)((uint8_t*)head + 8) = head;
    }
    return self->head != nullptr;
}
}   // namespace f4m_1403d9ca0

// @f4 0x1403d9d00
// BSTList<NiPointer<TESObjectREFR>,BSTListScrapAllocator>::CreateNode   bstlist.inl:1095
namespace f4m_1403d9d10 {
struct MemoryManager;
struct ScrapHeap;
struct ScrapListAllocator;

struct SharedObject
{
    const void* vtable;
    void* owner;
    void* metadata;
    void* context;
    uint64_t identifier;
    long references;
};

struct SharedObjectPtr
{
    SharedObject* object;

    SharedObjectPtr(const SharedObjectPtr& source)
    {
        object = source.object;
        SharedObject* retained = source.object;
        if (retained)
        {
            _InterlockedIncrement(&retained->references);
        }
        object = retained;
    }
};

struct ScrapListNode
{
    ScrapListNode* next;
    ScrapListNode* previous;
    SharedObjectPtr value;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
void* ScrapHeap_Allocate(ScrapHeap* heap, size_t size, size_t alignment);

inline ScrapHeap* GetThreadScrapHeap()
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
}

ScrapListNode* BSTList_CreateNode(ScrapListAllocator*, const SharedObjectPtr& source)
{
    ScrapListNode* node = static_cast<ScrapListNode*>(
        ScrapHeap_Allocate(GetThreadScrapHeap(), sizeof(ScrapListNode), __alignof(ScrapListNode)));
    if (node)
    {
        new (&node->value) SharedObjectPtr(source);
    }
    return node;
}
}   // namespace f4m_1403d9d10

// @f4 0x1403d9d70
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSMultiBoundNode *,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_1403d9d80 {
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
}   // namespace f4m_1403d9d80

// @f4 0x1403d9db0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,NiNode *,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_1403d9dc0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_2(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1403d9dc0

// @f4 0x1403d9df0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,TESForm *,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_1403d9e00 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_3(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1403d9e00

// @f4 0x1403d9e30
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,NiPointer<BSMultiBoundNode>,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_1403d9e40 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_4(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1403d9e40

// @f4 0x1403d9e70
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSTSmartPointer<BGSWaterCollisionManager::BGSWaterUpdateI,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<BGSWaterCollisionManager::BGSWaterUpdateI,   bstscattertable.h:1666
namespace f4m_1403d9e80 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_5(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1403d9e80

// @f4 0x1403d9ed0
// DFALL<NiTListItem<TESObjectCELL *> >::Deallocate   nitdefaultallocator.h:34
namespace f4m_1403d9ee0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void DFALL_Deallocate(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1403d9ee0

// @f4 0x1403d9f10
// NiTPointerListBase<DFALL<NiTListItem<TESObjectCELL *> >,TESObjectCELL *>::DeleteItem   nitpointerlistbase.inl:50
namespace f4m_1403d9f20 {
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

struct PooledNode1403d9f20 {
    void* unk00;
    void* unk08;
    void* next;
};

struct NodeAllocator1403d9f20 {
    void Free(PooledNode1403d9f20* node);
};

// src: reasoned name (clears the node's link and returns it to the memory pool)
void NodeAllocator1403d9f20::Free(PooledNode1403d9f20* node)
{
    node->next = 0;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(DAT_1438cc980, node, 0);
}
}   // namespace f4m_1403d9f20

// @f4 0x1403da050
// BSTArray<BSTTuple<NiPointer<bhkNPCollisionObjectBase>,unsigned int>,BSScrapArrayAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_1403da060 {
struct RefCounted_1403da060
{
    virtual void unk00();
    virtual void unk08();

    uint32_t refCount;
    uint32_t unk0c;
};

struct Slot_1403da060
{
    RefCounted_1403da060* object;
    uint64_t unk08;
};

struct SlotArray_1403da060
{
    uint64_t unk00;
    Slot_1403da060* slots;
};

void BSTArray_DestructItems(SlotArray_1403da060* array, uint32_t first, uint32_t count)
{
    Slot_1403da060* slot = &array->slots[first];
    for (uint32_t i = 0; i < count; ++i)
    {
        RefCounted_1403da060* object = slot->object;
        if (object && _InterlockedDecrement((long*)&object->refCount) == 0)
            object->unk08();
        ++slot;
    }
}
}   // namespace f4m_1403da060

// @f4 0x1403da0a0
// BSTArray<CELLJobs::AnimatedRefJobData,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_1403da0b0 {
// MSVC recognizes this name as an intrinsic; declare it explicitly so the
// translation unit builds without pulling in a platform header.
extern "C" long _InterlockedDecrement(volatile long* addend);

// Refcounted target: vtable pointer at +0, refcount at +8.
struct RefTarget {
    virtual void vfn0() = 0;
    virtual void vfn1() = 0;
    volatile long refCount;   // +8
};

struct Element {
    RefTarget* target;   // +0
    uint64_t unk08;
    uint64_t unk10;
};

struct Holder {
    Element* data;   // +0
};

// Releases the refcounted target held by each element in a range.
void BSTArray_DestructItems_2(Holder* self, uint32_t start, uint32_t count)
{
    Element* elem = self->data + start;
    for (uint32_t i = 0; i < count; ++i) {
        RefTarget* p = elem->target;
        if (p) {
            if (_InterlockedDecrement(&p->refCount) == 0)
                p->vfn1();
        }
        ++elem;
    }
}
}   // namespace f4m_1403da0b0

// @f4 0x1403da110
// BSTArray<NiPointer<NiNode>,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_1403da120 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void BSTArray_DestructItems_3(RefCounted*** apThis, unsigned int auiStart, unsigned int auiCount)
{
	RefCounted** ppEntry = *apThis + auiStart;
	for (unsigned int i = 0; i < auiCount; ++i)
	{
		RefCounted* pObject = ppEntry[i];
		if (pObject && !_InterlockedDecrement(&pObject->iRefCount))
			pObject->DeleteThis();
	}
}
}   // namespace f4m_1403da120

// @f4 0x1403da160
// BSTArray<NiPointer<TESObjectREFR>,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_1403da170 {
struct BSHandleRefObject
{
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    uint32_t refCount;
};

struct TESObjectREFR
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    BSHandleRefObject handleRefObject;
};

struct RefPointerArray
{
    TESObjectREFR** data;
};

void BSTArray_DestructItems_4(RefPointerArray* array, uint32_t start, uint32_t count)
{
    TESObjectREFR** entry = array->data + start;
    for (uint32_t i = 0; i < count; ++i)
    {
        TESObjectREFR* ref = entry[i];
        if (ref)
        {
            BSHandleRefObject* obj = &ref->handleRefObject;
            if ((_InterlockedDecrement((long*)&obj->refCount) & 0x3FF) == 0)
                obj->DeleteThis();
        }
    }
}
}   // namespace f4m_1403da170

// @f4 0x1403da630
// BSTHashMapBase<BSTHashMapTraits<unsigned int,NiPointer<NiNode>,BSTDefaultScatterTable<unsigned int,NiPointer<NiNode> > > >::GetAt   bsthashmap.h:211
namespace f4m_1403da640 {
// BSTHashMapBase_GetAt: hashes a 32-bit key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);  // hashes a 32-bit key

struct Table_1403da640
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_GetAt_5(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* a_value);
};

struct Owner_1403da640
{
	void*           vtbl;   // 00
	Table_1403da640 table;  // 08

	void BSTHashMapBase_GetAt(const uint32_t& a_key, void* a_value);
};
void Owner_1403da640::BSTHashMapBase_GetAt(const uint32_t& a_key, void* a_value)
{
	Table_1403da640* t = &table;
	uint32_t hash;
	BSCRC32_GenerateCRC(&hash, a_key, 0);
	t->BSTScatterTableKernel_GetAt_5(t->entries, hash, a_key, a_value);
}
}   // namespace f4m_1403da640

// @f4 0x1403da690
// BSTHashMapBase<BSTHashMapTraits<BSGeometry *,NiPointer<BSFadeNode>,BSTDefaultScatterTable<BSGeometry *,NiPointer<BSFadeNode> > > >::GetAt   bsthashmap.h:211
namespace f4m_1403da6a0 {
struct HashTable;

void BSCRC32_GenerateCRC_2(uint32_t& hash, void* key, uint32_t seed);  // CalculateCRC32_64 (src: F4SE 0.6.23 GameUtilities.cpp)
bool BSTScatterTableKernel_GetAt_3(HashTable* table, void* entries, uint32_t hash, void* const& key, void*& value);

struct HashTable
{
    bool Lookup(void* const& key, void*& value)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_2(hash, key, 0);
        return BSTScatterTableKernel_GetAt_3(this, entries, hash, key, value);
    }

    uint8_t unknown000[0x20];
    void* entries;
};

struct TableOwner
{
    uint8_t unknown000[0x8];
    HashTable table;
};

// Looks a key up in the owner's table and returns whether it was found.
bool BSTHashMapBase_GetAt_2(TableOwner* owner, void* const& key, void*& value)
{
    return owner->table.Lookup(key, value);
}
}   // namespace f4m_1403da6a0

// @f4 0x1403da790
// BSTHashMapBase<BSTHashMapTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,NiPointer<BSMultiBoundNode>,BSTDefaultScatterTable<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,   bsthashmap.h:211
namespace f4m_1403da7a0 {
// BSTHashMapBase_GetAt_3: hashes a 32-bit key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);  // hashes a 32-bit key

struct Table_1403da7a0
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_GetAt_4(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* a_value);
};

struct Owner_1403da7a0
{
	void*           vtbl;   // 00
	Table_1403da7a0 table;  // 08

	void BSTHashMapBase_GetAt_3(const uint32_t& a_key, void* a_value);
};
void Owner_1403da7a0::BSTHashMapBase_GetAt_3(const uint32_t& a_key, void* a_value)
{
	Table_1403da7a0* t = &table;
	uint32_t hash;
	BSCRC32_GenerateCRC(&hash, a_key, 0);
	t->BSTScatterTableKernel_GetAt_4(t->entries, hash, a_key, a_value);
}
}   // namespace f4m_1403da7a0

// @f4 0x1403da7f0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,NiPointer<NiNode>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEn   bstscattertable.h:301
namespace f4m_1403da800 {
// One slot of a hash table keyed by a 32-bit id.
struct IDHashEntry {
    uint32_t key;
    void* value;
    IDHashEntry* next;
};

// The header of that hash table.
struct IDHashTable {
    uint32_t pad;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    IDHashEntry* sentinel;
};

// src: reasoned name: finds the entry for key in the chain its hash selects
IDHashEntry* IDHashTableFind(IDHashTable* table, IDHashEntry* entries, uint32_t hash, const uint32_t* key)
{
    IDHashEntry* result = 0;
    if (entries) {
        IDHashEntry* entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}
}   // namespace f4m_1403da800

// @f4 0x1403da850
// BSTScatterTableKernel<BSTScatterTableTraits<BSGeometry *,NiPointer<BSFadeNode>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSGeometry *>,BSTScatterTableHeapAllocator<BSTScatterTab   bstscattertable.h:301
namespace f4m_1403da860 {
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

    TableEntry* BSTScatterTableKernel_GetAt_6(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_6(TableEntry* table, uint32_t hash, const uint64_t& key) const {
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
}   // namespace f4m_1403da860

// @f4 0x1403da8b0
// BSTScatterTableKernel<BSTScatterTableTraits<NiNode *,TESObjectREFR *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiNode *>,BSTScatterTableScrapAllocator<BSTScatterTableEntry<NiNod   bstscattertable.h:301
namespace f4m_1403da8c0 {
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

    TableEntry* BSTScatterTableKernel_GetAt_7(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_7(TableEntry* table, uint32_t hash, const uint64_t& key) const {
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
}   // namespace f4m_1403da8c0

// @f4 0x1403da910
// BSTScatterTableKernel<BSTScatterTableTraits<bhkPhysicsSystem *,bhkPhysicsSystem *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<bhkPhysicsSystem *>,BSTScatterTableScrapAllocator<BST   bstscattertable.h:301
namespace f4m_1403da920 {
struct FUN_1403da920_Entry {
    uint64_t key;
    uint64_t value;
    FUN_1403da920_Entry* next;
};

struct FUN_1403da920_Table {
    uint32_t reserved;
    uint32_t capacity;
    uint64_t pad;
    FUN_1403da920_Entry* sentinel;
};

// Finds the entry holding the key in the hash chain selected by the hash, or null.
FUN_1403da920_Entry* BSTScatterTableKernel_GetAt_8(FUN_1403da920_Table* table, FUN_1403da920_Entry* entries, uint32_t hash, const uint64_t* key)
{
    FUN_1403da920_Entry* result = 0;
    if (entries) {
        FUN_1403da920_Entry* entry = &entries[(table->capacity - 1) & hash];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}
}   // namespace f4m_1403da920

// @f4 0x1403da970
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,NiPointer<BSMultiBoundNode>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BS   bstscattertable.h:301
namespace f4m_1403da980 {
struct TableEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_9(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_9(TableEntry* table, uint32_t hash, const uint32_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint32_t k = key;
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
}   // namespace f4m_1403da980

// @f4 0x1403daaa0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,NiPointer<NiNode>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntr   bstscattertable.h:1133
namespace f4m_1403daab0 {
// BSTScatterTableBase_GetAtImpl: hashes a 32-bit key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);  // hashes a 32-bit key

struct Table_1403daab0
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_GetAt_5(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* a_value);
	void BSTScatterTableBase_GetAtImpl(const uint32_t& a_key, void* a_value);
};

void Table_1403daab0::BSTScatterTableBase_GetAtImpl(const uint32_t& a_key, void* a_value)
{
	Table_1403daab0* t = this;
	uint32_t hash;
	BSCRC32_GenerateCRC(&hash, a_key, 0);
	t->BSTScatterTableKernel_GetAt_5(t->entries, hash, a_key, a_value);
}
}   // namespace f4m_1403daab0

// @f4 0x1403daaf0
// BSTScatterTableBase<BSTScatterTableTraits<BSGeometry *,NiPointer<BSFadeNode>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSGeometry *>,BSTScatterTableHeapAllocator<BSTScatterTable   bstscattertable.h:1133
namespace f4m_1403dab00 {
// BSTScatterTableBase_GetAtImpl_2: hashes a pointer key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_2(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table_1403dab00
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_GetAt_3(void* a_entries, uint32_t a_hash, void* const& a_key, void* a_value);
	void BSTScatterTableBase_GetAtImpl_2(void* const& a_key, void* a_value);
};

void Table_1403dab00::BSTScatterTableBase_GetAtImpl_2(void* const& a_key, void* a_value)
{
	Table_1403dab00* t = this;
	uint32_t hash;
	BSCRC32_GenerateCRC_2(&hash, a_key, 0);
	t->BSTScatterTableKernel_GetAt_3(t->entries, hash, a_key, a_value);
}
}   // namespace f4m_1403dab00

// @f4 0x1403dab50
// BSTScatterTableBase<BSTScatterTableTraits<NiNode *,TESObjectREFR *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiNode *>,BSTScatterTableScrapAllocator<BSTScatterTableEntry<NiNode    bstscattertable.h:1133
namespace f4m_1403dab60 {
void BSCRC32_GenerateCRC_2(uint32_t *hash, const void *key, uint32_t unk);

// One chained entry of the map: the key, the value and the next entry.
struct HashEntry {
    const void *key;    // +0x00
    uint64_t value;     // +0x08
    HashEntry *next;    // +0x10
};

// The map: a bucket array of chained entries plus the end marker it stops at.
struct HashTable {
    uint32_t unk000;      // +0x00
    uint32_t mask;        // +0x04
    uint32_t unk008;      // +0x08
    uint32_t unk00c;      // +0x0c
    HashEntry *end;       // +0x10
    uint64_t unk018;      // +0x18
    HashEntry *buckets;   // +0x20
};

bool BSTScatterTableBase_GetAtImpl_3(HashTable *table, const void **key, uint64_t *out)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *key, 0);

    HashEntry *found = 0;
    HashEntry *buckets = table->buckets;
    if (buckets) {
        uint64_t index = (table->mask - 1) & (uint64_t)hash;
        HashEntry *entry = &buckets[index];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry)
                    break;
            } while (entry != table->end);
        }
    }

    bool result = found != 0;
    if (result)
        *out = found->value;

    return result;
}
}   // namespace f4m_1403dab60

// @f4 0x1403dabf0
// BSTScatterTableBase<BSTScatterTableTraits<bhkPhysicsSystem *,bhkPhysicsSystem *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<bhkPhysicsSystem *>,BSTScatterTableScrapAllocator<BSTSc   bstscattertable.h:1133
namespace f4m_1403dac00 {
void BSCRC32_GenerateCRC_2(uint32_t* result, uint64_t key, uint32_t seed);

struct HashEntry_1403dac00
{
    uint64_t key;
    uint64_t value;
    HashEntry_1403dac00* next;
};

struct HashMap_1403dac00
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashEntry_1403dac00* sentinel;
    uint64_t unk18;
    HashEntry_1403dac00* entries;
};

bool BSTScatterTableBase_GetAtImpl_4(HashMap_1403dac00* map, const uint64_t* key, uint64_t* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *key, 0);
    HashEntry_1403dac00* found = nullptr;
    if (map->entries) {
        HashEntry_1403dac00* entry = &map->entries[hash & (map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != map->sentinel);
        }
    }
    bool result = found != nullptr;
    if (result) {
        *value = found->value;
    }
    return result;
}
}   // namespace f4m_1403dac00

// @f4 0x1403dad10
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,NiPointer<BSMultiBoundNode>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPo   bstscattertable.h:1133
namespace f4m_1403dad20 {
// BSTScatterTableBase_GetAtImpl_5: hashes a 32-bit key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);  // hashes a 32-bit key

struct Table_1403dad20
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_GetAt_4(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* a_value);
	void BSTScatterTableBase_GetAtImpl_5(const uint32_t& a_key, void* a_value);
};

void Table_1403dad20::BSTScatterTableBase_GetAtImpl_5(const uint32_t& a_key, void* a_value)
{
	Table_1403dad20* t = this;
	uint32_t hash;
	BSCRC32_GenerateCRC(&hash, a_key, 0);
	t->BSTScatterTableKernel_GetAt_4(t->entries, hash, a_key, a_value);
}
}   // namespace f4m_1403dad20

// @f4 0x1403daf10
// ConcreteFormFactory<TESObjectCELL,63>::GetFormID   tesform.h:219
namespace f4m_1403daf20 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: TESObjectCELL factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetTESObjectCELLFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x3f);
}
}   // namespace f4m_1403daf20

// @f4 0x1403daf20
// ConcreteFormFactory<TESObjectCELL,63>::GetFormName   tesform.h:215
namespace f4m_1403daf30 {
class TESObjectCELLFactory
{
public:
    virtual ~TESObjectCELLFactory();
    virtual const char* ConcreteFormFactory_GetFormName() const;

private:
    const char* formName;
};

const char* TESObjectCELLFactory::ConcreteFormFactory_GetFormName() const
{
    return formName;
}
}   // namespace f4m_1403daf30

// @f4 0x1403daf40
// NiTListBase<DFALL<NiTListItem<TESObjectCELL *> >,TESObjectCELL *>::GetHeadPos   nitlistbase.inl:48
namespace f4m_1403daf50 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_1403daf50 {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t NiTListBase_GetHeadPos(Owner_1403daf50* p) { return p->value; }
}   // namespace f4m_1403daf50

// @f4 0x1403daf60
// BSTArray<LOADED_CELL_DATA::AnimatedRefObject,BSTArrayHeapAllocator>::GetIndex   bstarray.inl:865
namespace f4m_1403daf70 {
int64_t BSTArray_GetIndex(uintptr_t rcx, uintptr_t rdx)
{
    int64_t a = *reinterpret_cast<int64_t*>(rdx);
    int64_t b = *reinterpret_cast<int64_t*>(rcx);
    return (a - b) >> 3;
}
}   // namespace f4m_1403daf70

// @f4 0x1403daf80
// BSTArray<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator>::GetIndex   bstarray.inl:865
namespace f4m_1403daf90 {
typedef uint8_t Entry[4];

// src: REASONED counts the entries between the two referenced pointers.
ptrdiff_t Count4ByteEntriesFrom0To0(const Entry* const* start, const Entry* const* finish) {
    return finish[0] - start[0];
}
}   // namespace f4m_1403daf90

// @f4 0x1403daf90
// BSTArray<NiPointer<TESObjectREFR>,BSTArrayHeapAllocator>::GetIndex   bstarray.inl:865
namespace f4m_1403dafa0 {
int64_t BSTArray_GetIndex_2(uintptr_t rcx, uintptr_t rdx)
{
    int64_t a = *reinterpret_cast<int64_t*>(rdx);
    int64_t b = *reinterpret_cast<int64_t*>(rcx);
    return (a - b) >> 3;
}
}   // namespace f4m_1403dafa0

// @f4 0x1403dafa0
// BSTScrapSet<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> > >::GetIsElement   bstscrapset.h:56
namespace f4m_1403dafb0 {
void BSTBTreePolicy_QContainsKeyImpl();

void BSTScrapSet_GetIsElement(void)
{
    BSTBTreePolicy_QContainsKeyImpl();
    return;
}
}   // namespace f4m_1403dafb0

// @f4 0x1403db0e0
// BSTScatterTableKernel<BSTScatterTableTraits<NiNode *,TESObjectREFR *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiNode *>,BSTScatterTableScrapAllocator<BSTScatterTableEntry<NiNod   bstscattertable.h:236
namespace f4m_1403db0f0 {
// BSTScatterTableEntry<NiNode*, TESObjectREFR*>: one slot of the hash table.
struct NiNodeTESObjectREFREntry {
    void* key;
    void* value;
    NiNodeTESObjectREFREntry* next;
};

// BSTScatterTableKernel for keys NiNode* and values TESObjectREFR*: the counts of a hash table.
struct NiNodeTESObjectREFREntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    NiNodeTESObjectREFREntry* BSTScatterTableKernel_GetNewEntry(NiNodeTESObjectREFREntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
NiNodeTESObjectREFREntry* NiNodeTESObjectREFREntryKernel::BSTScatterTableKernel_GetNewEntry(NiNodeTESObjectREFREntry* entries)
{
    NiNodeTESObjectREFREntry* entry = nullptr;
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
}   // namespace f4m_1403db0f0

// @f4 0x1403db140
// BSTScatterTableKernel<BSTScatterTableTraits<bhkPhysicsSystem *,bhkPhysicsSystem *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<bhkPhysicsSystem *>,BSTScatterTableScrapAllocator<BST   bstscattertable.h:236
namespace f4m_1403db150 {
// BSTScatterTableEntry<bhkPhysicsSystem*, bhkPhysicsSystem*>: one slot of the hash table.
struct BhkPhysicsSystemBhkPhysicsSystemEntry {
    void* key;
    void* value;
    BhkPhysicsSystemBhkPhysicsSystemEntry* next;
};

// BSTScatterTableKernel for keys bhkPhysicsSystem* and values bhkPhysicsSystem*: the counts of a hash table.
struct BhkPhysicsSystemBhkPhysicsSystemEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BhkPhysicsSystemBhkPhysicsSystemEntry* BSTScatterTableKernel_GetNewEntry_2(BhkPhysicsSystemBhkPhysicsSystemEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BhkPhysicsSystemBhkPhysicsSystemEntry* BhkPhysicsSystemBhkPhysicsSystemEntryKernel::BSTScatterTableKernel_GetNewEntry_2(BhkPhysicsSystemBhkPhysicsSystemEntry* entries)
{
    BhkPhysicsSystemBhkPhysicsSystemEntry* entry = nullptr;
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
}   // namespace f4m_1403db150

// @f4 0x1403db1a0
// BSTScatterTableKernel<BSTScatterTableTraits<BSTSmartPointer<BGSWaterCollisionManager::BGSWaterUpdateI,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<BGSWaterCollisionManager::BGSWaterUpdateI,BSTSma   bstscattertable.h:236
namespace f4m_1403db1b0 {
struct HashEntry_1403db1b0
{
    uint64_t value;     // 00
    HashEntry_1403db1b0* next;    // 08
};

struct HashTable_1403db1b0
{
    uint32_t unk00;       // 00
    uint32_t capacity;    // 04
    uint32_t freeCount;   // 08
    uint32_t freeOffset;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
HashEntry_1403db1b0* BSTScatterTableKernel_GetNewEntry_3(HashTable_1403db1b0* table, HashEntry_1403db1b0* entries)
{
    HashEntry_1403db1b0* result = 0;
    if (table->freeCount != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeOffset = (table->freeOffset - 1) & mask;
            HashEntry_1403db1b0* entry = &entries[table->freeOffset];
            if (entry->next == 0) {
                result = entry;
            }
        } while (result == 0);
        --table->freeCount;
    }
    return result;
}
}   // namespace f4m_1403db1b0

// @f4 0x1403db1f0
// NiTPointerListBase<DFALL<NiTListItem<TESObjectCELL *> >,TESObjectCELL *>::GetNext   nitpointerlistbase.inl:70
namespace f4m_1403db200 {
// A chain of fixed nodes whose head pointer lives inside another object, so this function is
// handed the address of that pointer rather than the pointer itself. Only the first link slot is
// followed and only the address of the payload is handed back, so nothing here claims what the
// other slot holds or what the payload is; the first argument is never consulted either.
struct Node
{
    Node* links[2];
    unsigned long long payload;
};

void* NiTPointerListBase_GetNext(void* context, Node** head)
{
    void* result = &(*head)->payload;
    Node* next = (*head)->links[0];
    *head = next;
    return result;
}
}   // namespace f4m_1403db200

// @f4 0x1403db220
// BSTScatterTableKernel<BSTScatterTableTraits<NiNode *,TESObjectREFR *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiNode *>,BSTScatterTableScrapAllocator<BSTScatterTableEntry<NiNod   bstscattertable.h:171
namespace f4m_1403db230 {
// addr: 0x140cd2190
// src: reasoned name

struct Node140cd2190 {
    char pad[0x10];
    void* field10;
};

Node140cd2190* BSTScatterTableKernel_GetOccupied(Node140cd2190* cur, Node140cd2190* end)
{
    auto keepGoing = [](Node140cd2190* c, Node140cd2190* e) {
        return c < e && c->field10 == nullptr;
    };
    while (keepGoing(cur, end))
        cur = (Node140cd2190*)((char*)cur + 0x18);
    return cur;
}
}   // namespace f4m_1403db230

// @f4 0x1403db240
// BSTScatterTableKernel<BSTScatterTableTraits<TESObjectREFR *,TESObjectREFR *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<TESObjectREFR *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<TES   bstscattertable.h:171
namespace f4m_1403db250 {
// BSTScatterTableKernel_GetOccupied_2: the first entry in [a_begin, a_end) whose pointer at +0x08 is set (a_end when none is).
// src: reasoned (name unknown); the skip test as a call keeps the loop top-tested (chaosen3)
struct Entry_1403db250 {
    uint64_t unk00;  // 00
    void*    value;  // 08
};

// An entry is skipped while it is inside the range and its pointer is empty.
static bool IsEmpty_1403db250(const Entry_1403db250* a_it, const Entry_1403db250* a_end)
{
    return a_it < a_end && a_it->value == 0;
}

Entry_1403db250* BSTScatterTableKernel_GetOccupied_2(Entry_1403db250* a_begin, Entry_1403db250* a_end)
{
    while (IsEmpty_1403db250(a_begin, a_end)) {
        ++a_begin;
    }
    return a_begin;
}
}   // namespace f4m_1403db250

// @f4 0x1403db260
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,NiNode *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESOb   bstscattertable.h:171
namespace f4m_1403db270 {
// addr: 0x140cd2190
// src: reasoned name

struct Node140cd2190 {
    char pad[0x10];
    void* field10;
};

Node140cd2190* BSTScatterTableKernel_GetOccupied_3(Node140cd2190* cur, Node140cd2190* end)
{
    auto keepGoing = [](Node140cd2190* c, Node140cd2190* e) {
        return c < e && c->field10 == nullptr;
    };
    while (keepGoing(cur, end))
        cur = (Node140cd2190*)((char*)cur + 0x18);
    return cur;
}
}   // namespace f4m_1403db270

// @f4 0x1403db280
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,TESForm *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESO   bstscattertable.h:171
namespace f4m_1403db290 {
// addr: 0x140cd2190
// src: reasoned name

struct Node140cd2190 {
    char pad[0x10];
    void* field10;
};

Node140cd2190* BSTScatterTableKernel_GetOccupied_4(Node140cd2190* cur, Node140cd2190* end)
{
    auto keepGoing = [](Node140cd2190* c, Node140cd2190* e) {
        return c < e && c->field10 == nullptr;
    };
    while (keepGoing(cur, end))
        cur = (Node140cd2190*)((char*)cur + 0x18);
    return cur;
}
}   // namespace f4m_1403db290

// @f4 0x1403db2a0
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,NiPointer<BSMultiBoundNode>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BS   bstscattertable.h:171
namespace f4m_1403db2b0 {
// addr: 0x140cd2190
// src: reasoned name

struct Node140cd2190 {
    char pad[0x10];
    void* field10;
};

Node140cd2190* BSTScatterTableKernel_GetOccupied_5(Node140cd2190* cur, Node140cd2190* end)
{
    auto keepGoing = [](Node140cd2190* c, Node140cd2190* e) {
        return c < e && c->field10 == nullptr;
    };
    while (keepGoing(cur, end))
        cur = (Node140cd2190*)((char*)cur + 0x18);
    return cur;
}
}   // namespace f4m_1403db2b0

// @f4 0x1403db2c0
// BSTScatterTableKernel<BSTScatterTableTraits<BSTSmartPointer<BGSWaterCollisionManager::BGSWaterUpdateI,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<BGSWaterCollisionManager::BGSWaterUpdateI,BSTSma   bstscattertable.h:171
namespace f4m_1403db2d0 {
// BSTScatterTableKernel_GetOccupied_6: the first entry in [a_begin, a_end) whose pointer at +0x08 is set (a_end when none is).
// src: reasoned (name unknown); the skip test as a call keeps the loop top-tested (chaosen3)
struct Entry_1403db2d0 {
    uint64_t unk00;  // 00
    void*    value;  // 08
};

// An entry is skipped while it is inside the range and its pointer is empty.
static bool IsEmpty_1403db2d0(const Entry_1403db2d0* a_it, const Entry_1403db2d0* a_end)
{
    return a_it < a_end && a_it->value == 0;
}

Entry_1403db2d0* BSTScatterTableKernel_GetOccupied_6(Entry_1403db2d0* a_begin, Entry_1403db2d0* a_end)
{
    while (IsEmpty_1403db2d0(a_begin, a_end)) {
        ++a_begin;
    }
    return a_begin;
}
}   // namespace f4m_1403db2d0

// @f4 0x1403db310
// BSTSmartPointer<BGSWaterCollisionManager::AutoWater,BSTSmartPointerIntrusiveRefCount>::GetPtr   bstsmartpointer.h:76
namespace f4m_1403db320 {
// Returns the first pointer-sized field of the object. Name unknown.
struct FUN_1403db320_Holder
{
    void* pFirst;  // 00
};

void* BSTSmartPointer_GetPtr(const FUN_1403db320_Holder* apHolder)
{
    return apHolder->pFirst;
}
}   // namespace f4m_1403db320

// @f4 0x1403db320
// BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>::GetPtr   bstsmartpointer.h:76
namespace f4m_1403db330 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_1403db330 {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t BSTSmartPointer_GetPtr_2(Owner_1403db330* p) { return p->value; }
}   // namespace f4m_1403db330

// @f4 0x1403db420
// BSTScatterTableDefaultHashPolicy<NiNode *>::Hash   bstscattertable.h:1634
namespace f4m_1403db430 {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC_2(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t BSTScatterTableDefaultHashPolicy_Hash(Context* context, Key** key)
{
    Handle handle;
    BSCRC32_GenerateCRC_2(&handle, *key, 0);
    return handle.value;
}
}   // namespace f4m_1403db430

// @f4 0x1403db440
// BSTScatterTableDefaultHashPolicy<bhkPhysicsSystem *>::Hash   bstscattertable.h:1634
namespace f4m_1403db450 {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC_2(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t BSTScatterTableDefaultHashPolicy_Hash_2(Context* context, Key** key)
{
    Handle handle;
    BSCRC32_GenerateCRC_2(&handle, *key, 0);
    return handle.value;
}
}   // namespace f4m_1403db450

// @f4 0x1403db460
// BSTScatterTableDefaultHashPolicy<BSTSmartPointer<BGSWaterCollisionManager::BGSWaterUpdateI,BSTSmartPointerIntrusiveRefCount> >::Hash   bstscattertable.h:1634
namespace f4m_1403db470 {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC_2(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t BSTScatterTableDefaultHashPolicy_Hash_3(Context* context, Key** key)
{
    Handle handle;
    BSCRC32_GenerateCRC_2(&handle, *key, 0);
    return handle.value;
}
}   // namespace f4m_1403db470

// @f4 0x1403db5c0
// BSTArray<NiPointer<TESObjectREFR>,BSTArrayHeapAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_1403db5d0 {
struct DispatchView1403db5d0 { const void* dispatch; void* receiver; };
extern const char DAT_142c4a948[];
void BSTArrayBase_InitialReserve(void* storage, const DispatchView1403db5d0* view, uint32_t index, uint32_t width);

void BSTArray_InitialReserve(void* self, uint32_t index)
{
    DispatchView1403db5d0 view = { DAT_142c4a948, self };
    BSTArrayBase_InitialReserve(static_cast<unsigned char*>(self) + 0x10, &view, index, 8);
}
}   // namespace f4m_1403db5d0

// @f4 0x1403db780
// BSTArray<LOADED_CELL_DATA::AnimatedRefObject,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_1403db790 {
struct LOADED_CELL_DATA_AnimatedRefObject;  // LOADED_CELL_DATA::AnimatedRefObject

// BSTArray<LOADED_CELL_DATA::AnimatedRefObject, BSTArrayHeapAllocator>
struct LOADED_CELL_DATA_AnimatedRefObjectArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void LOADED_CELL_DATA_AnimatedRefObjectArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 8  /* sizeof(LOADED_CELL_DATA::AnimatedRefObject) */);
}
}   // namespace f4m_1403db790

// @f4 0x1403db7e0
// BSTArray<NiPointer<TESObjectREFR>,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_1403db7f0 {
struct NiPointerTESObjectREFR;  // NiPointer<TESObjectREFR>

// BSTArray<NiPointer<TESObjectREFR>, BSTArrayHeapAllocator>
struct NiPointerTESObjectREFRArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void NiPointerTESObjectREFRArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 8  /* sizeof(NiPointer<TESObjectREFR>) */);
}
}   // namespace f4m_1403db7f0

// @f4 0x1403db8b0
// NiTPointerListBase<DFALL<NiTListItem<TESObjectCELL *> >,TESObjectCELL *>::NewItem   nitpointerlistbase.inl:43
namespace f4m_1403db8c0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* NiTPointerListBase_NewItem()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    return MemoryManager_Allocate(&DAT_1438cc980, 24, 0, false);
}
}   // namespace f4m_1403db8c0

// @f4 0x1403db940
// BSTScatterTableKernel<BSTScatterTableTraits<BSMultiBoundNode *,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSMultiBoun   bstscattertable.h:148
namespace f4m_1403db950 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_2()
{
}
}   // namespace f4m_1403db950

// @f4 0x1403db950
// BSTScatterTableKernel<BSTScatterTableTraits<NiNode *,TESObjectREFR *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiNode *>,BSTScatterTableScrapAllocator<BSTScatterTableEntry<NiNod   bstscattertable.h:148
namespace f4m_1403db960 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_3()
{
}
}   // namespace f4m_1403db960

// @f4 0x1403db960
// BSTScatterTableKernel<BSTScatterTableTraits<bhkPhysicsSystem *,bhkPhysicsSystem *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<bhkPhysicsSystem *>,BSTScatterTableScrapAllocator<BST   bstscattertable.h:148
namespace f4m_1403db970 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_4()
{
}
}   // namespace f4m_1403db970

// @f4 0x1403db970
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,NiNode *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESOb   bstscattertable.h:148
namespace f4m_1403db980 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_5()
{
}
}   // namespace f4m_1403db980

// @f4 0x1403db980
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,TESForm *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESO   bstscattertable.h:148
namespace f4m_1403db990 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_6()
{
}
}   // namespace f4m_1403db990

// @f4 0x1403db990
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,NiPointer<BSMultiBoundNode>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BS   bstscattertable.h:148
namespace f4m_1403db9a0 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_7()
{
}
}   // namespace f4m_1403db9a0

// @f4 0x1403db9a0
// BSTScatterTableKernel<BSTScatterTableTraits<BSTSmartPointer<BGSWaterCollisionManager::BGSWaterUpdateI,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<BGSWaterCollisionManager::BGSWaterUpdateI,BSTSma   bstscattertable.h:148
namespace f4m_1403db9b0 {
void BSTScatterTableKernel_NoOpFunctor()
{
}
}   // namespace f4m_1403db9b0

// @f4 0x1403db9b0
// BSTObjectArena<bhkNPCollisionObject *,BSTObjectArenaScrapAlloc,64>::PageEnd   bstobjectarena.h:66
namespace f4m_1403db9c0 {
void* BSTObjectArena_PageEnd(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x200);
}
}   // namespace f4m_1403db9c0

// @f4 0x1403db9d0
// BSTObjectArena<hknpBodyCinfo,BSTObjectArenaScrapAlignAlloc<16>,32>::PageEnd   bstobjectarena.h:66
namespace f4m_1403db9e0 {
struct Obj { char m_pad[1]; };
Obj* BSTObjectArena_PageEnd_3(Obj* self) { return (Obj*)((char*)self + 0xc00); }
}   // namespace f4m_1403db9e0

// @f4 0x1403db9e0
// BSTObjectArena<NiPointer<Actor>,BSTObjectArenaScrapAlloc,64>::PageEnd   bstobjectarena.h:66
namespace f4m_1403db9f0 {
void* BSTObjectArena_PageEnd_4(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x200);
}
}   // namespace f4m_1403db9f0

// @f4 0x1403db9f0
// BSTObjectArena<NiPointer<BSLeafAnimNode>,BSTObjectArenaScrapAlloc,32>::PageEnd   bstobjectarena.h:66
namespace f4m_1403dba00 {
void* BSTObjectArena_PageEnd_5(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x100);
}
}   // namespace f4m_1403dba00

// @f4 0x1403dba00
// BSTObjectArena<NiPointer<BSTriShape>,BSTObjectArenaScrapAlloc,32>::PageEnd   bstobjectarena.h:66
namespace f4m_1403dba10 {
void* BSTObjectArena_PageEnd_6(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x100);
}
}   // namespace f4m_1403dba10

// @f4 0x1403dba10
// BSTObjectArena<NiPointer<TESObjectREFR>,BSTObjectArenaScrapAlloc,32>::PageEnd   bstobjectarena.h:66
namespace f4m_1403dba20 {
void* BSTObjectArena_PageEnd_7(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x100);
}
}   // namespace f4m_1403dba20

// @f4 0x1403dba20
// BSTObjectArena<NiPointer<TESObjectREFR>,BSTObjectArenaScrapAlloc,64>::PageEnd   bstobjectarena.h:66
namespace f4m_1403dba30 {
void* BSTObjectArena_PageEnd_8(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x200);
}
}   // namespace f4m_1403dba30

// @f4 0x1403dba30
// BSTObjectArena<bhkNPCollisionObject *,BSTObjectArenaScrapAlloc,64>::PageEndT   bstobjectarena.h:68
namespace f4m_1403dba40 {
void* BSTObjectArena_PageEndT(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x200);
}
}   // namespace f4m_1403dba40

// @f4 0x1403dba40
// BSTObjectArena<hknpBodyCinfo,BSTObjectArenaScrapAlignAlloc<16>,32>::PageEndT   bstobjectarena.h:68
namespace f4m_1403dba50 {
struct Obj { char m_pad[1]; };
Obj* BSTObjectArena_PageEndT_2(Obj* self) { return (Obj*)((char*)self + 0xc00); }
}   // namespace f4m_1403dba50

// @f4 0x1403dba50
// BSTObjectArena<NiPointer<Actor>,BSTObjectArenaScrapAlloc,64>::PageEndT   bstobjectarena.h:68
namespace f4m_1403dba60 {
void* BSTObjectArena_PageEndT_3(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x200);
}
}   // namespace f4m_1403dba60

// @f4 0x1403dba60
// BSTObjectArena<NiPointer<BSLeafAnimNode>,BSTObjectArenaScrapAlloc,32>::PageEndT   bstobjectarena.h:68
namespace f4m_1403dba70 {
void* BSTObjectArena_PageEndT_4(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x100);
}
}   // namespace f4m_1403dba70

// @f4 0x1403dba70
// BSTObjectArena<NiPointer<BSTriShape>,BSTObjectArenaScrapAlloc,32>::PageEndT   bstobjectarena.h:68
namespace f4m_1403dba80 {
void* BSTObjectArena_PageEndT_5(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x100);
}
}   // namespace f4m_1403dba80

// @f4 0x1403dba80
// BSTObjectArena<NiPointer<NiAVObject>,BSTObjectArenaScrapAlloc,32>::PageEndT   bstobjectarena.h:68
namespace f4m_1403dba90 {
void* BSTObjectArena_PageEndT_6(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x100);
}
}   // namespace f4m_1403dba90

// @f4 0x1403dba90
// BSTObjectArena<NiPointer<TESObjectREFR>,BSTObjectArenaScrapAlloc,32>::PageEndT   bstobjectarena.h:68
namespace f4m_1403dbaa0 {
void* BSTObjectArena_PageEndT_7(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x100);
}
}   // namespace f4m_1403dbaa0

// @f4 0x1403dbaa0
// BSTObjectArena<NiPointer<TESObjectREFR>,BSTObjectArenaScrapAlloc,64>::PageEndT   bstobjectarena.h:68
namespace f4m_1403dbab0 {
void* BSTObjectArena_PageEndT_8(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x200);
}
}   // namespace f4m_1403dbab0

// @f4 0x1403dbb30
// BSTBTreePolicy<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTScrapSet<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandl   bstbtree.h:347
namespace f4m_1403dbb40 {
struct BTreeNode
{
    uint32_t keys[8];
    BTreeNode* children[9];
    uint32_t count;
};

struct BTree
{
    uint64_t unk00;
    uint64_t unk08;
    BTreeNode* root;
};

bool BSTBTreePolicy_QContainsKeyImpl(BTree* tree, const uint32_t* key)
{
    if (tree->root)
    {
        BTreeNode* node = tree->root;
        bool found = false;
        do
        {
            uint32_t count = node->count;
            uint32_t lo = 0;
            uint32_t hi = count;
            if (count)
            {
                do
                {
                    uint32_t mid = (hi + lo) >> 1;
                    if (*key <= node->keys[mid])
                        hi = mid;
                    else
                        lo = mid + 1;
                } while (lo < hi);
                if (hi < count && node->keys[hi] == *key)
                {
                    found = true;
                    break;
                }
            }
            node = node->children[hi];
        } while (node);
        return found;
    }
    return false;
}
}   // namespace f4m_1403dbb40

// @f4 0x1403dc240
// BSTScatterTableBase<BSTScatterTableTraits<NiNode *,TESObjectREFR *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiNode *>,BSTScatterTableScrapAllocator<BSTScatterTableEntry<NiNode    bstscattertable.h:916
namespace f4m_1403dc250 {
// BSTScatterTableBase_Rehash: grows a hash map. Doubles its capacity (8 when empty), allocates and clears a
// new entry block, re-inserts every occupied entry of the old block by its key's hash, and
// frees the old block.

struct HashCode
{
    unsigned int value;
};

void BSCRC32_GenerateCRC_2(HashCode* a_out, void* a_key, int a_unk);

struct ScrapAllocator;

void* ScrapHeap_Allocate(ScrapAllocator* a_allocator, unsigned __int64 a_size, unsigned int a_alignment);
void ScrapHeap_Deallocate(ScrapAllocator* a_allocator, void* a_block);

struct MapEntry
{
    void* key;
    void* value;
    MapEntry* next;
};

struct ScrapMap
{
    void BSTScatterTableBase_Rehash();
    void BSTScatterTableKernel_SetAt_4(MapEntry* a_entries, unsigned int a_hash, MapEntry* a_entry);

    unsigned int unk00;
    unsigned int capacity;
    unsigned int free;
    unsigned int good;
    void* sentinel;
    ScrapAllocator* allocator;
    MapEntry* entries;
};

void ScrapMap::BSTScatterTableBase_Rehash()
{
    unsigned int oldCapacity = capacity;
    MapEntry* oldEntries = entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;
    MapEntry* newEntries = static_cast<MapEntry*>(ScrapHeap_Allocate(allocator, newCapacity * sizeof(MapEntry), 0x10));
    capacity = newCapacity;
    free = newCapacity;
    entries = newEntries;
    good = newCapacity;
    if (newEntries) {
        MapEntry* entry = newEntries;
        for (unsigned int i = newCapacity; i != 0; --i) {
            entry->next = 0;
            ++entry;
        }
    }
    if (oldEntries) {
        MapEntry* entry = oldEntries;
        unsigned int remaining = oldCapacity;
        while (remaining) {
            --remaining;
            if (entry->next) {
                HashCode hash;
                BSCRC32_GenerateCRC_2(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_4(entries, hash.value, entry);
            }
            ++entry;
        }
        ScrapHeap_Deallocate(allocator, oldEntries);
    }
}
}   // namespace f4m_1403dc250

// @f4 0x1403dc310
// BSTScatterTableBase<BSTScatterTableTraits<bhkPhysicsSystem *,bhkPhysicsSystem *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<bhkPhysicsSystem *>,BSTScatterTableScrapAllocator<BSTSc   bstscattertable.h:916
namespace f4m_1403dc320 {
// Element of the hashed array (0x18 bytes).
struct Node1403dc320 {
    void* key;
    void* f08;
    void* f10;
};

// Stand-in (Q5 flagged until include/ has the class).
class Cls1403dc320 {
public:
    uint32_t unk00;         // +0x00
    uint32_t f04;           // +0x04 count
    uint32_t f08;           // +0x08
    uint32_t f0c;           // +0x0c
    uint32_t unk10;         // +0x10
    uint32_t unk14;         // +0x14
    void* f18;              // +0x18 allocator context
    Node1403dc320* f20;     // +0x20 data

    void BSTScatterTableBase_Rehash_2();
};

extern void* ScrapHeap_Allocate(void*, uint64_t, int);
extern void BSCRC32_GenerateCRC_2(int*, void*, int);
extern void BSTScatterTableKernel_SetAt_5(Cls1403dc320*, Node1403dc320*, int, Node1403dc320*);
extern void ScrapHeap_Deallocate(void*, void*);

void Cls1403dc320::BSTScatterTableBase_Rehash_2()
{
    uint32_t count = f04;
    Node1403dc320* old = f20;
    uint32_t cap = count ? count * 2 : 8;
    Node1403dc320* data = (Node1403dc320*)ScrapHeap_Allocate(f18, (uint64_t)cap * sizeof(Node1403dc320), 16);
    f04 = cap;
    f08 = cap;
    f20 = data;
    f0c = cap;
    if (data) {
        Node1403dc320* q = data;
        for (uint32_t i = cap; i != 0; --i) {
            q->f10 = 0;
            ++q;
        }
    }
    if (old) {
        Node1403dc320* p = old;
        uint32_t i = count;
        while (i != 0) {
            --i;
            if (p->f10) {
                int h;
                BSCRC32_GenerateCRC_2(&h, p->key, 0);
                BSTScatterTableKernel_SetAt_5(this, f20, h, p);
            }
            ++p;
        }
        ScrapHeap_Deallocate(f18, old);
    }
}
}   // namespace f4m_1403dc320

// @f4 0x1403dc3e0
// BSTScatterTableBase<BSTScatterTableTraits<BSTSmartPointer<BGSWaterCollisionManager::BGSWaterUpdateI,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<BGSWaterCollisionManager::BGSWaterUpdateI,BSTSmart   bstscattertable.h:916
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_1403dc3f0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSCRC32_GenerateCRC_2(uint32_t* hash, uint64_t key, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt_6(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
template <class Key, size_t PayloadSize>
struct ScatterGrowSlot {
    union {
        Key key;
        unsigned char item[PayloadSize];
    };
    ScatterGrowSlot* next;
};
#endif

void BSTScatterTableBase_Rehash_3(unsigned char* table)
{
    typedef ScatterGrowSlot<uint64_t, 8> Slot;
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    Slot*& entries = *reinterpret_cast<Slot**>(table + 0x20);
    Slot* oldEntries = entries;
    uint32_t oldCapacity = counts.capacity;
    uint32_t capacity = oldCapacity ? oldCapacity * 2 : 8;
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    Slot* allocated = static_cast<Slot*>(MemoryManager_Allocate(DAT_1438cc980, sizeof(Slot) * capacity, 0, false));
    counts.capacity = capacity;
    counts.freeCount = capacity;
    entries = allocated;
    counts.freeOffset = capacity;
    if (allocated) {
        Slot* slot = allocated;
        for (uint32_t remaining = capacity; remaining--; ++slot) {
            slot->next = 0;
        }
    }
    if (oldEntries) {
        Slot* slot = oldEntries;
        for (uint32_t remaining = oldCapacity; remaining--; ++slot) {
            if (slot->next) {
                uint32_t hash;
                BSCRC32_GenerateCRC_2(&hash, slot->key, 0);
                BSTScatterTableKernel_SetAt_6(table, entries, hash, slot->item);
            }
        }
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_1403dc3f0
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x1403dc5b0
// BSTArray<LOADED_CELL_DATA::AnimatedRefObject,BSTArrayHeapAllocator>::Remove   bstarray.inl:1040
namespace f4m_1403dc5c0 {
void BSTArray_Remove_2(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 8);
        array->elements.size -= count;
    }
}
}   // namespace f4m_1403dc5c0

// @f4 0x1403dc680
// BSTArray<NiPointer<TESObjectREFR>,BSTArrayHeapAllocator>::Remove   bstarray.inl:1040
namespace f4m_1403dc690 {
struct RefCounted_1403dc690 {
    virtual void Vfunc0();
    virtual void DeleteThis();
    volatile long refCount;
};

struct Counted_1403dc690 {
    char pad[0x20];
    RefCounted_1403dc690 ref;
};

static void Release(RefCounted_1403dc690* r)
{
    if ((_InterlockedDecrement(&r->refCount) & 0x3ff) == 0) {
        r->DeleteThis();
    }
}

struct PtrArray_1403dc690 {
    void BSTArray_Remove(uint32_t index, uint32_t count);

    Counted_1403dc690** data;
    uint32_t capacity;
    char pad0c[4];
    uint32_t size;
};

void PtrArray_1403dc690::BSTArray_Remove(uint32_t index, uint32_t count)
{
    if (count == size) {
        Counted_1403dc690** p = data;
        if (p) {
        if (size) {
            uint64_t n = size;
            do {
                if (*p) { Release(&(*p)->ref); }
                ++p;
            } while (--n);
        }
            size = 0;
        }
    } else {
        Counted_1403dc690** q = data + index;
        if (count) {
            uint64_t n = count;
            do {
                if (*q) { Release(&(*q)->ref); }
                ++q;
            } while (--n);
        }
        ((BSTArrayBase*)&size)->MoveItems(data, index, index + count, size - index - count, 8);
        size -= count;
    }
}
}   // namespace f4m_1403dc690

// @f4 0x1403dc780
// BSTScatterTableKernel<BSTScatterTableTraits<BSTSmartPointer<BGSWaterCollisionManager::BGSWaterUpdateI,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<BGSWaterCollisionManager::BGSWaterUpdateI,BSTSma   bstscattertable.h:691
namespace f4m_1403dc790 {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return BSTScatterTableKernel_ConditionalRemoveAt(self, a, b, c, scratch);
}
}   // namespace f4m_1403dc790

// @f4 0x1403dc7a0
// NiTPointerListBase<DFALL<NiTListItem<TESObjectCELL *> >,TESObjectCELL *>::RemoveAll   nitpointerlistbase.inl:16
namespace f4m_1403dc7b0 {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct List_14012ba60 {
    void* head;
    void* unk08;
    uint32_t count;
};

struct Node_14012ba60 {
    Node_14012ba60* next;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" void NiTPointerListBase_RemoveAll(List_14012ba60* self)
{
    Node_14012ba60* node = static_cast<Node_14012ba60*>(self->head);
    if (node != nullptr) {
        do {
            Node_14012ba60* cur = node;
            node = node->next;
            cur->unk10 = 0;
            if (DAT_1438cce00 != 2U) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, cur, false);
        } while (node != nullptr);
    }
    self->count = 0;
    self->head = nullptr;
    self->unk08 = nullptr;
}
}   // namespace f4m_1403dc7b0

// @f4 0x1403dc820
// BSTArray<LOADED_CELL_DATA::AnimatedRefObject,BSTArrayHeapAllocator>::RemoveAt   bstarray.inl:1076
namespace f4m_1403dc830 {
struct Iterator {
    Iterator(void** p) : ptr(p) {}
    Iterator(const Iterator& other) : ptr(other.ptr) {}
    ~Iterator() {}

    void** ptr;
};

struct PointerArray {
    Iterator BSTArray_RemoveAt(Iterator pos);

    uint32_t IndexOf(Iterator it) { return (uint32_t)(it.ptr - Data()); }
    void** Data() { return static_cast<void**>(allocator.data); }

    void Clear()
    {
        if (allocator.data) {
            base.size = 0;
        }
    }

    void RemoveAt(uint32_t index)
    {
        if (base.size == 1) {
            Clear();
        } else {
            base.MoveItems(allocator.data, index, index + 1, base.size - index - 1, sizeof(void*));
            --base.size;
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Iterator PointerArray::BSTArray_RemoveAt(Iterator pos)
{
    uint32_t index = IndexOf(pos);
    RemoveAt(index);
    if (base.size == 0) {
        return Iterator(0);
    }
    return Iterator(Data() + index);
}
}   // namespace f4m_1403dc830

// @f4 0x1403dc960
// BSTArray<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator>::RemoveAt   bstarray.inl:1076
namespace f4m_1403dc970 {
class TESObjectREFR;

// The packed index and age of a handle.  src: PC_PDB_2019 (class name)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t handle;
};

// A handle to an object.  src: PC_PDB_2019 (class name)
template <class T, class Handle>
class BSPointerHandle
{
public:
    Handle handle;
};

// Points at one element of a BSTArray.  src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* item) : ptr(item) {}
    BSTArrayIterator(const BSTArrayIterator& other) : ptr(other.ptr) {}
    ~BSTArrayIterator() {}

    T* ptr;
};

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // Destroys count elements from index and closes the gap.
    void Remove(uint32_t index, uint32_t count)
    {
        T* items = static_cast<T*>(this->data);
        if (count == size) {
            if (items) {
                for (uint32_t i = 0; i < size; ++i) {
                    items[i].~T();
                }
                size = 0;
            }
        } else {
            for (uint32_t i = 0; i < count; ++i) {
                items[index + i].~T();
            }
            MoveItems(items, index, index + count, size - index - count, sizeof(T));
            size -= count;
        }
    }

    uint32_t IndexOf(BSTArrayIterator<T> it) { return static_cast<uint32_t>(it.ptr - static_cast<T*>(this->data)); }

    BSTArrayIterator<T> RemoveAt(BSTArrayIterator<T> it);
};

// Removes the element the iterator points at; returns an iterator to the element now at that index.
// src: PC_PDB_2019 0x1403dc970
template <class T, class Allocator>
BSTArrayIterator<T> BSTArray<T, Allocator>::RemoveAt(BSTArrayIterator<T> it)
{
    uint32_t index = IndexOf(it);
    Remove(index, 1);
    return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + index);
}

template BSTArrayIterator<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > > BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > >);
}   // namespace f4m_1403dc970

// @f4 0x1403dca00
// BSTArray<NiPointer<TESObjectREFR>,BSTArrayHeapAllocator>::RemoveAt   bstarray.inl:1076
namespace f4m_1403dca10 {
class TESObjectREFR;

// A counted reference to an object.  src: PC_PDB_2019 (class name)
template <class T>
class NiPointer
{
public:
    T* object;
};

// Points at one element of a BSTArray.  src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* item) : ptr(item) {}
    BSTArrayIterator(const BSTArrayIterator& other) : ptr(other.ptr) {}
    ~BSTArrayIterator() {}

    T* ptr;
};

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // src: PC_PDB_2019
    void Remove(uint32_t index, uint32_t count);

    uint32_t IndexOf(BSTArrayIterator<T> it) { return static_cast<uint32_t>(it.ptr - static_cast<T*>(this->data)); }

    BSTArrayIterator<T> RemoveAt(BSTArrayIterator<T> it);
};

// Removes the element the iterator points at; returns an iterator to the element now at that index.
// src: PC_PDB_2019 0x1403dca10
template <class T, class Allocator>
BSTArrayIterator<T> BSTArray<T, Allocator>::RemoveAt(BSTArrayIterator<T> it)
{
    uint32_t index = IndexOf(it);
    Remove(index, 1);
    return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + index);
}

template BSTArrayIterator<NiPointer<TESObjectREFR> > BSTArray<NiPointer<TESObjectREFR>, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<NiPointer<TESObjectREFR> >);
}   // namespace f4m_1403dca10

// @f4 0x1403dca80
// BSTSetBase<BSTSetTraits<BSTSmartPointer<BGSWaterCollisionManager::BGSWaterUpdateI,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator> >::RemoveElement   bstset.h:84
namespace f4m_1403dca90 {
struct UnkTable_1403dca90
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner_1403dca90
{
    uint64_t unk00;
    UnkTable_1403dca90 table;
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_ConditionalRemoveAt(UnkTable_1403dca90* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTSetBase_RemoveElement(UnkOwner_1403dca90* owner, uint64_t* key)
{
    UnkTable_1403dca90* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC_2(&hash, *key, 0);
    BSTScatterTableKernel_ConditionalRemoveAt(table, table->unk20, hash, key, &result);
}
}   // namespace f4m_1403dca90

// @f4 0x1403dcad0
// BSTArray<LOADED_CELL_DATA::AnimatedRefObject,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1121
namespace f4m_1403dcae0 {
struct Iterator {
    Iterator(void** p) : ptr(p) {}
    Iterator(const Iterator& other) : ptr(other.ptr) {}
    ~Iterator() {}

    void** ptr;
};

struct PointerArray {
    Iterator BSTArray_RemoveFast(Iterator pos);

    uint32_t IndexOf(Iterator it) { return (uint32_t)(it.ptr - Data()); }
    void** Data() { return static_cast<void**>(allocator.data); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Iterator PointerArray::BSTArray_RemoveFast(Iterator pos)
{
    uint32_t index = IndexOf(pos);
    uint32_t count = base.size - index - 1;
    uint32_t moved = 1;
    if (count < moved) {
        moved = count;
    }
    base.MoveItems(allocator.data, index, base.size - moved, moved, sizeof(void*));
    if (--base.size == 0) {
        return Iterator(0);
    }
    return Iterator(Data() + index);
}
}   // namespace f4m_1403dcae0

// @f4 0x1403dcb60
// BSTArray<LOADED_CELL_DATA::AnimatedRefObject,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_1403dcb70 {
struct LOADED_CELL_DATA_AnimatedRefObject;  // LOADED_CELL_DATA::AnimatedRefObject

// BSTArray<LOADED_CELL_DATA::AnimatedRefObject, BSTArrayHeapAllocator>
struct LOADED_CELL_DATA_AnimatedRefObjectArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_RemoveFast_2(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void LOADED_CELL_DATA_AnimatedRefObjectArray::BSTArray_RemoveFast_2(uint32_t index, uint32_t count)
{
    uint32_t remaining = size - index - count;
    uint32_t moveCount = remaining < count ? remaining : count;
    MoveItems(data, index, size - moveCount, moveCount, 8  /* sizeof(LOADED_CELL_DATA::AnimatedRefObject) */);
    size -= count;
}
}   // namespace f4m_1403dcb70

// @f4 0x1403dccb0
// BSTArray<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1121
namespace f4m_1403dccc0 {
class TESObjectREFR;
template<unsigned Bits, unsigned AgeShift> class BSUntypedPointerHandle {
    unsigned value;
};
template<class T, class Handle> class BSPointerHandle {
    Handle handle;
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ReferenceHandle;

template<class T> class BSTArrayIterator {
public:
    T* current;
    template<class A> BSTArrayIterator(A& a, unsigned i) {
        if (a.size == 0)
            current = 0;
        else
            current = a.GetData() + i;
    }
    BSTArrayIterator(const BSTArrayIterator& other) : current(other.current) {}
};

template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* GetData() { return static_cast<T*>(this->data); }
    unsigned IndexOf(BSTArrayIterator<T> it) {
        return static_cast<unsigned>(it.current - GetData());
    }
    BSTArrayIterator<T> RemoveFast(BSTArrayIterator<T> aWhere);
};
typedef BSTArray<ReferenceHandle, BSTArrayHeapAllocator> ReferenceHandleArray;
typedef BSTArrayIterator<ReferenceHandle> ReferenceHandleIterator;

template<>
// src: PC_PDB_2019 0x1403dccc0
ReferenceHandleIterator ReferenceHandleArray::RemoveFast(ReferenceHandleIterator aWhere)
{
    unsigned index = IndexOf(aWhere);
    unsigned remaining = size - index - 1;
    unsigned moved = remaining < 1 ? remaining : 1;
    MoveItems(GetData(), index, size - moved, moved, sizeof(ReferenceHandle));
    --size;
    return ReferenceHandleIterator(*this, index);
}
}   // namespace f4m_1403dccc0

// @f4 0x1403dcd40
// BSTArray<NiPointer<TESObjectREFR>,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1121
namespace f4m_1403dcd50 {
// addr: 0x140fdee10
// src: reasoned from PC_PDB_2019 0x140fdee10 (BSTArray<BSPointerHandleSmartPointer<Projectile handle>,BSTArrayHeapAllocator>::RemoveFast)

struct Item_140fdee10
{
    uint64_t ptr;
};

class Iterator_140fdee10
{
public:
    Iterator_140fdee10() : pItem(0) {}
    Iterator_140fdee10(Item_140fdee10* apItem) : pItem(apItem) {}
    Iterator_140fdee10(const Iterator_140fdee10& arOther) : pItem(arOther.pItem) {}

    Item_140fdee10* pItem;
};

class Array_140fdee10
{
public:
    bool empty() const { return uiSize == 0; }

    unsigned int IndexOf(Iterator_140fdee10 aWhere)
    {
        return static_cast<unsigned int>(aWhere.pItem - pData);
    }

    Iterator_140fdee10 At(unsigned int auiIndex)
    {
        if (empty())
            return Iterator_140fdee10();
        return Iterator_140fdee10(pData + auiIndex);
    }

    void BSTArray_RemoveFast_4(unsigned int auiIndex, unsigned int auiHowMany);
    Iterator_140fdee10 BSTArray_RemoveFast_5(Iterator_140fdee10 aWhere);

    Item_140fdee10* pData;   // 00
    uint32_t uiCapacity;     // 08
    uint32_t uiPad;          // 0c
    uint32_t uiSize;         // 10
};

Iterator_140fdee10 Array_140fdee10::BSTArray_RemoveFast_5(Iterator_140fdee10 aWhere)
{
    unsigned int uiIndex = IndexOf(aWhere);
    BSTArray_RemoveFast_4(uiIndex, 1);
    return At(uiIndex);
}
}   // namespace f4m_1403dcd50

// @f4 0x1403dcdb0
// BSTArray<NiPointer<TESObjectREFR>,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_1403dcdc0 {
struct ReferenceHandle
{
    virtual ~ReferenceHandle();
    virtual void DeleteThis();

    long references;

    void Release()
    {
        const long countMask = 0x3ff;
        if (((_InterlockedExchangeAdd(&references, -1) - 1) & countMask) == 0)
            DeleteThis();
    }
};

struct ObjectReference
{
    const void* formVtable;
    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formId;
    uint64_t formRuntimeData;
    ReferenceHandle handle;
};

struct ObjectReferencePtr
{
    ObjectReference* reference;

    void Release()
    {
        if (reference)
            reference->handle.Release();
    }
};

struct ReferenceArrayStorage
{
    ObjectReferencePtr* entries;
    uint32_t capacity;
};

struct ReferenceArray
{
    ReferenceArrayStorage storage;
    uint32_t size;

    void BSTArray_RemoveFast_4(uint32_t first, uint32_t count);
};

void BSTArrayBase_MoveItems(uint32_t* size, ObjectReferencePtr* entries, uint32_t first,
                   uint32_t last, uint32_t shift, uint32_t stride);

void ReferenceArray::BSTArray_RemoveFast_4(uint32_t first, uint32_t count)
{
    const uint32_t trailing = size - first - count;
    const uint32_t shift = trailing < count ? trailing : count;
    ObjectReferencePtr* entry = storage.entries + first;
    if (count)
    {
        size_t remaining = count;
        do
        {
            entry->Release();
            ++entry;
        } while (--remaining);
    }
    BSTArrayBase_MoveItems(&size, storage.entries, first, size - shift,
                  shift, sizeof(ObjectReferencePtr));
    size -= count;
}
}   // namespace f4m_1403dcdc0

// @f4 0x1403dce80
// BSTObjectArena<bhkNPCollisionObject *,BSTObjectArenaScrapAlloc,64>::RemoveHeadPage   bstobjectarena.h:105
namespace f4m_1403dce90 {
struct Node
{
    uint8_t unknown000[0x200];
    Node* unknown200;
};

struct Object
{
    uint8_t unknown000[0x08];
    Node* unknown008;
    Node** unknown010;
    Node* unknown018;
    Node* unknown020;
    void* unknown028;
    Node* unknown030;
};

void BSTObjectArenaScrapAlloc_Deallocate(Object* object, Node* node);

void BSTObjectArena_RemoveHeadPage_8(Object* object, bool flag)
{
    Node* node = object->unknown008;
    Node* next = node->unknown200;
    if (node == object->unknown018)
    {
        object->unknown010 = &object->unknown008;
        object->unknown028 = NULL;
        object->unknown030 = NULL;
        object->unknown018 = NULL;
    }
    else
    {
        object->unknown030 = next;
    }
    if (flag)
    {
        BSTObjectArenaScrapAlloc_Deallocate(object, node);
        object->unknown008 = next;
    }
    else
    {
        node->unknown200 = object->unknown020;
        Node* previousHead = object->unknown008;
        object->unknown008 = next;
        object->unknown020 = previousHead;
    }
}
}   // namespace f4m_1403dce90

// @f4 0x1403dcf80
// BSTObjectArena<hknpBodyCinfo,BSTObjectArenaScrapAlignAlloc<16>,32>::RemoveHeadPage   bstobjectarena.h:105
namespace f4m_1403dcf90 {
struct Page_1403dcf90 {
    char data[0xc00];
    Page_1403dcf90* next;
};

struct Pool_1403dcf90 {
    void* alloc;
    Page_1403dcf90* cur;
    Page_1403dcf90** tail;
    Page_1403dcf90* last;
    Page_1403dcf90* freeList;
    void* p28;
    Page_1403dcf90* p30;

    void BSTObjectArena_RemoveHeadPage_2(bool release);
};

void ScrapHeap_Deallocate(void* alloc, void* page) throw();

void Pool_1403dcf90::BSTObjectArena_RemoveHeadPage_2(bool release)
{
    Page_1403dcf90* page = cur;
    Page_1403dcf90* next = page->next;
    if (page == last) {
        tail = &cur;
        p28 = 0;
        p30 = 0;
        last = 0;
    } else {
        p30 = next;
    }
    if (release) {
        ScrapHeap_Deallocate(alloc, page);
        cur = next;
    } else {
        page->next = freeList;
        Page_1403dcf90* old = cur;
        cur = next;
        freeList = old;
    }
}
}   // namespace f4m_1403dcf90

// @f4 0x1403dd000
// BSTObjectArena<NiPointer<Actor>,BSTObjectArenaScrapAlloc,64>::RemoveHeadPage   bstobjectarena.h:105
namespace f4m_1403dd010 {
struct Node
{
    uint8_t unknown000[0x200];
    Node* unknown200;
};

struct Object
{
    uint8_t unknown000[0x08];
    Node* unknown008;
    Node** unknown010;
    Node* unknown018;
    Node* unknown020;
    void* unknown028;
    Node* unknown030;
};

void BSTObjectArenaScrapAlloc_Deallocate(Object* object, Node* node);

void BSTObjectArena_RemoveHeadPage_3(Object* object, bool flag)
{
    Node* node = object->unknown008;
    Node* next = node->unknown200;
    if (node == object->unknown018)
    {
        object->unknown010 = &object->unknown008;
        object->unknown028 = NULL;
        object->unknown030 = NULL;
        object->unknown018 = NULL;
    }
    else
    {
        object->unknown030 = next;
    }
    if (flag)
    {
        BSTObjectArenaScrapAlloc_Deallocate(object, node);
        object->unknown008 = next;
    }
    else
    {
        node->unknown200 = object->unknown020;
        Node* previousHead = object->unknown008;
        object->unknown008 = next;
        object->unknown020 = previousHead;
    }
}
}   // namespace f4m_1403dd010

// @f4 0x1403dd080
// BSTObjectArena<NiPointer<BSLeafAnimNode>,BSTObjectArenaScrapAlloc,32>::RemoveHeadPage   bstobjectarena.h:105
namespace f4m_1403dd090 {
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
void BSTObjectArena_RemoveHeadPage_4(NodeQueue* queue, bool release)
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
}   // namespace f4m_1403dd090

// @f4 0x1403dd100
// BSTObjectArena<NiPointer<BSTriShape>,BSTObjectArenaScrapAlloc,32>::RemoveHeadPage   bstobjectarena.h:105
namespace f4m_1403dd110 {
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
void BSTObjectArena_RemoveHeadPage_5(NodeQueue* queue, bool release)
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
}   // namespace f4m_1403dd110

// @f4 0x1403dd180
// BSTObjectArena<NiPointer<TESObjectREFR>,BSTObjectArenaScrapAlloc,32>::RemoveHeadPage   bstobjectarena.h:105
namespace f4m_1403dd190 {
struct QueueBlock
{
    uint8_t payload[0x100];
    QueueBlock* next;
};

struct QueueBlockPool;

struct BlockQueue
{
    QueueBlockPool* pool;
    QueueBlock* head;
    QueueBlock** tailLink;
    QueueBlock* tail;
    QueueBlock* recycled;
    QueueBlock* writeBlock;
    QueueBlock* readBlock;
};

void BSTObjectArenaScrapAlloc_Deallocate(BlockQueue* queue, QueueBlock* block);

void BSTObjectArena_RemoveHeadPage_6(BlockQueue* queue, bool releaseBlock)
{
    QueueBlock*& head = queue->head;
    QueueBlock* block = head;
    QueueBlock* next = block->next;

    if (block == queue->tail)
    {
        queue->tailLink = &head;
        queue->writeBlock = 0;
        queue->readBlock = 0;
        queue->tail = 0;
    }
    else
    {
        queue->readBlock = next;
    }

    if (releaseBlock)
    {
        BSTObjectArenaScrapAlloc_Deallocate(queue, block);
        head = next;
    }
    else
    {
        block->next = queue->recycled;
        QueueBlock* removed = next;
        std::swap(head, removed);
        queue->recycled = removed;
    }
}
}   // namespace f4m_1403dd190

// @f4 0x1403dd200
// BSTObjectArena<NiPointer<TESObjectREFR>,BSTObjectArenaScrapAlloc,64>::RemoveHeadPage   bstobjectarena.h:105
namespace f4m_1403dd210 {
struct Node
{
    uint8_t unknown000[0x200];
    Node* unknown200;
};

struct Object
{
    uint8_t unknown000[0x08];
    Node* unknown008;
    Node** unknown010;
    Node* unknown018;
    Node* unknown020;
    void* unknown028;
    Node* unknown030;
};

void BSTObjectArenaScrapAlloc_Deallocate(Object* object, Node* node);

void BSTObjectArena_RemoveHeadPage_7(Object* object, bool flag)
{
    Node* node = object->unknown008;
    Node* next = node->unknown200;
    if (node == object->unknown018)
    {
        object->unknown010 = &object->unknown008;
        object->unknown028 = NULL;
        object->unknown030 = NULL;
        object->unknown018 = NULL;
    }
    else
    {
        object->unknown030 = next;
    }
    if (flag)
    {
        BSTObjectArenaScrapAlloc_Deallocate(object, node);
        object->unknown008 = next;
    }
    else
    {
        node->unknown200 = object->unknown020;
        Node* previousHead = object->unknown008;
        object->unknown008 = next;
        object->unknown020 = previousHead;
    }
}
}   // namespace f4m_1403dd210

// @f4 0x1403dd280
// BSTScatterTableBase<BSTScatterTableTraits<BSTSmartPointer<BGSWaterCollisionManager::BGSWaterUpdateI,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<BGSWaterCollisionManager::BGSWaterUpdateI,BSTSmart   bstscattertable.h:1159
namespace f4m_1403dd290 {
struct HashedNameTable
{
    void* header[4];
    void* buckets;
};

extern void BSCRC32_GenerateCRC_2(unsigned* hashOut, const char* name, int flags);
extern void BSTScatterTableKernel_ConditionalRemoveAt(HashedNameTable* table, void* buckets, unsigned hash, const char** name, bool* inserted);

// src: reasoned name, twin of 0x140610a00 (hashes the string, then inserts it into the table's buckets)
void InsertHashedName_1403dd290(HashedNameTable* table, const char** name)
{
    unsigned hash;
    BSCRC32_GenerateCRC_2(&hash, *name, 0);
    bool inserted;
    BSTScatterTableKernel_ConditionalRemoveAt(table, table->buckets, hash, name, &inserted);
}
}   // namespace f4m_1403dd290

// @f4 0x1403dd2d0
// BSTObjectArena<TESObjectCELL *,BSTObjectArenaScrapAlloc,32>::Reserve   bstobjectarena.h:72
namespace f4m_1403dd2e0 {
struct PoolBlock_1403dd2e0
{
    void* items[32];
    PoolBlock_1403dd2e0* next;
};

struct BlockPool_1403dd2e0
{
    uint64_t unk00;
    uint64_t unk08;
    PoolBlock_1403dd2e0** tailLink;
    PoolBlock_1403dd2e0* current;
    PoolBlock_1403dd2e0* freeList;
    void** cursor;
    PoolBlock_1403dd2e0* first;
    uint32_t count;
};

void* BSTObjectArenaScrapAlloc_Allocate(BlockPool_1403dd2e0* pool, size_t size);

void** BSTObjectArena_Reserve_7(BlockPool_1403dd2e0* pool)
{
    if (!pool->current || pool->cursor == pool->current->items + 32) {
        PoolBlock_1403dd2e0* block = pool->freeList;
        if (block) {
            pool->freeList = block->next;
        } else {
            block = (PoolBlock_1403dd2e0*)BSTObjectArenaScrapAlloc_Allocate(pool, sizeof(PoolBlock_1403dd2e0));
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
}   // namespace f4m_1403dd2e0

// @f4 0x1403dd360
// BSTObjectArena<bhkNPCollisionObject *,BSTObjectArenaScrapAlloc,64>::Reserve   bstobjectarena.h:72
namespace f4m_1403dd370 {
extern "C" void* BSTObjectArenaScrapAlloc_Allocate(void*, uint32_t sz);
struct Block {
    char data[0x200];
    Block* next;
};
struct Queue {
    uint64_t u0;
    Block* head;
    Block** tailLink;
    Block* tail;
    Block* freeList;
    char* cur;
    char* first;
    uint32_t count;
};
void* BSTObjectArena_Reserve_3(Queue* q) {
    Block* t = q->tail;
    if (!t || q->cur == (char*)t + 0x200) {
        Block* blk = q->freeList;
        if (blk) {
            q->freeList = blk->next;
        } else {
            blk = (Block*)BSTObjectArenaScrapAlloc_Allocate(q, 0x208);
        }
        if (blk) {
            blk->next = 0;
            *q->tailLink = blk;
            q->tailLink = &blk->next;
        }
        q->tail = blk;
        q->cur = (char*)blk;
        if (!q->first) {
            q->first = (char*)blk;
        }
    }
    void* slot = q->cur;
    q->count++;
    q->cur += 0x8;
    return slot;
}
}   // namespace f4m_1403dd370

// @f4 0x1403dd480
// BSTObjectArena<hknpBodyCinfo,BSTObjectArenaScrapAlignAlloc<16>,32>::Reserve   bstobjectarena.h:72
namespace f4m_1403dd490 {
void* ScrapHeap_Allocate(void* heap, size_t size, size_t align);

struct Pool {
    void* heap;
    uint64_t unk08;
    uint8_t** tail;
    uint8_t* curBlock;
    uint8_t* freeList;
    uint8_t* cursor;
    uint8_t* first;
    int32_t count;

    uint8_t* Next();
};

uint8_t* Pool::Next()
{
    if (!curBlock || cursor == curBlock + 0xc00) {
        uint8_t* block = freeList;
        if (block) {
            freeList = *(uint8_t**)(block + 0xc00);
        } else {
            block = (uint8_t*)ScrapHeap_Allocate(heap, 0xc08, 0x10);
        }
        if (block) {
            uint8_t** link = (uint8_t**)(block + 0xc00);
            *link = 0;
            *tail = block;
            tail = link;
        }
        curBlock = block;
        cursor = block;
        if (!first) {
            first = block;
        }
    }
    uint8_t* result = cursor;
    ++count;
    cursor = result + 0x60;
    return result;
}
}   // namespace f4m_1403dd490

// @f4 0x1403dd510
// BSTObjectArena<NiPointer<Actor>,BSTObjectArenaScrapAlloc,64>::Reserve   bstobjectarena.h:72
namespace f4m_1403dd520 {
extern "C" void* BSTObjectArenaScrapAlloc_Allocate(void*, uint32_t sz);
struct Block {
    char data[0x200];
    Block* next;
};
struct Queue {
    uint64_t u0;
    Block* head;
    Block** tailLink;
    Block* tail;
    Block* freeList;
    char* cur;
    char* first;
    uint32_t count;
};
void* BSTObjectArena_Reserve_4(Queue* q) {
    Block* t = q->tail;
    if (!t || q->cur == (char*)t + 0x200) {
        Block* blk = q->freeList;
        if (blk) {
            q->freeList = blk->next;
        } else {
            blk = (Block*)BSTObjectArenaScrapAlloc_Allocate(q, 0x208);
        }
        if (blk) {
            blk->next = 0;
            *q->tailLink = blk;
            q->tailLink = &blk->next;
        }
        q->tail = blk;
        q->cur = (char*)blk;
        if (!q->first) {
            q->first = (char*)blk;
        }
    }
    void* slot = q->cur;
    q->count++;
    q->cur += 0x8;
    return slot;
}
}   // namespace f4m_1403dd520

// @f4 0x1403dd5a0
// BSTObjectArena<NiPointer<BSLeafAnimNode>,BSTObjectArenaScrapAlloc,32>::Reserve   bstobjectarena.h:72
namespace f4m_1403dd5b0 {
struct Entry
{
    uintptr_t value;
};

struct EntryBlock
{
    Entry entries[32];
    EntryBlock* next;
};

struct EntryPool
{
    void* vtable;
    EntryBlock* firstBlock;
    EntryBlock** appendLink;
    EntryBlock* currentBlock;
    EntryBlock* freeBlocks;
    Entry* nextEntry;
    EntryBlock* firstActiveBlock;
    uint32_t entryCount;
};

EntryBlock* BSTObjectArenaScrapAlloc_Allocate(EntryPool* pool, size_t size);

Entry* BSTObjectArena_Reserve_5(EntryPool* pool)
{
    if (!pool->currentBlock || pool->nextEntry == pool->currentBlock->entries + 32)
    {
        EntryBlock* block = pool->freeBlocks;
        if (block)
            pool->freeBlocks = block->next;
        else
            block = BSTObjectArenaScrapAlloc_Allocate(pool, sizeof(EntryBlock));

        if (block)
        {
            block->next = 0;
            *pool->appendLink = block;
            pool->appendLink = &block->next;
        }

        pool->currentBlock = block;
        pool->nextEntry = block ? block->entries : 0;
        if (!pool->firstActiveBlock)
            pool->firstActiveBlock = block;
    }

    ++pool->entryCount;
    return pool->nextEntry++;
}
}   // namespace f4m_1403dd5b0

// @f4 0x1403dd630
// BSTObjectArena<NiPointer<BSTriShape>,BSTObjectArenaScrapAlloc,32>::Reserve   bstobjectarena.h:72
namespace f4m_1403dd640 {
struct Chunk_1403dd640
{
    void* items[32];            // 0x00
    Chunk_1403dd640* next;      // 0x100
};

void* BSTObjectArenaScrapAlloc_Allocate(void* self, size_t size);

class ChunkList_1403dd640
{
public:
    void** BSTObjectArena_Reserve_2();

    char pad00[0x10];
    Chunk_1403dd640** tail;     // 0x10
    Chunk_1403dd640* current;   // 0x18
    Chunk_1403dd640* freeList;  // 0x20
    void** cursor;              // 0x28
    Chunk_1403dd640* first;     // 0x30
    uint32_t count;             // 0x38
};

void** ChunkList_1403dd640::BSTObjectArena_Reserve_2()
{
    if (!current || cursor == (void**)&current->next)
    {
        Chunk_1403dd640* chunk = freeList;
        if (chunk)
            freeList = chunk->next;
        else
            chunk = (Chunk_1403dd640*)BSTObjectArenaScrapAlloc_Allocate(this, sizeof(Chunk_1403dd640));
        if (chunk)
        {
            chunk->next = 0;
            *tail = chunk;
            tail = &chunk->next;
        }
        current = chunk;
        cursor = (void**)chunk;
        if (!first)
            first = chunk;
    }
    void** slot = cursor;
    ++count;
    cursor = slot + 1;
    return slot;
}
}   // namespace f4m_1403dd640

// @f4 0x1403dd6c0
// BSTObjectArena<NiPointer<TESObjectREFR>,BSTObjectArenaScrapAlloc,32>::Reserve   bstobjectarena.h:72
namespace f4m_1403dd6d0 {
// A block of a block queue: 32 slots, then the link to the next block.
struct QueueBlock {
    void* slots[32];
    QueueBlock* next;
};

// A queue stored in a chain of fixed-size blocks, with used blocks kept for reuse.
struct BlockQueue {
    void* BSTObjectArenaScrapAlloc_Allocate(uint32_t size);
    void** BSTObjectArena_Reserve_8();

    void* unk00;
    void* unk08;
    QueueBlock** tailLink;
    QueueBlock* currentBlock;
    QueueBlock* spareBlocks;
    void** writeCursor;
    void** readCursor;
    uint32_t count;
};

// Reserves the next slot at the back of the queue and returns it. When the current block is full (or there is
// none yet) a spare block is reused or a new one allocated and linked to the end of the chain.
void** BlockQueue::BSTObjectArena_Reserve_8()
{
    if (!currentBlock || writeCursor == currentBlock->slots + 32) {
        QueueBlock* block = spareBlocks;
        if (block) {
            spareBlocks = block->next;
        } else {
            block = static_cast<QueueBlock*>(BSTObjectArenaScrapAlloc_Allocate(sizeof(QueueBlock)));
        }
        if (block) {
            block->next = 0;
            *tailLink = block;
            tailLink = &block->next;
        }
        currentBlock = block;
        writeCursor = block->slots;
        if (!readCursor) {
            readCursor = block->slots;
        }
    }
    void** slot = writeCursor;
    ++count;
    writeCursor = slot + 1;
    return slot;
}
}   // namespace f4m_1403dd6d0

// @f4 0x1403dd750
// BSTObjectArena<NiPointer<TESObjectREFR>,BSTObjectArenaScrapAlloc,64>::Reserve   bstobjectarena.h:72
namespace f4m_1403dd760 {
extern "C" void* BSTObjectArenaScrapAlloc_Allocate(void*, uint32_t sz);
struct Block {
    char data[0x200];
    Block* next;
};
struct Queue {
    uint64_t u0;
    Block* head;
    Block** tailLink;
    Block* tail;
    Block* freeList;
    char* cur;
    char* first;
    uint32_t count;
};
void* BSTObjectArena_Reserve(Queue* q) {
    Block* t = q->tail;
    if (!t || q->cur == (char*)t + 0x200) {
        Block* blk = q->freeList;
        if (blk) {
            q->freeList = blk->next;
        } else {
            blk = (Block*)BSTObjectArenaScrapAlloc_Allocate(q, 0x208);
        }
        if (blk) {
            blk->next = 0;
            *q->tailLink = blk;
            q->tailLink = &blk->next;
        }
        q->tail = blk;
        q->cur = (char*)blk;
        if (!q->first) {
            q->first = (char*)blk;
        }
    }
    void* slot = q->cur;
    q->count++;
    q->cur += 0x8;
    return slot;
}
}   // namespace f4m_1403dd760

// @f4 0x1403dd830
// BSTArray<CELLJobs::AnimatedRefJobData,BSTArrayHeapAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_1403dd840 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_SetAllocSize(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 24);
}
}   // namespace f4m_1403dd840

// @f4 0x1403dd8b0
// BSTArray<NiPointer<TESObjectREFR>,BSTArrayHeapAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_1403dd8c0 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_SetAllocSize_3(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_SetAllocSize_3(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 8);
}
}   // namespace f4m_1403dd8c0

// @f4 0x1403dd930
// BSTScatterTableKernel<BSTScatterTableTraits<NiNode *,TESObjectREFR *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiNode *>,BSTScatterTableScrapAllocator<BSTScatterTableEntry<NiNod   bstscattertable.h:370
namespace f4m_1403dd940 {
struct HashEntry
{
    uint64_t key;
    uint64_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_4(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), entry, sizeof(*entry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace f4m_1403dd940

// @f4 0x1403dda80
// BSTScatterTableKernel<BSTScatterTableTraits<bhkPhysicsSystem *,bhkPhysicsSystem *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<bhkPhysicsSystem *>,BSTScatterTableScrapAllocator<BST   bstscattertable.h:370
namespace f4m_1403dda90 {
struct HashEntry
{
    uint64_t key;
    uint64_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry_2(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_5(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_2(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), entry, sizeof(*entry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace f4m_1403dda90

// @f4 0x1403ddbd0
// BSTScatterTableKernel<BSTScatterTableTraits<BSTSmartPointer<BGSWaterCollisionManager::BGSWaterUpdateI,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<BGSWaterCollisionManager::BGSWaterUpdateI,BSTSma   bstscattertable.h:370
namespace f4m_1403ddbe0 {
struct SetEntry
{
    uint64_t key;
    SetEntry* next;
};

struct SetTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    SetEntry* chainEnd;
};

extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint64_t key, uint32_t seed);

inline SetEntry* GetFreeEntry(SetTable* table, SetEntry* entries)
{
    SetEntry* result = 0;
    if (table->freeCount) {
        do {
            table->freeCursor = (table->freeCursor - 1) & (table->capacity - 1);
            SetEntry* entry = &entries[table->freeCursor];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        --table->freeCount;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool BSTScatterTableKernel_SetAt_6(SetTable* table, SetEntry* entries, uint32_t hash, const SetEntry* value)
{
    if (entries) {
    SetEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
    if (!bucket->next) {
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
        --table->freeCount;
        return true;
    }
    SetEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
    SetEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
    if (bucket == home) {
        memcpy_s(freeEntry, sizeof(*freeEntry), value, sizeof(*value));
        freeEntry->next = bucket->next;
        bucket->next = freeEntry;
    } else {
        while (home->next != bucket) {
            home = home->next;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
        home->next = freeEntry;
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
    }
    return true;
    }
    return false;
}
}   // namespace f4m_1403ddbe0

// @f4 0x1403ddff0
// BSTScatterTableBase<BSTScatterTableTraits<NiNode *,TESObjectREFR *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiNode *>,BSTScatterTableScrapAllocator<BSTScatterTableEntry<NiNode    bstscattertable.h:1077
namespace f4m_1403de000 {
struct HashMap_1403de000
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_1403de000* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash(HashMap_1403de000* map);

void BSTScatterTableBase_SetAtImpl_4(HashMap_1403de000* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash(map);
}
}   // namespace f4m_1403de000

// @f4 0x1403de080
// BSTScatterTableBase<BSTScatterTableTraits<bhkPhysicsSystem *,bhkPhysicsSystem *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<bhkPhysicsSystem *>,BSTScatterTableScrapAllocator<BSTSc   bstscattertable.h:1077
namespace f4m_1403de090 {
struct HashMap_1403de090
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_2(HashMap_1403de090* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_2(HashMap_1403de090* map);

void BSTScatterTableBase_SetAtImpl_5(HashMap_1403de090* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_2(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_2(map);
}
}   // namespace f4m_1403de090

// @f4 0x1403de110
// BSTScatterTableBase<BSTScatterTableTraits<BSTSmartPointer<BGSWaterCollisionManager::BGSWaterUpdateI,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<BGSWaterCollisionManager::BGSWaterUpdateI,BSTSmart   bstscattertable.h:1077
namespace f4m_1403de120 {
struct HashMap_1403de120
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_3(HashMap_1403de120* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_3(HashMap_1403de120* map);

void BSTScatterTableBase_SetAtImpl_6(HashMap_1403de120* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_3(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_3(map);
}
}   // namespace f4m_1403de120

// @f4 0x1403de360
// BSTArray<NiPointer<TESObjectREFR>,BSTArrayHeapAllocator>::SetSize   bstarray.inl:380
namespace f4m_1403de370 {
// src: PC_PDB_2019 (class names)
template <int Bits, int Age>
class BSUntypedPointerHandle {
public:
    uint32_t uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {};


// src: PC_PDB_2019 (class name).  The reference count's low 10 bits count references.
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    volatile long m_uiRefCount;
};

// src: PC_PDB_2019 (class name)
template <class T>
class NiPointer {
public:
    struct Adopt {
    };

    NiPointer() : m_pObject(nullptr) {}
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (class name).  Reasoned layout.
class TESObjectREFR {
public:
    virtual ~TESObjectREFR();

    void DecRefCount() { kHandleRef.DecRefCount(); }

    uint64_t uiData08;
    uint64_t uiData10;
    uint64_t uiData18;
    BSHandleRefObject kHandleRef;
};

// BSTArrayHeapAllocator::Allocate and ::Reallocate (bound in the shared symbol map; not declared in BSTArray.h yet)
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* apAllocator, unsigned int auiCount, unsigned int auiItemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* apAllocator, unsigned int auiMinCount, unsigned int auiFrontCount,
                   unsigned int auiShiftCount, unsigned int auiBackCount, unsigned int auiItemSize);

// src: PC_PDB_2019 (class and member names)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool SetSize(unsigned int aiNewSize);

private:
    void ConstructItems(unsigned int auiStart, unsigned int auiCount)
    {
        T* pItem = static_cast<T*>(this->data) + auiStart;
        for (unsigned int i = 0; i < auiCount; ++i) {
            new (pItem) T();
            ++pItem;
        }
    }
    void DestructItems(unsigned int auiStart, unsigned int auiCount);
};

// src: PC_PDB_2019 0x1403de370
template <class T, class Allocator>
bool BSTArray<T, Allocator>::SetSize(unsigned int aiNewSize)
{
    bool bResult = true;
    if (aiNewSize == 0) {
        if (this->data) {
            T* pItem = static_cast<T*>(this->data);
            const unsigned int uiCount = size;
            for (unsigned int i = 0; i < uiCount; ++i) {
                pItem->~T();
                ++pItem;
            }
            size = 0;
        }
    } else if (aiNewSize == size) {
        bResult = true;
    } else if (aiNewSize > this->capacity) {
        if (this->capacity == 0) {
            bResult = BSTArrayHeapAllocator_Allocate(this, aiNewSize, sizeof(T));
        } else {
            bResult = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, size, 0, 0, sizeof(T));
        }
        if (bResult) {
            ConstructItems(size, aiNewSize - size);
        }
    } else if (aiNewSize < size) {
        DestructItems(aiNewSize, size - aiNewSize);
    } else {
        ConstructItems(size, aiNewSize - size);
    }
    if (bResult) {
        size = aiNewSize;
    }
    return bResult;
}

template bool BSTArray<NiPointer<TESObjectREFR>, BSTArrayHeapAllocator>::SetSize(unsigned int);
}   // namespace f4m_1403de370

// @f4 0x1403decb0
// BSTObjectArena<NiPointer<Actor>,BSTObjectArenaScrapAlloc,64>::begin   bstobjectarena.h:555
namespace f4m_1403decc0 {
// Returns a pair of pointers taken from the object's cursor fields.
struct CursorPair {
    void* first;
    void* second;

    CursorPair() {}
    CursorPair(void* firstValue, void* secondValue) : first(firstValue), second(secondValue) {}
};

struct CursorRange {
    void* field_00;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
    void* field_28;
    void* field_30;

    CursorPair BSTObjectArena_begin_3();
};

inline CursorPair CursorBeginPair(CursorRange* range) {
    void* cursor = range->field_28;
    if (range->field_18 != nullptr) {
        void* limit = static_cast<char*>(range->field_18) + 0x200;
        if (cursor >= limit) {
            void* link = *static_cast<void**>(limit);
            if (link != nullptr) {
                cursor = link;
            }
        }
    }
    return CursorPair(cursor, nullptr);
}

inline CursorPair CursorLinkPair(CursorRange* range) {
    void* first = range->field_08 != nullptr ? range->field_30 : nullptr;
    return CursorPair(first, range->field_08);
}

CursorPair CursorRange::BSTObjectArena_begin_3() {
    return field_30 == field_28 ? CursorBeginPair(this) : CursorLinkPair(this);
}
}   // namespace f4m_1403decc0

// @f4 0x1403ded20
// BSTObjectArena<NiPointer<BSLeafAnimNode>,BSTObjectArenaScrapAlloc,32>::begin   bstobjectarena.h:555
namespace f4m_1403ded30 {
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
Cursor* BSTObjectArena_begin_4(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace f4m_1403ded30

// @f4 0x1403ded90
// BSTObjectArena<NiPointer<BSTriShape>,BSTObjectArenaScrapAlloc,32>::begin   bstobjectarena.h:555
namespace f4m_1403deda0 {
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
Cursor* BSTObjectArena_begin_5(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace f4m_1403deda0

// @f4 0x1403deee0
// BSTObjectArena<NiPointer<TESObjectREFR>,BSTObjectArenaScrapAlloc,64>::begin   bstobjectarena.h:555
namespace f4m_1403deef0 {
// Returns a pair of pointers taken from the object's cursor fields.
struct CursorPair {
    void* first;
    void* second;

    CursorPair() {}
    CursorPair(void* firstValue, void* secondValue) : first(firstValue), second(secondValue) {}
};

struct CursorRange {
    void* field_00;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
    void* field_28;
    void* field_30;

    CursorPair BSTObjectArena_begin_8();
};

inline CursorPair CursorBeginPair(CursorRange* range) {
    void* cursor = range->field_28;
    if (range->field_18 != nullptr) {
        void* limit = static_cast<char*>(range->field_18) + 0x200;
        if (cursor >= limit) {
            void* link = *static_cast<void**>(limit);
            if (link != nullptr) {
                cursor = link;
            }
        }
    }
    return CursorPair(cursor, nullptr);
}

inline CursorPair CursorLinkPair(CursorRange* range) {
    void* first = range->field_08 != nullptr ? range->field_30 : nullptr;
    return CursorPair(first, range->field_08);
}

CursorPair CursorRange::BSTObjectArena_begin_8() {
    return field_30 == field_28 ? CursorBeginPair(this) : CursorLinkPair(this);
}
}   // namespace f4m_1403deef0

// @f4 0x1403def60
// BSTArray<LOADED_CELL_DATA::AnimatedRefObject,BSTArrayHeapAllocator>::end   bstarray.inl:308
namespace f4m_1403def70 {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* BSTArray_end(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}
}   // namespace f4m_1403def70

// @f4 0x1403defc0
// BSTArray<BSTSmartPointer<NavMesh,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::end   bstarray.inl:308
namespace f4m_1403defd0 {
// Private stand-ins (Q5 debt): the table root pointer lives at +0x00 and its
// element index at +0x10; the addressed cell (not its value) is written out.
struct RootObj {
    unsigned long long base;       // 0x00 — qword array pointer
    unsigned long long f08;        // 0x08
    unsigned int index;            // 0x10
};

unsigned long long* BSTArray_end_3(RootObj* src, unsigned long long* dst)
{
    if (src->index == 0) {
        *dst = 0;
        return dst;
    }
    unsigned long long* cells = reinterpret_cast<unsigned long long*>(src->base);
    *dst = reinterpret_cast<unsigned long long>(cells + src->index);
    return dst;
}
}   // namespace f4m_1403defd0

// @f4 0x1403deff0
// BSTArray<NiPointer<TESObjectREFR>,BSTArrayHeapAllocator>::end   bstarray.inl:308
namespace f4m_1403df000 {
// Private stand-ins (Q5 debt): the table root pointer lives at +0x00 and its
// element index at +0x10; the addressed cell (not its value) is written out.
struct RootObj {
    unsigned long long base;       // 0x00 — qword array pointer
    unsigned long long f08;        // 0x08
    unsigned int index;            // 0x10
};

unsigned long long* BSTArray_end_4(RootObj* src, unsigned long long* dst)
{
    if (src->index == 0) {
        *dst = 0;
        return dst;
    }
    unsigned long long* cells = reinterpret_cast<unsigned long long*>(src->base);
    *dst = reinterpret_cast<unsigned long long>(cells + src->index);
    return dst;
}
}   // namespace f4m_1403df000

// @f4 0x1403df020
// BSTArray<NiPointer<TESObjectREFR>,BSTArrayHeapAllocator>::end   bstarray.inl:297
namespace f4m_1403df030 {
// Private stand-ins (Q5 debt): the table root pointer lives at +0x00 and its
// element index at +0x10; the addressed cell (not its value) is written out.
struct RootObj {
    unsigned long long base;       // 0x00 — qword array pointer
    unsigned long long f08;        // 0x08
    unsigned int index;            // 0x10
};

unsigned long long* BSTArray_end_5(RootObj* src, unsigned long long* dst)
{
    if (src->index == 0) {
        *dst = 0;
        return dst;
    }
    unsigned long long* cells = reinterpret_cast<unsigned long long*>(src->base);
    *dst = reinterpret_cast<unsigned long long>(cells + src->index);
    return dst;
}
}   // namespace f4m_1403df030

// @f4 0x1403df0d0
// BSTObjectArena<NiPointer<Actor>,BSTObjectArenaScrapAlloc,64>::end   bstobjectarena.h:551
namespace f4m_1403df0e0 {
// src: REASONED builds the current iterator state, following the next chunk when needed.
uintptr_t* GetCurrentChunkIteratorAtBoundary200_1403df0e0(const uintptr_t* fields, uintptr_t* result) {
    const uintptr_t chunk = fields[3];
    uintptr_t current = fields[5];
    if (chunk && current >= chunk + 0x200) {
        const uintptr_t next = *reinterpret_cast<const uintptr_t*>(chunk + 0x200);
        current = next ? next : current;
    }
    result[0] = current;
    result[1] = 0;
    return result;
}
}   // namespace f4m_1403df0e0

// @f4 0x1403df110
// BSTObjectArena<NiPointer<BSLeafAnimNode>,BSTObjectArenaScrapAlloc,32>::end   bstobjectarena.h:551
namespace f4m_1403df120 {
struct Page
{
    unsigned char data[0x100];
    Page* next;
};

struct Position
{
    Position(unsigned char* where, void* owner) : where(where), owner(owner) {}

    unsigned char* where;
    void* owner;
};

struct PagedBuffer
{
    uint8_t unknown000[0x18];
    Page* page;
    uint8_t unknown020[0x8];
    unsigned char* start;

    Position BSTObjectArena_end() const;
};

Position PagedBuffer::BSTObjectArena_end() const
{
    unsigned char* where = start;
    if (page && where >= page->data + 0x100 && page->next)
        where = page->next->data;
    return Position(where, 0);
}
}   // namespace f4m_1403df120

// @f4 0x1403df150
// BSTObjectArena<NiPointer<BSTriShape>,BSTObjectArenaScrapAlloc,32>::end   bstobjectarena.h:551
namespace f4m_1403df160 {
struct Page
{
    unsigned char data[0x100];
    Page* next;
};

struct Position
{
    Position(unsigned char* where, void* owner) : where(where), owner(owner) {}

    unsigned char* where;
    void* owner;
};

struct PagedBuffer
{
    uint8_t unknown000[0x18];
    Page* page;
    uint8_t unknown020[0x8];
    unsigned char* start;

    Position BSTObjectArena_end_2() const;
};

Position PagedBuffer::BSTObjectArena_end_2() const
{
    unsigned char* where = start;
    if (page && where >= page->data + 0x100 && page->next)
        where = page->next->data;
    return Position(where, 0);
}
}   // namespace f4m_1403df160

// @f4 0x1403df210
// BSTObjectArena<NiPointer<TESObjectREFR>,BSTObjectArenaScrapAlloc,64>::end   bstobjectarena.h:551
namespace f4m_1403df220 {
// src: REASONED builds the current iterator state, following the next chunk when needed.
uintptr_t* GetCurrentChunkIteratorAtBoundary200_1403df220(const uintptr_t* fields, uintptr_t* result) {
    const uintptr_t chunk = fields[3];
    uintptr_t current = fields[5];
    if (chunk && current >= chunk + 0x200) {
        const uintptr_t next = *reinterpret_cast<const uintptr_t*>(chunk + 0x200);
        current = next ? next : current;
    }
    result[0] = current;
    result[1] = 0;
    return result;
}
}   // namespace f4m_1403df220

// @f4 0x1403df250
// hkPtrAndInt<hkSlot,unsigned int,3>::getInt   hkptrandint.inl:54
namespace f4m_1403df260 {
struct Self1403df260 {
    unsigned int value;
};

// src: reasoned — low two bits of the field at offset 0
unsigned int hkPtrAndInt_getInt(Self1403df260* self)
{
    return self->value & 3;
}
}   // namespace f4m_1403df260

// @f4 0x1403df260
// NiPointer<BSLeafAnimNode>::getPtr   nismartpointer.h:191
namespace f4m_1403df270 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_1403df270 {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t NiPointer_getPtr(Owner_1403df270* p) { return p->value; }
}   // namespace f4m_1403df270

// @f4 0x1403df270
// hkPtrAndInt<hkSlot,unsigned int,3>::getPtr   hkptrandint.inl:36
namespace f4m_1403df280 {
// src: REASONED returns the field with the observed unsigned shift or mask applied.
uint64_t MaskQwordAt0ByFFFFFFFFFFFFFFFC(const uint64_t* fields) {
    return static_cast<uint64_t>(fields[0]) & 0xfffffffffffffffc;
}
}   // namespace f4m_1403df280

// @f4 0x1429cbf20
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_1429cbf30 {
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
}   // namespace f4m_1429cbf30

// @f4 0x1429cbf50
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_1429cbf60 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_1429cbf60

// @f4 0x1429cbfc0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::Ent   bsresourcestreamer.h:162
namespace f4m_1429cbfd0 {
void destroy_MaxKeyValue_2();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_1429cbfd0

// @f4 0x1429cc6d0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_1429cc6e0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_1429cc6e0

// @f4 0x1429cc6f0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_1429cc700 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_1429cc700

// @f4 0x1429cc710
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_1429cc720 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_1429cc720

// @f4 0x142b68fb0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142b68fc0 {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem DAT_1458cd038[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray_142b68fc0() {
    int i = 0x1fffff;
    NiPtrElem* p = DAT_1458cd038;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace f4m_142b68fc0

// @f4 0x142b69030
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142b69040 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142b69040
