#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "TESForm.h"
#include "BaseFormComponent.h"
#include "IKeywordFormBase.h"
#include <new>
#include <string.h>
#include "BSIntrusiveRefCounted.h"
#include "BSScrapArray.h"
#include "BSFixedString.h"
#include "BSTArray_inst.h"
#include "BSTSmartPointer_BSConnectPoint_Parent_BSTSmartPointerIntrusiveRefCount.h"
#include "NiExtraData.h"
#include "NiMatrix3.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "NiTransform.h"
#include "NiPointer_NiTexture.h"
#include "BSSpinLock.h"
#include "Setting.h"
#include <type_traits>

// @f4 0x140354bc0
// BSTArray<IKeywordFormBase const *,BSScrapArrayAllocator>::Add<TESObjectWEAP *>   bstarray.inl:629
namespace f4m_140354bd0 {
// The interface forms implement when they hold keywords.
class IKeywordFormBase {
public:
    int unk00;
};

// The fields of a weapon before its keyword component (0x158 bytes in the 2019 layout).
class TESObjectWEAPPrefix {
public:
    int unk000;
    char unk004[0x154];
};

// A weapon; its keyword interface object is the second base, at 0x158.
class TESObjectWEAP : public TESObjectWEAPPrefix, public IKeywordFormBase {
};

// The engine's dynamic array over a scrap allocator.
template <class T, class Alloc>
class BSTArray {
public:
    Alloc allocator;
    BSTArrayBase base;

    template <class U>
    unsigned int Add(U* aP0);
};

template <class T, class Alloc>
template <class U>
unsigned int BSTArray<T, Alloc>::Add(U* aP0) {
    uint32_t index = base.AddUninitialized(BSTArrayAllocatorFunctor<Alloc>(&allocator),
                                           allocator.capacity, sizeof(T));
    if (index != static_cast<uint32_t>(-1)) {
        T* p = &static_cast<T*>(allocator.data)[index];
        if (p)
            *p = aP0;
    }
    return index;
}

// src: PC_PDB_2019 0x140354bd0
template unsigned int BSTArray<IKeywordFormBase const*, BSScrapArrayAllocator>::Add<TESObjectWEAP>(TESObjectWEAP* aP0);
}   // namespace f4m_140354bd0

