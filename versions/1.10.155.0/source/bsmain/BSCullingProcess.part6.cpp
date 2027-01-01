#include "f4_common.h"
#include "NiRefObject.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include <xmmintrin.h>
#include "NiPoint3.h"
#include <DirectXMath.h>
#include <DirectXPackedVector.h>
#include <emmintrin.h>
#include <stdint.h>
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include "NiTransform.h"
#include "Setting.h"

// @f4 0x141ccf5b0
// BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *,bool,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiAVObject *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObjec   bstscattertable.h:342
namespace f4m_141ccf5c0 {
// Scatter-table lookup: finds the entry for a key in a bucket chain and copies out its byte value.

struct ScatterEntry
{
    unsigned long long key;
    unsigned char value;
    ScatterEntry* next;
};

struct ScatterTable
{
    unsigned int unk00;
    unsigned int capacity;
    unsigned int free;
    unsigned int unk0C;
    ScatterEntry* sentinel;

    ScatterEntry* FindEntry(ScatterEntry* entries, unsigned int hash, const unsigned long long& key) const
    {
        ScatterEntry* result = 0;
        if (entries) {
            ScatterEntry* entry = &entries[hash & (capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                    if (!entry)
                        break;
                } while (entry != sentinel);
            }
        }
        return result;
    }
};

bool BSTScatterTableKernel_GetAt(ScatterTable* table, ScatterEntry* entries, unsigned int hash, const unsigned long long* key, unsigned char* out)
{
    ScatterEntry* entry = table->FindEntry(entries, hash, *key);
    bool found = entry != 0;
    if (found)
        *out = entry->value;
    return found;
}
}   // namespace f4m_141ccf5c0

// @f4 0x141ccf620
// BSTScatterTableBase<BSTScatterTableTraits<NiAVObject *,bool,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiAVObject *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject    bstscattertable.h:962
namespace f4m_141ccf630 {
extern int DAT_1438cce00;
extern char DAT_1438cc980[];

extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* a, void* b, int c);

// One 0x18-byte entry in the owner's array.
struct Entry {
    uint64_t unk00;
    void* unk08;
    void* handle;   // +0x10
};

// The owning container.
struct Owner {
    uint32_t unk00;
    int count;      // +4
    int lastA;      // +8
    int lastB;      // +0xc
    uint64_t unk10;
    uint64_t unk18;
    Entry* entries; // +0x20
};

typedef void (*EntryCallback)(Entry*, void*);

void BSTScatterTableBase_KillTable(Owner* self, EntryCallback cb, bool flag)
{
    Entry* e = self->entries;
    if (e)
    {
        int n = self->count;
        while (n--)
        {
            if (e->handle)
            {
                cb(e, &e->unk08);
                e->handle = 0;
            }
            ++e;
        }
        if (flag)
        {
            Entry* pending = self->entries;
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, pending, 0);
            self->count = 0;
            self->entries = 0;
        }
    }
    else
    {
        self->count = 0;
    }
    int v = self->count;
    self->lastA = v;
    self->lastB = v;
}
}   // namespace f4m_141ccf630

