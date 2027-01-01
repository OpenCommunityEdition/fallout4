#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <stdint.h>
#include <string.h>
#include <new>
#include <atomic>
#include "BSTArray.h"
#include <DirectXMath.h>

// @f4 0x14067fe10
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14067fe20 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_3917b636_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_14067fe20

// @f4 0x14067fe60
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14067fe70 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(DispatchSink* sink, Record* record);

bool lambda_4b841932_op_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_14067fe70

// @f4 0x14067feb0
// BSFaceGenModelMap::BSFaceGenModelMap   bsfacegenmodelmap.cpp:29
namespace f4m_14067fec0 {
class BSFixedString;
template <class T> class NiPointer;

class BSReadWriteLock {
    uint32_t writerThread;
    volatile uint32_t lockState;

public:
    BSReadWriteLock();
};

template <class Key, class Value> struct BSTScatterTableEntry;
template <class Key, class Value> struct BSTScatterTableTraits {};
template <class Key> struct BSTScatterTableDefaultHashPolicy {};
template <class Key, class Value> struct BSTHashMapTraits {};

template <class Key, class Value> class BSTScatterTableKernel
    : BSTScatterTableTraits<Key, Value>, BSTScatterTableDefaultHashPolicy<Key> {
    typedef BSTScatterTableEntry<Key, Value> Entry;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    const Entry* terminator;

protected:
    explicit BSTScatterTableKernel(const Entry* endEntry)
        : size(0), freeCount(0), lastFree(0), terminator(endEntry) {}
};

template <class Entry> struct BSTScatterTableHeapAllocator {};

template <class Key, class Value> class BSTDefaultScatterTable : BSTScatterTableKernel<Key, Value> {
    typedef BSTScatterTableEntry<Key, Value> Entry;
    BSTScatterTableHeapAllocator<Entry> allocator;
    Entry* entries;

protected:
    explicit BSTDefaultScatterTable(const Entry* endEntry)
        : BSTScatterTableKernel<Key, Value>(endEntry), entries(nullptr) {}
};

template <class Key, class Value, template <class, class> class Table> class BSTHashMap
    : BSTHashMapTraits<Key, Value>, Table<Key, Value> {
public:
    explicit BSTHashMap(const BSTScatterTableEntry<Key, Value>* endEntry) : Table<Key, Value>(endEntry) {}
};

class BSFaceGenModelMap {
public:
    class Entry;
    BSFaceGenModelMap();

private:
    BSTHashMap<BSFixedString, NiPointer<Entry>, BSTDefaultScatterTable> Map;
    BSReadWriteLock Lock;
    bool bHasFaceGenData;
};

extern "C" const BSTScatterTableEntry<BSFixedString, NiPointer<BSFaceGenModelMap::Entry>> DAT_1437340b0;

// src: PC_PDB_2019 0x14067fec0
BSFaceGenModelMap::BSFaceGenModelMap()
    : Map(&DAT_1437340b0), Lock(BSReadWriteLock()), bHasFaceGenData(false)
{
    static_assert(offsetof(BSFaceGenModelMap, Lock) == 0x30, "FaceGen map lock layout");
    static_assert(offsetof(BSFaceGenModelMap, bHasFaceGenData) == 0x38, "FaceGen data flag layout");
}
}   // namespace f4m_14067fec0

// @f4 0x14067fef0
// BSFaceGenModelMap::~BSFaceGenModelMap   bsfacegenmodelmap.cpp:33
namespace f4m_14067ff00 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_dtor(void*);

void BSFaceGenModelMap_dtor(Object* apArg1)
{
    BSTScatterTableBase_dtor(&apArg1->m8);
}
}   // namespace f4m_14067ff00

// @f4 0x140680a10
// BSFaceGenModelMap::Remove   bsfacegenmodelmap.cpp:58
namespace f4m_140680a20 {
class BSReadWriteLock
{
public:
    void BSReadWriteLock_LockForWrite() throw();     // LockForWrite
    void UnlockWrite() throw();

    uint32_t writerThread;
    volatile uint32_t lockCount;
};

struct BSAutoWriteLock_140680a20
{
    explicit BSAutoWriteLock_140680a20(BSReadWriteLock* lock) throw() : lock(lock) { lock->BSReadWriteLock_LockForWrite(); }
    ~BSAutoWriteLock_140680a20() throw()
    {
        if (lock)
            lock->UnlockWrite();
    }

    BSReadWriteLock* lock;
};

void BSCRC32_GenerateCRC(uint32_t& crc, uint64_t data, uint32_t seed) throw();

struct Table_140680a20
{
    char pad00[0x20];
    void* entries;          // 0x20
    bool BSTScatterTableKernel_ConditionalRemoveAt(void* entries, uint32_t hash, const uint64_t* key, void* out) throw();
};

struct Registry_140680a20
{
    char pad00[8];
    Table_140680a20 table;  // 0x08
    BSReadWriteLock lock;   // 0x30