// @f4 0x140354fe0
// Find<BSTEventSink<WeaponFiredEvent> *,ArrayEqualFunctor<BSTEventSink<WeaponFiredEvent> *,BSTEventSink<WeaponFiredEvent> *>,BSTArrayHeapAllocator,BSTEventSink<WeaponFiredEvent> *>   bstarrayalg.h:197
namespace f4m_140354ff0 {
struct BSTEventSinkWeaponFiredEvent;  // BSTEventSink<WeaponFiredEvent>

// BSTArray<BSTEventSink<WeaponFiredEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWeaponFiredEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<WeaponFiredEvent>*, BSTEventSink<WeaponFiredEvent>*>: tells whether two items are the same.
struct BSTEventSinkWeaponFiredEventEqualFunctor {
    bool operator()(const BSTEventSinkWeaponFiredEvent* a, const BSTEventSinkWeaponFiredEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_f(BSTEventSinkWeaponFiredEventPtrArray& array, BSTEventSinkWeaponFiredEvent*& key, uint32_t start, BSTEventSinkWeaponFiredEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkWeaponFiredEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140354ff0

// @f4 0x140355030
// Find<BSTEventSink<WeaponFiredEvent> *,BSTArrayHeapAllocator,BSTEventSink<WeaponFiredEvent> *>   bstarrayalg.h:220
namespace f4m_140355040 {
struct BSTEventSinkWeaponFiredEvent;  // BSTEventSink<WeaponFiredEvent>

// BSTArray<BSTEventSink<WeaponFiredEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWeaponFiredEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_2(BSTEventSinkWeaponFiredEventPtrArray& array, BSTEventSinkWeaponFiredEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkWeaponFiredEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140355040

// @f4 0x1403566f0
// TESForm::InitItemTT<BGSAimModel,TESForm::DefaultFormIDResolver<BGSAimModel> >   tesform.h:1165
#pragma push_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma push_macro("F4_FORM_REFERENCE_BGSAimModel_DEFINED")
namespace f4m_140356700 {
class TESFile;
#ifndef F4_FORM_REFERENCE_BASE_DEFINED
#define F4_FORM_REFERENCE_BASE_DEFINED
template <class T>
union FormReference {
    uint32_t id;
    T* form;
};
#endif

#ifndef F4_FORM_REFERENCE_BGSAimModel_DEFINED
#define F4_FORM_REFERENCE_BGSAimModel_DEFINED
class BGSAimModel : public TESForm {};
#endif

extern TESFile* TESForm_GetFile(TESForm* owner, int index);
extern void TESForm_AddCompileIndex(uint32_t& id, TESFile* file);
extern TESForm* TESForm_GetFormByNumericID(uint32_t id);

bool TESForm_InitItemTT(FormReference<BGSAimModel>& reference, uint32_t& id, TESForm* owner)
{
    bool resolved = true;
    id = reference.id;
    if (id && owner) {
        TESForm_AddCompileIndex(id, TESForm_GetFile(owner, -1));
        TESForm* form = TESForm_GetFormByNumericID(id);
        reference.form = dynamic_cast<BGSAimModel*>(form);
        resolved = reference.form != 0;
    }
    return resolved;
}
}   // namespace f4m_140356700
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_BGSAimModel_DEFINED")

// @f4 0x1403567f0
// TESForm::InitItemTT<TESAmmo,TESForm::DefaultFormIDResolver<TESAmmo> >   tesform.h:1165
#pragma push_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma push_macro("F4_FORM_REFERENCE_TESAmmo_DEFINED")
namespace f4m_140356800 {
class TESFile;
#ifndef F4_FORM_REFERENCE_BASE_DEFINED
#define F4_FORM_REFERENCE_BASE_DEFINED
template <class T>
union FormReference {
    uint32_t id;
    T* form;
};
#endif

#ifndef F4_FORM_REFERENCE_TESAmmo_DEFINED
#define F4_FORM_REFERENCE_TESAmmo_DEFINED
class TESAmmo : public TESForm {};
#endif

extern TESFile* TESForm_GetFile(TESForm* owner, int index);
extern void TESForm_AddCompileIndex(uint32_t& id, TESFile* file);
extern TESForm* TESForm_GetFormByNumericID(uint32_t id);

bool TESForm_InitItemTT_3(FormReference<TESAmmo>& reference, uint32_t& id, TESForm* owner)
{
    bool resolved = true;
    id = reference.id;
    if (id && owner) {
        TESForm_AddCompileIndex(id, TESForm_GetFile(owner, -1));
        TESForm* form = TESForm_GetFormByNumericID(id);
        reference.form = dynamic_cast<TESAmmo*>(form);
        resolved = reference.form != 0;
    }
    return resolved;
}
}   // namespace f4m_140356800
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_TESAmmo_DEFINED")

// @f4 0x140356870
// TESForm::InitItemTT<TESLevItem,TESForm::DefaultFormIDResolver<TESLevItem> >   tesform.h:1165
#pragma push_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma push_macro("F4_FORM_REFERENCE_TESLevItem_DEFINED")
namespace f4m_140356880 {
class TESFile;
#ifndef F4_FORM_REFERENCE_BASE_DEFINED
#define F4_FORM_REFERENCE_BASE_DEFINED
template <class T>
union FormReference {
    uint32_t id;
    T* form;
};
#endif

#ifndef F4_FORM_REFERENCE_TESLevItem_DEFINED
#define F4_FORM_REFERENCE_TESLevItem_DEFINED
class TESLevItem : public TESForm {};
#endif

extern TESFile* TESForm_GetFile(TESForm* owner, int index);
extern void TESForm_AddCompileIndex(uint32_t& id, TESFile* file);
extern TESForm* TESForm_GetFormByNumericID(uint32_t id);

bool TESForm_InitItemTT_4(FormReference<TESLevItem>& reference, uint32_t& id, TESForm* owner)
{
    bool resolved = true;
    id = reference.id;
    if (id && owner) {
        TESForm_AddCompileIndex(id, TESForm_GetFile(owner, -1));
        TESForm* form = TESForm_GetFormByNumericID(id);
        reference.form = dynamic_cast<TESLevItem*>(form);
        resolved = reference.form != 0;
    }
    return resolved;
}
}   // namespace f4m_140356880
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_TESLevItem_DEFINED")

// @f4 0x140356d00
// BSTBTreePolicy<SubgraphIdentifier,SubgraphIdentifier,BSTScrapSet<SubgraphIdentifier>::Entry,BSTObjectArenaScrapAlloc,128,0>::InsertEntryAtRoot<BSTBTreePolicy<SubgraphIdentifier,SubgraphIdentifier,BSTS   bstbtree.h:507
namespace f4m_140356d10 {
struct Node {
    char field_00[0x30];
    Node* next;
    char field_38[0x30];
    uint32_t field_68;
};

struct Pool {
    char field_00[0xc];
    uint32_t count;
    Node* root;
    Node* freeList;
};

Node* BSTObjectArenaScrapAlloc_Allocate(Pool* pool, uint32_t size);
bool BSTBTreePolicy_InsertEntry_2(Pool* pool, Node** slot, void* first, void* second, void* third, bool flag);

// Creates the root node from the free list (or a fresh allocation) when absent, then forwards the arguments.
bool BSTBTreePolicy_InsertEntryAtRoot(Pool* pool, void* first, void* second, void* third, bool flag)
{
    if (!pool->root) {
        Node* node = pool->freeList;
        if (node) {
            pool->freeList = node->next;
        } else {
            node = BSTObjectArenaScrapAlloc_Allocate(pool, 0x80);
            pool->count += 6;
        }
        node->field_68 = 0;
        pool->root = node;
        node->next = 0;
    }
    return BSTBTreePolicy_InsertEntry_2(pool, &pool->root, first, second, third, flag);
}
}   // namespace f4m_140356d10

// @f4 0x140356da0
// IsInArray<BSTEventSink<WeaponFiredEvent> *,ArrayEqualFunctor<BSTEventSink<WeaponFiredEvent> *,BSTEventSink<WeaponFiredEvent> *>,BSTArrayHeapAllocator,BSTEventSink<WeaponFiredEvent> *>   bstarrayalg.h:305
namespace f4m_140356db0 {
struct BSTEventSinkWeaponFiredEvent;  // BSTEventSink<WeaponFiredEvent>

// BSTArray<BSTEventSink<WeaponFiredEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWeaponFiredEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<WeaponFiredEvent>*, BSTEventSink<WeaponFiredEvent>*>: tells whether two items are the same.
struct BSTEventSinkWeaponFiredEventEqualFunctor {
    bool operator()(const BSTEventSinkWeaponFiredEvent* a, const BSTEventSinkWeaponFiredEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_f(BSTEventSinkWeaponFiredEventPtrArray& array, BSTEventSinkWeaponFiredEvent*& key, BSTEventSinkWeaponFiredEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkWeaponFiredEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140356db0

// @f4 0x140356e00
// IsInArray<BSTEventSink<WeaponFiredEvent> *,BSTArrayHeapAllocator,BSTEventSink<WeaponFiredEvent> *>   bstarrayalg.h:310
namespace f4m_140356e10 {
struct BSTEventSinkWeaponFiredEvent;  // BSTEventSink<WeaponFiredEvent>

// BSTArray<BSTEventSink<WeaponFiredEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWeaponFiredEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_2(BSTEventSinkWeaponFiredEventPtrArray& array, BSTEventSinkWeaponFiredEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkWeaponFiredEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140356e10

// @f4 0x140356e60
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,enum MELEE_ATTACK_SPEED,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTab   bstscattertable.h:962
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_140356e70 {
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
        for (uint32_t remaining = counts.capacity; remaining--; entry += 16) {
            void*& next = *reinterpret_cast<void**>(entry + 8);
            if (next) {
                destroy(entry, entry + 4);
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
}   // namespace f4m_140356e70
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x140356f20
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,enum MELEE_ATTACK_SPEED,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterT   bstscattertable.h:438
namespace f4m_140356f30 {
struct HashEntry
{
    uint32_t key;
    uint32_t value;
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
extern void BSCRC32_GenerateCRC(uint32_t* result, uint32_t key, uint32_t seed);

inline void Fill(HashEntry* entry, HashEntry* next, const uint32_t* key, const uint32_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint32_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt(HashTable* table, HashEntry* entries, uint32_t hash, const uint32_t* key, const uint32_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, key, value);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, key);
            if (found) {
                found->value = *value;
                inserted = true;
            } else {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Fill(freeEntry, bucket->next, key, value);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Fill(bucket, table->chainEnd, key, value);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace f4m_140356f30

// @f4 0x140357090
// BSTBTreePolicy<SubgraphIdentifier,SubgraphIdentifier,BSTScrapSet<SubgraphIdentifier>::Entry,BSTObjectArenaScrapAlloc,128,0>::SetAtIfNotPresentImpl<BSTBTreePolicy<SubgraphIdentifier,SubgraphIdentifier,   bstbtree.h:280
namespace f4m_1403570a0 {
void BSTBTreePolicy_InsertEntryAtRoot(void* first, void* second, void* third, void* fourth, uint8_t fifth);

void BSTBTreePolicy_SetAtIfNotPresentImpl(void* first, void* second, void* third, void* fourth)
{
    BSTBTreePolicy_InsertEntryAtRoot(first, second, third, fourth, 1);
}
}   // namespace f4m_1403570a0

// @f4 0x1403570b0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,enum MELEE_ATTACK_SPEED,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTab   bstscattertable.h:1058
namespace f4m_1403570c0 {
extern "C" {
void BSCRC32_GenerateCRC(uint32_t* out, uint32_t value, uint32_t seed);
bool BSTScatterTableKernel_SetAt(void* map, void* table, uint32_t hash, uint32_t* key, uint64_t a3, uint64_t a4);
void BSTScatterTableBase_Rehash(void* map);
}

struct Map {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* table;
};

// BSTScatterTableBase_SetAtImpl: insert with retry after growing.
void BSTScatterTableBase_SetAtImpl(Map* map, uint32_t* key, uint64_t a3, uint64_t a4)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    uint32_t h = hash;
    while (!BSTScatterTableKernel_SetAt(map, map->table, h, key, a3, a4)) {
        BSTScatterTableBase_Rehash(map);
    }
}
}   // namespace f4m_1403570c0

// @f4 0x140357de0
// BSScrapArray<NiPoint2>::BSScrapArray<NiPoint2>   bsscraparray.inl:23
namespace f4m_140357df0 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls140357df0 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls140357df0* BSScrapArray_ctor_2();
};

extern void BSTArrayBase_ctor(void*);

Cls140357df0* Cls140357df0::BSScrapArray_ctor_2()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace f4m_140357df0

// @f4 0x140357e10
// BSTArray<BSTEventSink<WeaponFiredEvent> *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<WeaponFiredEvent> *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140357e20 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140357e20

// @f4 0x140357ea0
// BSTArray<NiPoint2,BSScrapArrayAllocator>::BSTArray<NiPoint2,BSScrapArrayAllocator>   bstarray.inl:43
namespace f4m_140357eb0 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls140357eb0 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls140357eb0* BSTArray_ctor_3();
};

extern void BSTArrayBase_ctor(void*);

Cls140357eb0* Cls140357eb0::BSTArray_ctor_3()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace f4m_140357eb0

// @f4 0x140357f10
// BSTEventSource<WeaponFiredEvent>::BSTEventSource<WeaponFiredEvent>   bstevent.h:126
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140357f20 {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

// Initialize the event lock, its three sink lists and the notification state.
EventSourceState* BSTEventSource_ctor(EventSourceState* source)
{
    source->Initialize();
    return source;
}
}   // namespace f4m_140357f20
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140358140
// ConcreteFormFactory<TESObjectWEAP,43>::ConcreteFormFactory<TESObjectWEAP,43>   tesform.h:206
namespace f4m_140358150 {
class TESForm;
class TESObjectWEAP;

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
ConcreteFormFactory<TESObjectWEAP, 43>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    IFormFactory_RegisterFormFactory(43, this);
}
}   // namespace f4m_140358150

// @f4 0x140358390
// BSTArray<BSTEventSink<WeaponFiredEvent> *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<WeaponFiredEvent> *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1403583a0 {
struct BSTEventSinkWeaponFiredEvent;  // BSTEventSink<WeaponFiredEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<WeaponFiredEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWeaponFiredEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkWeaponFiredEventPtrArray::BSTArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_1403583a0

// @f4 0x140358450
// BSTArray<NiPoint2,BSScrapArrayAllocator>::~BSTArray<NiPoint2,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_140358460 {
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
}   // namespace f4m_140358460

// @f4 0x140358580
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,enum MELEE_ATTACK_SPEED,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTab   bstscattertable.h:1024
namespace f4m_140358590 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void BSTScatterTableKernel_NoOpFunctor(void* key, void* val);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void BSTScatterTableBase_dtor(uint8_t* self) {
    uint8_t* table = *reinterpret_cast<uint8_t**>(self + 0x20);
    if (table != nullptr) {
        uint32_t i = *reinterpret_cast<const uint32_t*>(self + 4);
        while (i != 0) {
            --i;
            if (*reinterpret_cast<void* const*>(table + 8) != nullptr) {
                BSTScatterTableKernel_NoOpFunctor(table, table + 4);
                *reinterpret_cast<void**>(table + 8) = nullptr;
            }
            table += 0x10;
        }
        HeapFree(*reinterpret_cast<void**>(self + 0x20));
        *reinterpret_cast<uint64_t*>(self + 4) = 0;
        *reinterpret_cast<void**>(self + 0x20) = nullptr;
        *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
        return;
    }
    *reinterpret_cast<uint64_t*>(self + 4) = 0;
    *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
}
}   // namespace f4m_140358590

// @f4 0x1403586a0
// ConcreteFormFactory<TESObjectWEAP,43>::~ConcreteFormFactory<TESObjectWEAP,43>   tesform.h:207
namespace f4m_1403586b0 {
class TESForm;
class TESObjectWEAP;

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
ConcreteFormFactory<TESObjectWEAP, 43>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(43);
    IFormFactory_dtor(this);
}
}   // namespace f4m_1403586b0

// @f4 0x1403589b0
// TESForm::DefaultFormIDResolver<BGSAimModel>::operator()   tesform.h:1147
namespace f4m_1403589c0 {
// src: RTTI
class BGSAimModel : public TESForm {
};

struct Context;
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Looks the form id up and returns it only if it is a BGSAimModel.
BGSAimModel* TESForm_DefaultFormIDResolver_op_call(Context* context, const uint32_t* formID)
{
    return dynamic_cast<BGSAimModel*>(TESForm_GetFormByNumericID(*formID));
}
}   // namespace f4m_1403589c0

// @f4 0x140358a10
// TESForm::DefaultFormIDResolver<TESAmmo>::operator()   tesform.h:1147
namespace f4m_140358a20 {
// src: RTTI
class TESAmmo : public TESForm {
};

struct Context;
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Looks the form id up and returns it only if it is a TESAmmo.
TESAmmo* TESForm_DefaultFormIDResolver_op_call_3(Context* context, const uint32_t* formID)
{
    return dynamic_cast<TESAmmo*>(TESForm_GetFormByNumericID(*formID));
}
}   // namespace f4m_140358a20

// @f4 0x140358a40
// TESForm::DefaultFormIDResolver<TESLevItem>::operator()   tesform.h:1147
namespace f4m_140358a50 {
// src: RTTI
class TESLevItem : public TESForm {
};

struct Context;
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Looks the form id up and returns it only if it is a TESLevItem.
TESLevItem* TESForm_DefaultFormIDResolver_op_call_4(Context* context, const uint32_t* formID)
{
    return dynamic_cast<TESLevItem*>(TESForm_GetFormByNumericID(*formID));
}
}   // namespace f4m_140358a50

// @f4 0x140358b90
// BSTScatterTableEntry<unsigned int,enum MELEE_ATTACK_SPEED,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_140358ba0 {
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

// BSTScatterTableEntry<uint, MELEE_ATTACK_SPEED>: one slot of the hash table.
struct UintMELEE_ATTACK_SPEEDEntry {
    uint32_t key;
    uint32_t value;
    UintMELEE_ATTACK_SPEEDEntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    UintMELEE_ATTACK_SPEEDEntry* BSTScatterTableEntry_scalar_deleting_destructor(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
UintMELEE_ATTACK_SPEEDEntry* UintMELEE_ATTACK_SPEEDEntry::BSTScatterTableEntry_scalar_deleting_destructor(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().MemoryManager_Deallocate(this, false);
    }
    return this;
}
}   // namespace f4m_140358ba0

// @f4 0x140358c50
// ConcreteFormFactory<TESObjectWEAP,43>::`scalar deleting destructor'
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_140358c60 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class TESObjectWEAP;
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

ConcreteFormFactory<TESObjectWEAP, 43>* ConcreteFormFactory_scalar_deleting_destructor(ConcreteFormFactory<TESObjectWEAP, 43>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESObjectWEAP, 43>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140358c60
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x140358cc0
// ConcreteObjectFormFactory<TESObjectWEAP,43,12,1>::`scalar deleting destructor'
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_140358cd0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class TESObjectWEAP;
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

ConcreteFormFactory<TESObjectWEAP, 43>* ConcreteObjectFormFactory_scalar_deleting_destructor(ConcreteFormFactory<TESObjectWEAP, 43>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESObjectWEAP, 43>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140358cd0
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x140358f60
// BSTArray<BSTEventSink<WeaponFiredEvent> *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140358f70 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_6(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140358f70

// @f4 0x140358fc0
// BSTArray<TESObjectWEAP *,BSScrapArrayAllocator>::Add   bstarray.inl:584
namespace f4m_140358fd0 {
uint32_t BSTArrayBase_AddUninitialized( void* base, void* functor, uint32_t capacity, uint32_t elemSize );

struct BSTArrayBase // src: RTTI
{
    struct IAllocatorFunctor // src: RTTI
    {
        virtual bool Allocate( uint32_t num, uint32_t elemSize ) = 0;
        virtual bool Resize( uint32_t needCapacity, uint32_t copyCount, uint32_t arg3, uint32_t arg4, uint32_t elemSize ) = 0;
    };

    uint32_t size;
};

template <class Allocator>
struct BSTArrayAllocatorFunctor : BSTArrayBase::IAllocatorFunctor // src: RTTI
{
    Allocator* allocator;

    BSTArrayAllocatorFunctor( Allocator* alloc ) : allocator( alloc ) {}
    virtual bool Allocate( uint32_t num, uint32_t elemSize );
    virtual bool Resize( uint32_t needCapacity, uint32_t copyCount, uint32_t arg3, uint32_t arg4, uint32_t elemSize );
};

class BSScrapArrayAllocator // src: RTTI
{
public:
    void* heap;
    void* data;
    uint32_t capacity;
};

template <class T>
struct ScrapArray : BSScrapArrayAllocator // src: reasoned
{
    BSTArrayBase base;

    uint32_t BSTArray_Add_7( const T& item );
};

template <class T>
uint32_t ScrapArray<T>::BSTArray_Add_7( const T& item )
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor( this );
    uint32_t idx = BSTArrayBase_AddUninitialized( &base, &functor, capacity, sizeof( T ) );
    if ( idx != static_cast<uint32_t>( -1 ) )
    {
        T* entries = static_cast<T*>( data );
        new ( &entries[idx] ) T( item );
    }
    return idx;
}

template struct ScrapArray<uint64_t>;
}   // namespace f4m_140358fd0

// @f4 0x140359030
// BSTArray<BSTEventSink<WeaponFiredEvent> *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140359040 {
struct BSTEventSinkWeaponFiredEvent;  // BSTEventSink<WeaponFiredEvent>

// BSTArray<BSTEventSink<WeaponFiredEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWeaponFiredEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkWeaponFiredEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkWeaponFiredEvent*));
}
}   // namespace f4m_140359040

// @f4 0x140359070
// BSTArray<TESObjectWEAP *,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140359080 {
struct TESObjectWEAP;  // TESObjectWEAP
class ScrapHeap;

// BSTArray<TESObjectWEAP*, BSScrapArrayAllocator>
struct TESObjectWEAPPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t TESObjectWEAPPtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(TESObjectWEAP*));
}
}   // namespace f4m_140359080

// @f4 0x140359140
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,enum MELEE_ATTACK_SPEED,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_140359150 {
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
}   // namespace f4m_140359150

// @f4 0x1403592a0
// BSTArray<BSTEventSink<WeaponFiredEvent> *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1403592b0 {
struct BSTEventSinkWeaponFiredEvent;  // BSTEventSink<WeaponFiredEvent>

// BSTArray<BSTEventSink<WeaponFiredEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWeaponFiredEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkWeaponFiredEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1403592b0

// @f4 0x140359360
// BSTArray<NiPoint2,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_140359370 {
struct ScrapBuffer14035 {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t pad14;
    uint32_t size;
};

extern void BSScrapArrayAllocator_Deallocate(ScrapBuffer14035* buffer);

// src: reasoned name (empties the buffer, optionally releasing its storage)
void BSTArray_Clear_2(ScrapBuffer14035* buffer, bool release)
{
    if (buffer->data) {
        if (release)
            BSScrapArrayAllocator_Deallocate(buffer);
        buffer->size = 0;
    }
}
}   // namespace f4m_140359370

// @f4 0x1403593c0
// ConcreteFormFactory<TESObjectWEAP,43>::Create   tesform.h:210
namespace f4m_1403593d0 {
class MemoryManager;
class TESObjectWEAP;
enum class ENUM_FORM_ID : int;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern TESObjectWEAP* TESObjectWEAP_ctor(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<TESObjectWEAP, static_cast<ENUM_FORM_ID>(43)> {
public:
    virtual ~ConcreteFormFactory();
    virtual TESObjectWEAP* DoCreate();
};

// src: RTTI identifies the factory specialization. The modding community names slot 1 DoCreate.
TESObjectWEAP* ConcreteFormFactory<TESObjectWEAP, static_cast<ENUM_FORM_ID>(43)>::DoCreate()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t objectSize = 0x300;
    void* storage = MemoryManager_Allocate(&DAT_1438cc980, objectSize, 0, false);
    if (storage) {
        return TESObjectWEAP_ctor(storage);
    }
    return nullptr;
}
}   // namespace f4m_1403593d0

// @f4 0x140359410
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,enum MELEE_ATTACK_SPEED,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_140359420 {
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
}   // namespace f4m_140359420

// @f4 0x1403595e0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,enum MELEE_ATTACK_SPEED,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTab   bstscattertable.h:1133
namespace f4m_1403595f0 {
extern void BSCRC32_GenerateCRC(uint32_t* outHash, uint32_t key, uint32_t seed);

bool BSTScatterTableBase_GetAtImpl(const void* table, const uint32_t* key, uint32_t* outValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);

    const uint8_t* base = static_cast<const uint8_t*>(table);
    const uint8_t* entries = *reinterpret_cast<const uint8_t* const*>(base + 0x20);
    const uint8_t* found = nullptr;

    if (entries != nullptr) {
        uint32_t capacity = *reinterpret_cast<const uint32_t*>(base + 0x4);
        const uint8_t* entry = entries + (static_cast<size_t>(hash & (capacity - 1)) << 4);
        if (entry != nullptr && *reinterpret_cast<const uint8_t* const*>(entry + 0x8) != nullptr) {
            do {
                if (*reinterpret_cast<const uint32_t*>(entry) == *key) {
                    found = entry;
                    break;
                }
                entry = *reinterpret_cast<const uint8_t* const*>(entry + 0x8);
            } while (entry != nullptr && entry != *reinterpret_cast<const uint8_t* const*>(base + 0x10));
        }
    }

    bool ok = (found != nullptr);
    if (ok) {
        *outValue = *reinterpret_cast<const uint32_t*>(found + 0x4);
    }
    return ok;
}
}   // namespace f4m_1403595f0

// @f4 0x1403597e0
// BGSProjectile::GetExplosionTimer   bgsprojectile.h:192
namespace f4m_1403597f0 {
float BGSProjectile_GetExplosionTimer(const void* self)
{
    return *reinterpret_cast<const float*>(static_cast<const unsigned char*>(self) + 0xe4);
}
}   // namespace f4m_1403597f0

// @f4 0x140359870
// ConcreteFormFactory<TESObjectWEAP,43>::GetFormID   tesform.h:219
namespace f4m_140359880 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: TESObjectWEAP factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetTESObjectWEAPFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x2b);
}
}   // namespace f4m_140359880

