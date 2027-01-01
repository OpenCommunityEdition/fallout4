#include "f4_common.h"
#include <intrin.h>
#include <emmintrin.h>
#include <stdint.h>
#include "NiRefObject.h"
#include "hknpCollisionTypes.h"
#include "hkPlanarPrelude.h"
#include <string.h>
#include <new>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <xmmintrin.h>

// @f4 0x1406399a0
// BSTScatterTableBase<BSTScatterTableTraits<hknpBodyId,hknpBodyId,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<hknpBodyId>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBodyId,hknpBodyI   bstscattertable.h:962
namespace f4m_1406399b0 {
struct Entry {
    void* field_00;
    void* payload;
};

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t field_10;
    uint64_t field_18;
    Entry* entries;
};

extern uint32_t DAT_1438cce00;
extern char DAT_1438cc980;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Runs a callback on every occupied entry, clears it, and optionally frees the storage.
void BSTScatterTableBase_KillTable(EntryTable* table, void (*callback)(Entry*, Entry*), bool freeStorage)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->payload) {
                    callback(entry, entry);
                    entry->payload = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeStorage) {
            void* memory = table->entries;
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace f4m_1406399b0

// @f4 0x140639a60
// BSTScatterTableKernel<BSTScatterTableTraits<hknpBodyId,hknpBodyId,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<hknpBodyId>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBodyId,hknpBod   bstscattertable.h:438
namespace f4m_140639a70 {
struct ScatterEntry_140639a70 {
    uint32_t key;
    ScatterEntry_140639a70* next;

    ScatterEntry_140639a70(const uint32_t& newKey, ScatterEntry_140639a70* nextEntry)
        : key(newKey), next(nextEntry) {}
};

struct ScatterTable_140639a70;
extern ScatterEntry_140639a70* BSTScatterTableKernel_GetNewEntry(ScatterTable_140639a70* table, ScatterEntry_140639a70* entries);
extern void BSCRC32_GenerateCRC(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable_140639a70 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_140639a70* sentinel;

    bool SetAt(ScatterEntry_140639a70* entries, uint32_t hash, const uint32_t* key, const uint32_t* unusedVal);
};

// src: PC_PDB_2019 0x140639a70
bool ScatterTable_140639a70::SetAt(ScatterEntry_140639a70* entries, uint32_t hash, const uint32_t* key, const uint32_t* unusedVal) {
    bool result = false;
    if (entries) {
        ScatterEntry_140639a70* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_140639a70(*key, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_140639a70* cur = entry;
            do {
                if (cur->key == *key) {
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_140639a70* freeEntry = BSTScatterTableKernel_GetNewEntry(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key, 0);
                    ScatterEntry_140639a70* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_140639a70(*key, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_140639a70), entry, sizeof(ScatterEntry_140639a70));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_140639a70(*key, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140639a70

// @f4 0x140639b90
// BSTScatterTableBase<BSTScatterTableTraits<hknpBodyId,hknpBodyId,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<hknpBodyId>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBodyId,hknpBodyI   bstscattertable.h:1058
namespace f4m_140639ba0 {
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
}   // namespace f4m_140639ba0

// @f4 0x140639d50
// BSTArray<BSTTuple<hknpBodyId,hknpBodyId>,BSTArrayHeapAllocator>::BSTArray<BSTTuple<hknpBodyId,hknpBodyId>,BSTArrayHeapAllocator>   bstarray.inl:56
namespace f4m_140639d60 {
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
PointerEntryArray* BSTArray_ctor(PointerEntryArray* array, uint32_t capacity)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor(&array->count);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(array);
    BSTArrayBase_InitialReserve(&array->count, &reserve, capacity, sizeof(PointerEntry));
    return array;
}
}   // namespace f4m_140639d60

// @f4 0x140639ef0
// BSTArray<BSTTuple<hknpBodyId,hknpBodyId>,BSTArrayHeapAllocator>::~BSTArray<BSTTuple<hknpBodyId,hknpBodyId>,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140639f00 {
struct BSTTupleHknpBodyIdHknpBodyId;  // BSTTuple<hknpBodyId,hknpBodyId>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTTuple<hknpBodyId,hknpBodyId>, BSTArrayHeapAllocator>
struct BSTTupleHknpBodyIdHknpBodyIdArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTTupleHknpBodyIdHknpBodyIdArray::BSTArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140639f00

// @f4 0x140639f40
// BSTScatterTableBase<BSTScatterTableTraits<hknpBodyId,hknpBodyId,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<hknpBodyId>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBodyId,hknpBodyI   bstscattertable.h:1024
namespace f4m_140639f50 {
struct Entry {
    uint64_t field_00;
    void* resource;
};

struct Counts {
    uint32_t count;
    uint32_t field_08;
};

struct Container {
    uint32_t field_00;
    Counts counts;
    uint32_t field_0c;
    uint8_t field_10[16];
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor(Entry* entry, Entry* source);
void MemoryManager_UpdateInitState(void* heap, void* guard);
void MemoryManager_Deallocate(void* heap, void* memory, bool flag);
extern char DAT_1438cc980;
extern int DAT_1438cce00;

// Releases every entry's resource, frees the entry block and clears the counts.
void BSTScatterTableBase_dtor(Container* container)
{
    Entry* entries = container->entries;
    if (entries) {
        Entry* entry = entries;
        uint32_t remaining = container->counts.count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->resource) {
                    BSTScatterTableKernel_NoOpFunctor(entry, entry);
                    entry->resource = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        void* block = container->entries;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, false);
        container->counts.count = 0;
        container->counts.field_08 = 0;
        container->entries = 0;
        container->field_0c = 0;
    } else {
        container->counts.count = 0;
        container->counts.field_08 = 0;
        container->field_0c = 0;
    }
}
}   // namespace f4m_140639f50

// @f4 0x14063a060
// hkRefPtr<hknpConvexShape const >::~hkRefPtr<hknpConvexShape const >   hkrefptr.inl:61
namespace f4m_14063a070 {
class hkClass;

class hkReferencedObject14063a070 {
public:
    virtual ~hkReferencedObject14063a070();
    virtual void ReservedVirtual();
    virtual const hkClass* GetClassType() const;
    virtual void DeleteThisReferencedObject();

    struct ReferenceFields14063a070 {
        uint16_t referenceCount;
        uint16_t memorySizeAndFlags;
    };

    union ReferenceState {
        ReferenceFields14063a070 fields;
        volatile long packed;
    } reference;
};

// src: reasoned name from decrementing the packed Havok reference count and clearing the slot.
void ResetHavokReferenceSlot_14063a070(hkReferencedObject14063a070*& slot)
{
    const uint32_t referenceCountMask = 0xffff;
    hkReferencedObject14063a070* object = slot;
    if (object && object->reference.fields.memorySizeAndFlags != 0) {
        long previous;
        long next;
        do {
            previous = object->reference.packed;
            const uint32_t bits = static_cast<uint32_t>(previous);
            next = static_cast<long>(bits ^ ((bits ^ (bits - 1)) & referenceCountMask));
        } while (_InterlockedCompareExchange(&object->reference.packed, next, previous) != previous);
        if ((next & referenceCountMask) == 0) {
            object->DeleteThisReferencedObject();
        }
    }
    slot = nullptr;
}
}   // namespace f4m_14063a070

// @f4 0x14063a0d0
// hknpScaledConvexShape::operator new   hknpscaledconvexshape.h:147
namespace f4m_14063a0e0 {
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

// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* hknpScaledConvexShape_op_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace f4m_14063a0e0

// @f4 0x14063a100
// LoadedAreaBound::operator delete   loadedareabound.h:55
namespace f4m_14063a110 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void LoadedAreaBound_op_delete(void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, true);
}
}   // namespace f4m_14063a110

// @f4 0x14063a140
// hkRefPtr<hknpConvexShape const >::operator=   hkrefptr.inl:109
namespace f4m_14063a150 {
struct SharedObject {
    void (**vtable)(SharedObject*);
    union {
        long bits;
        struct {
            unsigned short count;
            unsigned short owners;
        };
    };
};

void hkRefPtr_op_assign(SharedObject** slot, SharedObject* object)
{
    if (object && object->owners) {
        long old;
        long updated;
        do {
            old = object->bits;
            updated = (((old + 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&object->bits, updated, old) != old);
    }
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = object;
}
}   // namespace f4m_14063a150

// @f4 0x14063a320
// BSTArray<BSTTuple<hknpBodyId,hknpBodyId>,BSTArrayHeapAllocator>::Add   bstarray.inl:602
namespace f4m_14063a330 {
// BSTTuple<hknpBodyId,hknpBodyId>
struct BSTTupleHknpBodyIdHknpBodyId {
    BSTTupleHknpBodyIdHknpBodyId(const BSTTupleHknpBodyIdHknpBodyId& other)
    {
        value0 = other.value0;
        value1 = other.value1;
    }

    uint32_t value0;
    uint32_t value1;
};

// BSTArray<BSTTuple<hknpBodyId,hknpBodyId>, BSTArrayHeapAllocator>
struct BSTTupleHknpBodyIdHknpBodyIdArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTTupleHknpBodyIdHknpBodyId&& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Moves item to the end of the array (growing the block when needed); returns its index.
uint32_t BSTTupleHknpBodyIdHknpBodyIdArray::Add(BSTTupleHknpBodyIdHknpBodyId&& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTTupleHknpBodyIdHknpBodyId));
    new (&static_cast<BSTTupleHknpBodyIdHknpBodyId*>(data)[index]) BSTTupleHknpBodyIdHknpBodyId(static_cast<BSTTupleHknpBodyIdHknpBodyId&&>(item));
    return index;
}
}   // namespace f4m_14063a330

// @f4 0x14063a390
// BSTArray<BSTTuple<hknpBodyId,hknpBodyId>,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_14063a3a0 {
struct BSTTupleHknpBodyIdHknpBodyId;  // BSTTuple<hknpBodyId,hknpBodyId>

// BSTArray<BSTTuple<hknpBodyId,hknpBodyId>, BSTArrayHeapAllocator>
struct BSTTupleHknpBodyIdHknpBodyIdArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleHknpBodyIdHknpBodyIdArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSTTuple<hknpBodyId,hknpBodyId>) */);
}
}   // namespace f4m_14063a3a0

// @f4 0x14063a3d0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBodyId,hknpBodyId,BSTSetKeyValuePolicy> >::Allocate   bstscattertable.h:1665
namespace f4m_14063a3e0 {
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
}   // namespace f4m_14063a3e0

// @f4 0x14063a460
// BSTArray<BSTTuple<hknpBodyId,hknpBodyId>,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_14063a470 {
struct BSTTupleHknpBodyIdHknpBodyId;  // BSTTuple<hknpBodyId,hknpBodyId>

// BSTArray<BSTTuple<hknpBodyId,hknpBodyId>, BSTArrayHeapAllocator>
struct BSTTupleHknpBodyIdHknpBodyIdArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTTupleHknpBodyIdHknpBodyIdArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_14063a470

// @f4 0x14063a4e0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBodyId,hknpBodyId,BSTSetKeyValuePolicy> >::Deallocate   bstscattertable.h:1666
namespace f4m_14063a4f0 {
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
}   // namespace f4m_14063a4f0

// @f4 0x14063a530
// BSTArray<BSTTuple<hknpBodyId,hknpBodyId>,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_14063a540 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems()
{
}
}   // namespace f4m_14063a540