    bool BSFaceGenModelMap_Remove(const uint64_t* key);
};

bool Registry_140680a20::BSFaceGenModelMap_Remove(const uint64_t* key)
{
    BSAutoWriteLock_140680a20 guard(&lock);
    Table_140680a20* t = &table;
    uint32_t hash;
    BSCRC32_GenerateCRC(hash, *key, 0);
    bool out;
    return t->BSTScatterTableKernel_ConditionalRemoveAt(t->entries, hash, key, &out);
}
}   // namespace f4m_140680a20

// @f4 0x140680aa0
// <lambda_944c6d90155441a09a4324cb1393e6ae>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140680ab0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458d08a0;
void BSResource_Streamer_RescheduleEntry_2(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_944c6d90_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_2(&DAT_1458d08a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140680ab0

// @f4 0x140680b30
// <lambda_49cf2494afbb2c22c70d5511f514e0e3>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140680b40 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1458d08a0;

void BSResource_EntryDBBase_ForceLoadEntry_2(DispatchSink* sink, Record* record);

bool lambda_49cf2494_op_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458d08a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_140680b40

// @f4 0x140680b80
// <lambda_49cf2494afbb2c22c70d5511f514e0e3>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140680b90 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458d08a0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_49cf2494(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458d08a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140680b90

// @f4 0x140680d30
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,NiPointer<BSFaceGenModelMap::Entry>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocat   bstscattertable.h:342
namespace f4m_140680d40 {
struct NiRefObject
{
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long refCount;
};

struct RefPtr_140680d40
{
    NiRefObject* object;

    RefPtr_140680d40& operator=(NiRefObject* rhs)
    {
        NiRefObject* old = object;
        if (old != rhs)
        {
            if (rhs)
                _InterlockedIncrement(&rhs->refCount);
            object = rhs;
            if (old && _InterlockedDecrement(&old->refCount) == 0)
                old->DeleteThis();
        }
        return *this;
    }
};

struct HashEntry
{
    unsigned __int64 key;
    NiRefObject* value;
    HashEntry* next;
};

struct HashTable
{
    unsigned int pad0;
    unsigned int capacity;
    unsigned __int64 free;
    HashEntry* eol;

    bool Get(HashEntry* entries, unsigned int hash, const unsigned __int64* key, RefPtr_140680d40& out);
};

bool HashTable::Get(HashEntry* entries, unsigned int hash, const unsigned __int64* key, RefPtr_140680d40& out)
{
    HashEntry* found = 0;
    if (entries)
    {
        HashEntry* entry = &entries[hash & (capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == *key)
                {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != eol);
        }
    }
    bool result = found != 0;
    if (result)
        out = found->value;
    return result;
}
}   // namespace f4m_140680d40

// @f4 0x140680eb0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,NiPointer<BSFaceGenModelMap::Entry>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocat   bstscattertable.h:438
namespace f4m_140680ec0 {
struct FixedStr_140680ec0;
extern "C" void BSFixedString_ctor(FixedStr_140680ec0* dst, const FixedStr_140680ec0* src);

struct FixedStr_140680ec0 {
    void* pData;
    __forceinline FixedStr_140680ec0(const FixedStr_140680ec0& o) { BSFixedString_ctor(this, &o); }
};

struct NiObj_140680ec0 {
    virtual ~NiObj_140680ec0();
    virtual void DeleteThis();
    volatile long refCount;
};

struct NiPtr_140680ec0 {
    NiObj_140680ec0* ptr;

    __forceinline NiPtr_140680ec0& operator=(const NiPtr_140680ec0& other) {
        NiObj_140680ec0* old = ptr;
        NiObj_140680ec0* p = other.ptr;
        if (old != p) {
            if (p) {
                _InterlockedIncrement(&p->refCount);
            }
            ptr = p;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                old->DeleteThis();
            }
        }
        return *this;
    }

    __forceinline NiPtr_140680ec0(const NiPtr_140680ec0& other) : ptr(other.ptr) {
        NiObj_140680ec0* p = other.ptr;
        if (p) {
            _InterlockedIncrement(&p->refCount);
        }
        ptr = p;
    }
};

struct ScatterEntry_140680ec0;
extern "C" void BSTScatterTableKernel_ConstructEntry(ScatterEntry_140680ec0* dst, ScatterEntry_140680ec0* next, const FixedStr_140680ec0* key, const NiPtr_140680ec0* value);

struct ScatterEntry_140680ec0 {
    FixedStr_140680ec0 key;
    NiPtr_140680ec0 value;
    ScatterEntry_140680ec0* next;

    __forceinline ScatterEntry_140680ec0(ScatterEntry_140680ec0* nextEntry, const FixedStr_140680ec0& newKey, const NiPtr_140680ec0& newValue)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_140680ec0;
extern ScatterEntry_140680ec0* BSTScatterTableKernel_GetNewEntry(ScatterTable_140680ec0* table, ScatterEntry_140680ec0* entries);
extern void BSCRC32_GenerateCRC(uint32_t* outHash, void* key, uint32_t seed);

struct ScatterTable_140680ec0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_140680ec0* sentinel;
    bool SetAt(ScatterEntry_140680ec0* entries, uint32_t hash, const FixedStr_140680ec0* key, const NiPtr_140680ec0* value);
};

// src: PC_PDB_2019 0x140680ec0
bool ScatterTable_140680ec0::SetAt(ScatterEntry_140680ec0* entries, uint32_t hash, const FixedStr_140680ec0* key, const NiPtr_140680ec0* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_140680ec0* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_140680ec0(sentinel, *key, *value);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_140680ec0* cur = entry;
            do {
                if (cur->key.pData == key->pData) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_140680ec0* freeEntry = BSTScatterTableKernel_GetNewEntry(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key.pData, 0);
                    ScatterEntry_140680ec0* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        BSTScatterTableKernel_ConstructEntry(freeEntry, entry->next, key, value);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_140680ec0), entry, sizeof(ScatterEntry_140680ec0));
                        home->next = freeEntry;
                        BSTScatterTableKernel_ConstructEntry(entry, sentinel, key, value);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140680ec0

// @f4 0x140681060
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,NiPointer<BSFaceGenModelMap::Entry>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator   bstscattertable.h:1058
namespace f4m_140681070 {
// Header of a scatter (open hash) table: only the slot array pointer is used here.
struct ScatterTableHeader20 {
    uint8_t pad00[0x20];  // 00
    void* entries;      // 20  slot array
};

void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);  // hashes a 64-bit key
bool BSTScatterTableKernel_SetAt(ScatterTableHeader20* table, void* entries, uint32_t hash, const uint64_t* key, void* arg1, void* arg2);  // tries to insert
void BSTScatterTableBase_Rehash(ScatterTableHeader20* table);  // grows the table

// The table's hash of a key.
inline uint32_t HashKey_141b10830(uint64_t key)
{
    uint32_t result;
    BSCRC32_GenerateCRC(&result, key, 0);
    return result;
}

// src: reasoned name (real name unknown). Hashes the key, then inserts it, growing the table until the insert finds room.
void BSTScatterTableBase_SetAtImpl(ScatterTableHeader20* table, const uint64_t* key, void* arg1, void* arg2)
{
    const uint32_t hash = HashKey_141b10830(*key);
    while (!BSTScatterTableKernel_SetAt(table, table->entries, hash, key, arg1, arg2)) {
        BSTScatterTableBase_Rehash(table);
    }
}
}   // namespace f4m_140681070

// @f4 0x140681190
// BSTScatterTableDefaultKVStorage<BSFixedString,NiPointer<BSFaceGenModelMap::Entry> >::BSTScatterTableDefaultKVStorage<BSFixedString,NiPointer<BSFaceGenModelMap::Entry> >   bstscattertable.h:1611
namespace f4m_1406811a0 {
struct FixedString;

void BSFixedString_ctor(FixedString* string, const char* text);

// Interned engine string (BSFixedString).
struct FixedString
{
    const char* data;

    FixedString(const char* text) { BSFixedString_ctor(this, text); }
};

// Reference-counted object (NiRefObject layout).
struct RefObject
{
    virtual ~RefObject();

    long refCount;  // 0x08
};

// Counted pointer: copying takes a reference.
struct RefPointer
{
    RefObject* object;

    RefPointer(const RefPointer& other) : object(other.object) { Attach(other.object); }

    // Takes a reference on the new object and points at it.
    void Attach(RefObject* newObject)
    {
        if (newObject)
            _InterlockedIncrement(&newObject->refCount);
        object = newObject;
    }
};

// A name paired with a counted object.
struct NamedReference
{
    FixedString name;
    RefPointer object;  // 0x08

    NamedReference(const char* text, const RefPointer& source) : name(text), object(source) {}

    NamedReference* BSTScatterTableDefaultKVStorage_ctor(const char* text, const RefPointer& source);
};

// Constructor: interns the name and takes a reference on the object.
NamedReference* NamedReference::BSTScatterTableDefaultKVStorage_ctor(const char* text, const RefPointer& source)
{
    this->NamedReference::NamedReference(text, source);
    return this;
}
}   // namespace f4m_1406811a0

// @f4 0x1406811d0
// BSTScatterTableEntry<BSFixedString,NiPointer<BSFaceGenModelMap::Entry>,BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry<BSFixedString,NiPointer<BSFaceGenModelMap::Entry>,BSTScatterTableDefaultKV   bstscattertable.h:70
namespace f4m_1406811e0 {
void BSFixedString_ctor(uint64_t, uint64_t);

int64_t BSTScatterTableEntry_ctor(int64_t argument1,uint64_t argument2,uint64_t argument3,int64_t *argument4)

{
  int64_t value1;
  
  BSFixedString_ctor((uint64_t)(argument1),(uint64_t)(argument3));
  *(int64_t *)(argument1 + 8) = *argument4;
  value1 = *argument4;
  if (value1 != 0) {
        _InterlockedIncrement((long *)((int *)(value1 + 8)));
  }
  *(int64_t *)(argument1 + 8) = value1;
  *(uint64_t *)(argument1 + 0x10) = argument2;
  return argument1;
}
}   // namespace f4m_1406811e0

// @f4 0x1406812f0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,NiPointer<BSFaceGenModelMap::Entry>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator   bstscattertable.h:1024
namespace f4m_140681300 {
struct Object3
{
    virtual void vf0();
    virtual void* vf1();
    int m8;
};

struct Object2
{
    uint8_t pad0[0x8];
    Object3* m8;
    void* m10;
};

struct Object
{
    uint8_t pad0[0x4];
    int m4;
    uint8_t pad8[0x4];
    int mc;
    uint8_t pad10[0x10];
    void* m20;
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BSTScatterTableKernel_NoOpFunctor(void*, void*);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*);

void BSTScatterTableBase_dtor(Object* apArg1)
{
    Object2* pTable = (Object2*)apArg1->m20;
    void* zero = nullptr;
    if (pTable != nullptr)
    {
        uint32_t count = (uint32_t)apArg1->m4;
        if (count != 0)
        {
            do
            {
                --count;
                if (pTable->m10 != zero)
                {
                    BSTScatterTableKernel_NoOpFunctor(pTable, (uint8_t*)pTable + 8);
                    Object3* value = pTable->m8;
                    pTable->m10 = zero;
                    if (value != nullptr)
                    {
                        long refCount = _InterlockedDecrement((long*)&value->m8);
                        if (refCount == 0)
                        {
                            value->vf1();
                        }
                    }
                    BSFixedString_dtor(pTable);
                }
                pTable = (Object2*)((uint8_t*)pTable + 0x18);
            } while (count != 0);
        }
        Object2* block = (Object2*)apArg1->m20;
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, block, 0);
        *(void**)((uint8_t*)apArg1 + 4) = zero;
        apArg1->m20 = zero;
        apArg1->mc = 0;
        return;
    }
    *(void**)((uint8_t*)apArg1 + 4) = zero;
    apArg1->mc = 0;
}
}   // namespace f4m_140681300

