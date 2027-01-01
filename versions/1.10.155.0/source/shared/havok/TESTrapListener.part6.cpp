#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <stdint.h>
#include <emmintrin.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <type_traits>
#include <new>
#include "TESObjectREFR.h"
#include <xmmintrin.h>

// @f4 0x1406429b0
// BSTArray<ActiveTriggers::TrapTriggerInfo,BSTArrayHeapAllocator>::ConstructItems<ActiveTriggers::TrapTriggerInfo const &>   bstarray.inl:1352
namespace f4m_1406429c0 {
template<unsigned N>
class BSTSmallArrayHeapAllocator {
    unsigned capacityAndFlags;
    union {
        void* heap;
        unsigned char local[N];
    };
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class Arg> void ConstructItems(unsigned aiStartIndex, unsigned aiCount, Arg aP0);
};

template<class T, unsigned N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> > {
public:
    BSTSmallArray(const BSTSmallArray& other) throw();
};

typedef BSTSmallArray<unsigned, 1> TriggerValues;
extern void BSTArray_ctor(TriggerValues*, const TriggerValues&) throw();
template<> inline TriggerValues::BSTSmallArray(const TriggerValues& other) throw()
{
    BSTArray_ctor(this, other);
}

class ActiveTriggers {
public:
    struct TrapTriggerInfo {
        unsigned trap;
        unsigned trigger;
        TriggerValues values;
        void* userData;
    };
};

typedef ActiveTriggers::TrapTriggerInfo TrapTriggerInfo;

template<> template<>
// src: PC_PDB_2019 0x1406429c0
void BSTArray<TrapTriggerInfo, BSTArrayHeapAllocator>::ConstructItems<const TrapTriggerInfo&>(
    unsigned aiStartIndex, unsigned aiCount, const TrapTriggerInfo& aP0)
{
    TrapTriggerInfo* next = static_cast<TrapTriggerInfo*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) TrapTriggerInfo(aP0);
}
}   // namespace f4m_1406429c0

// @f4 0x140642b30
// Find<ActiveTriggers::TrapTriggerInfo,bool __cdecl(ActiveTriggers::TrapTriggerInfo const &,ActiveTriggers::TrapTriggerInfo const &),BSTArrayHeapAllocator,ActiveTriggers::TrapTriggerInfo>   bstarrayalg.h:197
namespace f4m_140642b40 {
template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {};

class ActiveTriggers {
public:
    struct TrapTriggerInfo {
        unsigned char triggerData[40];
    };
};

template<class T, class Predicate, class Allocator, class Value>
// src: PC_PDB_2019 0x140642b40
unsigned Find(const BSTArray<T, Allocator>& arArray, const Value& arValue,
              unsigned aiStartIndex, Predicate& arFunctor) {
    unsigned found = ~0u;
    const unsigned size = arArray.size;
    for (unsigned i = aiStartIndex; i < size && found == ~0u; ++i) {
        const T* entries = static_cast<const T*>(arArray.data);
        if (arFunctor(entries[i], arValue))
            found = i;
    }
    return found;
}

typedef bool TriggerPredicate(const ActiveTriggers::TrapTriggerInfo&, const ActiveTriggers::TrapTriggerInfo&);
template unsigned Find<ActiveTriggers::TrapTriggerInfo, TriggerPredicate, BSTArrayHeapAllocator, ActiveTriggers::TrapTriggerInfo>(
    const BSTArray<ActiveTriggers::TrapTriggerInfo, BSTArrayHeapAllocator>&, const ActiveTriggers::TrapTriggerInfo&, unsigned, TriggerPredicate&);
}   // namespace f4m_140642b40

// @f4 0x140642e70
// BSTArray<ActiveTriggers::TrapTriggerInfo,BSTArrayHeapAllocator>::BSTArray<ActiveTriggers::TrapTriggerInfo,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140642e80 {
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
}   // namespace f4m_140642e80

// @f4 0x140643020
// BSTObjectArena<hknpBody const *,BSTObjectArenaScrapAlloc,32>::BSTObjectArena<hknpBody const *,BSTObjectArenaScrapAlloc,32>   bstobjectarena.h:145
namespace f4m_140643030 {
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
}   // namespace f4m_140643030

