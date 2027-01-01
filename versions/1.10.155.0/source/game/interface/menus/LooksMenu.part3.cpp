#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include <new>
#include "MemoryManager.h"
#include "NiPoint3.h"
#include <stdint.h>
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSHandleRefObject.h"
#include "NiPointer.h"

// @f4 0x140b3bb00
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::<lambda_3917b636d00e7b1a4c4f23c1c804481b>   bsqueuedresourcecollection.h:216
namespace f4m_140b3bb10 {
// mov eax, dword ptr [rdx]. // src: reasoned name

void* lambda_3917b636_ctor(void* self, void* a2, void* a3, void* a4)
{
    *(int*)((char*)self + 0) = *(int*)((char*)a2 + 0);
    return self;
}
}   // namespace f4m_140b3bb10

// @f4 0x140b43300
// BSCRC32::CRC<enum BGSHeadPart::HeadPartType>   bscrc32.h:107
namespace f4m_140b43310 {
// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC(Handle* handle, uint32_t id, int flags);

// The handle for the id.
uint32_t BSCRC32_CRC(const uint32_t* id, int flags)
{
    Handle handle;
    BSCRC32_GenerateCRC(&handle, *id, flags);
    return handle.value;
}
}   // namespace f4m_140b43310

// @f4 0x140b43320
// BSCRC32::CRC<enum BGSHeadPart::HeadPartType>   bscrc32.h:88
namespace f4m_140b43330 {
void BSCRC32_GenerateCRC(int* apOut, int aiA, int aiB);

int BSCRC32_CRC_2(int* apThis, int aiValue, void* apUnused)
{
	int iResult;
	BSCRC32_GenerateCRC(&iResult, *apThis, aiValue);
	return iResult;
}
}   // namespace f4m_140b43330

// @f4 0x140b43440
// Find<BSTEventSink<ChargenCharacterUpdateEvent> *,ArrayEqualFunctor<BSTEventSink<ChargenCharacterUpdateEvent> *,BSTEventSink<ChargenCharacterUpdateEvent> *>,BSTArrayHeapAllocator,BSTEventSink<ChargenCh   bstarrayalg.h:197
namespace f4m_140b43450 {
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
}   // namespace f4m_140b43450