// @f4 0x140359880
// ConcreteFormFactory<TESObjectWEAP,43>::GetFormName   tesform.h:215
namespace f4m_140359890 {
class TESObjectWEAP;

enum class ENUM_FORM_ID : int;

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<TESObjectWEAP, static_cast<ENUM_FORM_ID>(43)> {
public:
    virtual const char* ConcreteFormFactory_GetFormName() const;

private:
    const char* name;
};

const char* ConcreteFormFactory<TESObjectWEAP, static_cast<ENUM_FORM_ID>(43)>::ConcreteFormFactory_GetFormName() const
{
    return name;
}
}   // namespace f4m_140359890

// @f4 0x1403598d0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,enum MELEE_ATTACK_SPEED,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterT   bstscattertable.h:236
namespace f4m_1403598e0 {
struct HashEntry_1403598e0
{
    uint64_t value;     // 00
    HashEntry_1403598e0* next;    // 08
};

struct HashTable_1403598e0
{
    uint32_t unk00;       // 00
    uint32_t capacity;    // 04
    uint32_t freeCount;   // 08
    uint32_t freeOffset;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
HashEntry_1403598e0* BSTScatterTableKernel_GetNewEntry(HashTable_1403598e0* table, HashEntry_1403598e0* entries)
{
    HashEntry_1403598e0* result = 0;
    if (table->freeCount != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeOffset = (table->freeOffset - 1) & mask;
            HashEntry_1403598e0* entry = &entries[table->freeOffset];
            if (entry->next == 0) {
                result = entry;
            }
        } while (result == 0);
        --table->freeCount;
    }
    return result;
}
}   // namespace f4m_1403598e0