// @f4 0x140643130
// ActiveTriggers::TrapTriggerInfo::TrapTriggerInfo
namespace f4m_140643140 {
struct Arg1;
struct Object;

struct Member8_Arg1
{
	char data[0x18];
};

struct Arg1
{
	unsigned int u0;
	unsigned int u4;
	Member8_Arg1 k8;
	unsigned __int64 u20;
};

struct Member8_Object
{
	char data[0x18];
};

struct Object
{
	unsigned int u0;
	unsigned int u4;
	Member8_Object k8;
	unsigned __int64 u20;
};

void BSTArray_ctor(void*, void*);

Object* ActiveTriggers_TrapTriggerInfo_ctor(Object* apThis, Arg1* apArg1)
{
	apThis->u0 = apArg1->u0;
	apThis->u4 = apArg1->u4;
	BSTArray_ctor(&apThis->k8, &apArg1->k8);
	apThis->u20 = apArg1->u20;
	return apThis;
}
}   // namespace f4m_140643140

// @f4 0x140643310
// BSTArray<ActiveTriggers::TrapTriggerInfo,BSTArrayHeapAllocator>::~BSTArray<ActiveTriggers::TrapTriggerInfo,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140643320 {
// src: PC_PDB_2019 0x140643320
// BSTArray<ActiveTriggers::TrapTriggerInfo, BSTArrayHeapAllocator>::~BSTArray() (Shared/Havok/TESTrapListener.cpp):
// destroys the trigger infos (each frees its small array), frees the heap block, then the BSTArrayBase and
// BSTArrayHeapAllocator parts.

// BSTArrayBase / BSTArrayHeapAllocator destructors (not declared by the shared header yet).
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocatorCore)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiCapacity : 31;    // 00
    unsigned int bLocal : 1;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>)
template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetBuffer() const { return bLocal ? (void*)Local : pHeap; }

    union
    {
        void* pHeap;
        char Local[N];
    };                               // 08
};

// Storage access and allocator teardown for each allocator kind.
inline void* GetArrayBuffer(const BSTArrayHeapAllocator& arAllocator)
{
    return arAllocator.data;
}

template <unsigned int N>
inline void* GetArrayBuffer(const BSTSmallArrayHeapAllocator<N>& arAllocator)
{
    return arAllocator.GetBuffer();
}

inline void DestroyAllocator(BSTArrayHeapAllocator* apAllocator)
{
    BSTArrayHeapAllocator_dtor(apAllocator);
}

template <unsigned int N>
inline void DestroyAllocator(BSTSmallArrayHeapAllocator<N>*)
{
}

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (GetArrayBuffer(*this)) {
            unsigned int count = this->size;
            T* items = (T*)GetArrayBuffer(*this);
            for (unsigned int i = 0; i < count; ++i) {
                items->~T();
                ++items;
            }
            this->Deallocate();
            this->size = 0;
        }
        BSTArrayBase_dtor(this);
        DestroyAllocator(this);
    }
};

// src: PC_PDB_2019 (BSTSmallArray<T, N>)
template <class T, unsigned int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> >
{
};

class ActiveTriggers
{
public:
    // src: PC_PDB_2019 (ActiveTriggers::TrapTriggerInfo, reduced)
    struct TrapTriggerInfo
    {
        void* pTrap;                       // 00
        BSTSmallArray<void*, 1> TargetsA;  // 08
        char unk20[0x28 - 0x20];
    };
};

template class BSTArray<ActiveTriggers::TrapTriggerInfo, BSTArrayHeapAllocator>;
}   // namespace f4m_140643320

// @f4 0x140643410
// BSTObjectArena<hknpBody const *,BSTObjectArenaScrapAlloc,32>::~BSTObjectArena<hknpBody const *,BSTObjectArenaScrapAlloc,32>   bstobjectarena.h:149
namespace f4m_140643420 {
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
}   // namespace f4m_140643420

// @f4 0x140643530
// BSTSmallArray<hknpBodyId,1>::~BSTSmallArray<hknpBodyId,1>
namespace f4m_140643540 {
// An array that keeps a few items inline: the top bit of the first word says which storage is live.  src: modding community (BSTSmallArray)
struct SmallArray {
    uint32_t capacity;
    uint32_t unknown004;
    union {
        void* heap;
        char local[8];
    } storage;
    BSTArrayBase base;