// @f4 0x140b43490
// Find<BSTEventSink<ChargenCharacterUpdateEvent> *,BSTArrayHeapAllocator,BSTEventSink<ChargenCharacterUpdateEvent> *>   bstarrayalg.h:220
namespace f4m_140b434a0 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_2(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140b434a0

// @f4 0x140b434e0
// Find<BSTEventSink<LooksMenuEvent> *,ArrayEqualFunctor<BSTEventSink<LooksMenuEvent> *,BSTEventSink<LooksMenuEvent> *>,BSTArrayHeapAllocator,BSTEventSink<LooksMenuEvent> *>   bstarrayalg.h:197
namespace f4m_140b434f0 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_3(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140b434f0

// @f4 0x140b43530
// Find<BSTEventSink<LooksMenuEvent> *,BSTArrayHeapAllocator,BSTEventSink<LooksMenuEvent> *>   bstarrayalg.h:220
namespace f4m_140b43540 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_4(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140b43540

// @f4 0x140b435a0
// BSTScatterTableBase<BSTScatterTableTraits<enum BGSHeadPart::HeadPartType,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<enum BGSHeadPart::HeadPartType>,BSTScatterTableHe   bstscattertable.h:1505
namespace f4m_140b435b0 {
// One pending record: a key, a value and the link that marks it as live.  src: reasoned name
struct PendingEntry {
    uint32_t key;    // 0x00
    uint32_t value;  // 0x04
    void* link;      // 0x08
};

// The list of pending records.  src: reasoned name
struct PendingList {
    uint32_t unknown00;              // 0x00
    uint32_t count;                  // 0x04
    unsigned char unknown08[0x18];   // 0x08
    PendingEntry* entries;           // 0x20
};

// The bucket array of the table the records are inserted into.  src: reasoned name
struct EntryTable {
    unsigned char unknown00[0x20];  // 0x00
    void* buckets;                  // 0x20
};

// The result slot of the hash routine and the padding that follows it.  src: reasoned name
struct HashSlot {
    volatile uint32_t value;  // 0x00, written by the hash routine
    uint32_t padding;         // 0x04
};

extern "C" void BSCRC32_GenerateCRC(uint32_t* result, uint32_t key, uint32_t seed);
extern "C" char BSTScatterTableKernel_SetAt(EntryTable* table, void* buckets, uint32_t hash, const PendingEntry* entry,
                             const uint32_t* value, const uint32_t* extra);
extern "C" void BSTScatterTableBase_Rehash(EntryTable* table);

// True while p is inside the range and its record has no link yet.  src: reasoned name
inline bool Skip(PendingEntry* p, const PendingEntry* end)
{
    return p < end && p->link == 0;
}

// Inserts every live record of the pending list into the entry table, growing the
// table and retrying when the insert cannot complete.
// src: reasoned name
void InsertPendingEntries(PendingList* list, void** holder)
{
    PendingEntry* it = 0;
    PendingEntry* end1 = 0;
    if (list->entries) {
        it = list->entries;
        end1 = it + list->count;
        while (Skip(it, end1))
            ++it;
    }

    PendingEntry* end2 = 0;
    if (list->entries)
        end2 = list->entries + list->count;

    for (; it != end2; ) {
        EntryTable* table = (EntryTable*)((char*)*holder + 8);
        uint32_t* value = &it->value;
        HashSlot hash;
        uint32_t extra;
        BSCRC32_GenerateCRC((uint32_t*)&hash.value, it->key, 0);
        uint32_t h = hash.value;
        while (!BSTScatterTableKernel_SetAt(table, table->buckets, h, it, value, &extra))
            BSTScatterTableBase_Rehash(table);
        do {
            ++it;
        } while (it < end1 && it->link == 0);
    }
}
}   // namespace f4m_140b435b0

// @f4 0x140b43760
// IsInArray<BSTEventSink<ChargenCharacterUpdateEvent> *,ArrayEqualFunctor<BSTEventSink<ChargenCharacterUpdateEvent> *,BSTEventSink<ChargenCharacterUpdateEvent> *>,BSTArrayHeapAllocator,BSTEventSink<Char   bstarrayalg.h:305
namespace f4m_140b43770 {
// Private type for IsInArray_f (shared headers do not define it yet — Q5 debt).
struct PointerArray {
    void** items;              // 0x000
    char pad0008[8];
    unsigned int count;        // 0x010
};

// True when one of the array's entries equals the referenced candidate;
// reports the first index in found.
bool IsInArray_f(PointerArray* self, void* const* candidate)
{
    int found = -1;

    for (unsigned int i = 0; i < self->count; ++i) {
        if (found != -1) {
            break;
        }
        if (self->items[i] == *candidate) {
            found = i;
        }
    }

    return found != -1;
}
}   // namespace f4m_140b43770

// @f4 0x140b437c0
// IsInArray<BSTEventSink<ChargenCharacterUpdateEvent> *,BSTArrayHeapAllocator,BSTEventSink<ChargenCharacterUpdateEvent> *>   bstarrayalg.h:310
namespace f4m_140b437d0 {
struct BSTEventSinkChargenCharacterUpdateEvent;  // BSTEventSink<ChargenCharacterUpdateEvent>

// BSTArray<BSTEventSink<ChargenCharacterUpdateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkChargenCharacterUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkChargenCharacterUpdateEventPtrArray& array, BSTEventSinkChargenCharacterUpdateEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkChargenCharacterUpdateEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140b437d0

// @f4 0x140b43820
// IsInArray<BSTEventSink<LooksMenuEvent> *,ArrayEqualFunctor<BSTEventSink<LooksMenuEvent> *,BSTEventSink<LooksMenuEvent> *>,BSTArrayHeapAllocator,BSTEventSink<LooksMenuEvent> *>   bstarrayalg.h:305
namespace f4m_140b43830 {
struct BSTEventSinkLooksMenuEvent;  // BSTEventSink<LooksMenuEvent>

// BSTArray<BSTEventSink<LooksMenuEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkLooksMenuEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<LooksMenuEvent>*, BSTEventSink<LooksMenuEvent>*>: tells whether two items are the same.
struct BSTEventSinkLooksMenuEventEqualFunctor {
    bool operator()(const BSTEventSinkLooksMenuEvent* a, const BSTEventSinkLooksMenuEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkLooksMenuEventPtrArray& array, BSTEventSinkLooksMenuEvent*& key, BSTEventSinkLooksMenuEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkLooksMenuEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140b43830

// @f4 0x140b43880
// IsInArray<BSTEventSink<LooksMenuEvent> *,BSTArrayHeapAllocator,BSTEventSink<LooksMenuEvent> *>   bstarrayalg.h:310
namespace f4m_140b43890 {
// A container whose element storage is a flat array of pointers.  The layout is stand-in:
// data at offset 0, count at offset 0x10.
struct PointerArray {
    void** data;      // 0x00
    uint64_t unk08;   // 0x08
    uint32_t count;   // 0x10
};

// Returns whether the array contains the pointer value pointed to by key.
bool IsInArray_2(PointerArray* self, void** key) {
    uint32_t found = (uint32_t)-1;
    for (uint32_t i = 0; i < self->count && found == (uint32_t)-1; ++i) {
        if (self->data[i] == *key) {
            found = i;
        }
    }
    return found != (uint32_t)-1;
}
}   // namespace f4m_140b43890

// @f4 0x140b438e0
// BSTScatterTableBase<BSTScatterTableTraits<enum BGSHeadPart::HeadPartType,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<enum BGSHeadPart::HeadPartType>,BSTScatterTableHe   bstscattertable.h:962
namespace f4m_140b438f0 {
extern "C" void MemoryManager_UpdateInitState(void *pool, int *state);
extern "C" void MemoryManager_Deallocate(void *pool, void *block, unsigned int mode);
extern "C" int DAT_1438cce00;
extern "C" unsigned char DAT_1438cc980[8];

struct NodeStub
{
    unsigned int unk00;
    unsigned int field4;
    void *field8;
};

struct OwnerStub
{
    unsigned int unk00;
    unsigned int count;
    unsigned int field8;
    unsigned int fieldC;
    void *unk10;
    void *unk18;
    NodeStub *list;

    void BSTScatterTableBase_KillTable(void (*callback)(NodeStub *, unsigned int *), unsigned char freeFlag);
};

// src: reasoned name - runs a callback over each list node, optionally frees the block, and resets the counts.
void OwnerStub::BSTScatterTableBase_KillTable(void (*callback)(NodeStub *, unsigned int *), unsigned char freeFlag)
{
    NodeStub *node = this->list;

    if (node != 0) {
        unsigned int count = this->count;
        while (count != 0) {
            --count;
            if (node->field8 != 0) {
                callback(node, &node->field4);
                node->field8 = 0;
            }
            ++node;
        }

        if (freeFlag) {
            void *block = this->list;
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, block, 0);
            this->count = 0;
            this->list = 0;
        }
    } else {
        this->count = 0;
    }

    unsigned int c = this->count;
    this->field8 = c;
    this->fieldC = c;
}
}   // namespace f4m_140b438f0

// @f4 0x140b439d0
// BSTScatterTableKernel<BSTScatterTableTraits<enum BGSHeadPart::HeadPartType,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<enum BGSHeadPart::HeadPartType>,BSTScatterTable   bstscattertable.h:438
namespace f4m_140b439e0 {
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
}   // namespace f4m_140b439e0

// @f4 0x140b43b40
// BSTScatterTableBase<BSTScatterTableTraits<enum BGSHeadPart::HeadPartType,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<enum BGSHeadPart::HeadPartType>,BSTScatterTableHe   bstscattertable.h:1058
namespace f4m_140b43b50 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash(object);
}
}   // namespace f4m_140b43b50

// @f4 0x140b43cb0
// BSGFxObject::make_unique_ptr<BSGFxShaderFXTarget,Scaleform::GFx::Value,char const [46]>   bsgfxobject.h:91
namespace f4m_140b43cc0 {
struct Object {
    virtual void* Destroy(uint32_t flags);
};

struct Holder {
    Object* object;

    Holder(Object* value) : object(value) {}

    void Replace(const Holder& other)
    {
        if (this != &other) {
            if (other.object != object) {
                if (object)
                    object->Destroy(1);
                object = other.object;
            }
        } else if (other.object) {
            other.object->Destroy(1);
        }
    }
};

extern char DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool flag);
Object* BSGFxShaderFXTarget_ctor(void* memory, void* first, void* second);

// Replaces the owned object of a holder with a newly created one.
void BSGFxObject_make_unique_ptr(Holder* target, void* first, void* second)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = MemoryManager_Allocate(&DAT_1438cc980, 0xb0, 0, false);
    target->Replace(Holder(memory ? BSGFxShaderFXTarget_ctor(memory, first, second) : 0));
}
}   // namespace f4m_140b43cc0

// @f4 0x140b43d70
// BSTArray<unsigned char,BSTArrayHeapAllocator>::BSTArray<unsigned char,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140b43d80 {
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
}   // namespace f4m_140b43d80

// @f4 0x140b440d0
// BSTArray<unsigned char,BSTArrayHeapAllocator>::~BSTArray<unsigned char,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140b440e0 {
struct Uchar;  // uchar
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<uchar, BSTArrayHeapAllocator>
struct UcharArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void UcharArray::BSTArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140b440e0

// @f4 0x140b44180
// BSTScatterTableBase<BSTScatterTableTraits<enum BGSHeadPart::HeadPartType,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<enum BGSHeadPart::HeadPartType>,BSTScatterTableHe   bstscattertable.h:1024
namespace f4m_140b44190 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* status);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