// @f4 0x1406813c0
// BSTScatterTableDefaultKVStorage<BSFixedString,NiPointer<BSFaceGenModelMap::Entry> >::~BSTScatterTableDefaultKVStorage<BSFixedString,NiPointer<BSFaceGenModelMap::Entry> >
namespace f4m_1406813d0 {
struct RefCounted
{
    virtual ~RefCounted();
    virtual void DeleteThis();
    volatile long referenceCount;
};

struct Object
{
    void* dispatch;
    RefCounted* retained;
};

void BSFixedString_dtor(Object* object);

void BSTScatterTableDefaultKVStorage_dtor(Object* object)
{
    RefCounted* retained = object->retained;
    if (retained && !_InterlockedDecrement(&retained->referenceCount))
        retained->DeleteThis();
    BSFixedString_dtor(object);
}
}   // namespace f4m_1406813d0

// @f4 0x1406813f0
// BSTScatterTableEntry<BSFixedString,NiPointer<BSFaceGenModelMap::Entry>,BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry<BSFixedString,NiPointer<BSFaceGenModelMap::Entry>,BSTScatterTableDefaultK   bstscattertable.h:73
namespace f4m_140681400 {
uint64_t BSFixedString_dtor(uint64_t);
class DispatchInterface140681400_23 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t BSTScatterTableEntry_dtor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = 0;
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    if (value2 == 0) {
        return BSFixedString_dtor(arg1);
    }
    const uint32_t atomicValue3 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value2 + 0x8)->fetch_sub(1) - 1);
    if (atomicValue3 != 0) {
        return BSFixedString_dtor(arg1);
    }
    reinterpret_cast<DispatchInterface140681400_23*>(value2)->Invoke();
    return BSFixedString_dtor(arg1);
}
}   // namespace f4m_140681400