// @f4 0x140359920
// ConcreteObjectFormFactory<TESObjectWEAP,43,12,1>::GetObjectCategory   tesform.h:235
namespace f4m_140359930 {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: TESObjectWEAP factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetTESObjectWEAPFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x1);
}
}   // namespace f4m_140359930

// @f4 0x140359930
// ConcreteObjectFormFactory<TESObjectWEAP,43,12,1>::GetObjectName   tesform.h:233
namespace f4m_140359940 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_140359940

// @f4 0x140359940
// ConcreteObjectFormFactory<TESObjectWEAP,43,12,1>::GetObjectType   tesform.h:234
namespace f4m_140359950 {
class IFormFactory;
enum class OBJECT_TYPE;

// src: TESObjectWEAP factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_TYPE GetTESObjectWEAPFactoryObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(0xc);
}
}   // namespace f4m_140359950

// @f4 0x1403599d0
// TESObjectWEAP::GetPreventUseInNormalCombat   tesobjectweap.h:899
namespace f4m_1403599e0 {
// An object with packed flags at +0x2a8.  src: reasoned name
struct Flags {
    char unknown000[0x2a8];
    uint32_t bits;

    uint32_t TESObjectWEAP_GetPreventUseInNormalCombat() const;
};

// The 1-bit field at bit 6.
uint32_t Flags::TESObjectWEAP_GetPreventUseInNormalCombat() const
{
    return (bits >> 6) & 1;
}
}   // namespace f4m_1403599e0

