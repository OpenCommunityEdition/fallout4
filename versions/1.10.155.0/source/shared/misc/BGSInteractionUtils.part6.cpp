#include "f4_common.h"
#include <string.h>
#include <type_traits>
#include "BSTArray.h"
#include <intrin.h>
#include "NiPoint3.h"
#include <stdint.h>
#include <math.h>
#include "BSScrapArray.h"
#include "BSFixedString.h"
#include <new>
#include "BSSpinLock.h"
#include <emmintrin.h>
#include <xmmintrin.h>
#include <atomic>

// @f4 0x14019e290
// BSTArray<BGSBehaviorRootData,BSScrapArrayAllocator>::Add<BSFixedString const &,BSFixedString const &,SubgraphIdentifier const &,bool>   bstarray.inl:665
namespace f4m_14019e2a0 {
extern void* DAT_142c49db8;
extern void* DAT_142c496c8;

extern uint32_t BSTArrayBase_AddUninitialized(void* pBase, void* pFunctor, uint32_t uiAlloc, uint32_t uiElemSize);
extern void BGSBehaviorRootData_ctor(void* pDst, void* pArg2, void* pArg3, void* pArg4, uint8_t uArg5);

struct BSTArrayAllocatorFunctor_14019e2a0 {
    void* vftable;
    void* m_pArray;
};

struct Array_14019e2a0 {
    uint8_t m_o0[0x8];
    void* m_o8;
    uint32_t m_o10;
    uint8_t m_o14[0x4];
    uint8_t m_o18[0x8];
};

uint32_t BSTArray_Add_4(Array_14019e2a0* pThis, void* pArg2, void* pArg3, void* pArg4, uint8_t uArg5) {
    BSTArrayAllocatorFunctor_14019e2a0 functor;
    functor.vftable = &DAT_142c49db8;
    functor.m_pArray = pThis;

    uint32_t idx = BSTArrayBase_AddUninitialized(&pThis->m_o18, &functor, pThis->m_o10, 0x20);
    functor.vftable = &DAT_142c496c8;

    if (idx != 0xFFFFFFFFu) {
        void* pElem = reinterpret_cast<uint8_t*>(pThis->m_o8) + (static_cast<size_t>(idx) << 5);
        if (pElem != nullptr) {
            BGSBehaviorRootData_ctor(pElem, pArg2, pArg3, pArg4, uArg5);
        }
    }

    return idx;
}
}   // namespace f4m_14019e2a0

// @f4 0x14019e550
// BSTArray<BSTTuple<IDLE_ANIM_ROOT *,unsigned int>,BSScrapArrayAllocator>::Add<IDLE_ANIM_ROOT *,unsigned int>   bstarray.inl:641
namespace f4m_14019e560 {
// Scrap-array allocator state: a spin lock, the current block and its capacity.
// src: RTTI vtable name
class BSScrapArrayAllocator {
public:
    BSSpinLock lock;
    void* data;
    uint32_t capacity;
};

// A BSTArray whose storage comes from the process-wide scrap allocator.
// src: RTTI vtable name
class BSScrapArray : public BSScrapArrayAllocator {
public:
    BSTArrayBase array;
};

struct Entry {
    void* ptr;
    uint32_t value;
};

// Append an entry to the scrap-backed array.
void BSTArray_Add_5(BSScrapArray* self, void* value, uint32_t number)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(self);
    uint32_t index = self->array.AddUninitialized(functor, self->capacity, sizeof(Entry));
    if (index == static_cast<uint32_t>(-1))
        return;

    uint64_t wideIndex = *(uint64_t*)(void*)&index & 0xFFFFFFFFull;
    Entry* data = static_cast<Entry*>(self->data);
    Entry* entry = &data[wideIndex];
    if (!entry)
        return;

    entry->ptr = value;
    entry->value = number;
}
}   // namespace f4m_14019e560

// @f4 0x14019e640
// AddUnique<SubgraphIdentifier,BSScrapArrayAllocator>   bstarrayalg.h:351
namespace f4m_14019e650 {
class ScrapHeap;

struct BSScrapArrayOfPointers_14019e650 {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void** Items() { return static_cast<void**>(allocator.data); }

    uint32_t Find(void* const& item)
    {
        uint32_t index = 0xFFFFFFFF;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && index == 0xFFFFFFFF; ++i) {
            if (Items()[i] == item) {
                index = i;
            }
        }
        return index;
    }

    uint32_t Push(void* const& item)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
        uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
        if (index != 0xFFFFFFFF) {
            new (&Items()[index]) void*(item);
        }
        return index;
    }

    uint32_t AddUnique(void* const& item);
};

// Returns the index of the item, appending it when the array does not hold it yet.
uint32_t BSScrapArrayOfPointers_14019e650::AddUnique(void* const& item)
{
    uint32_t index = Find(item);
    if (index == 0xFFFFFFFF) {
        index = Push(item);
    }
    return index;
}
}   // namespace f4m_14019e650

// @f4 0x14019e6f0
// AddUnique<BSFixedString,BSTObjectArenaScrapAlloc,32>   bstarrayalg.h:364
namespace f4m_14019e700 {
void BSFixedString_ctor(void* dest, const void* source); // copies a name string

// src: reasoned (a name table)
struct NameTable_14019e700
{
    int32_t AddUnique_2(const void* name);
    int32_t Find_f(const void* name, uint32_t* hint);
    void*   BSTObjectArena_Reserve(); // adds an empty slot

    uint8_t unk00[0x38];
    int32_t count; // 0x38
};

// The index of the name, adding it when it is missing.
int32_t NameTable_14019e700::AddUnique_2(const void* name)
{
    uint32_t hint;
    int32_t index = Find_f(name, &hint);
    if (index == -1)
    {
        index = count;
        void* slot = BSTObjectArena_Reserve();
        if (slot)
            BSFixedString_ctor(slot, name);
    }
    return index;
}
}   // namespace f4m_14019e700

// @f4 0x14019e750
// AllocateSufficient<BGSBehaviorRootData,BSScrapArrayAllocator>   bstarrayalg.h:162
namespace f4m_14019e760 {
struct ScrapHeap;

struct ScrapArray : BSScrapArrayAllocator {
    uint32_t size;
};

struct ScrapAllocatorView {
    const void* dispatch;
    BSScrapArrayAllocator* allocator;
};

extern const void* const DAT_142c49db8[];
bool BSTArrayBase_SetAllocSize(uint32_t* size, ScrapAllocatorView* allocator,
                   uint32_t capacity, uint32_t requested, uint32_t elementSize);

void AllocateSufficient_f(ScrapArray* array, uint32_t additional)
{
    const uint32_t elementSize = 32;
    const uint32_t requested = array->size + additional;
    if (requested > array->capacity) {
        ScrapAllocatorView allocator = { DAT_142c49db8, array };
        BSTArrayBase_SetAllocSize(&array->size, &allocator, array->capacity, requested, elementSize);
    }
}
}   // namespace f4m_14019e760