struct StringEntry
{
    uint32_t hash;
    uint32_t handle;
    const char* text;
};

void BSTScatterTableKernel_NoOpFunctor(StringEntry* entry, uint32_t* handle);

inline void FreeStringEntries(StringEntry* entries)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, entries, false);
}

struct StringTable
{
    uint32_t policy;
    uint32_t capacity;
    uint32_t size;
    uint32_t freeCount;
    void* allocatorContext;
    void* endOfChain;
    StringEntry* entries;

    void BSTScatterTableBase_dtor();
};

void StringTable::BSTScatterTableBase_dtor()
{
    StringEntry* entry = entries;
    if (entry)
    {
        uint32_t remaining = capacity;
        while (remaining)
        {
            --remaining;
            if (entry->text)
            {
                BSTScatterTableKernel_NoOpFunctor(entry, &entry->handle);
                entry->text = 0;
            }
            ++entry;
        }
        FreeStringEntries(entries);
        capacity = 0;
        size = 0;
        entries = 0;
        freeCount = 0;
    }
    else
    {
        capacity = 0;
        size = 0;
        freeCount = 0;
    }
}
}   // namespace f4m_140b44190

// @f4 0x140b44410
// BSTHashMapBase<BSTHashMapTraits<enum BGSHeadPart::HeadPartType,unsigned int,BSTDefaultScatterTable<enum BGSHeadPart::HeadPartType,unsigned int> > >::CopyKV<BSTHashMapTraits<enum BGSHeadPart::HeadPartT   bsthashmap.h:435
namespace f4m_140b44420 {
void BSTScatterTableBase_SetAtImpl_2(void*);

int BSTHashMapBase_CopyKV_op_call(void* apArg1)
{
    void* v1 = *(void**)apArg1;
    v1 = (void*)((uintptr_t)v1 + 8);
    BSTScatterTableBase_SetAtImpl_2(v1);
    return 1;
}
}   // namespace f4m_140b44420