// @f4 0x140681470
// BSFaceGenModelMap::Entry::~Entry
namespace f4m_140681480 {
// The live-object counter every reference-counted engine object updates.
// src: reasoned name (incremented by the constructors, dropped by this
// destructor and by the other NiRefObject-derived destructors)
extern long NiRefObject_ms_uiObjects;

// The engine's base class for reference-counted objects: the vtable at 0, the
// count at 8, and a virtual delete that frees the object.  src: RTTI
// (??_7NiRefObject@@6B@, slots: deleting destructor, DeleteThis)
struct NiRefObject {
    long refCount;  // 0x08

    virtual ~NiRefObject() throw()
    {
        _InterlockedDecrement(&NiRefObject_ms_uiObjects);
    }
    virtual void DeleteThis();
};

// A pointer that drops its reference when it goes away.  src: Fallout 3 /
// New Vegas twin (Gamebryo NiPointer)
struct NiPointer {
    NiRefObject* object;  // 0x00

    ~NiPointer() throw()
    {
        NiRefObject* old = object;
        if (old != 0 && _InterlockedDecrement(&old->refCount) == 0) {
            void** vtbl = *reinterpret_cast<void***>(old);
            reinterpret_cast<void(__fastcall*)(NiRefObject*)>(vtbl[1])(old);
        }
    }
};

namespace BSFaceGenModelMap {

// One map entry of the face-gen model map.  src: RTTI
// (??_7Entry@BSFaceGenModelMap@@6B@)
struct Entry : NiRefObject {
    NiPointer model;  // 0x10
};

// The entry's destructor is implicitly declared; this reference keeps the
// unit's out-of-line copy of it (a stack object makes the compiler emit the
// constructor and the destructor rather than delete them with the code).
inline void TouchEntry()
{
    Entry entry;
    (void)entry;
}

}  // namespace BSFaceGenModelMap

void (*g_touchEntry)() = &BSFaceGenModelMap::TouchEntry;
}   // namespace f4m_140681480