// @f4 0x141ccf6e0
// BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *,bool,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiAVObject *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObjec   bstscattertable.h:438
namespace f4m_141ccf6f0 {
struct HashEntry
{
    uint64_t key;
    uint8_t value;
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
extern void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

inline void Fill(HashEntry* entry, HashEntry* next, const uint64_t* key, const uint8_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint64_t* key)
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
bool BSTScatterTableKernel_SetAt(HashTable* table, HashEntry* entries, uint32_t hash, const uint64_t* key, const uint8_t* value)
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
}   // namespace f4m_141ccf6f0

// @f4 0x141ccf850
// BSTScatterTableBase<BSTScatterTableTraits<NiAVObject *,bool,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiAVObject *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject    bstscattertable.h:1058
namespace f4m_141ccf860 {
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
}   // namespace f4m_141ccf860

// @f4 0x141ccf8e0
// BSTArray<CullingJob::BatchCull::BatchParam,BSTArrayHeapAllocator>::BSTArray<CullingJob::BatchCull::BatchParam,BSTArrayHeapAllocator>   bstarray.inl:56
namespace f4m_141ccf8f0 {
extern void BSTArrayBase_ctor(BSTArrayBase*);
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
extern bool BSTArrayBase_InitialReserve(BSTArrayBase*, BSTArrayBase::IAllocatorFunctor*, uint32_t, uint32_t);

// src: REASONED initializes the array and reserves storage with the allocator identified by RTTI.
uint8_t* InitializeHeapArrayFor68ByteEntries(uint8_t* fields, uint32_t count) {
    BSTArrayHeapAllocator* heap = reinterpret_cast<BSTArrayHeapAllocator*>(fields);
    BSTArrayHeapAllocator_ctor(heap);
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    BSTArrayBase_ctor(entries);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> callback(heap);
    BSTArrayBase_InitialReserve(entries, &callback, count, 0x68);
    return fields;
}
}   // namespace f4m_141ccf8f0

// @f4 0x141ccf940
// BSTArray<CullingJob::BatchCull::CullParam,BSTArrayHeapAllocator>::BSTArray<CullingJob::BatchCull::CullParam,BSTArrayHeapAllocator>   bstarray.inl:56
namespace f4m_141ccf950 {
extern void BSTArrayBase_ctor(BSTArrayBase*);
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
extern bool BSTArrayBase_InitialReserve(BSTArrayBase*, BSTArrayBase::IAllocatorFunctor*, uint32_t, uint32_t);

// src: REASONED initializes the array and reserves storage with the allocator identified by RTTI.
uint8_t* InitializeHeapArrayFor28ByteEntries(uint8_t* fields, uint32_t count) {
    BSTArrayHeapAllocator* heap = reinterpret_cast<BSTArrayHeapAllocator*>(fields);
    BSTArrayHeapAllocator_ctor(heap);
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    BSTArrayBase_ctor(entries);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> callback(heap);
    BSTArrayBase_InitialReserve(entries, &callback, count, 0x28);
    return fields;
}
}   // namespace f4m_141ccf950

// @f4 0x141ccfea0
// BSTArray<CullingJob::BatchCull::BatchParam,BSTArrayHeapAllocator>::~BSTArray<CullingJob::BatchCull::BatchParam,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_141ccfeb0 {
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

class CullingJob
{
public:
    class BatchCull
    {
    public:
        // An element of the array; its fields are not identified yet.
        struct BatchParam
        {
            uint64_t unk00;
            uint64_t unk08;
            uint64_t unk10;
            NiPointer<NiRefObject> unk18;
            uint64_t unk20;
            uint64_t unk28;
            uint64_t unk30;
            uint64_t unk38;
            uint64_t unk40;
            uint64_t unk48;
            uint64_t unk50;
            uint64_t unk58;
            uint64_t unk60;
        };
    };
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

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
// src: PC_PDB_2019 0x141ccfeb0
template <class T, class Allocator>
BSTArray<T, Allocator>::~BSTArray()
{
    Clear(true);
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}

template BSTArray<CullingJob::BatchCull::BatchParam, BSTArrayHeapAllocator>::~BSTArray();
}   // namespace f4m_141ccfeb0

// @f4 0x141ccff20
// BSTArray<CullingJob::BatchCull::CullParam,BSTArrayHeapAllocator>::~BSTArray<CullingJob::BatchCull::CullParam,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_141ccff30 {
struct CullingJob_BatchCull_CullParam;  // CullingJob::BatchCull::CullParam
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<CullingJob::BatchCull::CullParam, BSTArrayHeapAllocator>
struct CullingJob_BatchCull_CullParamArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void CullingJob_BatchCull_CullParamArray::BSTArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_141ccff30

// @f4 0x141ccffd0
// BSTScatterTableBase<BSTScatterTableTraits<NiAVObject *,bool,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiAVObject *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject    bstscattertable.h:1024
namespace f4m_141ccffe0 {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace f4m_141ccffe0

// @f4 0x141cd0240
// NiPointer<NiAccumulator>::operator=   nismartpointer.h:143
namespace f4m_141cd0250 {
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
}   // namespace f4m_141cd0250

// @f4 0x141cd0280
// NiPointer<NiAccumulator>::operator=   nismartpointer.h:155
namespace f4m_141cd0290 {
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
}   // namespace f4m_141cd0290

// @f4 0x141cd04f0
// BSTScatterTableEntry<NiAVObject *,bool,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_141cd0500 {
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
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_141cd0500

// @f4 0x141cd0830
// BSTArray<CullingJob::BatchCull::CullParam,BSTArrayHeapAllocator>::Add   bstarray.inl:616
namespace f4m_141cd0840 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    uint32_t BSTArray_Add();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_Add()
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    return AddUninitialized(functor, oldCapacity, 40);
}
}   // namespace f4m_141cd0840

// @f4 0x141cd0a00
// BSTArray<CullingJob::BatchCull::BatchParam,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_141cd0a10 {
struct CullingJob_BatchCull_BatchParam;  // CullingJob::BatchCull::BatchParam

// BSTArray<CullingJob::BatchCull::BatchParam, BSTArrayHeapAllocator>
struct CullingJob_BatchCull_BatchParamArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t CullingJob_BatchCull_BatchParamArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 104  /* sizeof(CullingJob::BatchCull::BatchParam) */);
}
}   // namespace f4m_141cd0a10