// @f4 0x14019e790
// AllocateSufficient<CollectQualifyingIdlesHelperData,BSScrapArrayAllocator>   bstarrayalg.h:162
#pragma push_macro("F4_SCRAP_ARRAY_RESERVE_TYPES")
namespace f4m_14019e7a0 {
#ifndef F4_SCRAP_ARRAY_RESERVE_TYPES
#define F4_SCRAP_ARRAY_RESERVE_TYPES
namespace RE {
struct ScrapHeap;

struct ScrapAllocatorFunctor {
    const void* dispatch;
    BSScrapArrayAllocator* allocator;
};

struct BSTArrayBase {
    uint32_t size;
    bool BSTArrayBase_SetAllocSize(ScrapAllocatorFunctor& allocator, uint32_t capacity,
                       uint32_t requested, uint32_t elementSize);
};

struct ScrapArrayStorage {
    BSScrapArrayAllocator allocator;
    BSTArrayBase elements;
};
}
#endif

extern const void* const DAT_142c49db8[];

extern "C" void AllocateSufficient_2(RE::ScrapArrayStorage& array, uint32_t additional)
{
    const uint32_t requested = array.elements.size + additional;
    if (requested > array.allocator.capacity) {
        RE::ScrapAllocatorFunctor allocator = { DAT_142c49db8, &array.allocator };
        array.elements.BSTArrayBase_SetAllocSize(allocator, array.allocator.capacity, requested, 32);
    }
}
}   // namespace f4m_14019e7a0
#pragma pop_macro("F4_SCRAP_ARRAY_RESERVE_TYPES")

// @f4 0x14019ebc0
// BSTArray<BGSBehaviorRootData,BSScrapArrayAllocator>::ConstructItems<BSFixedString const &,BSFixedString const &,SubgraphIdentifier const &,bool const >   bstarray.inl:1394
namespace f4m_14019ebd0 {
void BGSBehaviorRootData_ctor(void* item, void* a2, void* a3, void* a4, uint8_t flag);

struct Item_14019ebd0
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
};

struct Owner_14019ebd0
{
    void* unk00;
    Item_14019ebd0* items;
};

void BSTArray_ConstructItems_2(Owner_14019ebd0* owner, uint32_t index, uint32_t count, void* a4, void* a5, void* a6, uint8_t flag)
{
    Item_14019ebd0* item = &owner->items[index];
    for (uint32_t i = 0; i < count; ++i)
    {
        if (item != 0)
            BGSBehaviorRootData_ctor(item, a4, a5, a6, flag);
        ++item;
    }
}
}   // namespace f4m_14019ebd0

// @f4 0x14019ec50
// BSTArray<BGSBehaviorRootData,BSScrapArrayAllocator>::ConstructItems<BSFixedString const &,BSFixedString const &,SubgraphIdentifier const &,bool>   bstarray.inl:1394
namespace f4m_14019ec60 {
void BGSBehaviorRootData_ctor(void* item, void* a2, void* a3, void* a4, uint8_t flag);

struct Item
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
};

struct Owner
{
    void* unk00;
    Item* items;
};

void BSTArray_ConstructItems_3(Owner* owner, uint32_t index, uint32_t count, void* a4, void* a5, void* a6, uint8_t flag)
{
    Item* item = &owner->items[index];
    for (uint32_t i = 0; i < count; ++i)
    {
        if (item != 0)
            BGSBehaviorRootData_ctor(item, a4, a5, a6, flag);
        ++item;
    }
}
}   // namespace f4m_14019ec60

// @f4 0x14019ece0
// BSTArray<BGSBehaviorRootData,BSScrapArrayAllocator>::ConstructItems<BSFixedString const &,BSFixedString const &,SubgraphIdentifier,bool const >   bstarray.inl:1394
namespace f4m_14019ecf0 {
class ScrapHeap;
class BSFixedString { const void* entry; };
struct SubgraphIdentifier { size_t identifier; };
struct BGSBehaviorRootData;
extern void BGSBehaviorRootData_ctor(BGSBehaviorRootData*, const BSFixedString&, const BSFixedString&,
                          const SubgraphIdentifier&, bool) throw();

struct BGSBehaviorRootData {
    BSFixedString idleManagerRootToUse;
    BSFixedString behaviorRootFilename;
    SubgraphIdentifier identifier;
    bool firstPerson;

    BGSBehaviorRootData(const BSFixedString& root, const BSFixedString& filename,
                        const SubgraphIdentifier& id, bool first) {
        BGSBehaviorRootData_ctor(this, root, filename, id, first);
    }
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P0, class P1, class P2, class P3>
    void ConstructItems(unsigned, unsigned, P0, P1, P2, P3);
};

template<> template<>
// src: PC_PDB_2019 0x14019ecf0
void BSTArray<BGSBehaviorRootData, BSScrapArrayAllocator>::ConstructItems<
    const BSFixedString&, const BSFixedString&, SubgraphIdentifier, const bool>(
    unsigned aiStartIndex, unsigned aiCount, const BSFixedString& aP0,
    const BSFixedString& aP1, SubgraphIdentifier aP2, const bool aP3)
{
    BGSBehaviorRootData* next = static_cast<BGSBehaviorRootData*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) BGSBehaviorRootData(aP0, aP1, aP2, aP3);
}
}   // namespace f4m_14019ecf0

// @f4 0x14019ef10
// BSTArray<TESIdleForm const *,BSScrapArrayAllocator>::CopyTo<TESIdleForm const *,BSScrapArrayAllocator>   bstarray.inl:166
namespace f4m_14019ef20 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

// The allocator of a BSScrapArray.  src: RTTI (BSScrapArrayAllocator)
struct Unknown14019ef20Allocator {
    void* heap;
    void* data;
    uint32_t capacity;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown14019ef20Functor {
    const void* const* vtable;
    Unknown14019ef20Allocator* allocator;
};

class Unknown14019ef20Array;

bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, Unknown14019ef20Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);
void BSTArray_SetSize(Unknown14019ef20Array* array, uint32_t count);

// A position in an array.
template <class T>
class Unknown14019ef20Iterator {
public:
    explicit Unknown14019ef20Iterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    Unknown14019ef20Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown14019ef20Iterator& other) const { return item != other.item; }

    T* item;
};

// A BSScrapArray of pointers.
class Unknown14019ef20Array {
public:
    void** Data() const { return static_cast<void**>(allocator.data); }

    Unknown14019ef20Iterator<void*> begin() const
    {
        void** first = nullptr;
        if (base.size) {
            first = Data();
        }
        return Unknown14019ef20Iterator<void*>(first);
    }
    Unknown14019ef20Iterator<void*> end() const
    {
        void** last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = Data() + base.size;
        }
        return Unknown14019ef20Iterator<void*>(last);
    }

    void Push(void* const& item)
    {
        Unknown14019ef20Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, 8);
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (&Data()[index]) void*(item);
        }
    }

    bool CopyTo(Unknown14019ef20Array& other) const;

    Unknown14019ef20Allocator allocator;
    BSTArrayBase base;
};