// @f4 0x1406814c0
// BSTScatterTableEntry<BSFixedString,NiPointer<BSFaceGenModelMap::Entry>,BSTScatterTableDefaultKVStorage>::operator=   bstscattertable.h:75
namespace f4m_1406814d0 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};
// The base part (one pointer-sized field); BSFixedString_op_assign copies it from another.
struct CopiedBase814d0
{
	void* unk00;  // 00

	void BSFixedString_op_assign(const CopiedBase814d0& a_source);
};

// A record over that base: a reference-counted pointer at +8 and a pointer-sized value at +0x10. BSTScatterTableEntry_op_assign is its
// copy assignment: the base part, the pointer as a counted assignment written out, then the value; returns *this.
struct PointerRecord814d0 : CopiedBase814d0
{
	NiPointer<NiRefObject> m_object;  // 08
	void*                  m_value;   // 10

	PointerRecord814d0& BSTScatterTableEntry_op_assign(const PointerRecord814d0& a_source);
};

PointerRecord814d0& PointerRecord814d0::BSTScatterTableEntry_op_assign(const PointerRecord814d0& a_source)
{
	CopiedBase814d0::BSFixedString_op_assign(a_source);
	NiRefObject* old = m_object.m_object;
	NiRefObject* object = a_source.m_object.m_object;
	if (old != object) {
		if (object) {
			_InterlockedIncrement(&object->m_refCount);
		}
		m_object.m_object = object;
		if (old) {
			old->DecRefCount();
		}
	}
	m_value = a_source.m_value;
	return *this;
}
}   // namespace f4m_1406814d0

// @f4 0x140681520
// NiPointer<BSFaceGenModel>::operator=   nismartpointer.h:143
namespace f4m_140681530 {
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
}   // namespace f4m_140681530

// @f4 0x140681560
// NiPointer<BSFaceGenModelMap::Entry>::operator=   nismartpointer.h:143
namespace f4m_140681570 {
class OwnedRef {
public:
    virtual ~OwnedRef();
    virtual void OnLastReference();
    volatile long referenceCount;
};

// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** NiPointer_op_assign_2(OwnedRef** destination, OwnedRef* const* source) {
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
}   // namespace f4m_140681570

// @f4 0x140681600
// BSTScatterTableEntry<BSFixedString,NiPointer<BSFaceGenModelMap::Entry>,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_140681610 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    Object2* m8; // +0x8
    void* m10; // +0x10
};

struct Object2
{
    virtual void vf0();
    virtual void* vf1(int);
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSFixedString_dtor(void*);

void* BSTScatterTableEntry_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m10 = 0;
    if (apArg1->m8 != 0)
    {
        Object2* value = apArg1->m8;
        if (_InterlockedDecrement((long*)&apArg1->m8->m8) == 0)
        {
            value->vf1(apArg2);
        }
    }
    BSFixedString_dtor(apArg1);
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
}   // namespace f4m_140681610

// @f4 0x140681680
// BSFaceGenModelMap::Entry::`scalar deleting destructor'
namespace f4m_140681690 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    Object2* m10; // +0x10
};

struct Object2
{
    virtual void vf0();
    virtual void* vf1(int);
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern int NiRefObject_ms_uiObjects;
extern unsigned char DAT_142c4cc38[];
extern unsigned char DAT_1438cc980[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* BSFaceGenModelMap_Entry_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    if (apArg1->m10 != 0)
    {
        Object2* value = apArg1->m10;
        if (_InterlockedDecrement((long*)&apArg1->m10->m8) == 0)
        {
            value->vf1(apArg2);
        }
    }
    apArg1->m0 = DAT_142c4cc38;
    _InterlockedDecrement((long*)&NiRefObject_ms_uiObjects);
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
}   // namespace f4m_140681690

// @f4 0x140681710
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString,NiPointer<BSFaceGenModelMap::Entry>,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_140681720 {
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
}   // namespace f4m_140681720

// @f4 0x1406817e0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,NiPointer<BSFaceGenModelMap::Entry>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocat   bstscattertable.h:209
namespace f4m_1406817f0 {
extern "C" void BSFixedString_ctor(void* dst, void* src);

struct Ref_1406817f0 {
    uint64_t unk00;
    volatile long refcount;
};

struct Obj_1406817f0 {
    uint64_t unk00;
    Ref_1406817f0* ref;
    void* unk10;
};

static __forceinline void SetRef_1406817f0(Ref_1406817f0** dst, Ref_1406817f0** src) {
    Ref_1406817f0* r = *src;
    *dst = r;
    r = *src;
    if (r) {
        _InterlockedIncrement(&r->refcount);
    }
    *dst = r;
}

void BSTScatterTableKernel_ConstructEntry(Obj_1406817f0* self, void* a1, void* a2, Ref_1406817f0** a3) {
    if (!self) {
        return;
    }
    BSFixedString_ctor(self, a2);
    SetRef_1406817f0(&self->ref, a3);
    self->unk10 = a1;
}
}   // namespace f4m_1406817f0

// @f4 0x140681840
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString,NiPointer<BSFaceGenModelMap::Entry>,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_140681850 {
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
}   // namespace f4m_140681850

// @f4 0x140681880
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,NiPointer<BSFaceGenModelMap::Entry>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocat   bstscattertable.h:211
namespace f4m_140681890 {
extern "C" void BSFixedString_dtor(void* self);

struct FUN_140681400_Struct
{
    uint64_t unk00;
    void* unk08;
    uint64_t unk10;
};

extern "C" void BSTScatterTableKernel_DestructEntry(FUN_140681400_Struct* self)
{
    self->unk10 = 0;
    void* p = self->unk08;
    if (p != nullptr) {
        long* refcount = reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(p) + 8);
        if (_InterlockedDecrement(refcount) == 0) {
            void** vtable = *reinterpret_cast<void***>(p);
            reinterpret_cast<void(*)(void*)>(vtable[1])(p);
        }
    }
    BSFixedString_dtor(self);
}
}   // namespace f4m_140681890