// @f4 0x140b44530
// BSTEventSink<ChargenCharacterUpdateEvent>::`scalar deleting destructor'
namespace f4m_140b44540 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

struct ChargenCharacterUpdateEvent;

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UChargenCharacterUpdateEvent@@@@)
template <>
class BSTEventSink<ChargenCharacterUpdateEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<ChargenCharacterUpdateEvent>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<ChargenCharacterUpdateEvent>* object, unsigned int flags)
{
    object->BSTEventSink<ChargenCharacterUpdateEvent>::~BSTEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140b44540

// @f4 0x140b44580
// BSTScatterTableEntry<enum BGSHeadPart::HeadPartType,unsigned int,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_140b44590 {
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
    self[1] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140b44590

// @f4 0x140b44890
// BSTArray<BSTEventSink<ChargenCharacterUpdateEvent> *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140b448a0 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_3(PointerArray* array, void* const& item) {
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
}   // namespace f4m_140b448a0

// @f4 0x140b448f0
// BSTArray<BSTEventSink<LooksMenuEvent> *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140b44900 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_4(PointerArray* array, void* const& item) {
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
}   // namespace f4m_140b44900

// @f4 0x140b44950
// BSTArray<BSTEventSink<ChargenCharacterUpdateEvent> *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140b44960 {
struct BSTEventSinkChargenCharacterUpdateEvent;  // BSTEventSink<ChargenCharacterUpdateEvent>