// @f4 0x14063a540
// BSTScatterTableBase<BSTScatterTableTraits<hknpBodyId,hknpBodyId,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<hknpBodyId>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBodyId,hknpBodyI   bstscattertable.h:1340
namespace f4m_14063a550 {
struct Item
{
    uint8_t unknown000[0x10];
};

struct Object
{
    uint8_t unknown000[0x4];
    uint32_t index;
    uint8_t unknown008[0x18];
    Item* items;
};

struct OutputRange
{
    void* begin;
    void* end;
};

OutputRange* BSTScatterTableBase_EndImpl(Object* object, OutputRange* result)
{
    if (object->items != nullptr)
    {
        Item* item = &object->items[object->index];
        result->begin = item;
        result->end = item;
        return result;
    }
    result->begin = nullptr;
    result->end = nullptr;
    return result;
}
}   // namespace f4m_14063a550

// @f4 0x14063a570
// Actor::GetEditorLocationCoord   actor.h:846
namespace f4m_14063a580 {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x2d8];
	unsigned int u2d8;
	unsigned int u2dc;
	unsigned int u2e0;
};

struct Arg1
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
};



Arg1* Actor_GetEditorLocationCoord(Object* apThis, Arg1* apArg1)
{
	apArg1->u0 = apThis->u2d8;
	apArg1->u4 = apThis->u2dc;
	apArg1->u8 = apThis->u2e0;
	return apArg1;
}
}   // namespace f4m_14063a580