// @f4 0x140681920
// BSTHashMapBase<BSTHashMapTraits<BSFixedString,NiPointer<BSFaceGenModelMap::Entry>,BSTDefaultScatterTable<BSFixedString,NiPointer<BSFaceGenModelMap::Entry> > > >::GetAt   bsthashmap.h:211
namespace f4m_140681930 {
struct FaceGenKey;
struct FaceGenResource;

struct FaceGenCacheEntry
{
    const FaceGenKey* key;
    FaceGenResource* resource;
    FaceGenCacheEntry* next;
};

struct FaceGenCacheTable
{
    uint32_t minimumCapacity;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFreeIndex;
    FaceGenCacheEntry* endOfChain;
    void* allocator;
    FaceGenCacheEntry* entries;
};

struct FaceGenCache
{
    const void* vtable;
    FaceGenCacheTable table;
};

void BSCRC32_GenerateCRC(uint32_t* hash, const FaceGenKey* key, uint32_t seed);
bool BSTScatterTableKernel_GetAt(FaceGenCacheTable* table, FaceGenCacheEntry* entries, uint32_t hash,
                   const FaceGenKey* const& key, FaceGenResource** resource);

inline uint32_t HashFaceGenKey(const FaceGenKey* key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    return hash;
}

bool BSTHashMapBase_GetAt(FaceGenCache* cache, const FaceGenKey* const& key, FaceGenResource** resource)
{
    FaceGenCacheTable& table = cache->table;
    const uint32_t hash = HashFaceGenKey(key);
    return BSTScatterTableKernel_GetAt(&table, table.entries, hash, key, resource);
}
}   // namespace f4m_140681930

// @f4 0x140681980
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,NiPointer<BSFaceGenModelMap::Entry>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocat   bstscattertable.h:301
namespace f4m_140681990 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// The slot a hash maps to.
inline ScatterEntry24* SlotFor(const ScatterTable24* table, ScatterEntry24* entries, uint32_t hash)
{
    return &entries[hash & (table->capacity - 1)];
}

// src: reasoned name. Looks up key in the chain for hash; returns its entry, or NULL.
ScatterEntry24* BSTScatterTableKernel_GetAt_2(ScatterTable24* table, ScatterEntry24* entries, uint32_t hash, const uint64_t* key)
{
    ScatterEntry24* result = NULL;
    if (entries) {
        ScatterEntry24* entry = SlotFor(table, entries, hash);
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
}   // namespace f4m_140681990

// @f4 0x1406819e0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,NiPointer<BSFaceGenModelMap::Entry>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator   bstscattertable.h:1133
namespace f4m_1406819f0 {
// BSTScatterTableBase_GetAtImpl: hash a 64-bit key, then look its owner up in a table.
// Callees: BSCRC32_GenerateCRC (hash), BSTScatterTableKernel_GetAt (table lookup).
struct TargetObj {
    char pad[0x20];
    void* table;
};

extern "C" {
uint32_t BSCRC32_GenerateCRC(uint32_t* out, uint64_t value, uint32_t seed);
bool BSTScatterTableKernel_GetAt(TargetObj* obj, void* table, uint32_t hash, void* key, void** value);
}

void BSTScatterTableBase_GetAtImpl(TargetObj* self, void* key, void** value) {
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *(uint64_t*)key, 0);
    BSTScatterTableKernel_GetAt(self, self->table, hash, key, value);
}
}   // namespace f4m_1406819f0

// @f4 0x140681a40
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,NiPointer<BSFaceGenModelMap::Entry>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocat   bstscattertable.h:236
namespace f4m_140681a50 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// src: reasoned name. Finds a free slot by walking down from the last one handed out, and counts it as used.
ScatterEntry24* BSTScatterTableKernel_GetNewEntry(ScatterTable24* table, ScatterEntry24* entries)
{
    ScatterEntry24* result = NULL;
    const uint32_t freeCount = table->freeCount;
    if (freeCount) {
        const uint32_t mask = table->capacity - 1;
        do {
            table->freeIndex = (table->freeIndex - 1) & mask;
            ScatterEntry24* entry = &entries[table->freeIndex];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        table->freeCount = freeCount - 1;
    }
    return result;
}
}   // namespace f4m_140681a50