// BSTArray<BSTEventSink<ChargenCharacterUpdateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkChargenCharacterUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkChargenCharacterUpdateEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkChargenCharacterUpdateEvent*));
}
}   // namespace f4m_140b44960

// @f4 0x140b44990
// BSTArray<BSTEventSink<LooksMenuEvent> *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140b449a0 {
struct BSTEventSinkLooksMenuEvent;  // BSTEventSink<LooksMenuEvent>

// BSTArray<BSTEventSink<LooksMenuEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkLooksMenuEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkLooksMenuEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkLooksMenuEvent*));
}
}   // namespace f4m_140b449a0

// @f4 0x140b449d0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<enum BGSHeadPart::HeadPartType,unsigned int,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_140b449e0 {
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

    const size_t elementSize = 16;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_140b449e0

// @f4 0x140b44ae0
// BSTArray<unsigned char,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140b44af0 {
struct Uchar;  // uchar

// BSTArray<uchar, BSTArrayHeapAllocator>
struct UcharArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void UcharArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140b44af0

// @f4 0x140b44b10
// BSTArray<BSTEventSink<LooksMenuEvent> *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140b44b20 {
struct BSTEventSinkLooksMenuEvent;  // BSTEventSink<LooksMenuEvent>

// BSTArray<BSTEventSink<LooksMenuEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkLooksMenuEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkLooksMenuEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140b44b20

// @f4 0x140b44c40
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<enum BGSHeadPart::HeadPartType,unsigned int,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_140b44c50 {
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
}   // namespace f4m_140b44c50

// @f4 0x140b44c90
// BSTArray<unsigned char,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140b44ca0 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems()
{
}
}   // namespace f4m_140b44ca0

// @f4 0x140b44ca0
// BSTArray<BSTEventSink<ChargenCharacterUpdateEvent> *,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140b44cb0 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_2()
{
}
}   // namespace f4m_140b44cb0

// @f4 0x140b44cb0
// BSTArray<BSTEventSink<LooksMenuEvent> *,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140b44cc0 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_3()
{
}
}   // namespace f4m_140b44cc0