    void BSTSmallArray_dtor();
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(SmallArray* array);
// The count's destructor.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);

// Frees the storage if there is any, empties the array and destroys the count.
void SmallArray::BSTSmallArray_dtor()
{
    void* data = (capacity & 0x80000000) ? storage.local : storage.heap;
    if (data) {
        BSTSmallArrayHeapAllocatorCore_Deallocate(this);
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace f4m_140643540

// @f4 0x140643580
// ActiveTriggers::TrapTriggerInfo::~TrapTriggerInfo
namespace f4m_140643590 {
struct Inner
{
    uint32_t flags;
    uint8_t unknown004[0x4];
    void* pointer;
    uint32_t value;
};

struct Object
{
    uint8_t unknown000[0x8];
    Inner inner;
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(Inner* inner);
void BSTArrayBase_dtor(uint32_t* value);

void ActiveTriggers_TrapTriggerInfo_dtor(Object* object)
{
    Inner* inner = &object->inner;
    void* target = (inner->flags & 0x80000000) != 0 ? (void*)&inner->pointer : inner->pointer;
    if (target != NULL)
    {
        BSTSmallArrayHeapAllocatorCore_Deallocate(inner);
        inner->value = 0;
    }
    BSTArrayBase_dtor(&inner->value);
}
}   // namespace f4m_140643590

// @f4 0x140643900
// ActiveTriggers::TrapTriggerInfo::`scalar deleting destructor'
namespace f4m_140643910 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, memory, false);
}

// Small-array block: one pointer inline (flag bit 31 set), otherwise on the heap.
struct SmallPointerAllocator
{
    uint32_t capacityAndFlags;
    uint32_t pad04;
    union
    {
        void** heapItems;
        void* localItems[1];
    };  // 0x08

    void** data() { return (capacityAndFlags & 0x80000000) ? localItems : heapItems; }
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(SmallPointerAllocator* allocator);
void BSTArrayBase_dtor(uint32_t* arrayBase);

// Small pointer array: the block followed by the element count.
struct SmallPointerArray
{
    SmallPointerAllocator allocator;  // 0x00
    uint32_t size;                    // 0x10

    ~SmallPointerArray()
    {
        if (allocator.data())
        {
            BSTSmallArrayHeapAllocatorCore_Deallocate(&allocator);
            size = 0;
        }
        BSTArrayBase_dtor(&size);
    }
};

// Heap object holding a small pointer array.
struct PointerListHolder
{
    void* owner;
    SmallPointerArray items;  // 0x08

    PointerListHolder* ActiveTriggers_TrapTriggerInfo_scalar_deleting_destructor(uint32_t flags);
};

// Deleting destructor: frees the array's heap block, then the holder itself when asked to.
PointerListHolder* PointerListHolder::ActiveTriggers_TrapTriggerInfo_scalar_deleting_destructor(uint32_t flags)
{
    items.~SmallPointerArray();
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace f4m_140643910

// @f4 0x1406439d0
// BSTArray<ActiveTriggers::TrapTriggerInfo,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_1406439e0 {
extern uint8_t DAT_142c496c8[];

struct EntryTail {
    uint32_t unk00;
    uint32_t unk04;
};

struct Entry {
    uint32_t id;
    uint32_t value;
    char unk08[0x18];
    uint64_t extra;
};

void BSTArray_ctor(void* dest, const void* src);

class EntryArray {
public:
    uint32_t Add(const Entry& src);

    Entry* items;
    uint32_t capacity;
    uint32_t unk0C;
    BSTArrayBase array;
};

uint32_t EntryArray::Add(const Entry& src)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor((BSTArrayHeapAllocator*)this);
    uint32_t index = array.AddUninitialized(functor, capacity, 0x28);
    *(void**)&functor = (void*)DAT_142c496c8;
    if (index != 0xFFFFFFFF) {
        Entry* entry = &items[index];
        if (entry) {
            entry->id = src.id;
            entry->value = src.value;
            BSTArray_ctor(&entry->unk08, &src.unk08);
            entry->extra = src.extra;
        }
    }
    return index;
}
}   // namespace f4m_1406439e0

// @f4 0x140643af0
// BSTArray<ActiveTriggers::TrapTriggerInfo,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140643b00 {
struct ActiveTriggers_TrapTriggerInfo;  // ActiveTriggers::TrapTriggerInfo

// BSTArray<ActiveTriggers::TrapTriggerInfo, BSTArrayHeapAllocator>
struct ActiveTriggers_TrapTriggerInfoArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t ActiveTriggers_TrapTriggerInfoArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 40  /* sizeof(ActiveTriggers::TrapTriggerInfo) */);
}
}   // namespace f4m_140643b00