// @f4 0x140681b90
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,NiPointer<BSFaceGenModelMap::Entry>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocat   bstscattertable.h:148
namespace f4m_140681ba0 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor()
{
}
}   // namespace f4m_140681ba0

// @f4 0x140681ba0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,NiPointer<BSFaceGenModelMap::Entry>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocat   bstscattertable.h:163
namespace f4m_140681bb0 {
extern void* DAT_1437340b0;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1437340b0.
void* BSTScatterTableKernel_QTerminatorAddr()
{
    return &DAT_1437340b0;
}
}   // namespace f4m_140681bb0

// @f4 0x140681bb0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,NiPointer<BSFaceGenModelMap::Entry>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator   bstscattertable.h:916
namespace f4m_140681bc0 {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager DAT_1438cc980;
// src: reasoned
extern "C" uint32_t DAT_1438cce00;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        return &DAT_1438cc980;
    }
};

// BSTScatterTable<uint64_t, uint64_t> entry; value type unverified  // src: modding community
struct ScatterEntry {
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_2(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint64_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash();
};

void BSTScatterTable::BSTScatterTableBase_Rehash() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_2(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_140681bc0

// @f4 0x140681ce0
// BSTHashMapBase<BSTHashMapTraits<BSFixedString,NiPointer<BSFaceGenModelMap::Entry>,BSTDefaultScatterTable<BSFixedString,NiPointer<BSFaceGenModelMap::Entry> > > >::Remove   bsthashmap.h:238
namespace f4m_140681cf0 {
struct UnkTable_140681cf0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner_140681cf0
{
    uint64_t unk00;
    UnkTable_140681cf0 table;
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_ConditionalRemoveAt(UnkTable_140681cf0* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove(UnkOwner_140681cf0* owner, uint64_t* key)
{
    UnkTable_140681cf0* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    BSTScatterTableKernel_ConditionalRemoveAt(table, table->unk20, hash, key, &result);
}
}   // namespace f4m_140681cf0

// @f4 0x140681d30
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,NiPointer<BSFaceGenModelMap::Entry>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocat   bstscattertable.h:691
namespace f4m_140681d40 {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return BSTScatterTableKernel_ConditionalRemoveAt(self, a, b, c, scratch);
}
}   // namespace f4m_140681d40

// @f4 0x140681d50
// BSTHashMapBase<BSTHashMapTraits<BSFixedString,NiPointer<BSFaceGenModelMap::Entry>,BSTDefaultScatterTable<BSFixedString,NiPointer<BSFaceGenModelMap::Entry> > > >::RemoveAt   bsthashmap.h:410
namespace f4m_140681d60 {
void BSTScatterTableBase_RemoveAtImpl(void*, void*);

void* BSTHashMapBase_RemoveAt(void* apArg1, void* apArg2)
{
    BSTScatterTableBase_RemoveAtImpl(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 8), apArg2);
    return apArg2;
}
}   // namespace f4m_140681d60

// @f4 0x140681d70
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,NiPointer<BSFaceGenModelMap::Entry>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator   bstscattertable.h:1442
namespace f4m_140681d80 {
// Reference-counted object: vtable, then the count; slot 1 deletes it.
struct RefCountedObject {
    virtual ~RefCountedObject();
    virtual void DeleteThis();
    long refCount;
};

struct StringKey {
    const char* data;
};

// One slot of the scatter table: key, value, chain link (null = slot free).
struct ScatterEntry {
    StringKey key;
    RefCountedObject* value;
    ScatterEntry* next;
};

struct ScatterTable {
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int lastFree;
    ScatterEntry* sentinel;
    void* allocator;
    ScatterEntry* entries;
};

struct ScatterIterator {
    ScatterEntry* current;
    ScatterEntry* end;
};

// First used slot at or after entry, or the iterator's end when there is none.
inline ScatterEntry* ScatterTable_SkipFree(ScatterEntry* entry, ScatterIterator* where)
{
    while (entry < where->end && entry->next == 0 && (++entry, entry >= (ScatterEntry*)0)) {
    }
    return entry;
}

void BSCRC32_GenerateCRC(unsigned int* hash, const char* data, unsigned int seed);
void BSTScatterTableEntry_op_assign(ScatterEntry* dest, ScatterEntry* source);
void BSFixedString_dtor(StringKey* key);

// Removes the entry an iterator points at and returns an iterator to the next used slot.
// src: reasoned name (scatter-table erase by iterator: unlinks the entry, releases its value and key)
ScatterIterator* ScatterTable_Erase(ScatterTable* table, ScatterIterator* result, ScatterIterator* where)
{
    ScatterEntry* entry = where->current;
    if (entry) {
        ScatterEntry* next = entry->next;
        if (next) {
            if (next == table->sentinel) {
                unsigned int hash;
                BSCRC32_GenerateCRC(&hash, entry->key.data, 0);
                ScatterEntry* bucket = &table->entries[hash & (table->capacity - 1)];
                if (bucket != entry) {
                    while (bucket->next != entry) {
                        bucket = bucket->next;
                    }
                    bucket->next = table->sentinel;
                }
                next = entry;
                ++entry;
            } else {
                BSTScatterTableEntry_op_assign(entry, next);
                if (next < entry) {
                    ++entry;
                }
            }
            RefCountedObject* value = next->value;
            next->next = 0;
            if (value && _InterlockedDecrement(&value->refCount) == 0) {
                value->DeleteThis();
            }
            BSFixedString_dtor(&next->key);
            ++table->freeCount;
        }
        entry = ScatterTable_SkipFree(entry, where);
    }
    result->end = where->end;
    result->current = entry;
    return result;
}
}   // namespace f4m_140681d80

// @f4 0x140681e70
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,NiPointer<BSFaceGenModelMap::Entry>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator   bstscattertable.h:1159
namespace f4m_140681e80 {
struct HashMap_140681e80
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	void* entries;   // 20
};

void BSCRC32_GenerateCRC(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt(HashMap_140681e80* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool BSTScatterTableBase_RemoveImpl(HashMap_140681e80* a_map, void** a_key)
{
	uint32_t hash;
	bool result;
	BSCRC32_GenerateCRC(&hash, *a_key, 0);
	return BSTScatterTableKernel_ConditionalRemoveAt(a_map, a_map->entries, hash, a_key, &result);
}
}   // namespace f4m_140681e80

// @f4 0x140681ec0
// BSTScatterTableDefaultKVStorage<BSFixedString,NiPointer<BSFaceGenModelMap::Entry> >::Set   bstscattertable.h:1621
namespace f4m_140681ed0 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};
// The base part (one pointer-sized field); BSFixedString_op_assign copies it from another.
struct CopiedBase81ed0
{
	void* unk00;  // 00

	void BSFixedString_op_assign(const CopiedBase81ed0& a_source);
};

// A record over that base with a reference-counted pointer at +8. BSTScatterTableDefaultKVStorage_Set copies the base part, then the pointer
// as a counted assignment written out.
struct PointerRecord81ed0 : CopiedBase81ed0
{
	NiPointer<NiRefObject> m_object;  // 08

	void BSTScatterTableDefaultKVStorage_Set(const PointerRecord81ed0& a_source);
};

void PointerRecord81ed0::BSTScatterTableDefaultKVStorage_Set(const PointerRecord81ed0& a_source)
{
	CopiedBase81ed0::BSFixedString_op_assign(a_source);
	NiRefObject* old = m_object.m_object;
	NiRefObject* object = a_source.m_object.m_object;
	if (old != object) {
		if (object) {
			_InterlockedIncrement(&object->m_refCount);
		}
		m_object.m_object = object;
		if (old) {
			old->DecRefCount();
		}
	}
}
}   // namespace f4m_140681ed0

// @f4 0x140681f10
// BSTScatterTableDefaultKVStorage<BSFixedString,NiPointer<BSFaceGenModelMap::Entry> >::Set   bstscattertable.h:1619
namespace f4m_140681f20 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};
// The base part (one pointer-sized field); BSFixedString_op_assign copies it from another.
struct CopiedBase81f20
{
	void* unk00;  // 00