// @f4 0x14035a0c0
// BSTArray<BSTEventSink<WeaponFiredEvent> *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_14035a0d0 {
// BSTArray<char*, BSTArrayHeapAllocator>
struct CharPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTArray_MoveItems(CharPtrArray* array, uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    array->MoveItems(array->data, destIndex, srcIndex, count, sizeof(char*));
}
}   // namespace f4m_14035a0d0

// @f4 0x14035a0f0
// BSTBTreePolicy<SubgraphIdentifier,SubgraphIdentifier,BSTScrapSet<SubgraphIdentifier>::Entry,BSTObjectArenaScrapAlloc,128,0>::MoveToNode   bstbtree.h:952
namespace f4m_14035a100 {
// Copies a run of elements to the destination, then the matching run seven elements further on.
void BSTBTreePolicy_MoveToNode(uint64_t* destination, uint32_t destinationIndex, const uint64_t* source, uint32_t sourceIndex, uint32_t count)
{
    if (count != 0) {
        size_t bytes = count * sizeof(uint64_t);
        size_t to = destinationIndex;
        size_t from = sourceIndex;
        memcpy_s(&destination[to], bytes, &source[from], bytes);
        memcpy_s(&destination[to + 7], bytes, &source[from + 7], bytes);
    }
}
}   // namespace f4m_14035a100