// Copies this array into the other one, growing the other one when it is shorter.
bool Unknown14019ef20Array::CopyTo(Unknown14019ef20Array& other) const
{
    if (other.base.size >= base.size) {
        uint32_t i = 0;
        for (auto& item : *this) {
            other.Data()[i++] = item;
        }
        BSTArray_SetSize(&other, base.size);
        return true;
    }
    if (other.allocator.capacity < base.size) {
        Unknown14019ef20Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = &other.allocator;
        if (!BSTArrayBase_SetAllocSize(&other.base, functor, other.allocator.capacity, base.size, 8)) {
            return false;
        }
    }
    uint32_t i = 0;
    uint32_t count = other.base.size;
    for (auto& item : *this) {
        if (i < count) {
            other.Data()[i++] = item;
        } else {
            other.Push(item);
        }
    }
    return true;
}
}   // namespace f4m_14019ef20

// @f4 0x14019f090
// Find<CollectQualifyingSubgraphsHelperData,bool __cdecl(CollectQualifyingSubgraphsHelperData const &,BSTSmallArray<BGSKeyword const *,1> const &),BSScrapArrayAllocator,BSTSmallArray<BGSKeyword const *,   bstarrayalg.h:197
namespace f4m_14019f0a0 {
struct SearchEntry
{
    void* subject;
    void* owner;
    void* payload;
    void* context;
    uint64_t identifier;
    uint64_t flags;
};

struct SearchCollection
{
    const void* vtable;
    SearchEntry* entries;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t count;
};

typedef bool (*EntryPredicate)(SearchEntry* entry, void* context);

uint32_t Find_2(SearchCollection* collection, void* context,
                       uint32_t startIndex, EntryPredicate predicate)
{
    const uint32_t count = collection->count;
    const uint32_t invalidIndex = static_cast<uint32_t>(-1);
    uint32_t found = invalidIndex;
    for (uint32_t index = startIndex; index < count && found == invalidIndex; ++index)
    {
        if (predicate(&collection->entries[index], context))
        {
            found = index;
        }
    }
    return found;
}
}   // namespace f4m_14019f0a0

// @f4 0x14019f100
// Find<SubgraphIdentifier,ArrayEqualFunctor<SubgraphIdentifier,SubgraphIdentifier>,BSScrapArrayAllocator,SubgraphIdentifier>   bstarrayalg.h:197
namespace f4m_14019f110 {
int32_t Find_3(const void* self, const uint64_t* val, uint32_t startIdx) {
    const uint32_t size = *reinterpret_cast<const uint32_t*>(
        static_cast<const uint8_t*>(self) + 0x18);
    int32_t idx = -1;
    for (uint32_t i = startIdx; i < size && idx == -1; ++i) {
        const uint64_t* data = *reinterpret_cast<uint64_t* const*>(
            static_cast<const uint8_t*>(self) + 8);
        if (data[i] == *val) {
            idx = static_cast<int32_t>(i);
        }
    }
    return idx;
}
}   // namespace f4m_14019f110

// @f4 0x14019f150
// Find<SubgraphIdentifier,BSScrapArrayAllocator,SubgraphIdentifier>   bstarrayalg.h:220
namespace f4m_14019f160 {
struct PointerArray
{
    const void* allocatorDispatch;
    void** entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;

    int32_t Find_4(void* const& value) const;
};

int32_t PointerArray::Find_4(void* const& value) const
{
    int32_t foundIndex = -1;
    uint32_t index = 0;
    if (count)
    {
        size_t byteOffset = 0;
        do
        {
            if (foundIndex != -1)
                break;
            const uint8_t* data = reinterpret_cast<const uint8_t*>(entries);
            if (*reinterpret_cast<void* const*>(data + byteOffset) == value)
                foundIndex = index;
            ++index;
            byteOffset += sizeof(void*);
        } while (index < count);
    }
    return foundIndex;
}
}   // namespace f4m_14019f160

// @f4 0x14019f1a0
// Find<BSFixedString,ArrayEqualFunctor<BSFixedString,BSFixedString>,BSTObjectArenaScrapAlloc,BSFixedString,32>   bstarrayalg.h:226
namespace f4m_14019f1b0 {
// Segmented pointer array: blocks of 32 pointers, the next block's address stored right after the last slot.
// src: reasoned layout (block walk at +0x100, cursors at +0x28/+0x30)
struct PointerBlock14019f1b0 {
    void* items[32];
    PointerBlock14019f1b0* next;
};

struct SegmentIterator14019f1b0 {
    void** current;
    PointerBlock14019f1b0* block;

    SegmentIterator14019f1b0(void** position, PointerBlock14019f1b0* owner) : current(position), block(owner) {}
    SegmentIterator14019f1b0(const SegmentIterator14019f1b0& other) : current(other.current), block(other.block) {}
};

struct SegmentedPointerArray14019f1b0 {
    void* unk00;
    PointerBlock14019f1b0* readBlock;
    void* unk10;
    PointerBlock14019f1b0* lastBlock;
    void* unk20;
    void** writeCursor;
    void** readCursor;

    inline void** Normalize(void** position) const
    {
        PointerBlock14019f1b0* block = lastBlock;
        if (block && position >= block->items + 32) {
            if (block->next)
                position = (void**)block->next;
        }
        return position;
    }

    inline SegmentIterator14019f1b0 Begin() const
    {
        return readCursor == writeCursor ? SegmentIterator14019f1b0(Normalize(writeCursor), 0)
                                         : SegmentIterator14019f1b0(readBlock ? readCursor : 0, readBlock);
    }
};

// src: reasoned name (index of the element equal to *value in read order, -1 when absent)
int SegmentedPointerArray_IndexOf_14019f1b0(SegmentedPointerArray14019f1b0* array, void* const* value)
{
    int index = 0;
    SegmentIterator14019f1b0 it = array->Begin();
    void** end = array->Normalize(array->writeCursor);
    void** current = it.current;
    PointerBlock14019f1b0* block = it.block;
    while (current != end) {
        if (*current == *value)
            return index;
        ++current;
        ++index;
        if (current >= block->items + 32) {
            block = block->next;
            if (block)
                current = (void**)block;
        }
    }
    return -1;
}
}   // namespace f4m_14019f1b0