// @f4 0x140643b70
// BSTObjectArena<hknpBody const *,BSTObjectArenaScrapAlloc,32>::Begin   bstobjectarena.h:554
namespace f4m_140643b80 {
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
}   // namespace f4m_140643b80

// @f4 0x140643be0
// BSTArray<ActiveTriggers::TrapTriggerInfo,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140643bf0 {
struct BSTSmallArrayHeapAllocatorCore {
    void Deallocate() throw();
    unsigned int uiAllocSize : 31;
    unsigned int uiUsingInternalBuffer : 1;
    unsigned int pad04;
    void* buffer;                       // heap block, or the inline storage
};

void BSTArrayBase_dtor(BSTArrayBase* base) throw();          // BSTArrayBase::~BSTArrayBase

struct SmallArray_140643bf0 {
    BSTSmallArrayHeapAllocatorCore core;    // 0x00
    BSTArrayBase base;                      // 0x10
    uint32_t pad14;

    ~SmallArray_140643bf0() throw()
    {
        void* data = core.uiUsingInternalBuffer ? (void*)&core.buffer : core.buffer;
        if (data)
        {
            core.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }
};

struct TrapTriggerInfo {
    uint64_t handle;                    // 0x00
    SmallArray_140643bf0 triggers;      // 0x08
    uint64_t pad20;
};

struct TrapTriggerArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool abFreeMemory);
};

// src: PC_PDB_2019 0x140643bf0
void TrapTriggerArray::Clear(bool abFreeMemory)
{
    TrapTriggerInfo* items = (TrapTriggerInfo*)data;
    if (items)
    {
        uint32_t count = size;
        if (count)
        {
            TrapTriggerInfo* it = items;
            for (size_t remaining = count; remaining; --remaining, ++it)
                it->triggers.~SmallArray_140643bf0();
        }
        if (abFreeMemory)
            Deallocate();
        size = 0;
    }
}
}   // namespace f4m_140643bf0

// @f4 0x140643cc0
// BSTObjectArena<hknpBody const *,BSTObjectArenaScrapAlloc,32>::Clear   bstobjectarena.h:367
namespace f4m_140643cd0 {
struct Block {
    void* items[32];
    Block* next;
};

struct BlockList {
    uint64_t field_00;
    Block* head;
    Block** headSlot;
    Block* current;
    Block* freeList;
    void** field_28;
    void** cursor;
    uint32_t count;
};

void BSTObjectArenaScrapAlloc_Deallocate(BlockList* list, Block* block);

inline void DiscardBlock(BlockList* list, Block* block, Block* next, bool release)
{
    if (block == list->current) {
        list->field_28 = 0;
        list->cursor = 0;
        list->headSlot = &list->head;
        list->current = 0;
    } else {
        list->cursor = reinterpret_cast<void**>(next);
    }
    if (release) {
        BSTObjectArenaScrapAlloc_Deallocate(list, block);
    } else {
        block->next = list->freeList;
        list->freeList = list->head;
    }
    list->head = next;
}

// Releases the chained blocks of a list, optionally freeing them.
void BSTObjectArena_Clear(BlockList* list, bool release)
{
    if (list->count != 0) {
        do {
            Block* block = list->head;
            list->cursor += 1;
            if (list->cursor >= block->items + 32)
                DiscardBlock(list, block, block->next, release);
            --list->count;
        } while (list->count != 0);
    }
    if (list->head != 0) {
        do {
            DiscardBlock(list, list->head, list->head->next, release);
        } while (list->head != 0);
    }
    list->current = 0;
    list->field_28 = 0;
    list->cursor = 0;
    list->headSlot = &list->head;
    if (release) {
        while (list->freeList != 0) {
            Block* next = list->freeList->next;
            BSTObjectArenaScrapAlloc_Deallocate(list, list->freeList);
            list->freeList = next;
        }
    }
}
}   // namespace f4m_140643cd0