// @f4 0x140b44cc0
// BSTScatterTableBase<BSTScatterTableTraits<enum BGSHeadPart::HeadPartType,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<enum BGSHeadPart::HeadPartType>,BSTScatterTableHe   bstscattertable.h:1340
namespace f4m_140b44cd0 {
struct SourceContainer
{
    uint8_t unk00[0x20];
    uint64_t data_ptr;
};

struct ResultStruct
{
    uint64_t field_0x00;
    uint64_t field_0x08;
};

extern "C" ResultStruct* BSTScatterTableBase_EndImpl(SourceContainer* self, ResultStruct* out_result)
{
    uint64_t base_ptr = self->data_ptr;

    if (base_ptr != 0)
    {
        uint32_t count = *(uint32_t*)&self->unk00[0x04];
        uint64_t offset = static_cast<uint64_t>(count) << 4;
        uint64_t element_ptr = base_ptr + offset;

        out_result->field_0x00 = element_ptr;
        out_result->field_0x08 = element_ptr;
        return out_result;
    }

    out_result->field_0x00 = 0;
    out_result->field_0x08 = 0;
    return out_result;
}
}   // namespace f4m_140b44cd0

// @f4 0x140b44cf0
// BGSChargenUtils::GetHairColor   chargenutils.h:137
namespace f4m_140b44d00 {
// BGSChargenUtils_GetHairColor: entry a_index of the pointer array at +0x78, or null when a_index is not below the count at +0x88.
// src: reasoned (name unknown)
struct Object_140b44d00 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    void**   data;  // 78
    uint32_t capacity;  // 80
    uint32_t unk84;  // 84
    uint32_t count;  // 88

    void* BGSChargenUtils_GetHairColor(uint32_t a_index);
};

void* Object_140b44d00::BGSChargenUtils_GetHairColor(uint32_t a_index)
{
    return a_index < count ? data[a_index] : 0;
}
}   // namespace f4m_140b44d00

// @f4 0x140b44d10
// BGSChargenUtils::GetHeadPart   chargenutils.h:149
namespace f4m_140b44d20 {
struct Entry;

// src: reasoned name
struct Bucket {
    Entry** data;
    void* unknown008;
    uint32_t count;
};

struct Table {
    char unknown000[0x98];
    Bucket buckets[1];

    Entry* BGSChargenUtils_GetHeadPart(int bucket, uint32_t index);
};

// The entry at the index in the bucket, or null when out of range.
Entry* Table::BGSChargenUtils_GetHeadPart(int bucket, uint32_t index)
{
    if (index < buckets[bucket].count)
        return buckets[bucket].data[index];
    return 0;
}
}   // namespace f4m_140b44d20

// @f4 0x140b44d40
// BSTScatterTableKernel<BSTScatterTableTraits<enum BGSHeadPart::HeadPartType,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<enum BGSHeadPart::HeadPartType>,BSTScatterTable   bstscattertable.h:236
namespace f4m_140b44d50 {
struct HashEntry_140b44d50
{
    uint64_t value;     // 00
    HashEntry_140b44d50* next;    // 08
};

struct HashTable_140b44d50
{
    uint32_t unk00;       // 00
    uint32_t capacity;    // 04
    uint32_t freeCount;   // 08
    uint32_t freeOffset;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
HashEntry_140b44d50* BSTScatterTableKernel_GetNewEntry(HashTable_140b44d50* table, HashEntry_140b44d50* entries)
{
    HashEntry_140b44d50* result = 0;
    if (table->freeCount != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeOffset = (table->freeOffset - 1) & mask;
            HashEntry_140b44d50* entry = &entries[table->freeOffset];
            if (entry->next == 0) {
                result = entry;
            }
        } while (result == 0);
        --table->freeCount;
    }
    return result;
}
}   // namespace f4m_140b44d50