// @f4 0x14019f850
// BSScrapArray<TESIdleForm const *>::BSScrapArray<TESIdleForm const *>   bsscraparray.inl:35
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace f4m_14019f860 {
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
}   // namespace f4m_14019f860
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x14019f8c0
// BSScrapArray<BSTTuple<IDLE_ANIM_ROOT *,unsigned int> >::BSScrapArray<BSTTuple<IDLE_ANIM_ROOT *,unsigned int> >   bsscraparray.inl:35
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace f4m_14019f8d0 {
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
ArrayStorage<BSScrapArrayAllocator>* BSScrapArray_ctor_3(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t count)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    BSTArrayBase_ctor(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    BSTArrayBase_InitialReserve(&storage->array, allocate, count, 16);
    return storage;
}
}   // namespace f4m_14019f8d0
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x14019f930
// BSScrapArray<BGSBehaviorRootData>::BSScrapArray<BGSBehaviorRootData>   bsscraparray.inl:35
namespace f4m_14019f940 {
// The scrap heap a scratch array takes its blocks from.
class ScrapHeap;

void* BSTArrayBase_ctor(uint32_t* size);
bool BSTArrayBase_InitialReserve(uint32_t* size, BSTArrayBase::IAllocatorFunctor* functor,
                   uint32_t capacity, uint32_t itemSize);

// An array of 32-byte records taken from a scrap heap.
class RecordScrapArray : public BSScrapArrayAllocator, public BSTArrayBase
{
};

// Builds an empty array with room for the requested number of items and returns it.
RecordScrapArray* BSScrapArray_ctor_4(RecordScrapArray* array, uint32_t capacity)
{
    array->heap = nullptr;
    array->data = nullptr;
    array->capacity = 0;
    BSTArrayBase_ctor(&array->size);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
    BSTArrayBase_InitialReserve(&array->size, &functor, capacity, 0x20);
    return array;
}
}   // namespace f4m_14019f940

// @f4 0x14019f9a0
// BSScrapArray<CollectQualifyingIdlesHelperData>::BSScrapArray<CollectQualifyingIdlesHelperData>   bsscraparray.inl:35
namespace f4m_14019f9b0 {
// BSScrapArray_ctor_5: sets up an empty scrap array of 32-byte entries and reserves room for
// a_capacity of them. Returns the array.

class BSTArrayBase
{
public:
    class IAllocatorFunctor
    {
    public:
        virtual bool Allocate(unsigned int a_num, unsigned int a_valueSize);
    };

    unsigned int size;
};

class BSScrapArrayAllocator
{
public:
    void* allocator;
    void* data;
    unsigned int capacity;
};

template <class Allocator>
class BSTArrayAllocatorFunctor : public BSTArrayBase::IAllocatorFunctor
{
public:
    BSTArrayAllocatorFunctor(Allocator* a_allocator) : allocator(a_allocator) {}

    virtual bool Allocate(unsigned int a_num, unsigned int a_valueSize);

    Allocator* allocator;
};

void BSTArrayBase_ctor(BSTArrayBase* a_base);
void BSTArrayBase_InitialReserve(BSTArrayBase* a_base, BSTArrayBase::IAllocatorFunctor* a_functor, unsigned int a_capacity,
                   unsigned int a_valueSize);

struct Entry32
{
    unsigned char pad00[0x20];
};

struct ScrapEntry32Array
{
    ScrapEntry32Array* BSScrapArray_ctor_5(unsigned int a_capacity);

    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

ScrapEntry32Array* ScrapEntry32Array::BSScrapArray_ctor_5(unsigned int a_capacity)
{
    allocator.allocator = 0;
    allocator.data = 0;
    allocator.capacity = 0;
    BSTArrayBase_ctor(&base);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, &functor, a_capacity, sizeof(Entry32));
    return this;
}
}   // namespace f4m_14019f9b0

// @f4 0x14019fa10
// BSScrapArray<CollectQualifyingSubgraphsHelperData>::BSScrapArray<CollectQualifyingSubgraphsHelperData>   bsscraparray.inl:23
namespace f4m_14019fa20 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls14019fa20 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls14019fa20* BSScrapArray_ctor_6();
};

extern void BSTArrayBase_ctor(void*);

Cls14019fa20* Cls14019fa20::BSScrapArray_ctor_6()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace f4m_14019fa20

// @f4 0x14019fb40
// BSTArray<TESIdleForm const *,BSScrapArrayAllocator>::BSTArray<TESIdleForm const *,BSScrapArrayAllocator>   bstarray.inl:56
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace f4m_14019fb50 {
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
ArrayStorage<BSScrapArrayAllocator>* BSTArray_ctor_2(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t count)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    BSTArrayBase_ctor(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    BSTArrayBase_InitialReserve(&storage->array, allocate, count, 8);
    return storage;
}
}   // namespace f4m_14019fb50
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x14019fbb0
// BSTArray<BSTTuple<IDLE_ANIM_ROOT *,unsigned int>,BSScrapArrayAllocator>::BSTArray<BSTTuple<IDLE_ANIM_ROOT *,unsigned int>,BSScrapArrayAllocator>   bstarray.inl:56
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace f4m_14019fbc0 {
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
ArrayStorage<BSScrapArrayAllocator>* BSTArray_ctor_3(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t count)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    BSTArrayBase_ctor(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    BSTArrayBase_InitialReserve(&storage->array, allocate, count, 16);
    return storage;
}
}   // namespace f4m_14019fbc0
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x14019fc20
// BSTArray<BGSBehaviorRootData,BSScrapArrayAllocator>::BSTArray<BGSBehaviorRootData,BSScrapArrayAllocator>   bstarray.inl:56
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace f4m_14019fc30 {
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
ArrayStorage<BSScrapArrayAllocator>* BSTArray_ctor_4(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t count)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    BSTArrayBase_ctor(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    BSTArrayBase_InitialReserve(&storage->array, allocate, count, 32);
    return storage;
}
}   // namespace f4m_14019fc30
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x14019fc90
// BSTArray<CollectQualifyingIdlesHelperData,BSScrapArrayAllocator>::BSTArray<CollectQualifyingIdlesHelperData,BSScrapArrayAllocator>   bstarray.inl:56
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace f4m_14019fca0 {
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
ArrayStorage<BSScrapArrayAllocator>* BSTArray_ctor_5(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t count)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    BSTArrayBase_ctor(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    BSTArrayBase_InitialReserve(&storage->array, allocate, count, 32);
    return storage;
}
}   // namespace f4m_14019fca0
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x14019fd00
// BSTArray<CollectQualifyingSubgraphsHelperData,BSScrapArrayAllocator>::BSTArray<CollectQualifyingSubgraphsHelperData,BSScrapArrayAllocator>   bstarray.inl:43
namespace f4m_14019fd10 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls14019fd10 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls14019fd10* BSTArray_ctor_6();
};

extern void BSTArrayBase_ctor(void*);

Cls14019fd10* Cls14019fd10::BSTArray_ctor_6()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace f4m_14019fd10

// @f4 0x1401a0540
// BSTArray<TESIdleForm const *,BSScrapArrayAllocator>::~BSTArray<TESIdleForm const *,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_1401a0550 {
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

    void BSTArray_dtor_2();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor_2()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_1401a0550

// @f4 0x1401a0570
// BSTArray<BSTTuple<IDLE_ANIM_ROOT *,unsigned int>,BSScrapArrayAllocator>::~BSTArray<BSTTuple<IDLE_ANIM_ROOT *,unsigned int>,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_1401a0580 {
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
}   // namespace f4m_1401a0580