// @f4 0x14063a590
// BSTScatterTableKernel<BSTScatterTableTraits<hknpBodyId,hknpBodyId,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<hknpBodyId>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBodyId,hknpBod   bstscattertable.h:236
namespace f4m_14063a5a0 {
struct HashEntry_14063a5a0
{
    uint64_t value;     // 00
    HashEntry_14063a5a0* next;    // 08
};

struct HashTable_14063a5a0
{
    uint32_t unk00;       // 00
    uint32_t capacity;    // 04
    uint32_t freeCount;   // 08
    uint32_t freeOffset;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
HashEntry_14063a5a0* BSTScatterTableKernel_GetNewEntry(HashTable_14063a5a0* table, HashEntry_14063a5a0* entries)
{
    HashEntry_14063a5a0* result = 0;
    if (table->freeCount != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeOffset = (table->freeOffset - 1) & mask;
            HashEntry_14063a5a0* entry = &entries[table->freeOffset];
            if (entry->next == 0) {
                result = entry;
            }
        } while (result == 0);
        --table->freeCount;
    }
    return result;
}
}   // namespace f4m_14063a5a0

// @f4 0x14063a5e0
// BSTScatterTableKernel<BSTScatterTableTraits<hknpBodyId,hknpBodyId,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<hknpBodyId>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBodyId,hknpBod   bstscattertable.h:171
namespace f4m_14063a5f0 {
// One entry of the array.  src: reasoned name
struct Entry
{
    uint8_t m_auGap00[8];
    void* m_pField08;    // 0x08
};

// src: reasoned name — skips the entries whose 0x08 field is set.
Entry* BSTScatterTableKernel_GetOccupied(Entry* position, Entry* end)
{
    for (;;)
    {
        bool stop = position >= end || position->m_pField08 != NULL;
        if (stop)
            break;

        ++position;
    }

    return position;
}
}   // namespace f4m_14063a5f0