	void BSFixedString_op_assign(const CopiedBase81f20& a_source);
};

// A record over that base with a reference-counted pointer at +8. BSTScatterTableDefaultKVStorage_Set_2 copies the base part from one source
// and takes the pointer from another (a counted assignment written out).
struct PointerRecord81f20 : CopiedBase81f20
{
	NiPointer<NiRefObject> m_object;  // 08

	void BSTScatterTableDefaultKVStorage_Set_2(const CopiedBase81f20& a_base, const NiPointer<NiRefObject>& a_object);
};

void PointerRecord81f20::BSTScatterTableDefaultKVStorage_Set_2(const CopiedBase81f20& a_base, const NiPointer<NiRefObject>& a_object)
{
	CopiedBase81f20::BSFixedString_op_assign(a_base);
	NiRefObject* old = m_object.m_object;
	NiRefObject* object = a_object.m_object;
	if (old != object) {
		if (object) {
			_InterlockedIncrement(&object->m_refCount);
		}
		m_object.m_object = object;
		if (old) {
			old->DecRefCount();
		}
	}
}
}   // namespace f4m_140681f20

// @f4 0x140681f70
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,NiPointer<BSFaceGenModelMap::Entry>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocat   bstscattertable.h:370
namespace f4m_140681f80 {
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
extern void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_2(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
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
            BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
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
}   // namespace f4m_140681f80

// @f4 0x1406820c0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,NiPointer<BSFaceGenModelMap::Entry>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator   bstscattertable.h:1077
namespace f4m_1406820d0 {
struct HashMap_1406820d0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_1406820d0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash(HashMap_1406820d0* map);

void BSTScatterTableBase_SetAtImpl_2(HashMap_1406820d0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash(map);
}
}   // namespace f4m_1406820d0