// @f4 0x1401a0690
// BSTArray<CollectQualifyingSubgraphsHelperData,BSScrapArrayAllocator>::~BSTArray<CollectQualifyingSubgraphsHelperData,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_1401a06a0 {
extern void BSTArrayBase_dtor(uint64_t);
extern void BSScrapArrayAllocator_Deallocate(uint64_t);

void BSTArray_dtor(int64_t argument1)
{
  int64_t value1;
  uint64_t value2;

  value1 = *(int64_t *)(argument1 + 8);
  if (value1 != 0) {
    if (*(uint32_t *)(argument1 + 0x18) != 0) {
      value2 = (uint64_t)*(uint32_t *)(argument1 + 0x18);
      do {
        if (*(int64_t *)(value1 + 8) != 0) {
          BSScrapArrayAllocator_Deallocate((uint64_t)(value1));
          *(uint32_t *)(value1 + 0x18) = 0;
        }
        BSTArrayBase_dtor((uint64_t)(value1 + 0x18));
        value1 = value1 + 0x30;
        value2 = value2 - 1;
      } while (value2 != 0);
    }
    BSScrapArrayAllocator_Deallocate((uint64_t)(argument1));
    *(uint32_t *)(argument1 + 0x18) = 0;
  }
  BSTArrayBase_dtor((uint64_t)(argument1 + 0x18));
  return;
}
}   // namespace f4m_1401a06a0

// @f4 0x1401a0980
// CollectQualifyingSubgraphsHelperData::~CollectQualifyingSubgraphsHelperData
namespace f4m_1401a0990 {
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

    void CollectQualifyingSubgraphsHelperData_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::CollectQualifyingSubgraphsHelperData_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_1401a0990

// @f4 0x1401a0a90
// hknpConvexShape::operator delete   hknpconvexshape.h:146
namespace f4m_1401a0aa0 {
// Import via IAT: dllimport makes the call site bind to __imp_TlsGetValue.
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);

extern unsigned long hkMemoryRouter_s_memoryRouter;

// Stand-ins (Q5 flagged until include/ has the classes).
class DispatchTarget_1401a0aa0 {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2(void*, uint32_t);
};

class Cls1401a0aa0 {
public:
    void* unk00;        // +0x00
    uint16_t f08;       // +0x08
    uint16_t f0a;       // +0x0a

    void hknpConvexShape_op_delete(uint64_t a2);
};

void Cls1401a0aa0::hknpConvexShape_op_delete(uint64_t a2)
{
    uint16_t w = f0a;
    uint64_t idx = a2;
    if (w != 0xffff) {
        idx = w;
    }
    void* tls = TlsGetValue(hkMemoryRouter_s_memoryRouter);
    DispatchTarget_1401a0aa0* tgt = *(DispatchTarget_1401a0aa0**)((char*)tls + 0x58);
    tgt->Slot2(this, (uint32_t)idx);
}
}   // namespace f4m_1401a0aa0

// @f4 0x1401a0ae0
// hknpShape::operator delete   hknpshape.h:243
namespace f4m_1401a0af0 {
// Import via IAT: dllimport makes the call site bind to __imp_TlsGetValue.
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);

extern unsigned long hkMemoryRouter_s_memoryRouter;

// Stand-ins (Q5 flagged until include/ has the classes).
class DispatchTarget_1401a0af0 {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2(void*, uint32_t);
};

class Cls1401a0af0 {
public:
    void* unk00;        // +0x00
    uint16_t f08;       // +0x08
    uint16_t f0a;       // +0x0a

    void hknpShape_op_delete(uint64_t a2);
};

void Cls1401a0af0::hknpShape_op_delete(uint64_t a2)
{
    uint16_t w = f0a;
    uint64_t idx = a2;
    if (w != 0xffff) {
        idx = w;
    }
    void* tls = TlsGetValue(hkMemoryRouter_s_memoryRouter);
    DispatchTarget_1401a0af0* tgt = *(DispatchTarget_1401a0af0**)((char*)tls + 0x58);
    tgt->Slot2(this, (uint32_t)idx);
}
}   // namespace f4m_1401a0af0

// @f4 0x1401a0b30
// hknpSphereShape::operator delete   hknpsphereshape.h:40
namespace f4m_1401a0b40 {
// Import via IAT: dllimport makes the call site bind to __imp_TlsGetValue.
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);

extern unsigned long hkMemoryRouter_s_memoryRouter;

// Stand-ins (Q5 flagged until include/ has the classes).
class DispatchTarget_1401a0b40 {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2(void*, uint32_t);
};

class Cls1401a0b40 {
public:
    void* unk00;        // +0x00
    uint16_t f08;       // +0x08
    uint16_t f0a;       // +0x0a

    void hknpSphereShape_op_delete(uint64_t a2);
};

void Cls1401a0b40::hknpSphereShape_op_delete(uint64_t a2)
{
    uint16_t w = f0a;
    uint64_t idx = a2;
    if (w != 0xffff) {
        idx = w;
    }
    void* tls = TlsGetValue(hkMemoryRouter_s_memoryRouter);
    DispatchTarget_1401a0b40* tgt = *(DispatchTarget_1401a0b40**)((char*)tls + 0x58);
    tgt->Slot2(this, (uint32_t)idx);
}
}   // namespace f4m_1401a0b40

// @f4 0x1401a0ee0
// BGSBehaviorRootData::`scalar deleting destructor'
namespace f4m_1401a0ef0 {
struct MemoryManager;
struct Holder;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00; // 2 once the memory manager is initialised

void BSFixedString_dtor(void* object);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, uint32_t alignment);

inline void FreeMemory(void* memory)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
}

struct Holder
{
    void* vtable;
    uint64_t member;

    Holder* BGSBehaviorRootData_scalar_deleting_destructor(uint32_t flags);
};

// Scalar deleting destructor: tears down the member and the object, frees the memory when bit 0 of flags is set.
Holder* Holder::BGSBehaviorRootData_scalar_deleting_destructor(uint32_t flags)
{
    BSFixedString_dtor(&member);
    BSFixedString_dtor(this);
    if (flags & 1)
    {
        FreeMemory(this);
    }
    return this;
}
}   // namespace f4m_1401a0ef0

// @f4 0x1401a0f50
// CollectQualifyingIdlesHelperData::`scalar deleting destructor'
namespace f4m_1401a0f60 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*);

void* CollectQualifyingIdlesHelperData_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSFixedString_dtor((char*)apArg1 + 0x10);
    BSFixedString_dtor((char*)apArg1 + 8);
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
}   // namespace f4m_1401a0f60

// @f4 0x1401a0fc0
// CollectQualifyingSubgraphsHelperData::`scalar deleting destructor'
namespace f4m_1401a0fd0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    uint8_t pad10[0x8];
    int m18; // +0x18
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* MemoryManager_Deallocate(void*, Object*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSTArrayBase_dtor(void*);
void* BSScrapArrayAllocator_Deallocate(Object*, int);

Object* CollectQualifyingSubgraphsHelperData_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    if (apArg1->m8 != 0)
    {
        BSScrapArrayAllocator_Deallocate(apArg1, apArg2);
        apArg1->m18 = 0;
    }
    BSTArrayBase_dtor(&apArg1->m18);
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
}   // namespace f4m_1401a0fd0