// @f4 0x14063a600
// BSTScatterTableKernel<BSTScatterTableTraits<hknpBodyId,hknpBodyId,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<hknpBodyId>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBodyId,hknpBod   bstscattertable.h:217
namespace f4m_14063a610 {
uint64_t BSTScatterTableKernel_HashToEntry(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x4);
    return (((static_cast<uint64_t>((value1 - 1)) & static_cast<uint64_t>(static_cast<uint32_t>(arg3))) << 4) + arg2);
}
}   // namespace f4m_14063a610

// @f4 0x14063a620
// BSTScatterTableKernel<BSTScatterTableTraits<hknpBodyId,hknpBodyId,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<hknpBodyId>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBodyId,hknpBod   bstscattertable.h:213
namespace f4m_14063a630 {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace f4m_14063a630

// @f4 0x14063a630
// BSTArray<BSTTuple<hknpBodyId,hknpBodyId>,BSTArrayHeapAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_14063a640 {
// BSTArray_InitialReserve: passes a count to the BSTArrayBase operation BSTArrayBase_InitialReserve for an array of 8-byte items, with a functor
// that lets it grow or free the array's BSTArrayHeapAllocator block.
// src: reasoned (the shape of a BSTArray member; BSTArrayBase and BSTArrayAllocatorFunctor from the shared header)

uint32_t BSTArrayBase_InitialReserve(BSTArrayBase* a_base, BSTArrayBase::IAllocatorFunctor& a_allocator, uint32_t a_count, uint32_t a_itemSize);

struct Array_14063a640 {
    void BSTArray_InitialReserve(uint32_t a_count);

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;  // 10
};

void Array_14063a640::BSTArray_InitialReserve(uint32_t a_count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, a_count, 8);
}
}   // namespace f4m_14063a640