// @f4 0x141cd0a40
// BSTArray<CullingJob::BatchCull::CullParam,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_141cd0a50 {
struct CullingJob_BatchCull_CullParam;  // CullingJob::BatchCull::CullParam

// BSTArray<CullingJob::BatchCull::CullParam, BSTArrayHeapAllocator>
struct CullingJob_BatchCull_CullParamArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t CullingJob_BatchCull_CullParamArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 40  /* sizeof(CullingJob::BatchCull::CullParam) */);
}
}   // namespace f4m_141cd0a50

// @f4 0x141cd0b20
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *,bool,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_141cd0b30 {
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
}   // namespace f4m_141cd0b30

// @f4 0x141cd14d0
// BSTObjectArena<CullingJob::SubGroup,BSCullingGroup::CullerArenaAlloc,16>::Begin   bstobjectarena.h:554
namespace f4m_141cd14e0 {
struct Page
{
    unsigned char data[0x400];
    Page* next;
};

struct Position
{
    Position(unsigned char* where, void* owner) : where(where), owner(owner) {}

    unsigned char* where;
    void* owner;
};

class PagedBuffer
{
public:
    unsigned char* StartPosition() const
    {
        unsigned char* where = start;
        if (page && where >= page->data + 0x400 && page->next)
            where = page->next->data;
        return where;
    }

    Position BSTObjectArena_Begin() const;

    void* owner;
    uint8_t unknown008[0x8];
    Page* page;
    uint8_t unknown018[0x8];
    unsigned char* start;
    unsigned char* current;
};

Position PagedBuffer::BSTObjectArena_Begin() const
{
    return current == start ? Position(StartPosition(), 0) : Position(owner ? current : 0, owner);
}
}   // namespace f4m_141cd14e0

// @f4 0x141cd1540
// BSTObjectArena<BSCuller,BSCullingGroup::CullerArenaAlloc,1>::Begin   bstobjectarena.h:554
namespace f4m_141cd1550 {
// A position in a block chain: the current pointer and the block it is in.
struct ChainPosition
{
    ChainPosition(char* current, void* block) : current(current), block(block) {}

    char* current;
    void* block;
};

// Owner of the chain: link to the next chain at 0x3a70.
struct ChainOwner
{
    uint8_t unk0000[0x3a70];
    char* next;  // 0x3a70
};

// Reader over a block chain.
struct ChainReader
{
    void* block;
    void* unk08;
    ChainOwner* owner;  // 0x10
    void* unk18;
    char* start;        // 0x20
    char* end;          // 0x28

    // The start pointer, moved on to the next chain when it has run past this one.
    char* ResolvedStart() const
    {
        char* current = start;
        if (owner && current >= reinterpret_cast<char*>(&owner->next) && owner->next)
            current = owner->next;
        return current;
    }

    ChainPosition BSTObjectArena_Begin_2() const;
};

// Returns the reader's current position.
ChainPosition ChainReader::BSTObjectArena_Begin_2() const
{
    return end == start ? ChainPosition(ResolvedStart(), 0) : ChainPosition(block ? end : 0, block);
}
}   // namespace f4m_141cd1550

// @f4 0x141cd15b0
// BSTObjectArena<BSCuller,CullingJob::SubGroupAlloc,1>::Begin   bstobjectarena.h:554
namespace f4m_141cd15c0 {
struct Entry;
struct EntryBlock;

struct EntryCursor
{
    Entry* entry;
    EntryBlock* block;
    EntryCursor(Entry* position, EntryBlock* owner) : entry(position), block(owner) {}
};

struct EntryRange
{
    EntryBlock* block;
    EntryBlock* lastBlock;
    const unsigned char* storage;
    const unsigned char* storageEnd;
    Entry* first;
    Entry* last;

    Entry* EmptyPosition() const
    {
        Entry* position = first;
        if (storage)
        {
            Entry* const* next = reinterpret_cast<Entry* const*>(storage + 0x3a70);
            if (reinterpret_cast<uintptr_t>(position) >= reinterpret_cast<uintptr_t>(next))
            {
                Entry* successor = *next;
                if (successor)
                    position = successor;
            }
        }
        return position;
    }

    EntryCursor BSTObjectArena_Begin_3() const;
};

EntryCursor EntryRange::BSTObjectArena_Begin_3() const
{
    return last == first
        ? EntryCursor(EmptyPosition(), 0)
        : EntryCursor(block ? last : 0, block);
}
}   // namespace f4m_141cd15c0

// @f4 0x141cd1630
// BSTArray<CullingJob::BatchCull::BatchParam,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_141cd1640 {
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