// @f4 0x1401a1300
// BSTArray<IKeywordFormBase const *,BSScrapArrayAllocator>::Add   bstarray.inl:584
namespace f4m_1401a1310 {
// BSScrapArrayAllocator: the heap block of a scrap array.  src: RTTI (class key)
class BSScrapArrayAllocator
{
public:
    void* heap;
    void** elements;
    uint32_t capacity;
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapAllocatorFunctor;

// BSTArray<void*, BSScrapArrayAllocator>
struct ScrapPointerArray : BSScrapArrayAllocator, BSTArrayBase
{
};

// Appends one element and hands back its index, or -1 when the array could not grow.
uint32_t BSTArray_Add_7(ScrapPointerArray* array, void* const& value)
{
    const uint32_t available = array->capacity;
    ScrapAllocatorFunctor allocator(array);
    const uint32_t index = array->AddUninitialized(allocator, available, sizeof(value));
    if (index != uint32_t(-1))
    {
        new (array->elements + index) void*(value);
    }
    return index;
}
}   // namespace f4m_1401a1310

// @f4 0x1401a1360
// BSTArray<TESIdleForm const *,BSScrapArrayAllocator>::Add   bstarray.inl:584
namespace f4m_1401a1370 {
struct ScrapArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Appends a pointer-sized element to a scrap-allocated array and returns its index.
uint32_t BSTArray_Add_8(ScrapArray* array, void** element)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        void** slot = &static_cast<void**>(array->allocator.data)[index];
        if (slot) {
            *slot = *element;
        }
    }
    return index;
}
}   // namespace f4m_1401a1370

// @f4 0x1401a14d0
// BSTArray<SubgraphIdentifier,BSScrapArrayAllocator>::Add   bstarray.inl:584
namespace f4m_1401a14e0 {
struct ScrapArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Appends a pointer-sized element to a scrap-allocated array and returns its index.
uint32_t BSTArray_Add_11(ScrapArray* array, void** element)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        void** slot = &static_cast<void**>(array->allocator.data)[index];
        if (slot) {
            *slot = *element;
        }
    }
    return index;
}
}   // namespace f4m_1401a14e0

// @f4 0x1401a1530
// BSTArray<TESIdleForm const *,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1401a1540 {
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
    uint32_t BSTArray_AddUninitialized();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_AddUninitialized()
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    return AddUninitialized(functor, oldCapacity, 8);
}
}   // namespace f4m_1401a1540

// @f4 0x1401a1570
// BSTArray<BSTTuple<IDLE_ANIM_ROOT *,unsigned int>,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1401a1580 {
struct BSTTupleIDLE_ANIM_ROOTUint;  // BSTTuple<IDLE_ANIM_ROOT*,uint>
class ScrapHeap;

// BSTArray<BSTTuple<IDLE_ANIM_ROOT*,uint>, BSScrapArrayAllocator>
struct BSTTupleIDLE_ANIM_ROOTUintArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleIDLE_ANIM_ROOTUintArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BSTTuple<IDLE_ANIM_ROOT*,uint>) */);
}
}   // namespace f4m_1401a1580

// @f4 0x1401a15b0
// BSTArray<BGSBehaviorRootData,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1401a15c0 {
struct BGSBehaviorRootData;  // BGSBehaviorRootData
class ScrapHeap;

// BSTArray<BGSBehaviorRootData, BSScrapArrayAllocator>
struct BGSBehaviorRootDataArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSBehaviorRootDataArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 32  /* sizeof(BGSBehaviorRootData) */);
}
}   // namespace f4m_1401a15c0

// @f4 0x1401a15f0
// BSTArray<CollectQualifyingIdlesHelperData,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1401a1600 {
struct CollectQualifyingIdlesHelperData;  // CollectQualifyingIdlesHelperData
class ScrapHeap;

// BSTArray<CollectQualifyingIdlesHelperData, BSScrapArrayAllocator>
struct CollectQualifyingIdlesHelperDataArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t CollectQualifyingIdlesHelperDataArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 32  /* sizeof(CollectQualifyingIdlesHelperData) */);
}
}   // namespace f4m_1401a1600

// @f4 0x1401a1630
// BSTArray<CollectQualifyingSubgraphsHelperData,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1401a1640 {
struct CollectQualifyingSubgraphsHelperData;  // CollectQualifyingSubgraphsHelperData
class ScrapHeap;

// BSTArray<CollectQualifyingSubgraphsHelperData, BSScrapArrayAllocator>
struct CollectQualifyingSubgraphsHelperDataArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t CollectQualifyingSubgraphsHelperDataArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 48  /* sizeof(CollectQualifyingSubgraphsHelperData) */);
}
}   // namespace f4m_1401a1640

// @f4 0x1401a1770
// BSTArray<SubgraphIdentifier,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1401a1780 {
struct SubgraphIdentifier;  // SubgraphIdentifier
class ScrapHeap;

// BSTArray<SubgraphIdentifier, BSScrapArrayAllocator>
struct SubgraphIdentifierArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t SubgraphIdentifierArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(SubgraphIdentifier) */);
}
}   // namespace f4m_1401a1780

// @f4 0x1401a1870
// BSTArray<TESIdleForm const *,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_1401a1880 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear_2(bool enable);
};

void NiCamera::BSTArray_Clear_2(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_1401a1880

// @f4 0x1401a18a0
// BSTArray<BSTTuple<IDLE_ANIM_ROOT *,unsigned int>,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_1401a18b0 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear_3(bool enable);
};

void NiCamera::BSTArray_Clear_3(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_1401a18b0

// @f4 0x1401a19d0
// BSTArray<CollectQualifyingSubgraphsHelperData,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_1401a19e0 {
void BSScrapArrayAllocator_Deallocate(uint64_t);
void BSTArrayBase_dtor(uint64_t);

void BSTArray_Clear_6(int64_t argument1,char argument2)

{
  int64_t value1;
  uint64_t value2;
  
  value1 = *(int64_t *)(argument1 + 8);
  if (value1 != 0) {
    if (*(uint32_t *)(argument1 + 0x18) != 0) {
      value2 = (uint64_t)*(uint32_t *)(argument1 + 0x18);
      do {
        if (*(int64_t *)(value1 + 8) != 0) {
          BSScrapArrayAllocator_Deallocate((uint64_t)(value1));
          *(uint32_t *)(value1 + 0x18) = 0;
        }
        BSTArrayBase_dtor((uint64_t)(value1 + 0x18));
        value1 = value1 + 0x30;
        value2 = value2 - 1;
      } while (value2 != 0);
    }
    if (argument2 != '\0') {
      BSScrapArrayAllocator_Deallocate((uint64_t)(argument1));
    }
    *(uint32_t *)(argument1 + 0x18) = 0;
  }
  return;
}
}   // namespace f4m_1401a19e0

