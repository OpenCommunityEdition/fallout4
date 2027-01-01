#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdint.h>
#include "BSScrapArray.h"
#include <new>
#include <float.h>
#include <string.h>
#include <cstdint>
#include <atomic>
#include "MemoryManager.h"
#include "BSFixedString.h"
#include <windows.h>
#include <emmintrin.h>

// @f4 0x14110a520
// BSTArray<BSTTuple<BGSWorldLocation,float>,BSScrapArrayAllocator>::Add<BGSWorldLocation,float>   bstarray.inl:641
namespace f4m_14110a530 {
// A point in space.  src: Gamebryo naming
class NiPoint3 {
public:
    NiPoint3(const NiPoint3& other) throw() : x(other.x), y(other.y), z(other.z) {}

    float x;
    float y;
    float z;
};

// Where something is and what it relates to.
struct Placement {
    NiPoint3 position;
    void* reference;
};

// A placement with a size.
struct SizedPlacement {
    SizedPlacement(const Placement& placement, float size) throw()
        : position(placement.position), reference(placement.reference), size(size)
    {
    }

    NiPoint3 position;
    void* reference;
    float size;
};

struct SizedPlacementArray : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t BSTArray_Add(const Placement& placement, float size);
};

// Appends the placement with the given size and returns its index, or 0xFFFFFFFF when the array cannot grow.
uint32_t SizedPlacementArray::BSTArray_Add(const Placement& placement, float size)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    uint32_t index = AddUninitialized(functor, capacity, sizeof(SizedPlacement));
    if (index != 0xFFFFFFFF) {
        SizedPlacement item(placement, size);
        new (&static_cast<SizedPlacement*>(data)[index]) SizedPlacement(item);
    }
    return index;
}
}   // namespace f4m_14110a530

// @f4 0x14110ad30
// BSTArray<BSTTuple<BGSWorldLocation,float>,BSScrapArrayAllocator>::ConstructItems<BGSWorldLocation,float>   bstarray.inl:1366
namespace f4m_14110ad40 {
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3(const NiPoint3& pt) : x(pt.x), y(pt.y), z(pt.z) {}
};

class TESForm;
class BGSWorldLocation {
public:
    NiPoint3 Point;
    TESForm* pSpace;
};

class ScrapHeap;
class BSScrapArrayAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    unsigned uiAllocSize;
};

template<class A, class B>
struct BSTTuple {
    A first;
    B second;
    BSTTuple(const A& a, const B& b) : first(a), second(b) {}
};
typedef BSTTuple<BGSWorldLocation, float> LocationTuple;

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P, class Q> void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0, Q aP1);
};

template<> template<>
// src: PC_PDB_2019 0x14110ad40
void BSTArray<LocationTuple, BSScrapArrayAllocator>::ConstructItems<BGSWorldLocation, float>(
    unsigned aiStartIndex, unsigned aiCount, BGSWorldLocation aP0, float aP1)
{
    LocationTuple* next = static_cast<LocationTuple*>(pBuffer) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) LocationTuple(aP0, aP1);
}
}   // namespace f4m_14110ad40

// @f4 0x14110be70
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,CombatNavmeshSearchNode,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTab   bstscattertable.h:962
namespace f4m_14110be80 {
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

void BSTScatterTableBase_KillTable(uint8_t* self, void (*fn)(void*, void*), bool freeTable) {
    uint8_t* table = *reinterpret_cast<uint8_t**>(self + 0x20);
    if (table != nullptr) {
        uint32_t i = *reinterpret_cast<const uint32_t*>(self + 4);
        while (i != 0) {
            --i;
            if (*reinterpret_cast<void* const*>(table + 48) != nullptr) {
                fn(table, table + 8);
                *reinterpret_cast<void**>(table + 48) = nullptr;
            }
            table += 56;
        }
        if (freeTable) {
            HeapFree(*reinterpret_cast<void**>(self + 0x20));
            *reinterpret_cast<uint32_t*>(self + 4) = 0;
            *reinterpret_cast<void**>(self + 0x20) = nullptr;
        }
    } else {
        *reinterpret_cast<uint32_t*>(self + 4) = 0;
    }
    uint32_t cap = *reinterpret_cast<const uint32_t*>(self + 4);
    *reinterpret_cast<uint32_t*>(self + 8) = cap;
    *reinterpret_cast<uint32_t*>(self + 0xc) = cap;
}
}   // namespace f4m_14110be80