// @f4 0x140643f30
// BSTArray<ActiveTriggers::TrapTriggerInfo,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140643f40 {
template<unsigned N>
class BSTSmallArrayHeapAllocator {
public:
    unsigned capacityAndFlags;
    union {
        void* heap;
        unsigned char local[N];
    };
    void* GetData() { return capacityAndFlags & 0x80000000u ? local : heap; }
};

extern void BSTSmallArrayHeapAllocatorCore_Deallocate(BSTSmallArrayHeapAllocator<4>*) throw();
extern void BSTArrayBase_dtor(BSTArrayBase*) throw();

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
public:
    ~BSTArray() {
        if (this->GetData()) {
            BSTSmallArrayHeapAllocatorCore_Deallocate(this);
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
};

template<class T, unsigned N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<N * sizeof(T)> > {};

typedef BSTSmallArray<unsigned, 1> TriggerValues;

class ActiveTriggers {
public:
    struct TrapTriggerInfo {
        unsigned trap;
        unsigned trigger;
        TriggerValues values;
        void* userData;
    };
};

typedef ActiveTriggers::TrapTriggerInfo TrapTriggerInfo;

template<>
// src: PC_PDB_2019 0x140643f40
void BSTArray<TrapTriggerInfo, BSTArrayHeapAllocator>::DestructItems(unsigned aiStartIndex, unsigned aiCount)
{
    TrapTriggerInfo* next = static_cast<TrapTriggerInfo*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        next->~TrapTriggerInfo();
}
}   // namespace f4m_140643f40

// @f4 0x140644100
// BSTArray<ActiveTriggers::TrapTriggerInfo,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140644110 {
struct ActiveTriggers_TrapTriggerInfo;  // ActiveTriggers::TrapTriggerInfo

// BSTArray<ActiveTriggers::TrapTriggerInfo, BSTArrayHeapAllocator>
struct ActiveTriggers_TrapTriggerInfoArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void ActiveTriggers_TrapTriggerInfoArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 40  /* sizeof(ActiveTriggers::TrapTriggerInfo) */);
}
}   // namespace f4m_140644110