// @f4 0x1401a1d40
// BSTArray<BGSBehaviorRootData,BSScrapArrayAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_1401a1d50 {
struct BGSBehaviorRootData {
    BSFixedString idleManagerRootToUse;
    BSFixedString behaviorRootFilename;
    unsigned __int64 identifier;
    bool firstPerson;
};

class ScrapHeap;
extern void BSFixedString_dtor(BSFixedString* string);

template <class T, class Allocator> class BSTArray;
template <> class BSTArray<BGSBehaviorRootData, BSScrapArrayAllocator>
    : public BSScrapArrayAllocator, public BSTArrayBase {
    void DestructItems(unsigned int aiStartIndex, unsigned int aiCount);
};

// src: PC_PDB_2019 0x1401a1d50
void BSTArray<BGSBehaviorRootData, BSScrapArrayAllocator>::DestructItems(unsigned int aiStartIndex, unsigned int aiCount)
{
    BGSBehaviorRootData* first = static_cast<BGSBehaviorRootData*>(data) + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i) {
        BSFixedString_dtor(&first[i].behaviorRootFilename);
        BSFixedString_dtor(&first[i].idleManagerRootToUse);
    }
}
}   // namespace f4m_1401a1d50

// @f4 0x1401a1d90
// BSTArray<CollectQualifyingIdlesHelperData,BSScrapArrayAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_1401a1da0 {
void BSFixedString_dtor(void* member);

struct Entry
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
};

struct Owner
{
    void* unk00;
    Entry* entries;
};

// Releases both members of each entry in the range [index, index + count).
void BSTArray_DestructItems(Owner* owner, uint32_t index, uint32_t count)
{
    Entry* entry = &owner->entries[index];
    for (uint32_t i = 0; i < count; ++i)
    {
        BSFixedString_dtor(&entry->unk10);
        BSFixedString_dtor(&entry->unk08);
        ++entry;
    }
}
}   // namespace f4m_1401a1da0

// @f4 0x1401a1de0
// BSTArray<CollectQualifyingSubgraphsHelperData,BSScrapArrayAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_1401a1df0 {
struct InnerArray {
    uint64_t unk00;
    void* data;
    uint32_t capacity;
    uint32_t unk14;
    BSTArrayBase base;
    uint64_t unk20;
    uint64_t unk28;
};

void BSScrapArrayAllocator_Deallocate(InnerArray* array);
void BSTArrayBase_dtor(BSTArrayBase* base);

struct InnerArrayList {
    uint64_t unk00;
    InnerArray* data;
};

// Destroys count inner arrays starting at index.
void BSTArray_DestructItems_2(InnerArrayList* list, uint32_t index, uint32_t count) {
    InnerArray* inner = &list->data[index];
    for (uint32_t i = 0; i < count; ++i, ++inner) {
        if (inner->data) {
            BSScrapArrayAllocator_Deallocate(inner);
            inner->base.size = 0;
        }
        BSTArrayBase_dtor(&inner->base);
    }
}
}   // namespace f4m_1401a1df0

// @f4 0x1401a2120
// BSTArray<TESIdleForm const *,BSScrapArrayAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_1401a2130 {
// Reserve the first block through the allocator functor.
bool BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray1401a2130 {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool BSTArray_InitialReserve(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray1401a2130::BSTArray_InitialReserve(uint32_t capacity)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return BSTArrayBase_InitialReserve(&base, functor, capacity, sizeof(void*));
}
}   // namespace f4m_1401a2130

// @f4 0x1401a2160
// BSTArray<BSTTuple<IDLE_ANIM_ROOT *,unsigned int>,BSScrapArrayAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_1401a2170 {
class ScrapArray_1401a2170 : public BSScrapArrayAllocator
{
public:
    void BSTArray_InitialReserve_2(uint32_t count);

    BSTArrayBase base;      // 0x18
};

// BSTArrayBase member (not declared in BSTArray.h yet): sizes the block for count items.
void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// Reserves room for count 16-byte items.
void ScrapArray_1401a2170::BSTArray_InitialReserve_2(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(&base, functor, count, 0x10);
}
}   // namespace f4m_1401a2170

// @f4 0x1401a21a0
// BSTArray<BGSBehaviorRootData,BSScrapArrayAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_1401a21b0 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void BSTArray_InitialReserve_3(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_InitialReserve_3(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, count, 32);
}
}   // namespace f4m_1401a21b0

// @f4 0x1401a21e0
// BSTArray<CollectQualifyingIdlesHelperData,BSScrapArrayAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_1401a21f0 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void BSTArray_InitialReserve_4(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_InitialReserve_4(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, count, 32);
}
}   // namespace f4m_1401a21f0

// @f4 0x1401a2260
// BSTArray<CollectQualifyingSubgraphsHelperData,BSScrapArrayAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_1401a2270 {
// src: REASONED moves the requested elements in the array’s allocated storage.
void MoveHeapArrayItemsOfSize30(uint8_t* array, uint32_t dest, uint32_t source, uint32_t count) {
    reinterpret_cast<BSTArrayBase*>(array + 0x18)->MoveItems(*reinterpret_cast<void**>(array + 8), dest, source, count, 0x30);
}
}   // namespace f4m_1401a2270

// @f4 0x1401a24d0
// BSTArray<CollectQualifyingSubgraphsHelperData,BSScrapArrayAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_1401a24e0 {
class ScrapHeap;
class BSScrapArrayAllocator {
public:
    void Deallocate();
protected:
    ScrapHeap* allocator;
    void* data;
    unsigned capacity;
};

class BGSKeyword;
extern void BSTArrayBase_dtor(BSTArrayBase*);

struct SubgraphIdentifier {
    size_t identifier;
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    ~BSTArray() {
        if (this->data) {
            this->Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
    void RemoveFast(unsigned aiIndex, unsigned aiHowMany);
};

typedef BSTArray<const BGSKeyword*, BSScrapArrayAllocator> ScrapKeywords;
struct CollectQualifyingSubgraphsHelperData {
    ScrapKeywords keywords;
    SubgraphIdentifier subgraph;
    unsigned index;

};

template<>
// src: PC_PDB_2019 0x1401a24e0
void BSTArray<CollectQualifyingSubgraphsHelperData, BSScrapArrayAllocator>::RemoveFast(unsigned aiIndex, unsigned aiHowMany)
{
    unsigned remaining = size - aiIndex - aiHowMany;
    unsigned moved = remaining < aiHowMany ? remaining : aiHowMany;
    CollectQualifyingSubgraphsHelperData* first = static_cast<CollectQualifyingSubgraphsHelperData*>(data) + aiIndex;
    for (unsigned i = 0; i < aiHowMany; ++i, ++first)
        first->~CollectQualifyingSubgraphsHelperData();
    MoveItems(data, aiIndex, size - moved, moved, sizeof(CollectQualifyingSubgraphsHelperData));
    size -= aiHowMany;
}
}   // namespace f4m_1401a24e0

// @f4 0x1401a2590
// BSTArray<TESIdleForm const *,BSScrapArrayAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_1401a25a0 {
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
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 8);
}
}   // namespace f4m_1401a25a0