class CullingJob
{
public:
    class BatchCull
    {
    public:
        // An element of the array; its fields are not identified yet.
        struct BatchParam
        {
            uint64_t unk00;
            uint64_t unk08;
            uint64_t unk10;
            NiPointer<NiRefObject> unk18;
            uint64_t unk20;
            uint64_t unk28;
            uint64_t unk30;
            uint64_t unk38;
            uint64_t unk40;
            uint64_t unk48;
            uint64_t unk50;
            uint64_t unk58;
            uint64_t unk60;
        };
    };
};

// The engine's dynamic array: the allocator's block followed by the element count.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    void Clear(bool freeMemory);
};

// Destroys every element, optionally frees the block, and empties the array.
// src: PC_PDB_2019 0x141cd1640
template <class T, class Allocator>
void BSTArray<T, Allocator>::Clear(bool freeMemory)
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

template void BSTArray<CullingJob::BatchCull::BatchParam, BSTArrayHeapAllocator>::Clear(bool);
}   // namespace f4m_141cd1640

// @f4 0x141cd16b0
// BSTArray<CullingJob::BatchCull::CullParam,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_141cd16c0 {
struct CullingJob_BatchCull_CullParam;  // CullingJob::BatchCull::CullParam

// BSTArray<CullingJob::BatchCull::CullParam, BSTArrayHeapAllocator>
struct CullingJob_BatchCull_CullParamArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void CullingJob_BatchCull_CullParamArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_141cd16c0

// @f4 0x141cd1a90
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *,bool,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_141cd1aa0 {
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
}   // namespace f4m_141cd1aa0

// @f4 0x141cd1c50
// BSTArray<CullingJob::BatchCull::BatchParam,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_141cd1c60 {
// Reference-counted base of the engine's shared objects.  src: Gamebryo naming
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            DeleteThis();
        }
    }

    volatile long refCount;
};

// Counted pointer.  src: Gamebryo naming
template <class T>
class NiPointer {
public:
    ~NiPointer()
    {
        if (object) {
            object->DecRefCount();
        }
    }

    T* object;
};

// A 104-byte element that holds one counted object.
struct Item {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    NiPointer<NiRefObject> object;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
};

// The storage of an array of the elements.
struct ItemArray {
    void BSTArray_DestructItems(uint32_t index, uint32_t count);

    Item* data;
};

// Ends count elements starting at an index, dropping the objects they hold.
void ItemArray::BSTArray_DestructItems(uint32_t index, uint32_t count)
{
    Item* item = &data[index];
    for (uint32_t i = 0; i < count; ++i) {
        item->~Item();
        ++item;
    }
}
}   // namespace f4m_141cd1c60

// @f4 0x141cd2530
// BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *,bool,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiAVObject *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObjec   bstscattertable.h:301
namespace f4m_141cd2540 {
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
}   // namespace f4m_141cd2540

// @f4 0x141cd2590
// BSTScatterTableBase<BSTScatterTableTraits<NiAVObject *,bool,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiAVObject *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject    bstscattertable.h:1133
namespace f4m_141cd25a0 {
struct Node {
    uint64_t key;
    uint8_t val;
    Node* next;
};

struct Map {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    Node* end;
    uint64_t unk18;
    Node* buckets;