// @f4 0x140b44d90
// BSTScatterTableKernel<BSTScatterTableTraits<enum BGSHeadPart::HeadPartType,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<enum BGSHeadPart::HeadPartType>,BSTScatterTable   bstscattertable.h:171
namespace f4m_140b44da0 {
// BSTScatterTableKernel_GetOccupied: the first entry in [a_begin, a_end) whose pointer at +0x08 is set (a_end when none is).
// src: reasoned (name unknown); the skip test as a call keeps the loop top-tested (chaosen3)
struct Entry_140b44da0 {
    uint64_t unk00;  // 00
    void*    value;  // 08
};

// An entry is skipped while it is inside the range and its pointer is empty.
static bool IsEmpty_140b44da0(const Entry_140b44da0* a_it, const Entry_140b44da0* a_end)
{
    return a_it < a_end && a_it->value == 0;
}

Entry_140b44da0* BSTScatterTableKernel_GetOccupied(Entry_140b44da0* a_begin, Entry_140b44da0* a_end)
{
    while (IsEmpty_140b44da0(a_begin, a_end)) {
        ++a_begin;
    }
    return a_begin;
}
}   // namespace f4m_140b44da0

// @f4 0x140b44db0
// IDEvent::HasIDCode   bsinputevent.h:105
namespace f4m_140b44dc0 {
class IDEvent;

bool IDEvent_HasIDCode(const IDEvent*)
{
    return true;
}
}   // namespace f4m_140b44dc0

// @f4 0x140b44dc0
// InputEvent::HasIDCode   bsinputevent.h:79
namespace f4m_140b44dd0 {
class InputEvent;

bool InputEvent_HasIDCode(const InputEvent*)
{
    return false;
}
}   // namespace f4m_140b44dd0

// @f4 0x140b44dd0
// BSTScatterTableDefaultHashPolicy<enum BGSHeadPart::HeadPartType>::Hash   bstscattertable.h:1634
namespace f4m_140b44de0 {
void BSCRC32_GenerateCRC(int* apOut, int aiA, int aiB);

int BSTScatterTableDefaultHashPolicy_Hash(void* apThis, int* apValue)
{
	int iResult;
	BSCRC32_GenerateCRC(&iResult, *apValue, 0);
	return iResult;
}
}   // namespace f4m_140b44de0

// @f4 0x140b44e40
// BSTArray<BSTEventSink<ChargenCharacterUpdateEvent> *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140b44e50 {
// BSTArray<char*, BSTArrayHeapAllocator>
struct CharPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTArray_MoveItems(CharPtrArray* array, uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    array->MoveItems(array->data, destIndex, srcIndex, count, sizeof(char*));
}
}   // namespace f4m_140b44e50

// @f4 0x140b44e70
// BSTArray<BSTEventSink<LooksMenuEvent> *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140b44e80 {
struct BSTEventSinkLooksMenuEvent;  // BSTEventSink<LooksMenuEvent>

// BSTArray<BSTEventSink<LooksMenuEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkLooksMenuEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkLooksMenuEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkLooksMenuEvent*));
}
}   // namespace f4m_140b44e80

// @f4 0x140b44ea0
// BSTScatterTableKernel<BSTScatterTableTraits<enum BGSHeadPart::HeadPartType,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<enum BGSHeadPart::HeadPartType>,BSTScatterTable   bstscattertable.h:148
namespace f4m_140b44eb0 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor()
{
}
}   // namespace f4m_140b44eb0

// @f4 0x140b44eb0
// BSTEventSource<LooksMenuEvent>::Notify   bstevent.h:207
namespace f4m_140b44ec0 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140b44ec0Functor {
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
        Unknown140b44ec0Functor functor;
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

class UnknownEvent140b44ec0;
class Unknown140b44ec0;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140b44ec0 {
public:
    virtual ~UnknownSink140b44ec0();
    virtual int ProcessEvent(const UnknownEvent140b44ec0* event, Unknown140b44ec0* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140b44ec0 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140b44ec0*> sinks;
    BSTArray<UnknownSink140b44ec0*> pendingRegisters;
    BSTArray<UnknownSink140b44ec0*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify(const UnknownEvent140b44ec0* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140b44ec0::BSTEventSource_Notify(const UnknownEvent140b44ec0* event)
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
}   // namespace f4m_140b44ec0

// @f4 0x140b456c0
// BSTEventSource<ChargenCharacterUpdateEvent>::RegisterSink   bstevent.h:131
namespace f4m_140b456d0 {
extern "C" void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = (tailCount < removeCount) ? tailCount : removeCount;
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    // BSTEventSource<T>::RegisterSink instantiation; exact owner unverified
    void BSTEventSource_RegisterSink(BSTEventSink* sink);
};

void BSTEventSource::BSTEventSource_RegisterSink(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingRegisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingRegisters.Push(sink);
        }
    } else {
        if (sinks.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            sinks.Push(sink);
        }
    }