// @f4 0x1401a25d0
// BSTArray<BGSBehaviorRootData,BSScrapArrayAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_1401a25e0 {
struct BGSBehaviorRootData;  // BGSBehaviorRootData
class ScrapHeap;

// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<BGSBehaviorRootData, BSScrapArrayAllocator>
struct BGSBehaviorRootDataArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void BGSBehaviorRootDataArrayScrap::SetAllocSize(uint32_t newSize)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    BSTArrayBase_SetAllocSize(*this, allocator, currentCapacity, newSize, 32  /* sizeof(BGSBehaviorRootData) */);
}
}   // namespace f4m_1401a25e0

// @f4 0x1401a2610
// BSTArray<CollectQualifyingIdlesHelperData,BSScrapArrayAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_1401a2620 {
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
    void BSTArray_SetAllocSize_2(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_SetAllocSize_2(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 32);
}
}   // namespace f4m_1401a2620

// @f4 0x1401a2710
// BSTArray<TESIdleForm const *,BSScrapArrayAllocator>::SetSize   bstarray.inl:380
namespace f4m_1401a2720 {
struct TESIdleForm;  // TESIdleForm
class ScrapHeap;

// BSScrapArrayAllocator: a BSTArray block taken from a scrap heap.
class BSScrapArrayAllocator {
public:
    ScrapHeap* heap;
    void* data;
    uint32_t capacity;
};
// BSScrapArrayAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool BSScrapArrayAllocator_Allocate(BSScrapArrayAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSScrapArrayAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool BSScrapArrayAllocator_Reallocate(BSScrapArrayAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<TESIdleForm*, BSScrapArrayAllocator>
struct TESIdleFormPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool TESIdleFormPtrArrayScrap::SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            result = BSScrapArrayAllocator_Allocate(this, newSize, sizeof(TESIdleForm*));
        } else {
            result = BSScrapArrayAllocator_Reallocate(this, newSize, size, 0, 0, sizeof(TESIdleForm*));
        }
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace f4m_1401a2720

// @f4 0x1401a27a0
// NiQuaternion::ToRotation   niquaternion.inl:154
namespace f4m_1401a27b0 {
class __declspec(align(16)) NiPoint4 {
public:
    float x, y, z, w;
    void Set(float a, float b, float c, float d) {
        x = a;
        y = b;
        z = c;
        w = d;
    }
};
class NiMatrix3 {
public:
    NiPoint4 m_pEntry[3];
    void SetCol(unsigned index, float x, float y, float z) {
        m_pEntry[index].Set(x, y, z, 0.0f);
    }
};
class NiQuaternion {
public:
    float m_fW, m_fX, m_fY, m_fZ;
    void ToRotation(NiMatrix3& rot) const;
};

// src: PC_PDB_2019 0x1401a27b0
void NiQuaternion::ToRotation(NiMatrix3& rot) const
{
    float tx = 2.0f * m_fX;
    float ty = 2.0f * m_fY;
    float tz = 2.0f * m_fZ;
    float twx = tx * m_fW;
    float twy = ty * m_fW;
    float twz = tz * m_fW;
    float txx = tx * m_fX;
    float txy = ty * m_fX;
    float txz = tz * m_fX;
    float tyy = ty * m_fY;
    float tyz = tz * m_fY;
    float tzz = tz * m_fZ;

    rot.SetCol(0, 1.0f-(tyy+tzz), txy+twz, txz-twy);
    rot.SetCol(1, txy-twz, 1.0f-(txx+tzz), tyz+twx);
    rot.SetCol(2, txz+twy, tyz-twx, 1.0f-(txx+tyy));
}
}   // namespace f4m_1401a27b0

// @f4 0x1401a2c80
// BSTArray<TESIdleForm const *,BSScrapArrayAllocator>::end   bstarray.inl:297
namespace f4m_1401a2c90 {
int64_t * BSTArray_end(int64_t argument1,int64_t *argument2)
{
  if (*(uint32_t *)(argument1 + 0x18) == 0) {
    *argument2 = 0;
    return argument2;
  }
  *argument2 = *(int64_t *)(argument1 + 8) + (uint64_t)*(uint32_t *)(argument1 + 0x18) * 8;
  return argument2;
}
}   // namespace f4m_1401a2c90

// @f4 0x1401a2cb0
// BSTArray<BGSBehaviorRootData,BSScrapArrayAllocator>::end   bstarray.inl:308
namespace f4m_1401a2cc0 {
int64_t * BSTArray_end_2(int64_t argument1,int64_t *argument2)
{
  if (*(uint32_t *)(argument1 + 0x18) == 0) {
    *argument2 = 0;
    return argument2;
  }
  *argument2 = (uint64_t)*(uint32_t *)(argument1 + 0x18) * 0x20 + *(int64_t *)(argument1 + 8);
  return argument2;
}
}   // namespace f4m_1401a2cc0

// @f4 0x1401a2d70
// hknpConvexShape::getNumberOfFaces   hknpconvexshape.h:181
namespace f4m_1401a2d80 {
class hknpConvexShape
{
public:
    virtual int getNumberOfFaces() const;
};

// src: PC_PDB_2019 0x1401a2d80
int hknpConvexShape::getNumberOfFaces() const
{
    return 0;
}
}   // namespace f4m_1401a2d80

// @f4 0x1401a30c0
// hknpConvexShape::getType   hknpconvexshape.h:172
namespace f4m_1401a30d0 {
namespace hknpShapeType
{
enum Enum
{
    CONVEX_SHAPE = 0
};
}

class hknpShape
{
public:
    virtual ~hknpShape() {}
};

class hknpConvexShape : public hknpShape
{
public:
    virtual hknpShapeType::Enum getType() const;
};

// src: PC_PDB_2019 0x1401a30d0
hknpShapeType::Enum hknpConvexShape::getType() const
{
    return hknpShapeType::CONVEX_SHAPE;
}
}   // namespace f4m_1401a30d0

// @f4 0x1401a30d0
// hknpSphereShape::getType   hknpsphereshape.h:50
namespace f4m_1401a30e0 {
struct Obj_1401a30e0
{
    int hknpSphereShape_getType();
};

int Obj_1401a30e0::hknpSphereShape_getType()
{
    return 2;
}
}   // namespace f4m_1401a30e0

// @f4 0x1401a31f0
// hkFlags<enum hknpShape::FlagsEnum,unsigned short>::orWith   hkbasetypes.h:799
namespace f4m_1401a3200 {
// Stand-in for the owner class until include/ defines it.
struct Owner_1401a3200 {
    uint16_t value;
};

// Updates the object's field in place.
void hkFlags_orWith(Owner_1401a3200* p, uint16_t value) { p->value |= value; }
}   // namespace f4m_1401a3200

// @f4 0x1429aeab0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_1429aeac0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor_2(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor_2(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_1429aeac0