// @f4 0x14063a690
// BSTScatterTableKernel<BSTScatterTableTraits<hknpBodyId,hknpBodyId,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<hknpBodyId>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBodyId,hknpBod   bstscattertable.h:148
namespace f4m_14063a6a0 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor()
{
}
}   // namespace f4m_14063a6a0

// @f4 0x14063a6a0
// BSTScatterTableEntry<hknpBodyId,hknpBodyId,BSTSetKeyValuePolicy>::QKey   bstscattertable.h:77
namespace f4m_14063a6b0 {
// Returns the object itself.
void* BSTScatterTableEntry_QKey(void* self) { return self; }
}   // namespace f4m_14063a6b0

// @f4 0x14063a6b0
// BSTSetKeyValuePolicy<hknpBodyId,hknpBodyId>::QKey   bstset.h:32
namespace f4m_14063a6c0 {
// Returns the object itself.
void* BSTSetKeyValuePolicy_QKey(void* self) { return self; }
}   // namespace f4m_14063a6c0

// @f4 0x14063a6c0
// BSTSetBase<BSTSetTraits<hknpBodyId,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator> >::QSize   bstset.h:91
namespace f4m_14063a6d0 {
// Answers the span between the two boundary fields (+0x0C raised, +0x10 lowered).
int BSTSetBase_QSize(const int* bounds)
{
    return bounds[3] - bounds[4];
}
}   // namespace f4m_14063a6d0

// @f4 0x14063a6d0
// BSTScatterTableBase<BSTScatterTableTraits<hknpBodyId,hknpBodyId,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<hknpBodyId>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBodyId,hknpBodyI   bstscattertable.h:1243
namespace f4m_14063a6e0 {
struct Record_14063a6e0
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
};
unsigned int BSTScatterTableBase_QSizeImpl(const Record_14063a6e0* record)
{
    return record->unk04 - record->unk08;
}
}   // namespace f4m_14063a6e0

// @f4 0x14063a6e0
// BSTScatterTableKernel<BSTScatterTableTraits<hknpBodyId,hknpBodyId,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<hknpBodyId>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBodyId,hknpBod   bstscattertable.h:163
namespace f4m_14063a6f0 {
extern void* DAT_1437187b8;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1437187b8.
void* BSTScatterTableKernel_QTerminatorAddr()
{
    return &DAT_1437187b8;
}
}   // namespace f4m_14063a6f0

// @f4 0x14063a6f0
// BSTScatterTableEntry<hknpBodyId,hknpBodyId,BSTSetKeyValuePolicy>::QValue   bstscattertable.h:78
namespace f4m_14063a700 {
// Returns the object itself.
void* BSTScatterTableEntry_QValue(void* self) { return self; }
}   // namespace f4m_14063a700

// @f4 0x14063a700
// BSTSetKeyValuePolicy<hknpBodyId,hknpBodyId>::QValue   bstset.h:33
namespace f4m_14063a710 {
// Returns the object itself.
void* BSTSetKeyValuePolicy_QValue(void* self) { return self; }
}   // namespace f4m_14063a710

// @f4 0x14063a830
// BSTScatterTableKernel<BSTScatterTableTraits<hknpBodyId,hknpBodyId,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<hknpBodyId>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBodyId,hknpBod   bstscattertable.h:370
namespace f4m_14063a840 {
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
}   // namespace f4m_14063a840

// @f4 0x14063a9c0
// BSTScatterTableBase<BSTScatterTableTraits<hknpBodyId,hknpBodyId,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<hknpBodyId>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBodyId,hknpBodyI   bstscattertable.h:1077
namespace f4m_14063a9d0 {
// A hash map whose entry table sits at +0x20.
struct HashMap_14063a9d0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_14063a9d0* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash(HashMap_14063a9d0* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_2(HashMap_14063a9d0* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash(map);
    }
}
}   // namespace f4m_14063a9d0