// @f4 0x14110ca90
// BSScrapArray<BSTTuple<BGSWorldLocation,float> >::BSScrapArray<BSTTuple<BGSWorldLocation,float> >   bsscraparray.inl:23
namespace f4m_14110caa0 {
struct InitializedOwner14110caa0 { void* first; void* second; uint32_t count; uintptr_t childStorage; };
void BSTArrayBase_ctor(void* child);

InitializedOwner14110caa0* BSScrapArray_ctor(InitializedOwner14110caa0* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    BSTArrayBase_ctor(&self->childStorage);
    return self;
}
}   // namespace f4m_14110caa0

// @f4 0x14110cac0
// BSTArray<BSTTuple<BGSWorldLocation,float>,BSScrapArrayAllocator>::BSTArray<BSTTuple<BGSWorldLocation,float>,BSScrapArrayAllocator>   bstarray.inl:43
namespace f4m_14110cad0 {
// Zeroes the three plain fields and constructs the embedded array.
// src: reasoned name (list constructor)

struct PointerListB {
    void* unk00;                      // 0x00
    BSTArrayHeapAllocator allocator;  // 0x08 data, 0x10 capacity
    BSTArrayBase base;                // 0x18 size
};

void* BSTArrayBase_ctor(BSTArrayBase* base);

PointerListB* BSTArray_ctor(PointerListB* self)
{
    self->unk00 = 0;
    self->allocator.data = 0;
    self->allocator.capacity = 0;
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_14110cad0

// @f4 0x14110caf0
// BSTDefaultScatterTable<unsigned int,CombatNavmeshSearchNode>::BSTDefaultScatterTable<unsigned int,CombatNavmeshSearchNode>   bstscattertable.h:1679
namespace f4m_14110cb00 {
void BSTScatterTableBase_ctor(void* apThis);

void* BSTDefaultScatterTable_ctor(void* apThis)
{
	BSTScatterTableBase_ctor(apThis);
	return apThis;
}
}   // namespace f4m_14110cb00

// @f4 0x14110cc40
// BSTScatterTable<unsigned int,CombatNavmeshSearchNode,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator,8>::BSTScatterTable<unsigned int,CombatNavmeshSearchN   bstscattertable.h:1593
namespace f4m_14110cc50 {
void BSTScatterTableBase_ctor(void* apThis);

void* BSTScatterTable_ctor(void* apThis)
{
	BSTScatterTableBase_ctor(apThis);
	return apThis;
}
}   // namespace f4m_14110cc50

// @f4 0x14110cc80
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,CombatNavmeshSearchNode,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTab   bstscattertable.h:1012
namespace f4m_14110cc90 {
class BGSObjectInstance
{
public:
    void* pForm;
    void* pInstanceData;
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;
    Value value;
    uint32_t uiPad14;
    BSTScatterTableEntry* pNext;
};

extern uint32_t DAT_1437d2868;
extern char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(char* apBuffer, uint32_t* apInitFence);
extern void* MemoryManager_Allocate(void* apManager, size_t auiSize, uint32_t auiAlignment, bool abAligned);

inline void* AllocateMemory(size_t auiSize)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    return MemoryManager_Allocate(DAT_1438cc980, auiSize, 0, false);
}

template <class Entry>
struct BSTScatterTableHeapAllocator
{
    uint8_t ucPad;

    Entry* Allocate(uint32_t auiSize)
    {
        return static_cast<Entry*>(AllocateMemory(static_cast<size_t>(auiSize) * sizeof(Entry)));
    }
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, uint32_t MinSize>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value mapped_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef Allocator allocator_type;
};

template <class Traits>
class BSTScatterTableKernel
{
public:
    typedef typename Traits::entry_type entry_type;

    static uint32_t NextPowerOfTwo(uint32_t auiSize)
    {
        if (auiSize)
        {
            uint32_t uiPower = 1;
            uint32_t uiShift = 31;
            while (uiPower < auiSize && uiShift--)
            {
                uiPower <<= 1;
            }
            return uiPower;
        }
        return 0;
    }

    BSTScatterTableKernel(uint32_t auiSize)
    {
        uint32_t uiCap = NextPowerOfTwo(auiSize);
        uiSize = uiCap;
        uiFreeCount = uiCap;
        uiFreeOffset = uiCap;
        pSentinel = reinterpret_cast<entry_type*>(&DAT_1437d2868);
    }

    uint32_t uiPad00;
    uint32_t uiSize;
    uint32_t uiFreeCount;
    uint32_t uiFreeOffset;
    entry_type* pSentinel;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::allocator_type
{
public:
    typedef typename Traits::entry_type entry_type;

protected:
    BSTScatterTableBase(uint32_t auiSize);

    entry_type* pTable;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* p;
};

struct CombatNavmeshSearchNode
{
    uint8_t data[0x28];
};

typedef BSTScatterTableTraits<
    unsigned int,
    CombatNavmeshSearchNode,
    BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<unsigned int>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatNavmeshSearchNode, BSTScatterTableDefaultKVStorage> >,
    8>
    CombatNavmeshTableTraits;

// src: PC_PDB_2019 0x14110cc90
template <>
BSTScatterTableBase<CombatNavmeshTableTraits>::BSTScatterTableBase(unsigned int auiSize)
    : BSTScatterTableKernel<CombatNavmeshTableTraits>(auiSize),
      pTable(auiSize ? Allocate(uiSize) : 0)
{
    if (auiSize && pTable)
    {
        uint32_t uiCount = uiSize;
        entry_type* pEntry = pTable;
        while (uiCount--)
        {
            pEntry->pNext = 0;
            ++pEntry;
        }
    }
}
}   // namespace f4m_14110cc90

// @f4 0x14110e1d0
// BSTArray<BSTTuple<BGSWorldLocation,float>,BSScrapArrayAllocator>::~BSTArray<BSTTuple<BGSWorldLocation,float>,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_14110e1e0 {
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

    void BSTArray_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_14110e1e0

// @f4 0x14110e290
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,CombatNavmeshSearchNode,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTab   bstscattertable.h:1024
namespace f4m_14110e2a0 {
extern "C" {
void BSTScatterTableKernel_NoOpFunctor(void* entry, void* val);
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, uint64_t c);
extern uint32_t DAT_1438cce00;
extern uint32_t DAT_1438cc980;
}

void BSTScatterTableBase_dtor(uint8_t* self)
{
    uint8_t* entries = *reinterpret_cast<uint8_t**>(self + 0x20);
    if (entries) {
        uint32_t count = *reinterpret_cast<uint32_t*>(self + 4);
        while (count) {
            --count;
            if (*reinterpret_cast<void**>(entries + 48)) {
                BSTScatterTableKernel_NoOpFunctor(entries, entries + 8);
                *reinterpret_cast<void**>(entries + 48) = nullptr;
            }
            entries += 56;
        }
        void* buf = *reinterpret_cast<void**>(self + 0x20);
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, buf, 0);
        *reinterpret_cast<uint64_t*>(self + 4) = 0;
        *reinterpret_cast<void**>(self + 0x20) = nullptr;
        *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
    } else {
        *reinterpret_cast<uint64_t*>(self + 4) = 0;
        *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
    }
}
}   // namespace f4m_14110e2a0