    bool BSTScatterTableBase_GetAtImpl(const uint64_t* key, uint8_t* outVal);
};

extern "C" {
void BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool Map::BSTScatterTableBase_GetAtImpl(const uint64_t* key, uint8_t* outVal) {
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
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
}   // namespace f4m_141cd25a0

// @f4 0x141cd2650
// BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *,bool,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiAVObject *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObjec   bstscattertable.h:236
namespace f4m_141cd2660 {
struct ScatterEntry
{
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t entryCount;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;

    ScatterEntry* BSTScatterTableKernel_GetNewEntry(ScatterEntry* entries);
};

ScatterEntry* ScatterTable::BSTScatterTableKernel_GetNewEntry(ScatterEntry* entries)
{
    ScatterEntry* entry = 0;
    if (freeCount)
    {
        const uint32_t mask = capacity - 1;
        do
        {
            freeHint = (freeHint - 1) & mask;
            ScatterEntry* candidate = &entries[freeHint];
            if (candidate->next == 0)
                entry = candidate;
        }
        while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_141cd2660

// @f4 0x141cd26c0
// BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *,bool,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiAVObject *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObjec   bstscattertable.h:217
namespace f4m_141cd26d0 {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    
    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;
    
    uint64_t offset = intermediate + (intermediate * 2);
    
    return rdx + (offset * 8);
}
}   // namespace f4m_141cd26d0

// @f4 0x141cd26e0
// BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *,bool,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiAVObject *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObjec   bstscattertable.h:215
namespace f4m_141cd26f0 {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_2(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    
    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;
    
    uint64_t offset = intermediate + (intermediate * 2);
    
    return rdx + (offset * 8);
}
}   // namespace f4m_141cd26f0

// @f4 0x141cd2700
// BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *,bool,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiAVObject *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObjec   bstscattertable.h:213
namespace f4m_141cd2710 {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace f4m_141cd2710

// @f4 0x141cd2710
// BSTSingletonSDM<CullingJob::BatchCull,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_141cd2720 {
extern unsigned char DAT_146098ee0[];
extern void* DAT_146098e30;
void* CullingJob_BatchCull_ctor(void*);

void BSTSingletonSDM_InitSDM()
{
    if (DAT_146098e30 == 0)
    {
        DAT_146098e30 = CullingJob_BatchCull_ctor(DAT_146098ee0);
    }
}
}   // namespace f4m_141cd2720

// @f4 0x141cd2800
// BSTSingletonSDMBase<BSTSDMTraits<CullingJob::BatchCull,BSTSingletonSDMOpStaticBuffer<CullingJob::BatchCull> > >::InitSDM   bstsingleton.h:101
namespace f4m_141cd2810 {
extern unsigned char DAT_146098ee0[];
extern void* DAT_146098e30;
void* CullingJob_BatchCull_ctor(void*);

void BSTSingletonSDMBase_InitSDM()
{
    if (DAT_146098e30 == 0)
    {
        DAT_146098e30 = CullingJob_BatchCull_ctor(DAT_146098ee0);
    }
}
}   // namespace f4m_141cd2810

// @f4 0x141cd28f0
// BSTArray<CullingJob::BatchCull::BatchParam,BSTArrayHeapAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_141cd2900 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void BSTArray_InitialReserve(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_InitialReserve(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, count, 104);
}
}   // namespace f4m_141cd2900

// @f4 0x141cd2930
// BSTArray<CullingJob::BatchCull::CullParam,BSTArrayHeapAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_141cd2940 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void BSTArray_InitialReserve_2(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_InitialReserve_2(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, count, 40);
}
}   // namespace f4m_141cd2940

// @f4 0x141cd29c0
// BSTSingletonSDM<CullingJob::BatchCull,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_141cd29d0 {
extern void* DAT_146098e30;
void CullingJob_BatchCull_dtor(void*);

void BSTSingletonSDM_KillSDM()
{
    if (DAT_146098e30 != 0)
    {
        CullingJob_BatchCull_dtor(DAT_146098e30);
        DAT_146098e30 = 0;
    }
}
}   // namespace f4m_141cd29d0

// @f4 0x141cd2a50
// BSTSingletonSDMBase<BSTSDMTraits<CullingJob::BatchCull,BSTSingletonSDMOpStaticBuffer<CullingJob::BatchCull> > >::KillSDM   bstsingleton.h:128
namespace f4m_141cd2a60 {
extern void* DAT_146098e30;
void CullingJob_BatchCull_dtor(void*);

void BSTSingletonSDMBase_KillSDM()
{
    if (DAT_146098e30 != 0)
    {
        CullingJob_BatchCull_dtor(DAT_146098e30);
        DAT_146098e30 = 0;
    }
}
}   // namespace f4m_141cd2a60

// @f4 0x141cd2ae0
// BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *,bool,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiAVObject *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObjec   bstscattertable.h:148
namespace f4m_141cd2af0 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor()
{
}
}   // namespace f4m_141cd2af0

// @f4 0x141cd2af0
// BSTObjectArena<CullingJob::SubGroup,BSCullingGroup::CullerArenaAlloc,16>::PageEnd   bstobjectarena.h:66
namespace f4m_141cd2b00 {
void* BSTObjectArena_PageEnd(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x400);
}
}   // namespace f4m_141cd2b00

// @f4 0x141cd2b00
// BSTObjectArena<BSCuller,CullingJob::SubGroupAlloc,1>::PageEnd   bstobjectarena.h:66
namespace f4m_141cd2b10 {
struct Obj { char m_pad[1]; };
Obj* BSTObjectArena_PageEnd_2(Obj* self) { return (Obj*)((char*)self + 0x3a70); }
}   // namespace f4m_141cd2b10

// @f4 0x141cd2b10
// BSTObjectArena<CullingJob::SubGroup,BSCullingGroup::CullerArenaAlloc,16>::PageEndT   bstobjectarena.h:68
namespace f4m_141cd2b20 {
void* BSTObjectArena_PageEndT(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x400);
}
}   // namespace f4m_141cd2b20

// @f4 0x141cd2b20
// BSTObjectArena<BSCuller,BSCullingGroup::CullerArenaAlloc,1>::PageEndT   bstobjectarena.h:68
namespace f4m_141cd2b30 {
struct Obj { char m_pad[1]; };
Obj* BSTObjectArena_PageEndT_2(Obj* self) { return (Obj*)((char*)self + 0x3a70); }
}   // namespace f4m_141cd2b30