    uint32_t unregIdx = pendingUnregisters.Find(sink);
    if (unregIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingUnregisters.RemoveFast(unregIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140b456d0

// @f4 0x140b45980
// BSTArray<BSTEventSink<ChargenCharacterUpdateEvent> *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140b45990 {
void BSTArray_RemoveFast(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_140b45990

// @f4 0x140b459e0
// BSTArray<BSTEventSink<LooksMenuEvent> *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140b459f0 {
void BSTArray_RemoveFast_2(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_140b459f0

// @f4 0x140b45a40
// LooksMenuEventHelper::SendEvent   looksmenu.h:85
namespace f4m_140b45a50 {
void BSTEventSource_Notify(char*, uint32_t*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void LooksMenuEventHelper_SendEvent(char* arg0, uint32_t arg1)
{
    uint32_t out1;
    out1 = arg1;
    BSTEventSource_Notify((arg0 + 0x8), &out1);
}
}   // namespace f4m_140b45a50

// @f4 0x140b45a70
// BSTScatterTableKernel<BSTScatterTableTraits<enum BGSHeadPart::HeadPartType,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<enum BGSHeadPart::HeadPartType>,BSTScatterTable   bstscattertable.h:370
namespace f4m_140b45a80 {
struct SetEntry
{
    uint32_t key;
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

extern void BSCRC32_GenerateCRC(uint32_t* result, uint32_t key, uint32_t seed);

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
bool BSTScatterTableKernel_SetAt_2(SetTable* table, SetEntry* entries, uint32_t hash, const SetEntry* value)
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
    BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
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
}   // namespace f4m_140b45a80

// @f4 0x140b45c00
// BSTScatterTableBase<BSTScatterTableTraits<enum BGSHeadPart::HeadPartType,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<enum BGSHeadPart::HeadPartType>,BSTScatterTableHe   bstscattertable.h:1077
namespace f4m_140b45c10 {
// A hash map whose entry table sits at +0x20.
struct HashMap_140b45c10
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_140b45c10* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash(HashMap_140b45c10* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_2(HashMap_140b45c10* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash(map);
    }
}
}   // namespace f4m_140b45c10

// @f4 0x140b45cf0
// BSTArray<unsigned char,BSTArrayHeapAllocator>::SetSize   bstarray.inl:380
namespace f4m_140b45d00 {
struct Uchar;  // uchar
// BSTArrayHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<uchar, BSTArrayHeapAllocator>
struct UcharArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool UcharArray::SetSize(uint32_t newSize)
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
            result = BSTArrayHeapAllocator_Allocate(this, newSize, 1  /* sizeof(uchar) */);
        } else {
            result = BSTArrayHeapAllocator_Reallocate(this, newSize, size, 0, 0, 1  /* sizeof(uchar) */);
        }
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace f4m_140b45d00

// @f4 0x140b45dc0
// BSTEventSource<ChargenCharacterUpdateEvent>::UnregisterSink   bstevent.h:166
namespace f4m_140b45dd0 {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void BSTEventSource_UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::BSTEventSource_UnregisterSink(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140b45dd0

// @f4 0x142a84bd0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a84be0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue();

void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142a84be0

// @f4 0x142bcc9b0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bcc9c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bcc9c0