// @f4 0x14110ea60
// NiPointer<CombatAimController>::operator=   nismartpointer.h:143
namespace f4m_14110ea70 {
class OwnedRef {
public:
    virtual ~OwnedRef();
    virtual void OnLastReference();
    volatile long referenceCount;
};

// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** NiPointer_op_assign(OwnedRef** destination, OwnedRef* const* source) {
    auto next = *source;
    auto previous = *destination;
    if (previous != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0) {
            previous->OnLastReference();
        }
    }
    return destination;
}
}   // namespace f4m_14110ea70

// @f4 0x14110eae0
// BSTHashMapBase<BSTHashMapTraits<unsigned int,CombatNavmeshSearchNode,BSTDefaultScatterTable<unsigned int,CombatNavmeshSearchNode> > >::CopyKV<BSTHashMapTraits<unsigned int,CombatNavmeshSearchNode,BSTD   bsthashmap.h:435
namespace f4m_14110eaf0 {
void BSTScatterTableBase_SetAtImpl_4(void*);

int BSTHashMapBase_CopyKV_op_call(void* apArg1)
{
    void* v1 = *(void**)apArg1;
    v1 = (void*)((uintptr_t)v1 + 8);
    BSTScatterTableBase_SetAtImpl_4(v1);
    return 1;
}
}   // namespace f4m_14110eaf0