// @f4 0x140644200
// BSTArray<ActiveTriggers::TrapTriggerInfo,BSTArrayHeapAllocator>::Remove   bstarray.inl:1040
namespace f4m_140644210 {
template<unsigned N>
class BSTSmallArrayHeapAllocator {
public:
    unsigned capacityAndFlags;
    union {
        void* heap;
        unsigned char local[N];
    };
    void* GetData() { return capacityAndFlags & 0x80000000u ? local : heap; }
};

extern void BSTSmallArrayHeapAllocatorCore_Deallocate(BSTSmallArrayHeapAllocator<4>*) throw();
extern void BSTArrayBase_dtor(BSTArrayBase*) throw();

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void Remove(unsigned aiIndex, unsigned aiHowMany);
public:
    ~BSTArray() {
        if (this->GetData()) {
            BSTSmallArrayHeapAllocatorCore_Deallocate(this);
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
};

template<class T, unsigned N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<N * sizeof(T)> > {};

typedef BSTSmallArray<unsigned, 1> TriggerValues;

class ActiveTriggers {
public:
    struct TrapTriggerInfo {
        unsigned trap;
        unsigned trigger;
        TriggerValues values;
        void* userData;
    };
};

typedef ActiveTriggers::TrapTriggerInfo TrapTriggerInfo;

extern void BSTArray_DestructItems(void* self, unsigned int aiStartIndex, unsigned int aiCount);

template<>
// src: PC_PDB_2019 0x140644210
void BSTArray<TrapTriggerInfo, BSTArrayHeapAllocator>::Remove(unsigned aiIndex, unsigned aiHowMany)
{
    if (aiHowMany == size) {
        TrapTriggerInfo* next = static_cast<TrapTriggerInfo*>(data);
        if (next) {
            for (unsigned i = 0, count = size; i < count; ++i, ++next)
                next->~TrapTriggerInfo();
            size = 0;
        }
    } else {
        BSTArray_DestructItems(this, aiIndex, aiHowMany);
        MoveItems(data, aiIndex, aiIndex + aiHowMany, size - aiIndex - aiHowMany, sizeof(TrapTriggerInfo));
        size -= aiHowMany;
    }
}
}   // namespace f4m_140644210

// @f4 0x1406442d0
// BSTArray<ActiveTriggers::TrapTriggerInfo,BSTArrayHeapAllocator>::RemoveAt   bstarray.inl:1076
namespace f4m_1406442e0 {
extern void BSTArray_Remove(void* self, uint32_t index, uint32_t count);

uint8_t** BSTArray_RemoveAt(uint8_t** self, uint8_t** outIt, uint8_t* const* it)
{
    ptrdiff_t idx = (*it - *self) / 40;
    BSTArray_Remove(self, static_cast<uint32_t>(idx), 1);
    if (*reinterpret_cast<const uint32_t*>(reinterpret_cast<const uint8_t*>(self) + 0x10) == 0) {
        *outIt = nullptr;
    } else {
        *outIt = *self + static_cast<uint32_t>(idx) * 40ULL;
    }
    return outIt;
}
}   // namespace f4m_1406442e0

// @f4 0x140644360
// BSTArray<ActiveTriggers::TrapTriggerInfo,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1121
namespace f4m_140644370 {
extern void BSTArray_RemoveFast(void* self, uint32_t index, uint32_t count);

uint8_t** BSTArray_RemoveFast_2(uint8_t** self, uint8_t** outIt, uint8_t* const* it)
{
    ptrdiff_t idx = (*it - *self) / 40;
    BSTArray_RemoveFast(self, static_cast<uint32_t>(idx), 1);
    if (*reinterpret_cast<const uint32_t*>(reinterpret_cast<const uint8_t*>(self) + 0x10) == 0) {
        *outIt = nullptr;
    } else {
        *outIt = *self + static_cast<uint32_t>(idx) * 40ULL;
    }
    return outIt;
}
}   // namespace f4m_140644370

// @f4 0x1406443f0
// BSTArray<ActiveTriggers::TrapTriggerInfo,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140644400 {
struct StringBuffer;
struct Record
{
    void* key;
    uint32_t stringFlags;
    StringBuffer* string;
    void* values;
    uint32_t valueCapacity;
    uint32_t valueCount;
};

struct RecordArray
{
    Record* records;
    uint32_t capacity;
    uint32_t allocatorFlags;
    uint32_t count;
};

void BSTArray_DestructItems(RecordArray* array, uint32_t index, uint32_t count);
void BSTArrayBase_MoveItems(uint32_t* size, Record* records, uint32_t destination,
                   uint32_t source, uint32_t moveCount, uint32_t elementSize);

void BSTArray_RemoveFast(RecordArray* array, uint32_t index, uint32_t count)
{
    const uint32_t following = array->count - index - count;
    const uint32_t moveCount = following < count ? following : count;
    BSTArray_DestructItems(array, index, count);
    BSTArrayBase_MoveItems(&array->count, array->records, index, array->count - moveCount, moveCount, sizeof(Record));
    array->count -= count;
}
}   // namespace f4m_140644400

// @f4 0x1406444d0
// BSTObjectArena<hknpBody const *,BSTObjectArenaScrapAlloc,32>::RemoveHeadPage   bstobjectarena.h:105
namespace f4m_1406444e0 {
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
}   // namespace f4m_1406444e0

// @f4 0x1406445e0
// BSTObjectArena<hknpBody const *,BSTObjectArenaScrapAlloc,32>::begin   bstobjectarena.h:555
namespace f4m_1406445f0 {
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
Cursor* BSTObjectArena_begin(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace f4m_1406445f0

// @f4 0x140644670
// BSTArray<ActiveTriggers::TrapTriggerInfo,BSTArrayHeapAllocator>::end   bstarray.inl:308
namespace f4m_140644680 {
struct Object;
struct Arg1;

struct Object
{
	unsigned __int64 u0;
	char pad08[0x8];
	unsigned int u10;
};

struct Arg1
{
	unsigned __int64 u0;
};



Arg1* BSTArray_end(Object* apThis, Arg1* apArg1)
{
	if (!apThis->u10)
	{
	apArg1->u0 = 0;
	return apArg1;
	}
	apArg1->u0 = apThis->u0 + (((unsigned __int64)apThis->u10 * 5) * 8);
	return apArg1;
}
}   // namespace f4m_140644680

// @f4 0x1406446e0
// BSTObjectArena<hknpBody const *,BSTObjectArenaScrapAlloc,32>::end   bstobjectarena.h:551
namespace f4m_1406446f0 {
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
}   // namespace f4m_1406446f0