// @f4 0x141cd2b30
// BSTObjectArena<BSCuller,CullingJob::SubGroupAlloc,1>::PageEndT   bstobjectarena.h:68
namespace f4m_141cd2b40 {
struct Obj { char m_pad[1]; };
Obj* BSTObjectArena_PageEndT_3(Obj* self) { return (Obj*)((char*)self + 0x3a70); }
}   // namespace f4m_141cd2b40

// @f4 0x141cd2b40
// BSTArray<CullingJob::BatchCull::BatchParam,BSTArrayHeapAllocator>::QAllocSize   bstarray.inl:367
namespace f4m_141cd2b50 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
};
int BSTArray_QAllocSize(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace f4m_141cd2b50

// @f4 0x141cd2b70
// BSTSingletonSDMOpStaticBuffer<CullingJob::BatchCull>::QBuffer   bstsingleton.h:212
namespace f4m_141cd2b80 {
extern char DAT_146098ee0;

class BGSProcedureRangeExecState
{
public:
    const void* BSTSingletonSDMOpStaticBuffer_QBuffer() const;
};

const void* BGSProcedureRangeExecState::BSTSingletonSDMOpStaticBuffer_QBuffer() const
{
    return &DAT_146098ee0;
}
}   // namespace f4m_141cd2b80

// @f4 0x141cd2b90
// BSTSingletonSDMOpStaticBuffer<CullingJob::SubGroupScrapHeap>::QBuffer   bstsingleton.h:212
namespace f4m_141cd2ba0 {
extern char DAT_146098f30;

class BGSProcedureRangeExecState
{
public:
    const void* BSTSingletonSDMOpStaticBuffer_QBuffer_3() const;
};

const void* BGSProcedureRangeExecState::BSTSingletonSDMOpStaticBuffer_QBuffer_3() const
{
    return &DAT_146098f30;
}
}   // namespace f4m_141cd2ba0

// @f4 0x141cd2bc0
// NiCullingProcess::QCustomCullPlanes   nicullingprocess.h:143
namespace f4m_141cd2bd0 {
struct Obj { char m_pad[1]; };
Obj* NiCullingProcess_QCustomCullPlanes(Obj* self) { return (Obj*)((char*)self + 0xac); }
}   // namespace f4m_141cd2bd0

// @f4 0x141cd2bd0
// BSTObjectArena<BSCuller,CullingJob::SubGroupAlloc,1>::QEmpty   bstobjectarena.h:157
namespace f4m_141cd2be0 {
struct Object_141cd2be0
{
    bool BSTObjectArena_QEmpty() const;

    uint8_t unk00[0x30];
    uint32_t value; // 0x30
};

// Compares the field with zero.
bool Object_141cd2be0::BSTObjectArena_QEmpty() const
{
    return value == 0;
}
}   // namespace f4m_141cd2be0

// @f4 0x141cd2be0
// BSCompoundFrustum::QEmpty   bscompoundfrustum.h:125
namespace f4m_141cd2bf0 {
// BSCompoundFrustum_QEmpty: whether the 32-bit value at +0xC4 is zero.
// src: reasoned (name unknown)
struct Object_141cd2bf0 {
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
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint32_t unkC0;  // C0
    uint32_t value;  // C4

    bool BSCompoundFrustum_QEmpty();
};

bool Object_141cd2bf0::BSCompoundFrustum_QEmpty()
{
    return value == 0;
}
}   // namespace f4m_141cd2bf0

// @f4 0x141cd2c10
// BSTSingletonSDM<CullingJob::BatchCull,BSTSingletonSDMOpStaticBuffer>::QInstance   bstsingleton.h:200
namespace f4m_141cd2c20 {
extern void* DAT_146098e30;

void* BSTSingletonSDM_QInstance()
{
    return DAT_146098e30;
}
}   // namespace f4m_141cd2c20

// @f4 0x141cd2c30
// BSTSingletonSDM<CullingJob::SubGroupScrapHeap,BSTSingletonSDMOpStaticBuffer>::QInstance   bstsingleton.h:200
namespace f4m_141cd2c40 {
extern void* DAT_146098e38;

void* BSTSingletonSDM_QInstance_3()
{
    return DAT_146098e38;
}
}   // namespace f4m_141cd2c40

// @f4 0x141cd2c40
// BSTSingletonSDMBase<BSTSDMTraits<CullingJob::BatchCull,BSTSingletonSDMOpStaticBuffer<CullingJob::BatchCull> > >::QInstance   bstsingleton.h:138
namespace f4m_141cd2c50 {
extern void* DAT_146098e30;

void* BSTSingletonSDMBase_QInstance()
{
    return DAT_146098e30;
}
}   // namespace f4m_141cd2c50

// @f4 0x141cd2c60
// BSTSingletonSDMBase<BSTSDMTraits<CullingJob::SubGroupScrapHeap,BSTSingletonSDMOpStaticBuffer<CullingJob::SubGroupScrapHeap> > >::QInstance   bstsingleton.h:138
namespace f4m_141cd2c70 {
extern void* DAT_146098e38;

void* BSTSingletonSDMBase_QInstance_3()
{
    return DAT_146098e38;
}
}   // namespace f4m_141cd2c70

// @f4 0x141cd2c70
// BSTSingletonSDMBase<BSTSDMTraits<CullingJob::BatchCull,BSTSingletonSDMOpStaticBuffer<CullingJob::BatchCull> > >::QInstancePtr   bstsingleton.h:81
namespace f4m_141cd2c80 {
extern char DAT_146098e30;

class BGSProcedureRangeExecState
{
public:
    const void* BSTSingletonSDMBase_QInstancePtr() const;
};

const void* BGSProcedureRangeExecState::BSTSingletonSDMBase_QInstancePtr() const
{
    return &DAT_146098e30;
}
}   // namespace f4m_141cd2c80

// @f4 0x141cd2c90
// BSTSingletonSDMBase<BSTSDMTraits<CullingJob::SubGroupScrapHeap,BSTSingletonSDMOpStaticBuffer<CullingJob::SubGroupScrapHeap> > >::QInstancePtr   bstsingleton.h:81
namespace f4m_141cd2ca0 {
extern char DAT_146098e38;

class BGSProcedureRangeExecState
{
public:
    const void* BSTSingletonSDMBase_QInstancePtr_3() const;
};

const void* BGSProcedureRangeExecState::BSTSingletonSDMBase_QInstancePtr_3() const
{
    return &DAT_146098e38;
}
}   // namespace f4m_141cd2ca0

// @f4 0x141cd2ca0
// BSTScatterTableDefaultKVStorage<NiAVObject *,bool>::QKey   bstscattertable.h:1615
namespace f4m_141cd2cb0 {
void* BSTScatterTableDefaultKVStorage_QKey(void* value)
{
    return value;
}
}   // namespace f4m_141cd2cb0

// @f4 0x141cd2cb0
// BSTScatterTableEntry<NiAVObject *,bool,BSTScatterTableDefaultKVStorage>::QKey   bstscattertable.h:77
namespace f4m_141cd2cc0 {
void* BSTScatterTableEntry_QKey(void* value)
{
    return value;
}
}   // namespace f4m_141cd2cc0

// @f4 0x141cd2ce0
// BSTObjectArena<CullingJob::SubGroup,BSCullingGroup::CullerArenaAlloc,16>::QSize   bstobjectarena.h:154
namespace f4m_141cd2cf0 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
};
int BSTObjectArena_QSize(const UnknownRecord* record)
{
    return record->unk30;
}
}   // namespace f4m_141cd2cf0