// @f4 0x14110f2d0
// BSTScatterTableEntry<unsigned int,CombatNavmeshSearchNode,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_14110f2e0 {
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

void* BSTScatterTableEntry_scalar_deleting_destructor(void** self, uint32_t flags) {
    self[6] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_14110f2e0

// @f4 0x141110c60
// BSTArray<BSTTuple<BGSWorldLocation,float>,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_141110c70 {
struct BSTTupleBGSWorldLocationFloat;  // BSTTuple<BGSWorldLocation,float>
class ScrapHeap;

// BSTArray<BSTTuple<BGSWorldLocation,float>, BSScrapArrayAllocator>
struct BSTTupleBGSWorldLocationFloatArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleBGSWorldLocationFloatArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 32  /* sizeof(BSTTuple<BGSWorldLocation,float>) */);
}
}   // namespace f4m_141110c70

// @f4 0x141110ca0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,CombatNavmeshSearchNode,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_141110cb0 {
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

    const size_t elementSize = 56;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_141110cb0

// @f4 0x141110ff0
// BSTArray<BSTTuple<BGSWorldLocation,float>,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_141111000 {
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
}   // namespace f4m_141111000

// @f4 0x141111130
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,CombatNavmeshSearchNode,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterT   bstscattertable.h:209
namespace f4m_141111140 {
struct SoundManager;
struct SoundSource;

struct SoundPosition
{
    float x;
    float y;
    float z;

    void CopyFrom(const SoundPosition& source)
    {
        x = source.x;
        y = source.y;
        z = source.z;
    }
};

struct SoundRequestData
{
    SoundSource* source;
    uint16_t route;
    uint32_t positionFlags;
    SoundPosition position;
    uint32_t playbackContext;
    uint32_t playbackFlags;
    uint16_t channel;
    uint8_t priority;
    uint8_t revision;

    void CopyFrom(const SoundRequestData& settings)
    {
        source = settings.source;
        route = settings.route;
        position.CopyFrom(settings.position);
        playbackFlags = settings.playbackFlags;
        channel = settings.channel;
        priority = settings.priority;
        revision = settings.revision;
    }
};

struct SoundRequest
{
    uint32_t id;
    SoundRequestData data;
    SoundManager* manager;
};

void BSTScatterTableKernel_ConstructEntry(SoundRequest* request, SoundManager* manager, const uint32_t& id,
                   const SoundRequestData& data)
{
    if (request)
    {
        request->id = id;
        request->data.CopyFrom(data);
        request->manager = manager;
    }
}
}   // namespace f4m_141111140

// @f4 0x141111ce0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,CombatNavmeshSearchNode,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_141111cf0 {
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
}   // namespace f4m_141111cf0

// @f4 0x141111dd0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,CombatNavmeshSearchNode,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterT   bstscattertable.h:211
namespace f4m_141111de0 {
struct Self141111de0 {
    void* f0;
    void* f1;
    void* f2;
    void* f3;
    void* f4;
    void* f5;
    void* value;
};

void BSTScatterTableKernel_DestructEntry(Self141111de0* self)
{
    self->value = nullptr;
}
}   // namespace f4m_141111de0

// @f4 0x141111de0
// BSTArray<BSTTuple<BGSWorldLocation,float>,BSScrapArrayAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_141111df0 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems()
{
}
}   // namespace f4m_141111df0

// @f4 0x141111df0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,CombatNavmeshSearchNode,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTab   bstscattertable.h:1340
namespace f4m_141111e00 {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x4];
	unsigned int u4;
	char pad08[0x18];
	unsigned __int64 u20;
};

struct Arg1
{
	unsigned __int64 u0;
	unsigned __int64 u8;
};



Arg1* BSTScatterTableBase_EndImpl(Object* apThis, Arg1* apArg1)
{
	unsigned __int64 v0 = apThis->u20;
	if (v0)
	{
	unsigned __int64 v1 = ((unsigned __int64)apThis->u4 * 0x38) + v0;
	apArg1->u0 = v1;
	apArg1->u8 = v1;
	return apArg1;
	}
	apArg1->u0 = 0;
	apArg1->u8 = 0;
	return apArg1;
}
}   // namespace f4m_141111e00