// @f4 0x14063ab20
// hkArrayBase<hknpBodyId>::_reserve   hkarray.inl:76
namespace f4m_14063ab30 {
struct ArrayAllocator;

struct ReserveResult
{
    int32_t code;
};

struct IndexArray
{
    int32_t* entries;
    int32_t count;
    uint32_t capacityAndFlags;
};

ReserveResult* hkArrayUtil_reserve(ReserveResult* result, ArrayAllocator* allocator,
                           IndexArray* array, int32_t capacity, int32_t elementSize);

ReserveResult* hkArrayBase_reserve(IndexArray* array, ReserveResult* result,
                            ArrayAllocator* allocator, int32_t requested)
{
    const int32_t capacity = array->capacityAndFlags & 0x3fffffffu;
    if (capacity < requested)
    {
        const int32_t doubled = capacity * 2;
        const int32_t grown = requested < doubled ? doubled : requested;
        hkArrayUtil_reserve(result, allocator, array, grown, sizeof(*array->entries));
    }
    else
    {
        result->code = 0;
    }
    return result;
}
}   // namespace f4m_14063ab30

// @f4 0x14063ab80
// hknpWorld::accessBody   hknpworld.inl:137
namespace f4m_14063ab90 {
// addr: 0x14005b500
// src: PC_PDB_2019 0x14005b500
// src: public symbol name, PC_PDB_2019 0x14005b500
// hknpWorld::getBodyUnchecked(bodyId): read-locked body lookup by body id

struct hknpBody_14005b500 {
    char pad[0x90];
};

struct hknpBodyId_14005b500 {
    int32_t value;
};

struct hknpThreadSafetyCheck_14005b500 {
    char pad[1];
};

extern "C" {
// acquireReadAccess
void hknpThreadSafetyCheck_acquireWriteAccess(hknpThreadSafetyCheck_14005b500* check) throw();
// releaseReadAccess
void hknpThreadSafetyCheck_releaseWriteAccess(hknpThreadSafetyCheck_14005b500* check) throw();
}

struct ReadAccessGuard_14005b500 {
    hknpThreadSafetyCheck_14005b500& check;

    ReadAccessGuard_14005b500(hknpThreadSafetyCheck_14005b500& c) : check(c)
    {
        hknpThreadSafetyCheck_acquireWriteAccess(&check);
    }

    ~ReadAccessGuard_14005b500()
    {
        hknpThreadSafetyCheck_releaseWriteAccess(&check);
    }

private:
    ReadAccessGuard_14005b500& operator=(const ReadAccessGuard_14005b500&);
};

struct hknpWorld_14005b500 {
    char pad000[0x20];
    hknpBody_14005b500* bodies;
    char pad028[0x690 - 0x28];
    mutable hknpThreadSafetyCheck_14005b500 safetyCheck;

    const hknpBody_14005b500& hknpWorld_accessBody(hknpBodyId_14005b500 bodyId) const;
};

const hknpBody_14005b500& hknpWorld_14005b500::hknpWorld_accessBody(hknpBodyId_14005b500 bodyId) const
{
    ReadAccessGuard_14005b500 guard(safetyCheck);
    return bodies[bodyId.value];
}
}   // namespace f4m_14063ab90

// @f4 0x14063ae70
// hkRefPtr<hknpConvexShape const >::setAndDontIncrementRefCount   hkrefptr.inl:139
namespace f4m_14063ae80 {
// Object with a 16-bit reference count in the low half of the word at +0x08; the upper half (+0x0A) is non-zero
// while the object is counted.
class RefCountedObject
{
public:
    virtual ~RefCountedObject();
    virtual void Unk_08();
    virtual void Unk_10();
    virtual void DeleteThis();

    union
    {
        long refCountAndFlags;  // 08
        struct
        {
            uint16_t refCount;  // 08
            uint16_t flags;     // 0A
        };
    };
};

void hkRefPtr_setAndDontIncrementRefCount(RefCountedObject** slot, RefCountedObject* object)
{
    RefCountedObject* old = *slot;
    if (old && old != object && old->flags != 0)
    {
        long expected;
        long desired;
        do
        {
            expected = old->refCountAndFlags;
            desired = (((expected - 1) ^ expected) & 0xFFFF) ^ expected;
        } while (_InterlockedCompareExchange(&old->refCountAndFlags, desired, expected) != expected);
        if ((uint16_t)desired == 0)
            old->DeleteThis();
    }
    *slot = object;
}
}   // namespace f4m_14063ae80