// @f4 0x14035a170
// BSTBTreePolicy<SubgraphIdentifier,SubgraphIdentifier,BSTScrapSet<SubgraphIdentifier>::Entry,BSTObjectArenaScrapAlloc,128,0>::NewNode   bstbtree.h:1100
namespace f4m_14035a180 {
// A pooled 0x80-byte node.
struct PoolNode
{
    uint8_t unk00[0x30];
    PoolNode* next;   // 0x30
    uint8_t unk38[0x30];
    uint32_t count;   // 0x68
    uint8_t unk6c[0x14];
};

// Node pool: fresh nodes come from the block allocator, released ones are kept on a free list.
struct NodePool
{
    uint8_t unk00[0xc];
    uint32_t allocatedUnits;  // 0x0c
    uint8_t unk10[0x8];
    PoolNode* freeList;       // 0x18

    PoolNode* BSTBTreePolicy_NewNode();
};

PoolNode* BSTObjectArenaScrapAlloc_Allocate(NodePool* pool, size_t size);

// Takes a node from the free list (or allocates one) and resets its link and count.
PoolNode* NodePool::BSTBTreePolicy_NewNode()
{
    PoolNode* node = freeList;
    if (node)
    {
        freeList = node->next;
    }
    else
    {
        node = BSTObjectArenaScrapAlloc_Allocate(this, sizeof(PoolNode));
        allocatedUnits += 6;
    }
    node->next = 0;
    node->count = 0;
    return node;
}
}   // namespace f4m_14035a180