// @f4 0x1411124a0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,CombatNavmeshSearchNode,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterT   bstscattertable.h:301
namespace f4m_1411124b0 {
struct HashEntry1124b0_1411124b0 {
    uint32_t key;                  
    uint32_t unk04;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    HashEntry1124b0_1411124b0* next;         
};

struct HashTable1124b0_1411124b0 {
    uint32_t unk00;                
    uint32_t bucketCount;          
    uint32_t unk08;
    uint32_t unk0c;
    HashEntry1124b0_1411124b0* end;          
};

HashEntry1124b0_1411124b0* BSTScatterTableKernel_GetAt(HashTable1124b0_1411124b0* table, HashEntry1124b0_1411124b0* buckets, uint32_t hash, uint32_t* key)
{
    HashEntry1124b0_1411124b0* found = 0;
    if (buckets != 0) {
        HashEntry1124b0_1411124b0* entry = &buckets[(table->bucketCount - 1) & hash];
        if (entry != 0 && entry->next != 0) {
            uint32_t wanted = *key;
            do {
                if (entry->key == wanted) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != 0 && entry != table->end);
        }
    }
    return found;
}
}   // namespace f4m_1411124b0

// @f4 0x141112cf0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,CombatNavmeshSearchNode,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterT   bstscattertable.h:236
namespace f4m_141112d00 {
class ScatterTable
{
public:
    struct Entry
    {
        uint8_t unknown000[0x30];
        void* unknown030;
    };

    Entry* BSTScatterTableKernel_GetNewEntry(Entry* entries);

    uint8_t unknown000[4];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
};

ScatterTable::Entry* ScatterTable::BSTScatterTableKernel_GetNewEntry(Entry* entries)
{
    Entry* entry = 0;
    if (freeCount != 0)
    {
        uint32_t mask = capacity - 1;
        do
        {
            freeIndex = (freeIndex - 1) & mask;
            Entry* candidate = &entries[freeIndex];
            if (candidate->unknown030 == 0)
                entry = candidate;
        } while (entry == 0);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_141112d00

// @f4 0x141113970
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,CombatNavmeshSearchNode,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterT   bstscattertable.h:171
namespace f4m_141113980 {
// BSTScatterTableKernel_GetOccupied: the first entry in [a_begin, a_end) whose pointer at +0x30 is set (a_end when none is).
// src: reasoned (name unknown); the skip test as a call keeps the loop top-tested (chaosen3)
struct Entry_141113980 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    void*    value;  // 30
};

// An entry is skipped while it is inside the range and its pointer is empty.
static bool IsEmpty_141113980(const Entry_141113980* a_it, const Entry_141113980* a_end)
{
    return a_it < a_end && a_it->value == 0;
}

Entry_141113980* BSTScatterTableKernel_GetOccupied(Entry_141113980* a_begin, Entry_141113980* a_end)
{
    while (IsEmpty_141113980(a_begin, a_end)) {
        ++a_begin;
    }
    return a_begin;
}
}   // namespace f4m_141113980

// @f4 0x1411140c0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,CombatNavmeshSearchNode,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterT   bstscattertable.h:217
namespace f4m_1411140d0 {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry(void* rcx, uint64_t rdx, uint32_t r8)
{
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 0x4);
    uint64_t masked_idx = static_cast<uint64_t>(val - 1);
    
    masked_idx &= r8;
    masked_idx *= 0x38;
    
    return masked_idx + rdx;
}
}   // namespace f4m_1411140d0

// @f4 0x1411140e0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,CombatNavmeshSearchNode,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterT   bstscattertable.h:215
namespace f4m_1411140f0 {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_2(void* rcx, uint64_t rdx, uint32_t r8)
{
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 0x4);
    uint64_t masked_idx = static_cast<uint64_t>(val - 1);
    
    masked_idx &= r8;
    masked_idx *= 0x38;
    
    return masked_idx + rdx;
}
}   // namespace f4m_1411140f0