// @f4 0x141cd2cf0
// BSTObjectArena<BSCuller,BSCullingGroup::CullerArenaAlloc,1>::QSize   bstobjectarena.h:154
namespace f4m_141cd2d00 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
};
int BSTObjectArena_QSize_2(const UnknownRecord* record)
{
    return record->unk30;
}
}   // namespace f4m_141cd2d00

// @f4 0x141cd2d10
// BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *,bool,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiAVObject *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObjec   bstscattertable.h:163
namespace f4m_141cd2d20 {
extern char DAT_14384e788;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr() const
{
    return &DAT_14384e788;
}
}   // namespace f4m_141cd2d20

// @f4 0x141cd2d20
// NiCullingProcess::QUseCustomCullPlanes   nicullingprocess.h:134
namespace f4m_141cd2d30 {
// movzx eax, byte ptr [rcx + 0x11f]. // src: reasoned name

unsigned char NiCullingProcess_QUseCustomCullPlanes(void* self, void* a2)
{
    return *(unsigned char*)((char*)self + 0x11f);
}
}   // namespace f4m_141cd2d30

// @f4 0x141cd2d30
// BSTScatterTableDefaultKVStorage<NiAVObject *,bool>::QValue   bstscattertable.h:1616
namespace f4m_141cd2d40 {
// lea rax, [rcx + 8]. // src: reasoned name

void* BSTScatterTableDefaultKVStorage_QValue(void* self)
{
    return (char*)self + 8;
}
}   // namespace f4m_141cd2d40

