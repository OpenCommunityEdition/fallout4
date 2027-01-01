#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <stdint.h>
#include <string.h>
#include <new>
#include <atomic>
#include "BSTArray.h"
#include <DirectXMath.h>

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