// @f4 0x141114100
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,CombatNavmeshSearchNode,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterT   bstscattertable.h:213
namespace f4m_141114110 {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace f4m_141114110

// @f4 0x141114110
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,CombatNavmeshSearchNode,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterT   bstscattertable.h:701
namespace f4m_141114120 {
struct EntryNode0120_141114120
{
    void* data;
};

void BSTScatterTableKernel_InitializeTable(uint32_t* bucketCount, void* bucket)
{
    if (!bucket)
        return;

    uint32_t count = *(uint32_t*)((uint8_t*)bucketCount + 4);
    if (!count)
        return;

    EntryNode0120_141114120* entry = (EntryNode0120_141114120*)((uint8_t*)bucket + 0x30);
    while (count--) {
        entry->data = 0;
        entry = (EntryNode0120_141114120*)((uint8_t*)entry + 0x38);
    }
}
}   // namespace f4m_141114120

// @f4 0x1411153b0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,CombatNavmeshSearchNode,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterT   bstscattertable.h:148
namespace f4m_1411153c0 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor()
{
}
}   // namespace f4m_1411153c0

// @f4 0x141115410
// BSTHashMapBase<BSTHashMapTraits<unsigned int,CombatNavmeshSearchNode,BSTDefaultScatterTable<unsigned int,CombatNavmeshSearchNode> > >::QContainsKey   bsthashmap.h:216
namespace f4m_141115420 {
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
}   // namespace f4m_141115420

// @f4 0x141115420
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,CombatNavmeshSearchNode,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterT   bstscattertable.h:360
namespace f4m_141115430 {
struct Entry_141115430 { uint32_t key; char pad[0x2c]; Entry_141115430* next; };

struct Table_141115430 {
    uint8_t pad0[4];
    uint32_t capacity;
    uint8_t pad8[8];
    Entry_141115430* sentinel;

    __forceinline Entry_141115430* find(const Entry_141115430* entries, uint32_t hash, const uint32_t& key) const
    {
        Entry_141115430* result = 0;
        if (entries) {
            Entry_141115430* entry = (Entry_141115430*)&entries[hash & (capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == key) { result = entry; break; }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return result;
    }
};

bool BSTScatterTableKernel_QContainsKey(Table_141115430* table, const Entry_141115430* entries, uint32_t hash, const uint32_t& key) { return table->find(entries, hash, key) ? true : false; }
}   // namespace f4m_141115430

// @f4 0x141115470
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,CombatNavmeshSearchNode,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTab   bstscattertable.h:1138
namespace f4m_141115480 {
struct HashEntry_141115480
{
    uint32_t key;                     // 0x00
    char pad04[0x2c];
    HashEntry_141115480* next;        // 0x30: null when the slot is empty
};

struct HashTable_141115480
{
    uint32_t pad00;
    uint32_t capacity;                // 0x04: power of two
    char pad08[0x8];
    HashEntry_141115480* sentinel;    // 0x10: end of a chain
    char pad18[0x8];
    HashEntry_141115480* entries;     // 0x20
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);

static inline HashEntry_141115480* Find_141115480(HashTable_141115480* table, HashEntry_141115480* entries, uint32_t hash, const uint32_t* key)
{
    HashEntry_141115480* result = 0;
    if (entries)
    {
        HashEntry_141115480* entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == *key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}

// True when the table holds an entry for the key.
bool BSTScatterTableBase_QContainsKeyImpl(HashTable_141115480* table, const uint32_t* key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    HashEntry_141115480* entry = Find_141115480(table, table->entries, hash, key);
    return entry ? true : false;
}
}   // namespace f4m_141115480

// @f4 0x141116a30
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,CombatNavmeshSearchNode,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTab   bstscattertable.h:1077
namespace f4m_141116a40 {
// A hash map whose entry table sits at +0x20.
struct HashMap_141116a40
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_141116a40* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash(HashMap_141116a40* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_4(HashMap_141116a40* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash(map);
    }
}
}   // namespace f4m_141116a40

// @f4 0x142abd340
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142abd350 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142abd350

// @f4 0x142abd360
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142abd370 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142abd370

// @f4 0x142abd380
// `dynamic initializer for 'DEG_60''   bscoremath.h:50
namespace f4m_142abd390 {
extern float DEG_1_f;
extern float DEG_60_f;

// Derives one global setting from another at startup.
void init_DEG_60()
{
    DEG_60_f = DEG_1_f * 60.0f;
}
}   // namespace f4m_142abd390