// @f4 0x141cd2d40
// BSTScatterTableEntry<NiAVObject *,bool,BSTScatterTableDefaultKVStorage>::QValue   bstscattertable.h:78
namespace f4m_141cd2d50 {
// lea rax, [rcx + 8]. // src: reasoned name

void* BSTScatterTableEntry_QValue(void* self)
{
    return (char*)self + 8;
}
}   // namespace f4m_141cd2d50

// @f4 0x141cd2d70
// BSCombinedTriShape::QWorldDatas   bscombinedtrishape.h:110
namespace f4m_141cd2d80 {
struct Obj { char m_pad[1]; };
Obj* BSCombinedTriShape_QWorldDatas(Obj* self) { return (Obj*)((char*)self + 0x1c0); }
}   // namespace f4m_141cd2d80

// @f4 0x141cd2d80
// BSTScatterTableBase<BSTScatterTableTraits<NiAVObject *,bool,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiAVObject *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject    bstscattertable.h:916
namespace f4m_141cd2d90 {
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
}   // namespace f4m_141cd2d90

// @f4 0x141cd3070
// BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *,bool,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiAVObject *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObjec   bstscattertable.h:370
namespace f4m_141cd3080 {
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
}   // namespace f4m_141cd3080

// @f4 0x141cd31c0
// BSTScatterTableBase<BSTScatterTableTraits<NiAVObject *,bool,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiAVObject *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject    bstscattertable.h:1077
namespace f4m_141cd31d0 {
struct HashMap_141cd31d0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_141cd31d0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash(HashMap_141cd31d0* map);

void BSTScatterTableBase_SetAtImpl_2(HashMap_141cd31d0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash(map);
}
}   // namespace f4m_141cd31d0

// @f4 0x141cd3410
// BSTObjectArena<CullingJob::SubGroup,BSCullingGroup::CullerArenaAlloc,16>::begin   bstobjectarena.h:555
namespace f4m_141cd3420 {
struct Page
{
    unsigned char data[0x400];
    Page* next;
};

struct Position
{
    Position(unsigned char* where, void* owner) : where(where), owner(owner) {}

    unsigned char* where;
    void* owner;
};

class PagedBuffer
{
public:
    unsigned char* StartPosition() const
    {
        unsigned char* where = start;
        if (page && where >= page->data + 0x400 && page->next)
            where = page->next->data;
        return where;
    }

    Position BSTObjectArena_begin() const;

    void* owner;
    uint8_t unknown008[0x8];
    Page* page;
    uint8_t unknown018[0x8];
    unsigned char* start;
    unsigned char* current;
};

Position PagedBuffer::BSTObjectArena_begin() const
{
    return current == start ? Position(StartPosition(), 0) : Position(owner ? current : 0, owner);
}
}   // namespace f4m_141cd3420

// @f4 0x141cd3480
// BSTObjectArena<BSCuller,BSCullingGroup::CullerArenaAlloc,1>::begin   bstobjectarena.h:555
namespace f4m_141cd3490 {
struct Page
{
    unsigned char data[0x3a70];
    Page* next;
};

struct Position
{
    Position(unsigned char* where, void* owner) : where(where), owner(owner) {}

    unsigned char* where;
    void* owner;
};

class PagedBuffer
{
public:
    unsigned char* StartPosition() const
    {
        unsigned char* where = start;
        if (page && where >= page->data + 0x3a70 && page->next)
            where = page->next->data;
        return where;
    }

    Position BSTObjectArena_begin_2() const;

    void* owner;
    uint8_t unknown008[0x8];
    Page* page;
    uint8_t unknown018[0x8];
    unsigned char* start;
    unsigned char* current;
};

Position PagedBuffer::BSTObjectArena_begin_2() const
{
    return current == start ? Position(StartPosition(), 0) : Position(owner ? current : 0, owner);
}
}   // namespace f4m_141cd3490

// @f4 0x141cd34f0
// BSTObjectArena<BSCuller,CullingJob::SubGroupAlloc,1>::begin   bstobjectarena.h:555
namespace f4m_141cd3500 {
struct Page
{
    unsigned char data[0x3a70];
    Page* next;
};

struct Position
{
    Position(unsigned char* where, void* owner) : where(where), owner(owner) {}

    unsigned char* where;
    void* owner;
};

class PagedBuffer
{
public:
    unsigned char* StartPosition() const
    {
        unsigned char* where = start;
        if (page && where >= page->data + 0x3a70 && page->next)
            where = page->next->data;
        return where;
    }

    Position BSTObjectArena_begin_3() const;

    void* owner;
    uint8_t unknown008[0x8];
    Page* page;
    uint8_t unknown018[0x8];
    unsigned char* start;
    unsigned char* current;
};

Position PagedBuffer::BSTObjectArena_begin_3() const
{
    return current == start ? Position(StartPosition(), 0) : Position(owner ? current : 0, owner);
}
}   // namespace f4m_141cd3500