// @f4 0x14035a1c0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,enum MELEE_ATTACK_SPEED,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterT   bstscattertable.h:148
namespace f4m_14035a1d0 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor()
{
}
}   // namespace f4m_14035a1d0

// @f4 0x14035a1d0
// BSTEventSource<WeaponFiredEvent>::Notify   bstevent.h:207
namespace f4m_14035a1e0 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown14035a1e0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown14035a1e0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent14035a1e0;
class Unknown14035a1e0;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink14035a1e0 {
public:
    virtual ~UnknownSink14035a1e0();
    virtual int ProcessEvent(const UnknownEvent14035a1e0* event, Unknown14035a1e0* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown14035a1e0 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink14035a1e0*> sinks;
    BSTArray<UnknownSink14035a1e0*> pendingRegisters;
    BSTArray<UnknownSink14035a1e0*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify(const UnknownEvent14035a1e0* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown14035a1e0::BSTEventSource_Notify(const UnknownEvent14035a1e0* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_14035a1e0

// @f4 0x14035a8f0
// BSTEventSource<WeaponFiredEvent>::RegisterSink   bstevent.h:131
namespace f4m_14035a900 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_RegisterSink(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace f4m_14035a900

// @f4 0x14035aaa0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,enum MELEE_ATTACK_SPEED,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTab   bstscattertable.h:916
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_14035aab0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt_2(unsigned char* table, void* entries, uint32_t hash, const void* item);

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

void BSTScatterTableBase_Rehash(unsigned char* table)
{
    typedef ScatterGrowSlot<uint32_t, 8> Slot;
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
                BSCRC32_GenerateCRC(&hash, slot->key, 0);
                BSTScatterTableKernel_SetAt_2(table, entries, hash, slot->item);
            }
        }
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_14035aab0
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x14035ac00
// BSTHashMapBase<BSTHashMapTraits<unsigned int,enum MELEE_ATTACK_SPEED,BSTDefaultScatterTable<unsigned int,enum MELEE_ATTACK_SPEED> > >::RemoveAt   bsthashmap.h:228
namespace f4m_14035ac10 {
// BSTHashMapBase_RemoveAt: hashes a 32-bit key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);

struct Table_14035ac10
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* const& a_value);
};

struct Owner_14035ac10
{
	void*           vtbl;   // 00
	Table_14035ac10 table;  // 08

	void BSTHashMapBase_RemoveAt(const uint32_t& a_key, void* a_value);
};
void Owner_14035ac10::BSTHashMapBase_RemoveAt(const uint32_t& a_key, void* a_value)
{
	Table_14035ac10* t = &table;
	uint32_t hash;
	BSCRC32_GenerateCRC(&hash, a_key, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt(t->entries, hash, a_key, value);
}
}   // namespace f4m_14035ac10

// @f4 0x14035ac60
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,enum MELEE_ATTACK_SPEED,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterT   bstscattertable.h:681
namespace f4m_14035ac70 {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct Value {
    void* data;
};

void BSTScatterTableKernel_ConditionalRemoveAt(Arg* a, Arg* b, Arg* c, Arg* d, Value* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void BSTScatterTableKernel_RemoveAt(Arg* a, Arg* b, Arg* c, Arg* d, void* data)
{
    Value value;
    value.data = data;
    BSTScatterTableKernel_ConditionalRemoveAt(a, b, c, d, &value);
}
}   // namespace f4m_14035ac70

// @f4 0x14035ac90
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,enum MELEE_ATTACK_SPEED,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTab   bstscattertable.h:1150
namespace f4m_14035aca0 {
// BSTScatterTableBase_RemoveAtImpl: hashes a 32-bit key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);  // hashes a 32-bit key

struct Table_14035aca0
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* const& a_value);
	void BSTScatterTableBase_RemoveAtImpl(const uint32_t& a_key, void* a_value);
};

void Table_14035aca0::BSTScatterTableBase_RemoveAtImpl(const uint32_t& a_key, void* a_value)
{
	Table_14035aca0* t = this;
	uint32_t hash;
	BSCRC32_GenerateCRC(&hash, a_key, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt(t->entries, hash, a_key, value);
}
}   // namespace f4m_14035aca0

// @f4 0x14035acf0
// BSTArray<BSTEventSink<WeaponFiredEvent> *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_14035ad00 {
struct BSTEventSinkWeaponFiredEvent;  // BSTEventSink<WeaponFiredEvent>

// BSTArray<BSTEventSink<WeaponFiredEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWeaponFiredEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_RemoveFast(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void BSTEventSinkWeaponFiredEventPtrArray::BSTArray_RemoveFast(uint32_t index, uint32_t count)
{
    uint32_t remaining = size - index - count;
    uint32_t moveCount = remaining < count ? remaining : count;
    MoveItems(data, index, size - moveCount, moveCount, sizeof(BSTEventSinkWeaponFiredEvent*));
    size -= count;
}
}   // namespace f4m_14035ad00

// @f4 0x14035b090
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,enum MELEE_ATTACK_SPEED,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTab   bstscattertable.h:1077
namespace f4m_14035b0a0 {
// A hash map whose entry table sits at +0x20.
struct HashMap_14035b0a0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_14035b0a0* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash(HashMap_14035b0a0* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_2(HashMap_14035b0a0* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash(map);
    }
}
}   // namespace f4m_14035b0a0

// @f4 0x14035b230
// BSTArray<NiPoint2,BSScrapArrayAllocator>::SetSize   bstarray.inl:380
namespace f4m_14035b240 {
struct NiPoint2;  // NiPoint2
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

// BSTArray<NiPoint2, BSScrapArrayAllocator>
struct NiPoint2ArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool NiPoint2ArrayScrap::SetSize(uint32_t newSize)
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
            result = BSScrapArrayAllocator_Allocate(this, newSize, 8  /* sizeof(NiPoint2) */);
        } else {
            result = BSScrapArrayAllocator_Reallocate(this, newSize, size, 0, 0, 8  /* sizeof(NiPoint2) */);
        }
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace f4m_14035b240

// @f4 0x14035b320
// BSTBTreePolicy<SubgraphIdentifier,SubgraphIdentifier,BSTScrapSet<SubgraphIdentifier>::Entry,BSTObjectArenaScrapAlloc,128,0>::ShiftRight   bstbtree.h:883
namespace f4m_14035b330 {
// Shifts the slots above index up by one in both 64-bit arrays.
void BSTBTreePolicy_ShiftRight(uint64_t* items, uint32_t index, uint32_t last)
{
    uint32_t count = last - index;
    if (count == 0)
        return;

    memmove_s(items + index + 1, count * sizeof(uint64_t), items + index, count * sizeof(uint64_t));
    memmove_s(items + index + 8, count * sizeof(uint64_t), items + index + 7, count * sizeof(uint64_t));
}
}   // namespace f4m_14035b330

// @f4 0x14035b3c0
// BSTEventSource<WeaponFiredEvent>::UnregisterSink   bstevent.h:166
namespace f4m_14035b3d0 {
struct ListedObject;

// A BSTArray<ListedObject*> laid out as the engine's arrays are.
struct ListedObjectArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A lock-guarded set of object lists.
struct ObjectLists {
    BSSpinLock lock;
    ListedObjectArray activeObjects;
    ListedObjectArray pendingObjects;
    ListedObjectArray deferredObjects;
    uint8_t deferring;
};

void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast(ListedObjectArray* array, uint32_t index, uint32_t count);

void BSTEventSource_UnregisterSink(ObjectLists* lists, ListedObject* object)
{
    if (!object) {
        return;
    }
    BSSpinLock_Lock(&lists->lock, NULL);

    uint32_t index = 0xFFFFFFFF;
    if (lists->deferring > 0) {
        ListedObjectArray& deferred = lists->deferredObjects;
        for (uint32_t i = 0; i < deferred.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(deferred.allocator.data)[i] == object) {
                index = i;
            }
        }
        if (index == 0xFFFFFFFF) {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&deferred.allocator);
            uint32_t slot = deferred.base.AddUninitialized(functor, deferred.allocator.capacity, sizeof(ListedObject*));
            if (slot != 0xFFFFFFFF) {
                ListedObject** entry = &static_cast<ListedObject**>(deferred.allocator.data)[slot];
                if (entry) {
                    *entry = object;
                }
            }
        }
    } else {
        ListedObjectArray& active = lists->activeObjects;
        for (uint32_t i = 0; i < active.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(active.allocator.data)[i] == object) {
                index = i;
            }
        }
        if (index != 0xFFFFFFFF) {
            BSTArray_RemoveFast(&active, index, 1);
        }
    }

    ListedObjectArray& pending = lists->pendingObjects;
    uint32_t pendingIndex = 0xFFFFFFFF;
    for (int j = 0; static_cast<uint32_t>(j) < pending.base.size && pendingIndex == 0xFFFFFFFF; ++j) {
        if (static_cast<ListedObject**>(pending.allocator.data)[j] == object) {
            pendingIndex = j;
        }
    }
    if (pendingIndex != 0xFFFFFFFF) {
        uint32_t count = 1;
        uint32_t tail = pending.base.size - pendingIndex - 1;
        if (tail < count) {
            count = tail;
        }
        pending.base.MoveItems(pending.allocator.data, pendingIndex, pending.base.size - count, count, sizeof(ListedObject*));
        --pending.base.size;
    }

    uint32_t lockCount = lists->lock.lockCount;
    if (lockCount - 1 == 0) {
        lists->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lists->lock.lockCount, 0, lockCount);
    } else {
        _InterlockedDecrement((long*)&lists->lock.lockCount);
    }
}
}   // namespace f4m_14035b3d0

// @f4 0x1429c6680
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_1429c6690 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor_2(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor_2(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_1429c6690
