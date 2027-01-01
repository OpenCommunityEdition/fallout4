#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <cstdint>
#include <string.h>
#include <stdint.h>
#include "MemoryManager.h"
#include <new>
#include "BSSpinLock.h"
#include "BSFixedString.h"
#include <stdlib.h>
#include <xmmintrin.h>
#include <locale.h>
#include <windows.h>
#include "hkPlanarPrelude.h"

// @f4 0x1416ab530
// AnimationStanceDataSingleton::InitSDM   animationstancedatasingleton.cpp:191
namespace f4m_1416ab540 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145b02fb8;
extern SingletonSource DAT_145b030c0;
Singleton* AnimationStanceDataHelperSingleton_ctor(SingletonSource* source);

// Creates the global object on first use.
void AnimationStanceDataSingleton_InitSDM()
{
    if (!DAT_145b02fb8)
        DAT_145b02fb8 = AnimationStanceDataHelperSingleton_ctor(&DAT_145b030c0);
}
}   // namespace f4m_1416ab540

// @f4 0x1416ab560
// AnimationStanceDataSingleton::KillSDM   animationstancedatasingleton.cpp:197
namespace f4m_1416ab570 {
extern char* DAT_145b02fb8;
extern char BSTScatterTableKernel_NoOpFunctor;

void BSTScatterTableBase_KillTable(void* list, void* callback, bool flag);

// src: reasoned; unregisters the global object callback (+0x10 list) and clears the global. Name unknown.
void AnimationStanceDataSingleton_KillSDM()
{
    if (DAT_145b02fb8) {
        BSTScatterTableBase_KillTable(DAT_145b02fb8 + 0x10, &BSTScatterTableKernel_NoOpFunctor, true);
        DAT_145b02fb8 = 0;
    }
}
}   // namespace f4m_1416ab570

// @f4 0x1416ab5a0
// AnimationStanceDataSingleton::GetStanceDataTypeName   animationstancedatasingleton.cpp:203
namespace f4m_1416ab5b0 {
extern char AnimationStanceDBDataNameSC_f;

class BGSProcedureRangeExecState
{
public:
    const void* AnimationStanceDataSingleton_GetStanceDataTypeName() const;
};

const void* BGSProcedureRangeExecState::AnimationStanceDataSingleton_GetStanceDataTypeName() const
{
    return &AnimationStanceDBDataNameSC_f;
}
}   // namespace f4m_1416ab5b0

// @f4 0x1416ab5b0
// AnimationStanceDataSingleton::GetAnimationStanceDataRelativePath   animationstancedatasingleton.cpp:211
namespace f4m_1416ab5c0 {
// Returns the string "Meshes\\AnimTextData\\AnimationStanceData".  src: STRING "Meshes\\AnimTextData\\AnimationStanceData"
const char* GetMeshesAnimTextDataAnimationStanceDataPath()
{
    return "Meshes\\AnimTextData\\AnimationStanceData";
}
}   // namespace f4m_1416ab5c0

// @f4 0x1416ab5c0
// AnimationStanceDataSingleton::GetStanceDataForSubgraph   animationstancedatasingleton.cpp:222
namespace f4m_1416ab5d0 {
struct Manager;

extern Manager* DAT_145b02fb8;

void AnimationStanceDataHelperSingleton_GetStanceDataForSubgraph(Manager* manager, void* first, void* second);

// Forwards both arguments to the global manager.
void AnimationStanceDataSingleton_GetStanceDataForSubgraph(void* first, void* second)
{
    AnimationStanceDataHelperSingleton_GetStanceDataForSubgraph(DAT_145b02fb8, first, second);
}
}   // namespace f4m_1416ab5d0

// @f4 0x1416ab5e0
// AnimationStanceDataSingleton::QueueStanceDataForSubgraph   animationstancedatasingleton.cpp:231
namespace f4m_1416ab5f0 {
struct FixedStringBuffer260_1416ab5f0 {
    char m_o00[0x108];
    const char* m_o108;
    uint32_t m_o110;
    uint32_t m_o114;
};

extern char DAT_142c4bb83;
extern uint8_t AnimationStanceDBDataNameSC_f;
extern int BSStringT_SPrintF(FixedStringBuffer260_1416ab5f0*, const char*, ...);
extern void FilePathUtilities_Join(const char*, const char*, FixedStringBuffer260_1416ab5f0*);
extern void* BShkbHkxDB_QueuedHandles_AddRequest(void*, const char*, uint32_t, void*);

void* AnimationStanceDataSingleton_QueueStanceDataForSubgraph(uint64_t* a1, void* a2) {
    FixedStringBuffer260_1416ab5f0 buf1;
    buf1.m_o108 = nullptr;
    buf1.m_o110 = 0;

    FixedStringBuffer260_1416ab5f0 buf2;
    buf2.m_o108 = nullptr;
    buf2.m_o110 = 0;

    BSStringT_SPrintF(&buf1, "%llu.txt", *a1);
    const char* s1 = buf1.m_o108 ? buf1.m_o108 : &DAT_142c4bb83;
    FilePathUtilities_Join("Meshes\\AnimTextData\\AnimationStanceData", s1, &buf2);
    const char* s2 = buf2.m_o108 ? buf2.m_o108 : &DAT_142c4bb83;
    return BShkbHkxDB_QueuedHandles_AddRequest(a2, s2, 0, &AnimationStanceDBDataNameSC_f);
}
}   // namespace f4m_1416ab5f0

// @f4 0x1416ab6a0
// <lambda_b422edfda53be11aba03e6c6dff999b8>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1416ab6b0 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_b422edfd_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1416ab6b0

// @f4 0x1416ab730
// <lambda_3b9aff89546ae48bee2979d85490f554>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1416ab740 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_3b9aff89_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1416ab740

// @f4 0x1416ab780
// <lambda_3b9aff89546ae48bee2979d85490f554>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1416ab790 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_3b9aff89(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1416ab790

// @f4 0x1416ab7e0
// BSTScatterTableKernel<BSTScatterTableTraits<SubgraphIdentifier,BSTSmartPointer<IAnimationStanceData,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<S   bstscattertable.h:606
namespace f4m_1416ab7f0 {
struct RefObj_1416ab7f0 {
    virtual ~RefObj_1416ab7f0();
    volatile long refCount;
};

struct SmartPtr_1416ab7f0 {
    RefObj_1416ab7f0* ptr;

    __forceinline ~SmartPtr_1416ab7f0() {
        RefObj_1416ab7f0* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            delete p;
        }
    }

    __forceinline SmartPtr_1416ab7f0& operator=(const SmartPtr_1416ab7f0& o) {
        RefObj_1416ab7f0* np = o.ptr;
        RefObj_1416ab7f0* old = ptr;
        if (np != old) {
            if (np) {
                _InterlockedIncrement(&np->refCount);
            }
            ptr = np;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                delete old;
            }
        }
        return *this;
    }
};

struct ScatterEntry_1416ab7f0 {
    uint64_t key;
    SmartPtr_1416ab7f0 value;
    ScatterEntry_1416ab7f0* next;

    __forceinline ~ScatterEntry_1416ab7f0() {
        next = 0;
    }
};

struct ExtractFunctor_1416ab7f0 {
    SmartPtr_1416ab7f0* outValue;
};

struct ScatterTable_1416ab7f0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1416ab7f0* sentinel;

    bool ConditionalRemoveAt(ScatterEntry_1416ab7f0* entries, uint32_t hash, const uint64_t* key, ExtractFunctor_1416ab7f0* pred);
};

// src: PC_PDB_2019 0x1416ab7f0
bool ScatterTable_1416ab7f0::ConditionalRemoveAt(ScatterEntry_1416ab7f0* entries, uint32_t hash, const uint64_t* key, ExtractFunctor_1416ab7f0* pred) {
    bool removed = false;
    if (entries) {
        ScatterEntry_1416ab7f0* cur = &entries[hash & (capacity - 1)];
        if (cur->next) {
            ScatterEntry_1416ab7f0* prev = 0;
            do {
                if (cur->key == *key) {
                    *pred->outValue = cur->value;
                    ScatterEntry_1416ab7f0* next = cur->next;
                    removed = true;
                    if (next == sentinel) {
                        if (prev) {
                            prev->next = sentinel;
                        }
                        cur->~ScatterEntry_1416ab7f0();
                    } else {
                        cur->~ScatterEntry_1416ab7f0();
                        memcpy_s(cur, sizeof(ScatterEntry_1416ab7f0), next, sizeof(ScatterEntry_1416ab7f0));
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
}   // namespace f4m_1416ab7f0

// @f4 0x1416ab940
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,IBSTCreator<IAnimationStanceData> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase   bstscattertable.h:342
namespace f4m_1416ab950 {
// Hash lookup: walks one bucket chain of 24-byte entries and hands back the
// value of the entry whose key matches.
// src: reasoned name (hash bucket lookup)

struct HashEntry {
    void* key;        // 0x00
    void* value;      // 0x08
    HashEntry* next;  // 0x10
};

struct HashTable {
    uint32_t unk00;       // 0x00
    uint32_t bucketCount; // 0x04
    uint32_t unk08;       // 0x08
    uint32_t unk0c;       // 0x0c
    HashEntry* end;       // 0x10
};

bool BSTScatterTableKernel_GetAt(HashTable* table, HashEntry* buckets, uint32_t hash, void** key, void** out)
{
    HashEntry* found = 0;
    if (buckets != 0) {
        HashEntry* entry = &buckets[(table->bucketCount - 1) & hash];
        if (entry != 0 && entry->next != 0) {
            void* wanted = *key;
            do {
                if (entry->key == wanted) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != 0 && entry != table->end);
        }
    }
    bool ok = found != 0;
    if (ok)
        *out = found->value;
    return ok;
}
}   // namespace f4m_1416ab950

// @f4 0x1416ab9b0
// BSTScatterTableKernel<BSTScatterTableTraits<SubgraphIdentifier,BSTSmartPointer<IAnimationStanceData,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<S   bstscattertable.h:342
namespace f4m_1416ab9c0 {
struct HashEntry
{
    unsigned long long key;     // 00
    unsigned long long value;   // 08
    HashEntry* next;            // 10
};

struct HashTableHeader_1416ab9c0
{
    unsigned int pad00;         // 00
    unsigned int capacity;      // 04
    unsigned long long pad08;   // 08
    HashEntry* sentinel;        // 10
};

bool BSTScatterTableKernel_GetAt_2(HashTableHeader_1416ab9c0* table, HashEntry* entries, unsigned int hash, const unsigned long long* key)
{
    HashEntry* found = 0;
    if (entries) {
        HashEntry* entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry) {
                    break;
                }
            } while (entry != table->sentinel);
        }
    }
    return found ? true : false;
}
}   // namespace f4m_1416ab9c0

// @f4 0x1416aba20
// BSTScatterTableKernel<BSTScatterTableTraits<SubgraphIdentifier,BSTSmartPointer<IAnimationStanceData,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<S   bstscattertable.h:342
namespace f4m_1416aba30 {
// BSTScatterTableKernel_GetAt_3: looks a 64-bit key up in the chain of the bucket of the given hash in a scatter table; when it is
// there, assigns its value (a reference-counted pointer) to the caller's. Returns whether it was found.
// The table is a private stand-in of BSTScatterTable (field names after CommonLibF4 BSTHashMap.h); the counted object
// and its pointer are private stand-ins (BSTSmartPointer-style: the last release deletes the object).

class RefCounted
{
public:
    virtual ~RefCounted();

    long refCount;
};

template <class T>
class CountedPointer
{
public:
    CountedPointer& operator=(T* ptr)
    {
        T* old = _ptr;
        if (ptr != old)
        {
            if (ptr)
                _InterlockedIncrement(&ptr->refCount);
            _ptr = ptr;
            if (old && _InterlockedDecrement(&old->refCount) == 0)
                delete old;
        }
        return *this;
    }

    CountedPointer& operator=(const CountedPointer& other) { return *this = other._ptr; }

    T* _ptr;
};

class ScatterTable
{
public:
    struct Entry
    {
        uint64_t key;
        CountedPointer<RefCounted> value;
        Entry* next;
    };

    bool BSTScatterTableKernel_GetAt_3(Entry* table, uint32_t hash, const uint64_t& key, CountedPointer<RefCounted>& value) const;

    unsigned char unknown000[4];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    Entry* sentinel;  // ends every chain
};

bool ScatterTable::BSTScatterTableKernel_GetAt_3(Entry* table, uint32_t hash, const uint64_t& key,
                                 CountedPointer<RefCounted>& value) const
{
    Entry* result = 0;
    if (table)
    {
        Entry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }

    bool found = result != 0;
    if (found)
        value = result->value;
    return found;
}
}   // namespace f4m_1416aba30

// @f4 0x1416abac0
// BSTScatterTableBase<BSTScatterTableTraits<SubgraphIdentifier,BSTSmartPointer<IAnimationStanceData,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<Sub   bstscattertable.h:962
namespace f4m_1416abad0 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* singleton, int* state);

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

// An intrusively reference-counted object with a virtual destructor.
class RefCountedObject
{
public:
    virtual ~RefCountedObject();

    long refCount;  // 08
};

// Smart pointer that releases its object when the last reference goes away.
struct RefCountedPtr_1416abad0
{
    RefCountedObject* object;
};

// One slot of a hash table with a plain key and a reference-counted value.
struct HashEntry
{
    uint64_t key;         // 00
    RefCountedPtr_1416abad0 value;  // 08
    HashEntry* next;      // 10
};

typedef void (*HashEntryVisitor)(HashEntry* entry, RefCountedPtr_1416abad0* value);

// Hash table of reference-counted objects.
struct HashTable
{
    uint32_t pad00;       // 00
    uint32_t capacity;    // 04
    uint32_t free;        // 08
    uint32_t good;        // 0C
    HashEntry* sentinel;  // 10
    uint64_t pad18;       // 18
    HashEntry* entries;   // 20
};

// Destroys every used slot (after handing it to the visitor) and optionally releases the slot storage.
void BSTScatterTableBase_KillTable(HashTable* table, HashEntryVisitor visitor, bool release)
{
    HashEntry* entry = table->entries;
    if (entry) {
        uint32_t count = table->capacity;
        while (count) {
            --count;
            if (entry->next) {
                visitor(entry, &entry->value);
                RefCountedObject* object = entry->value.object;
                entry->next = 0;
                if (object && _InterlockedDecrement(&object->refCount) == 0) {
                    delete object;
                }
            }
            ++entry;
        }
        if (release) {
            HashEntry* storage = table->entries;
            GetMemoryManager().Deallocate(storage, false);
            table->capacity = 0;
            table->entries = 0;
        }
    } else {
        table->capacity = 0;
    }
    table->free = table->capacity;
    table->good = table->capacity;
}
}   // namespace f4m_1416abad0

// @f4 0x1416abbb0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,IBSTCreator<IAnimationStanceData> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<B   bstscattertable.h:962
namespace f4m_1416abbc0 {
struct SlotEntry {
    void* field_0;
    char field_8[8];
    void* payload;
};

struct SlotTable {
    char field_0[4];
    uint32_t count;
    uint32_t field_8;
    uint32_t field_c;
    char field_10[200];
    SlotEntry* entries;
};

typedef void (*SlotCallback)(SlotEntry* entry, void* data);

extern void BSFixedString_dtor(SlotEntry* entry);

void BSTScatterTableBase_KillTable_2(SlotTable* table, SlotCallback callback, bool release)
{
    SlotEntry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                remaining--;
                if (entry->payload != 0) {
                    callback(entry, entry->field_8);
                    entry->payload = 0;
                    BSFixedString_dtor(entry);
                }
                entry++;
            } while (remaining != 0);
        }
        if (release) {
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_8 = table->count;
    table->field_c = table->count;
}
}   // namespace f4m_1416abbc0

// @f4 0x1416abc50
// BSTScatterTableKernel<BSTScatterTableTraits<SubgraphIdentifier,BSTSmartPointer<IAnimationStanceData,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<S   bstscattertable.h:438
namespace f4m_1416abc60 {
struct RefObj_1416abc60 {
    virtual ~RefObj_1416abc60();
    volatile long refCount;
};

struct Ptr_1416abc60 {
    RefObj_1416abc60* ptr;

    __forceinline Ptr_1416abc60& operator=(const Ptr_1416abc60& other) {
        RefObj_1416abc60* old = ptr;
        RefObj_1416abc60* p = other.ptr;
        if (p != old) {
            if (p) {
                _InterlockedIncrement(&p->refCount);
            }
            ptr = p;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                delete old;
            }
        }
        return *this;
    }

    Ptr_1416abc60(const Ptr_1416abc60& other) : ptr(other.ptr) {
        if (other.ptr) { _InterlockedIncrement(&other.ptr->refCount); }
    }
};

struct ScatterEntry_1416abc60 {
    uint64_t key;
    Ptr_1416abc60 value;
    ScatterEntry_1416abc60* next;
    ScatterEntry_1416abc60(const uint64_t& newKey, const Ptr_1416abc60& newValue, ScatterEntry_1416abc60* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_1416abc60;
extern ScatterEntry_1416abc60* BSTScatterTableKernel_GetNewEntry(ScatterTable_1416abc60* table, ScatterEntry_1416abc60* entries);
extern void BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable_1416abc60 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1416abc60* sentinel;
    bool SetAt(ScatterEntry_1416abc60* entries, uint32_t hash, const uint64_t* key, const Ptr_1416abc60* value);
};

// src: PC_PDB_2019 0x1416abc60
bool ScatterTable_1416abc60::SetAt(ScatterEntry_1416abc60* entries, uint32_t hash, const uint64_t* key, const Ptr_1416abc60* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_1416abc60* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_1416abc60(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_1416abc60* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_1416abc60* freeEntry = BSTScatterTableKernel_GetNewEntry(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key, 0);
                    ScatterEntry_1416abc60* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_1416abc60(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_1416abc60), entry, sizeof(ScatterEntry_1416abc60));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_1416abc60(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1416abc60

// @f4 0x1416abe20
// BSTScatterTableBase<BSTScatterTableTraits<SubgraphIdentifier,BSTSmartPointer<IAnimationStanceData,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<Sub   bstscattertable.h:1058
namespace f4m_1416abe30 {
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
}   // namespace f4m_1416abe30

// @f4 0x1416abeb0
// AutoRegisterCreator<AnimationStanceDataSingletonDBData,BSTCreateFactoryManager<BSFixedString,BSAnimationDBData,32> >::AutoRegisterCreator<AnimationStanceDataSingletonDBData,BSTCreateFactoryManager<BSF   bstcreatefactory.h:124
namespace f4m_1416abec0 {
// vftables (src: RTTI): AutoRegisterFactory<BSTDerivedCreator<ZeroPitchHandler, IHandlerFunctor<Actor, BSFixedString>>,
// BSTCreateFactoryManager<...>> and AutoRegisterCreator<ZeroPitchHandler, BSTCreateFactoryManager<...>>.
extern const void* const DAT_142dc0900[];
extern const void* const DAT_142dc0920[];

struct FixedString1416abec0 {
    const char* data;
};

struct FactoryManager1416abec0 {
    void* vftable;       // 00
    char factories[1];   // 08 (map name -> creator)
};
// BSTCreateFactoryManager singleton.
FactoryManager1416abec0* BSTSingletonImplicit_QInstance();
// Register a creator under a name.
void BSTScatterTableBase_SetAtImpl_2(void* factories, const FixedString1416abec0& name, void* const& creator);

// Stand-in for AutoRegisterCreator<ZeroPitchHandler, ...>.
struct AutoRegisterCreator1416abec0 {
    const void* const* vftable;

    AutoRegisterCreator1416abec0* AutoRegisterCreator_ctor(const FixedString1416abec0& name);
};

// src: RTTI - AutoRegisterCreator<ZeroPitchHandler, ...> constructor: register this creator under `name`.
AutoRegisterCreator1416abec0* AutoRegisterCreator1416abec0::AutoRegisterCreator_ctor(const FixedString1416abec0& name)
{
    vftable = DAT_142dc0900;
    void* self = this;
    BSTScatterTableBase_SetAtImpl_2(BSTSingletonImplicit_QInstance()->factories, name, self);
    vftable = DAT_142dc0920;
    return this;
}
}   // namespace f4m_1416abec0

// @f4 0x1416abf00
// AutoRegisterFactory<BSTDerivedCreator<AnimationStanceDataSingletonDBData,BSAnimationDBData>,BSTCreateFactoryManager<BSFixedString,BSAnimationDBData,32> >::AutoRegisterFactory<BSTDerivedCreator<Animati   bstfactory.h:205
namespace f4m_1416abf10 {
class AnimationStanceDataSingletonDBData;
class BSAnimationDBData;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_2(BSFixedString& key, IBSTCreator<BSAnimationDBData>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<AnimationStanceDataSingletonDBData, BSAnimationDBData >, BSTCreateFactoryManager<BSFixedString, BSAnimationDBData, 32 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<BSAnimationDBData>* creator = this;
    BSTSingletonImplicit_QInstance()->creators.BSTScatterTableBase_SetAtImpl_2(key, creator);
}
}   // namespace f4m_1416abf10

// @f4 0x1416ac210
// AnimationStanceDataHelperSingleton::AnimationStanceDataHelperSingleton   animationstancedatasingleton.cpp:32
namespace f4m_1416ac220 {
struct SubgraphIdentifier { uint64_t ulIdentifier; };
class IAnimationStanceData;
struct BSTSmartPointerIntrusiveRefCount;
template<class T, class P> class BSTSmartPointer {
public:
    T* pPtr;
};

struct BSTObjectArenaHeapAlloc {};
template<class T, class A, unsigned N> class BSTObjectArena : public A {
public:
    struct Page {
        T Items[N]; // element storage for one arena page
        Page* pNext;
    };

    struct Iterator {
        Iterator(char* pos, Page* page) : pPos(pos), pPage(page) {}
        const T& operator*() const { return *reinterpret_cast<const T*>(pPos); }
        bool operator!=(const Iterator& other) const { return pPos != other.pPos; }
        Iterator& operator++()
        {
            pPos += sizeof(T);
            if (pPos >= reinterpret_cast<char*>(pPage->Items + N)) {
                pPage = pPage->pNext;
                if (pPage)
                    pPos = reinterpret_cast<char*>(pPage->Items);
            }
            return *this;
        }

        char* pPos;
        Page* pPage;
    };

    Iterator begin() const
    {
        return pCurrHeadPos == pCurrAddPos ? end() : Iterator(pHead ? pCurrHeadPos : 0, pHead);
    }

    Iterator end() const
    {
        char* pos = pCurrAddPos;
        if (pCurr && pos >= reinterpret_cast<char*>(pCurr->Items + N) && pCurr->pNext)
            pos = reinterpret_cast<char*>(pCurr->pNext->Items);
        return Iterator(pos, 0);
    }

    BSTObjectArena() throw() : pHead(0), ppTail(&pHead), pCurr(0), pAvail(0),
        pCurrAddPos(0), pCurrHeadPos(0), Size(0) {}
    ~BSTObjectArena() throw();
    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;
};

typedef BSTObjectArena<SubgraphIdentifier, BSTObjectArenaHeapAlloc, 32> StanceArena;
namespace AnimationSystemUtils {
    void RetrieveStanceInfoSubgraphsWithFiles(StanceArena&) throw();
}
namespace BSCRC32 {
    void GenerateCRC(unsigned int&, uint64_t, unsigned int) throw();
}

extern unsigned char DAT_14382c0c8;
template<class K, class V> struct BSTScatterTableDefaultKVStorage;
template<class K, class V, template<class, class> class S> struct BSTScatterTableEntry;
template<class K> struct BSTScatterTableDefaultHashPolicy {
    unsigned int operator()(const K& key) const throw() {
        unsigned int crc;
        BSCRC32::GenerateCRC(crc, key.ulIdentifier, 0);
        return crc;
    }
};
template<class E> struct BSTScatterTableHeapAllocator {};
template<class K, class V, template<class, class> class S, class H, class A, unsigned N>
struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef BSTScatterTableEntry<K,V,S> Entry;
    typedef A Allocator;
    typedef H Hash;
};
template<class Traits>
class BSTScatterTableKernel : public Traits, public Traits::Hash {
public:
    struct NoOpPreviousValueFunctor {};
    template<class F> bool SetAt(typename Traits::Entry*, unsigned int,
        const typename Traits::Key&, const typename Traits::Value&, F&) throw();
    BSTScatterTableKernel() throw() : uiSize(0), uiFree(0), uiLastFree(0),
        pTerminator(reinterpret_cast<typename Traits::Entry*>(&DAT_14382c0c8)) {}
    unsigned int uiSize, uiFree, uiLastFree;
    typename Traits::Entry* pTerminator;
};
template<class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::Allocator {
public:
    BSTScatterTableBase() throw() : pTable(0) {}
    void SetAtImpl(const typename Traits::Key& key, const typename Traits::Value& value) throw() {
        NoOpPreviousValueFunctor previous;
        const unsigned int hash = this->Hash::operator()(key);
        while (!this->SetAt(pTable, hash, key, value, previous))
            Rehash();
    }
private:
    void Rehash() throw();
    typename Traits::Entry* pTable;
};
template<class K, class V> struct BSTDefaultScatterTable {
    typedef BSTScatterTableEntry<K,V,BSTScatterTableDefaultKVStorage> Entry;
    typedef BSTScatterTableBase<BSTScatterTableTraits<K,V,BSTScatterTableDefaultKVStorage,
        BSTScatterTableDefaultHashPolicy<K>,BSTScatterTableHeapAllocator<Entry>,8> > Table;
};
template<class K,class V, template<class,class> class T> struct BSTHashMapTraits {};
template<class K,class V, template<class,class> class T> class BSTHashMap :
    public BSTHashMapTraits<K,V,T>, public T<K,V>::Table {};

class BSReadWriteLock {
public:
    BSReadWriteLock() throw();
    void LockForWrite() throw();
    void UnlockWrite() throw();
    unsigned int uiWriterThread; // inferred name
    volatile unsigned int uiLockCount; // inferred name
};
template<class T> struct BSAutoLockWriteLockPolicy {
    static void Lock(T& lock) throw() { lock.LockForWrite(); }
    static void Unlock(T& lock) throw() { lock.UnlockWrite(); }
};

class AnimationStanceDataHelperSingleton;
extern AnimationStanceDataHelperSingleton* DAT_145b02fb8;
template<class T> struct BSTSingletonSDMOpStaticBuffer {};
template<class T, class Storage> struct BSTSDMTraits { typedef Storage Allocator; };
template<class Traits> struct BSTSingletonSDMBase : Traits, Traits::Allocator {};
template<class T, template<class> class Storage>
struct BSTSingletonSDM : BSTSingletonSDMBase<BSTSDMTraits<T, Storage<T> > >
{
    BSTSingletonSDM() throw() { DAT_145b02fb8 = static_cast<T*>(this); }
};

class AnimationStanceDataHelperSingleton :
    public BSTSingletonSDM<AnimationStanceDataHelperSingleton,BSTSingletonSDMOpStaticBuffer> {
public:
    AnimationStanceDataHelperSingleton() throw();
private:
    typedef BSTSmartPointer<IAnimationStanceData,BSTSmartPointerIntrusiveRefCount> StancePtr;
    BSTHashMap<SubgraphIdentifier,StancePtr,BSTDefaultScatterTable> StanceDataMap;
    BSReadWriteLock InternalsLock;
};

// src: PC_PDB_2019 0x1416ac220
AnimationStanceDataHelperSingleton::AnimationStanceDataHelperSingleton() throw()
{
    StanceArena StanceInfoSubgraphsWithFileA;
    AnimationSystemUtils::RetrieveStanceInfoSubgraphsWithFiles(StanceInfoSubgraphsWithFileA);
    BSAutoLock<BSReadWriteLock,BSAutoLockWriteLockPolicy> lock(InternalsLock);
    StanceArena::Iterator it = StanceInfoSubgraphsWithFileA.begin();
    StanceArena::Iterator end = StanceInfoSubgraphsWithFileA.end();
    StancePtr empty;
    if (it != end) {
        empty.pPtr = 0;
        do {
            StanceDataMap.SetAtImpl(*it, empty);
            ++it;
        } while (it != end);
    }
}
}   // namespace f4m_1416ac220

// @f4 0x1416ac410
// AnimationStanceDataSingletonDBData::AnimationStanceDataSingletonDBData   animationstancedatasingleton.cpp:133
namespace f4m_1416ac420 {
extern void* DAT_142dc08c0[];
void SubgraphIdentifier_ctor(void* apThis);

void** AnimationStanceDataSingletonDBData_ctor(void** apThis)
{
	*apThis = DAT_142dc08c0;
	SubgraphIdentifier_ctor(apThis + 1);
	return apThis;
}
}   // namespace f4m_1416ac420

// @f4 0x1416ac520
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,IBSTCreator<IAnimationStanceData> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<B   bstscattertable.h:1024
namespace f4m_1416ac530 {
class BSFixedString {
public:
    ~BSFixedString();
    const char* data;
};

struct Entry_1416ac530 {
    BSFixedString key;
    uint64_t unk08;
    void* ptr10;
};

extern "C" void BSTScatterTableKernel_NoOpFunctor_2(Entry_1416ac530* entry, uint64_t* out);

struct Map_1416ac530 {
    uint32_t unk00;
    uint32_t count;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10[25];
    Entry_1416ac530* items;

    void BSTScatterTableBase_dtor();
};

void Map_1416ac530::BSTScatterTableBase_dtor() {
    Entry_1416ac530* cur = items;
    if (cur != nullptr) {
        uint32_t n = count;
        if (n != 0) {
            do {
                --n;
                if (cur->ptr10 != nullptr) {
                    BSTScatterTableKernel_NoOpFunctor_2(cur, &cur->unk08);
                    cur->ptr10 = nullptr;
                    cur->key.~BSFixedString();
                }
                ++cur;
            } while (n != 0);
        }
        count = 0;
        unk08 = 0;
        items = nullptr;
        unk0c = 0;
    } else {
        count = 0;
        unk08 = 0;
        unk0c = 0;
    }
}
}   // namespace f4m_1416ac530

// @f4 0x1416ac6c0
// AnimationStanceDataHelperSingleton::~AnimationStanceDataHelperSingleton   animationstancedatasingleton.cpp:43
namespace f4m_1416ac6d0 {
extern uint8_t BSTScatterTableKernel_NoOpFunctor;
extern void* DAT_145b02fb8;

void BSTScatterTableBase_KillTable(void* arg0, void* arg1, bool arg2);

void AnimationStanceDataHelperSingleton_dtor(uint8_t* object)
{
    BSTScatterTableBase_KillTable(object + 0x10, &BSTScatterTableKernel_NoOpFunctor, true);
    DAT_145b02fb8 = 0;
}
}   // namespace f4m_1416ac6d0

// @f4 0x1416ac6f0
// AnimationStanceDataSingletonDBData::~AnimationStanceDataSingletonDBData   animationstancedatasingleton.cpp:135
namespace f4m_1416ac700 {
// The base animation database object.  src: RTTI (base of the class, placeholder name binds the destructor)
class _FUN_1414a5c20
{
public:
    virtual ~_FUN_1414a5c20();
};

// The singleton stance database.  src: RTTI (class key)
class AnimationStanceDataSingletonDBData : public _FUN_1414a5c20
{
public:
    virtual ~AnimationStanceDataSingletonDBData();

    void* m_pUnk008;  // 0x08
};

// The global stance database registry.  src: reasoned name
extern "C" uint8_t* DAT_145b02fb8;

// Removes a registered stance database entry.  src: reasoned name
extern "C" void AnimationStanceDataHelperSingleton_RemoveStanceDataForSubgraph(void* pRegistry, void** ppEntry);

AnimationStanceDataSingletonDBData::~AnimationStanceDataSingletonDBData()
{
    if (DAT_145b02fb8 != NULL && m_pUnk008 != NULL)
        AnimationStanceDataHelperSingleton_RemoveStanceDataForSubgraph(DAT_145b02fb8, &m_pUnk008);
}
}   // namespace f4m_1416ac700

// @f4 0x1416ac740
// BSTScatterTableKernel<BSTScatterTableTraits<SubgraphIdentifier,BSTSmartPointer<IAnimationStanceData,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<S   bstscattertable.h:137
namespace f4m_1416ac750 {
struct RefCounted_1416ac750 {
    virtual void Release(uint32_t flags);
    volatile long refCount;
};

extern "C" bool BSTScatterTableKernel_AlwaysMatchExtractValueFunctor_op_call(void** slot, void* unused, void** src)
{
    void** target = *reinterpret_cast<void***>(slot);
    RefCounted_1416ac750* incoming = *reinterpret_cast<RefCounted_1416ac750**>(src);
    RefCounted_1416ac750* current = *reinterpret_cast<RefCounted_1416ac750**>(target);
    if (incoming != current) {
        if (incoming != nullptr) {
            _InterlockedIncrement(&incoming->refCount);
        }
        *target = incoming;
        if (current != nullptr) {
            long prev = _InterlockedExchangeAdd(&current->refCount, -1) - 1;
            if (prev == 0) {
                current->Release(1);
            }
        }
    }
    return true;
}
}   // namespace f4m_1416ac750

// @f4 0x1416ac780
// AutoRegisterCreator<AnimationStanceDataSingletonDBData,BSTCreateFactoryManager<BSFixedString,BSAnimationDBData,32> >::`scalar deleting destructor'
namespace f4m_1416ac790 {
class BSAnimationDBData;

// The engine's heap.  src: modding community (MemoryManager)
struct MemoryManager
{
    static MemoryManager& GetSingleton();
};

extern MemoryManager DAT_1438cc980;
extern uint32_t      DAT_1438cce00; // 2 once the heap is initialised

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

// src: RTTI
template <class T>
struct IBSTCreator
{
    virtual ~IBSTCreator() {}

    static void operator delete(void* block) { MemoryManager_Deallocate(&MemoryManager::GetSingleton(), block, false); }

    void* AutoRegisterCreator_scalar_deleting_destructor(uint32_t flags);
};

// The deleting destructor (vtable slot 0) of AutoRegisterCreator<AnimationStanceDataSingletonDBData, ...>, written
// out by hand: the derived destructor is empty, so only the base class part remains.
template <>
void* IBSTCreator<BSAnimationDBData>::AutoRegisterCreator_scalar_deleting_destructor(uint32_t flags)
{
    this->IBSTCreator<BSAnimationDBData>::~IBSTCreator();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_1416ac790

// @f4 0x1416ac7d0
// AutoRegisterFactory<BSTDerivedCreator<AnimationStanceDataSingletonDBData,BSAnimationDBData>,BSTCreateFactoryManager<BSFixedString,BSAnimationDBData,32> >::`scalar deleting destructor'
namespace f4m_1416ac7e0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class BSAnimationDBData;

// src: RTTI (IBSTCreator<BSAnimationDBData>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_destructor(unsigned int flags);
};

template <>
void* IBSTCreator<BSAnimationDBData>::AutoRegisterFactory_scalar_deleting_destructor(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1416ac7e0

// @f4 0x1416ac820
// BSTDerivedCreator<AnimationStanceDataSingletonDBData,BSAnimationDBData>::`scalar deleting destructor'
namespace f4m_1416ac830 {
class BSAnimationDBData;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<AnimationStanceDataSingletonDBData, BSAnimationDBData>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<BSAnimationDBData>* BSTDerivedCreator_AnimationStanceDataSingletonDBData_ScalarDeletingDestructor(IBSTCreator<BSAnimationDBData>* creator, uint32_t flags)
{
    creator->IBSTCreator<BSAnimationDBData>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1416ac830

// @f4 0x1416ac870
// BSTScatterTableEntry<SubgraphIdentifier,BSTSmartPointer<IAnimationStanceData,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_1416ac880 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

struct ReferencedObject
{
    virtual ~ReferencedObject() throw();
    long references;
};

struct ObjectHandle
{
    ReferencedObject* object;

    ~ObjectHandle() throw()
    {
        ReferencedObject* current = object;
        if (current && !_InterlockedDecrement(&current->references))
            delete current;
    }
};

struct ObjectOwner
{
    const void* dispatch;
    ObjectHandle object;
    void* context;

    ~ObjectOwner() throw()
    {
        context = 0;
    }

    ObjectOwner* BSTScatterTableEntry_scalar_deleting_destructor(uint32_t flags);
};

ObjectOwner* ObjectOwner::BSTScatterTableEntry_scalar_deleting_destructor(uint32_t flags)
{
    this->ObjectOwner::~ObjectOwner();
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1416ac880

// @f4 0x1416ac8f0
// BSTScatterTableEntry<BSFixedString,IBSTCreator<IAnimationStanceData> const *,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_1416ac900 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* BSTScatterTableEntry_scalar_deleting_destructor_2(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    BSFixedString_dtor(apArg1, apArg2);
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
}   // namespace f4m_1416ac900

// @f4 0x1416ac950
// AnimationStanceDataHelperSingleton::`scalar deleting destructor'
namespace f4m_1416ac960 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern void* DAT_145b02fb8;
void* BSTScatterTableBase_KillTable(void*, void (*)(), unsigned char);
void BSTScatterTableKernel_NoOpFunctor_3();
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* AnimationStanceDataHelperSingleton_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    BSTScatterTableBase_KillTable(&apArg1->m10, BSTScatterTableKernel_NoOpFunctor_3, 1);
    DAT_145b02fb8 = 0;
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
}   // namespace f4m_1416ac960

// @f4 0x1416ac9c0
// AnimationStanceDataSingletonDBData::`scalar deleting destructor'
namespace f4m_1416ac9d0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern int DAT_1438cce00;
extern unsigned char DAT_142dc08c0[];
extern unsigned char DAT_1438cc980[];
extern void* DAT_145b02fb8;
void* BSAnimationDBData_dtor(void*);
void* AnimationStanceDataHelperSingleton_RemoveStanceDataForSubgraph(void*, void*);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* AnimationStanceDataSingletonDBData_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142dc08c0;
    if (DAT_145b02fb8 != 0 && apArg1->m8 != 0)
    {
        AnimationStanceDataHelperSingleton_RemoveStanceDataForSubgraph(DAT_145b02fb8, &apArg1->m8);
    }
    BSAnimationDBData_dtor(apArg1);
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
}   // namespace f4m_1416ac9d0

// @f4 0x1416acb70
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<SubgraphIdentifier,BSTSmartPointer<IAnimationStanceData,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_1416acb80 {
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
}   // namespace f4m_1416acb80

// @f4 0x1416acbf0
// BSTCreateFactoryManager<BSFixedString,IAnimationStanceData,4>::Create   bstcreatefactory.h:79
namespace f4m_1416acc00 {
class BSFixedString;
class FactoryManager_1416acc00;

class FactoryCreator_1416acc00
{
public:
    virtual ~FactoryCreator_1416acc00();
    virtual void* Create();
};

FactoryManager_1416acc00* BSTSingletonImplicit_QInstance_2();
FactoryCreator_1416acc00* BSTFactoryManager_GetFactory(FactoryManager_1416acc00* manager, const BSFixedString& name);

// src: reasoned name (singleton creator table lookup by name, then the creator's Create slot)
void* CreateByName_1416acc00(const BSFixedString& name)
{
    void* result = 0;
    FactoryCreator_1416acc00* creator = BSTFactoryManager_GetFactory(BSTSingletonImplicit_QInstance_2(), name);
    if (creator)
        result = creator->Create();
    return result;
}
}   // namespace f4m_1416acc00

// @f4 0x1416acc30
// BSTDerivedCreator<AnimationStanceDataSingletonDBData,BSAnimationDBData>::Create   bstcreatefactory.h:110
namespace f4m_1416acc40 {
struct Result1;

struct Member8_Result1
{
	char data[0x8];
};

struct Result1
{
	void** pVtable;
	Member8_Result1 k8;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern void* DAT_142dc08c0[];
void MemoryManager_UpdateInitState(void*, void*);
void SubgraphIdentifier_ctor(void*);

Result1* BSTDerivedCreator_Create()
{
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	Result1* r1 = static_cast<Result1*>(DAT_1438cc980.Allocate(0x10, 0, false));
	if (r1)
	{
	r1->pVtable = DAT_142dc08c0;
	SubgraphIdentifier_ctor(&r1->k8);
	return r1;
	}
	return r1;
}
}   // namespace f4m_1416acc40

// @f4 0x1416accb0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<SubgraphIdentifier,BSTSmartPointer<IAnimationStanceData,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_1416accc0 {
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
}   // namespace f4m_1416accc0

// @f4 0x1416acd00
// BSTDerivedCreator<AnimationStanceDataSingletonDBData,BSAnimationDBData>::Destroy   bstcreatefactory.h:111
#pragma push_macro("BSAnimationDBData_DESTRUCTOR_DECLARED")
namespace f4m_1416acd10 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef BSAnimationDBData_DESTRUCTOR_DECLARED
#define BSAnimationDBData_DESTRUCTOR_DECLARED
class BSAnimationDBData {
public:
    virtual ~BSAnimationDBData();
};
#endif

void BSTDerivedCreator_Destroy(void*, BSAnimationDBData* product)
{
    delete product;
}
}   // namespace f4m_1416acd10
#pragma pop_macro("BSAnimationDBData_DESTRUCTOR_DECLARED")

// @f4 0x1416acd20
// BSTSingletonSDMOpStaticBuffer<AnimationStanceDataHelperSingleton>::Destroy   bstsingleton.h:225
namespace f4m_1416acd30 {
extern uint8_t BSTScatterTableKernel_NoOpFunctor;
extern void* DAT_145b02fb8;

void BSTScatterTableBase_KillTable(void* arg0, void* arg1, bool arg2);

void BSTSingletonSDMOpStaticBuffer_Destroy(uint8_t* object)
{
    BSTScatterTableBase_KillTable(object + 0x10, &BSTScatterTableKernel_NoOpFunctor, true);
    DAT_145b02fb8 = 0;
}
}   // namespace f4m_1416acd30

// @f4 0x1416acd90
// BSTHashMapBase<BSTHashMapTraits<SubgraphIdentifier,BSTSmartPointer<IAnimationStanceData,BSTSmartPointerIntrusiveRefCount>,BSTDefaultScatterTable<SubgraphIdentifier,BSTSmartPointer<IAnimationStanceData   bsthashmap.h:211
namespace f4m_1416acda0 {
struct HashTable;

void BSCRC32_GenerateCRC(uint32_t& hash, void* key, uint32_t seed);  // CalculateCRC32_64 (src: F4SE 0.6.23 GameUtilities.cpp)
bool BSTScatterTableKernel_GetAt_3(HashTable* table, void* entries, uint32_t hash, void* const& key, void*& value);

struct HashTable
{
    bool Lookup(void* const& key, void*& value)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC(hash, key, 0);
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
bool BSTHashMapBase_GetAt(TableOwner* owner, void* const& key, void*& value)
{
    return owner->table.Lookup(key, value);
}
}   // namespace f4m_1416acda0

// @f4 0x1416ace00
// BSTScatterTableKernel<BSTScatterTableTraits<SubgraphIdentifier,BSTSmartPointer<IAnimationStanceData,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<S   bstscattertable.h:301
namespace f4m_1416ace10 {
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

    TableEntry* BSTScatterTableKernel_GetAt_4(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_4(TableEntry* table, uint32_t hash, const uint64_t& key) const {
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
}   // namespace f4m_1416ace10

// @f4 0x1416ace60
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,IBSTCreator<IAnimationStanceData> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase   bstscattertable.h:301
namespace f4m_1416ace70 {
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

    TableEntry* BSTScatterTableKernel_GetAt_5(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_5(TableEntry* table, uint32_t hash, const uint64_t& key) const {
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
}   // namespace f4m_1416ace70

// @f4 0x1416acec0
// BSTScatterTableBase<BSTScatterTableTraits<SubgraphIdentifier,BSTSmartPointer<IAnimationStanceData,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<Sub   bstscattertable.h:1133
namespace f4m_1416aced0 {
struct Resource;
struct ResourceRef {
    Resource* resource;
};

struct ResourceEntry {
    uint64_t key;
    ResourceRef value;
    ResourceEntry* next;
};

struct ResourceMap {
    uint32_t size;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    ResourceEntry* endOfChain;
    void* allocator;
    ResourceEntry* entries;

    bool BSTScatterTableKernel_GetAt_3(ResourceEntry* bucketArray, uint32_t hash,
                       const uint64_t& key, ResourceRef* output);
    bool BSTScatterTableBase_GetAtImpl(const uint64_t& key, ResourceRef* output);
};

extern void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t value, uint32_t seed);

bool ResourceMap::BSTScatterTableBase_GetAtImpl(const uint64_t& key, ResourceRef* output) {
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    return BSTScatterTableKernel_GetAt_3(entries, hash, key, output);
}
}   // namespace f4m_1416aced0

// @f4 0x1416acf20
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,IBSTCreator<IAnimationStanceData> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<B   bstscattertable.h:1133
namespace f4m_1416acf30 {
// BSTScatterTableBase_GetAtImpl_2: looks a 64-bit key up in a scatter table that keeps its entries in a fixed block inside the table;
// when it is there, copies its value out. Returns whether it was found.

typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;

void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);  // the engine's hash of a 64-bit key

inline uint32_t HashKey(const uint64_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    return hash;
}

// A BSTScatterTable with a fixed in-place allocator of 8 entries (field names after CommonLibF4); a private stand-in
// until include/ has the type.
class ScatterTable
{
public:
    struct Entry
    {
        uint64_t key;
        uint64_t value;
        Entry* next;
    };

    bool BSTScatterTableBase_GetAtImpl_2(const uint64_t& key, uint64_t& value) const;

    unsigned char unknown000[4];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    Entry* sentinel;  // ends every chain
    unsigned char unknown018[0xc0];
    Entry* entries;
};

bool ScatterTable::BSTScatterTableBase_GetAtImpl_2(const uint64_t& key, uint64_t& value) const
{
    uint32_t hash = HashKey(key);
    Entry* result = 0;
    if (entries)
    {
        Entry* entry = &entries[hash & (capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }

    bool found = result != 0;
    if (found)
        value = result->value;
    return found;
}
}   // namespace f4m_1416acf30

// @f4 0x1416acfc0
// AnimationStanceDataSingletonDBData::GetDBDataTypeImpl   animationstancedatasingleton.cpp:144
namespace f4m_1416acfd0 {
extern char AnimationStanceDBDataNameSC_f;

class BGSProcedureRangeExecState
{
public:
    const void* AnimationStanceDataSingletonDBData_GetDBDataTypeImpl() const;
};

const void* BGSProcedureRangeExecState::AnimationStanceDataSingletonDBData_GetDBDataTypeImpl() const
{
    return &AnimationStanceDBDataNameSC_f;
}
}   // namespace f4m_1416acfd0

// @f4 0x1416acfd0
// BSTFactoryManager<BSFixedString,IBSTCreator<IAnimationStanceData>,4,BSTSingletonImplicit>::GetFactory   bstfactory.h:124
namespace f4m_1416acfe0 {
extern "C" void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);

struct Entry_1416acfe0 { uint64_t key; void* value; Entry_1416acfe0* next; };

struct Table_1416acfe0 {
    uint8_t pad0[0x4];
    uint32_t capacity;
    uint8_t pad8[0x8];
    Entry_1416acfe0* sentinel;
    uint8_t pad18[0xc0];
    Entry_1416acfe0* entries;

    __forceinline Entry_1416acfe0* find(const uint64_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, key, 0);
        Entry_1416acfe0* result = 0;
        if (entries) {
            Entry_1416acfe0* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner_1416acfe0 {
    uint8_t pad0[0x8];
    Table_1416acfe0 table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue_1416acfe0(Owner_1416acfe0* table, const uint64_t& key)
{
    void* value = 0;
    Entry_1416acfe0* e = table->table.find(key);
    if (e)
        value = e->value;
    return value;
}
}   // namespace f4m_1416acfe0

// @f4 0x1416ad060
// BSTScatterTableKernel<BSTScatterTableTraits<SubgraphIdentifier,BSTSmartPointer<IAnimationStanceData,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<S   bstscattertable.h:236
namespace f4m_1416ad070 {
// The same machine code as BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<BSFixedString,IBSTCreator<IProcedure>*,256,BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage>>,256>>::GetNewEntry(BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage>*) (0x140011ca0); the declarations below are named after that copy's types.

// BSTScatterTableEntry<BSFixedString, IBSTCreator<IProcedure>*>: one slot of the hash table.
struct BSFixedStringIBSTCreatorIProcedureEntry {
    void* key;
    void* value;
    BSFixedStringIBSTCreatorIProcedureEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values IBSTCreator<IProcedure>*: the counts of a hash table.
struct BSFixedStringIBSTCreatorIProcedureEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringIBSTCreatorIProcedureEntry* BSTScatterTableKernel_GetNewEntry(BSFixedStringIBSTCreatorIProcedureEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringIBSTCreatorIProcedureEntry* BSFixedStringIBSTCreatorIProcedureEntryKernel::BSTScatterTableKernel_GetNewEntry(BSFixedStringIBSTCreatorIProcedureEntry* entries)
{
    BSFixedStringIBSTCreatorIProcedureEntry* entry = nullptr;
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
}   // namespace f4m_1416ad070

// @f4 0x1416ad1d0
// BSTSingletonSDM<AnimationStanceDataHelperSingleton,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_1416ad1e0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145b02fb8;
extern SingletonSource DAT_145b030c0;
Singleton* AnimationStanceDataHelperSingleton_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM()
{
    if (!DAT_145b02fb8)
        DAT_145b02fb8 = AnimationStanceDataHelperSingleton_ctor(&DAT_145b030c0);
}
}   // namespace f4m_1416ad1e0

// @f4 0x1416ad200
// BSTSingletonSDMBase<BSTSDMTraits<AnimationStanceDataHelperSingleton,BSTSingletonSDMOpStaticBuffer<AnimationStanceDataHelperSingleton> > >::InitSDM   bstsingleton.h:101
namespace f4m_1416ad210 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145b02fb8;
extern SingletonSource DAT_145b030c0;
Singleton* AnimationStanceDataHelperSingleton_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM()
{
    if (!DAT_145b02fb8)
        DAT_145b02fb8 = AnimationStanceDataHelperSingleton_ctor(&DAT_145b030c0);
}
}   // namespace f4m_1416ad210

// @f4 0x1416ad250
// BSTSingletonSDM<AnimationStanceDataHelperSingleton,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_1416ad260 {
extern char* DAT_145b02fb8;
extern char BSTScatterTableKernel_NoOpFunctor;

void BSTScatterTableBase_KillTable(void* list, void* callback, bool flag);

// src: reasoned; unregisters the global object callback (+0x10 list) and clears the global (a second copy). Name unknown.
void BSTSingletonSDM_KillSDM()
{
    if (DAT_145b02fb8) {
        BSTScatterTableBase_KillTable(DAT_145b02fb8 + 0x10, &BSTScatterTableKernel_NoOpFunctor, true);
        DAT_145b02fb8 = 0;
    }
}
}   // namespace f4m_1416ad260

// @f4 0x1416ad290
// BSTSingletonSDMBase<BSTSDMTraits<AnimationStanceDataHelperSingleton,BSTSingletonSDMOpStaticBuffer<AnimationStanceDataHelperSingleton> > >::KillSDM   bstsingleton.h:128
namespace f4m_1416ad2a0 {
struct Holder_1416ad2a0
{
    char pad[0x10];
    char member[8];
};

extern Holder_1416ad2a0* DAT_145b02fb8;
extern char BSTScatterTableKernel_NoOpFunctor;

void BSTScatterTableBase_KillTable(void* member, void* arg, bool flag);

void BSTSingletonSDMBase_KillSDM()
{
    if (DAT_145b02fb8)
    {
        BSTScatterTableBase_KillTable(DAT_145b02fb8->member, &BSTScatterTableKernel_NoOpFunctor, true);
        DAT_145b02fb8 = 0;
    }
}
}   // namespace f4m_1416ad2a0

// @f4 0x1416ad2d0
// AnimationStanceDataSingletonDBData::LoadImpl   animationstancedatasingleton.cpp:152
namespace f4m_1416ad2e0 {
// ---------------------------------------------------------------------------
// Types used by the animation stance data loading code.
// ---------------------------------------------------------------------------

namespace BSStringPool {
	struct Entry;
}

// A string with its own fixed-size buffer.  src: PDB 1.10.155
template <unsigned short N>
class BSStaticStringT
{
public:
	char pMemberString[N];
	char* pString;
	unsigned short sLen;
	unsigned short sMaxLen;
};

// A node of the animation graph; the value that names a subgraph.  src: PDB 1.10.155
struct SubgraphIdentifier
{
	SubgraphIdentifier(unsigned __int64 aulIdentifier);

	unsigned __int64 ulIdentifier;
};

namespace BSResource {
	class Stream;
}

// src: PDB 1.10.155
template <class T>
struct BSTSmartPointerIntrusiveRefCount;

// src: PDB 1.10.155
template <class T, template <class> class RefPolicy>
class BSTSmartPointer
{
public:
	T* pPtr;
};

// src: PDB 1.10.155
class NiBinaryStream
{
public:
	void* pVtbl;
	unsigned __int64 m_uiAbsoluteCurrentPos;
};

// A stream over a resource file; its storage sits at 0x10.  src: PDB 1.10.155
class BSResourceNiBinaryStream : public NiBinaryStream
{
public:
	BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> spStream;
	void* pBuffer;
	unsigned __int64 uiStreamPos;
	int eLastError;
};

// src: PDB 1.10.155
struct BSIntrusiveRefCounted
{
	unsigned int uiRefCount;
};

class AnimationBoneTransformData;
class NiAVObject;

// src: PDB 1.10.155
class IAnimationStanceData : public BSIntrusiveRefCounted
{
public:
	virtual ~IAnimationStanceData();
	virtual void AddNodeLocationData(unsigned int auiNodeIndex, const AnimationBoneTransformData* apTransformData);
	virtual void AddFireLocationData(unsigned int auiNodeIndex, const void* apLocationPoint, const AnimationBoneTransformData* apTransformData);
	virtual void AddFireLocationData(const void* apTransformData, unsigned int auiNodeIndex, const void* apLocationPoint, const void* apLocationPoint2);
	virtual void GenerateNodeLocationDataArray(const NiAVObject* apRoot, void* apOut);
	virtual void GenerateFireLocationDataArray(unsigned int auiNodeIndex, const NiAVObject* apRoot, const void* apLocationPoint, void* apOut);
	virtual const BSFixedString* GetType();
	virtual bool LoadBinary(NiBinaryStream* apStream);
};

// src: PDB 1.10.155
template <class T>
struct IBSTCreator
{
	virtual ~IBSTCreator();
	virtual T* Create();
	virtual void Destroy(const T* apObject);
};

// src: PDB 1.10.155
template <class KeyT, class ValueT>
struct BSTScatterTableDefaultKVStorage
{
	KeyT Key;
	ValueT Value;
};

// src: PDB 1.10.155
template <class KeyT, class ValueT>
struct BSTScatterTableEntry : BSTScatterTableDefaultKVStorage<KeyT, ValueT>
{
	BSTScatterTableEntry* pNext;
};

// The open-addressing table that backs a static hash map.  src: PDB 1.10.155
template <class EntryT>
struct BSTScatterTableKernel
{
	unsigned char pAllocatorStorage[0xc];
	unsigned int uiSize;
	unsigned int uiFree;
	unsigned int uiLastFree;
	EntryT* pTerminator;
	unsigned char pTableStorage[0xc0];
	EntryT* pTable;
};

// src: PDB 1.10.155
template <class T>
class BSTSingletonImplicit
{
public:
	static T& QInstance();
};

// src: PDB 1.10.155
template <class KeyT, class ValueT, unsigned int N, template <class> class SingletonPolicy>
class BSTFactoryManager : public BSTSingletonImplicit<BSTFactoryManager<KeyT, ValueT, N, SingletonPolicy> >
{
public:
	typedef BSTScatterTableEntry<KeyT, ValueT*> TableEntry;

	BSTScatterTableKernel<TableEntry> Factories;
};

// src: PDB 1.10.155
class AnimationStanceDataHelperSingleton
{
public:
	bool AddStanceDataForSubgraph(const SubgraphIdentifier& arIdentifier, const BSTSmartPointer<IAnimationStanceData, BSTSmartPointerIntrusiveRefCount>& arStanceData);
};

typedef BSTFactoryManager<BSFixedString, IBSTCreator<IAnimationStanceData>, 4, BSTSingletonImplicit> AnimationStanceDataFactoryManager;
typedef AnimationStanceDataFactoryManager::TableEntry AnimationStanceDataFactoryEntry;

// src: PDB 1.10.155
class BSAnimationDBData
{
public:
	virtual ~BSAnimationDBData();          // vtable slot 0
	virtual bool GetDBDataTypeImpl();      // vtable slot 1
};

// src: PDB 1.10.155
struct AnimationStanceDataSingletonDBData : BSAnimationDBData
{
private:
	virtual bool LoadImpl(const char* apAssetName, BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>& arpStream);  // vtable slot 2

public:
	SubgraphIdentifier IdentifierForData;
};

// ---------------------------------------------------------------------------
// External routines and data.  The constructors and destructors below keep the
// names the executable binds them to; the two objects they build are released
// by explicit calls, so the function carries no exception cleanup for them.
// ---------------------------------------------------------------------------

void BSResourceNiBinaryStream_ctor(BSResourceNiBinaryStream* apStream, const BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>& arStream, bool abTakeOwnership, bool abSync);
void BSResourceNiBinaryStream_dtor(BSResourceNiBinaryStream* apStream);
void BSFixedString_ctor(BSFixedString* apString);   // BSFixedString::BSFixedString  // src: PDB 1.10.155
void BSFixedString_dtor(BSFixedString* apString);   // BSFixedString::~BSFixedString  // src: PDB 1.10.155
void SaveLoadBinaryHelpers_LoadFixedString(BSResourceNiBinaryStream& arStream, BSFixedString& arString);  // SaveLoadBinaryHelpers  // src: PDB 1.10.155

namespace BSCRC32 {
	void GenerateCRC(unsigned int& auiCRC, unsigned __int64 aullData, unsigned int auiLen);
}

namespace FilePathUtilities {
	bool SplitPath(const char* apPath, BSStaticStringT<260>& arFileName, BSStaticStringT<260>& arExtension);
	bool SplitExt(const char* apPath, BSStaticStringT<260>& arFileName, BSStaticStringT<260>& arExtension);
}

extern "C" {
extern unsigned __int64 DAT_145b02fb8;
extern const char DAT_142c4bb83[];
extern unsigned __int64 (*imp_strtoui64)(const char* apString, char** appEnd, int aiRadix);
}

// The lookup of the factory table: the entry whose key matches, or null.
inline AnimationStanceDataFactoryEntry* FindStanceDataFactory(const BSTScatterTableKernel<AnimationStanceDataFactoryEntry>& arTable, unsigned int auiCRC, const BSFixedString& arKey)
{
	if (arTable.pTable == nullptr)
	{
		return nullptr;
	}

	AnimationStanceDataFactoryEntry* pEntry = &arTable.pTable[auiCRC & (arTable.uiSize - 1)];
	if (pEntry == nullptr || pEntry->pNext == nullptr)
	{
		return nullptr;
	}

	for (; pEntry->Key.pData != arKey.pData; pEntry = pEntry->pNext)
	{
		AnimationStanceDataFactoryEntry* pNext = pEntry->pNext;
		if (pNext == nullptr || pNext == arTable.pTerminator)
		{
			return nullptr;
		}
	}

	return pEntry;
}

// ---------------------------------------------------------------------------
// AnimationStanceDataSingletonDBData::LoadImpl
// ---------------------------------------------------------------------------

// src: PC_PDB_2019 0x1416ad2e0
bool AnimationStanceDataSingletonDBData::LoadImpl(const char* apAssetName, BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>& arpStream)
{
	bool result = false;

	BSResourceNiBinaryStream stanceDataFile;
	BSResourceNiBinaryStream_ctor(&stanceDataFile, arpStream, true, false);

	BSFixedString stanceDataType;
	BSFixedString_ctor(&stanceDataType);
	SaveLoadBinaryHelpers_LoadFixedString(stanceDataFile, stanceDataType);

	IAnimationStanceData* pStanceData = nullptr;

	AnimationStanceDataFactoryManager* pFactoryManager = &AnimationStanceDataFactoryManager::QInstance();

	unsigned int aiCRC;
	BSCRC32::GenerateCRC(aiCRC, reinterpret_cast<unsigned __int64>(stanceDataType.pData), 0);

	AnimationStanceDataFactoryEntry* pEntry = nullptr;
	if (pFactoryManager->Factories.pTable != nullptr)
	{
		AnimationStanceDataFactoryEntry* pCursor = &pFactoryManager->Factories.pTable[aiCRC & (pFactoryManager->Factories.uiSize - 1)];
		if (pCursor != nullptr && pCursor->pNext != nullptr)
		{
			while (pCursor->Key.pData != stanceDataType.pData)
			{
				pCursor = pCursor->pNext;
				if (pCursor != nullptr && pCursor != pFactoryManager->Factories.pTerminator) continue;
				pCursor = nullptr;
				break;
			}
			pEntry = pCursor;
		}
	}

	if (pEntry != nullptr)
	{
		IBSTCreator<IAnimationStanceData>* pCreator = pEntry->Value;
		if (pCreator != nullptr)
		{
			pStanceData = pCreator->Create();
		}
	}

	BSTSmartPointer<IAnimationStanceData, BSTSmartPointerIntrusiveRefCount> spstanceData;
	spstanceData.pPtr = pStanceData;

	if (pStanceData != nullptr)
	{
		_InterlockedIncrement(reinterpret_cast<long*>(&pStanceData->uiRefCount));

		if (pStanceData->LoadBinary(&stanceDataFile))
		{
			BSStaticStringT<260> identifier;
			BSStaticStringT<260> unusedPath;
			BSStaticStringT<260> unusedExt;

			unusedPath.pString = nullptr;
			unusedPath.sLen = 0;
			unusedPath.sMaxLen = 0;
			identifier.pString = nullptr;
			identifier.sLen = 0;
			identifier.sMaxLen = 0;
			unusedExt.pString = nullptr;
			unusedExt.sLen = 0;
			unusedExt.sMaxLen = 0;

			FilePathUtilities::SplitPath(apAssetName, unusedPath, identifier);

			const char* pIdentifier = identifier.pString != nullptr ? identifier.pString : DAT_142c4bb83;
			FilePathUtilities::SplitExt(pIdentifier, identifier, unusedExt);

			const char* pNumber = identifier.pString != nullptr ? identifier.pString : DAT_142c4bb83;
			unsigned __int64 uiIdentifier = imp_strtoui64(pNumber, nullptr, 10);

			this->IdentifierForData = SubgraphIdentifier(uiIdentifier);

			AnimationStanceDataHelperSingleton* pHelper = reinterpret_cast<AnimationStanceDataHelperSingleton*>(DAT_145b02fb8);
			result = pHelper->AddStanceDataForSubgraph(this->IdentifierForData, spstanceData);
		}

		if (_InterlockedDecrement(reinterpret_cast<long*>(&pStanceData->uiRefCount)) == 0)
		{
			delete pStanceData;
		}
	}

	BSFixedString_dtor(&stanceDataType);
	BSResourceNiBinaryStream_dtor(&stanceDataFile);

	return result;
}
}   // namespace f4m_1416ad2e0

// @f4 0x1416ad4d0
// BSTScatterTableKernel<BSTScatterTableTraits<SubgraphIdentifier,BSTSmartPointer<IAnimationStanceData,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<S   bstscattertable.h:148
namespace f4m_1416ad4e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void BSTScatterTableKernel_NoOpFunctor_3()
{
}
}   // namespace f4m_1416ad4e0

// @f4 0x1416ad4e0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,IBSTCreator<IAnimationStanceData> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase   bstscattertable.h:148
namespace f4m_1416ad4f0 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_2()
{
}
}   // namespace f4m_1416ad4f0

// @f4 0x1416ad4f0
// BSTSingletonSDMOpStaticBuffer<AnimationStanceDataHelperSingleton>::QBuffer   bstsingleton.h:212
namespace f4m_1416ad500 {
extern char DAT_145b030c0;

class BGSProcedureRangeExecState
{
public:
    const void* BSTSingletonSDMOpStaticBuffer_QBuffer() const;
};

const void* BGSProcedureRangeExecState::BSTSingletonSDMOpStaticBuffer_QBuffer() const
{
    return &DAT_145b030c0;
}
}   // namespace f4m_1416ad500

// @f4 0x1416ad500
// BSTHashMapBase<BSTHashMapTraits<SubgraphIdentifier,BSTSmartPointer<IAnimationStanceData,BSTSmartPointerIntrusiveRefCount>,BSTDefaultScatterTable<SubgraphIdentifier,BSTSmartPointer<IAnimationStanceData   bsthashmap.h:216
namespace f4m_1416ad510 {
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
}   // namespace f4m_1416ad510

// @f4 0x1416ad510
// BSTScatterTableKernel<BSTScatterTableTraits<SubgraphIdentifier,BSTSmartPointer<IAnimationStanceData,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<S   bstscattertable.h:360
namespace f4m_1416ad520 {
struct HashEntry
{
    unsigned long long key;     // 00
    unsigned long long value;   // 08
    HashEntry* next;            // 10
};

struct HashTableHeader_1416ad520
{
    unsigned int pad00;         // 00
    unsigned int capacity;      // 04
    unsigned long long pad08;   // 08
    HashEntry* sentinel;        // 10
};

bool BSTScatterTableKernel_QContainsKey(HashTableHeader_1416ad520* table, HashEntry* entries, unsigned int hash, const unsigned long long* key)
{
    HashEntry* found = 0;
    if (entries) {
        HashEntry* entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry) {
                    break;
                }
            } while (entry != table->sentinel);
        }
    }
    return found ? true : false;
}
}   // namespace f4m_1416ad520

// @f4 0x1416ad580
// BSTScatterTableBase<BSTScatterTableTraits<SubgraphIdentifier,BSTSmartPointer<IAnimationStanceData,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<Sub   bstscattertable.h:1138
namespace f4m_1416ad590 {
extern "C" void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);

struct ScatterEntry_1416ad590 { uint64_t key; void* value; ScatterEntry_1416ad590* next; };

struct ScatterTable_1416ad590 {
    uint32_t pad0;
    uint32_t capacity;
    uint8_t pad8[8];
    ScatterEntry_1416ad590* sentinel;
    uint8_t pad18[8];
    ScatterEntry_1416ad590* entries;

    __forceinline ScatterEntry_1416ad590* find(const uint64_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, key, 0);
        ScatterEntry_1416ad590* result = 0;
        if (entries) {
            ScatterEntry_1416ad590* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

// src: reasoned name (hash-table membership test)
bool ScatterTableContains_1416ad590(ScatterTable_1416ad590* table, const uint64_t& key)
{
    return table->find(key) ? true : false;
}
}   // namespace f4m_1416ad590

// @f4 0x1416ad620
// BSTSingletonImplicit<BSTFactoryManager<BSFixedString,IBSTCreator<IAnimationStanceData>,4,BSTSingletonImplicit> >::QInstance   bstsingleton.h:412
namespace f4m_1416ad630 {
// src: PC_PDB_2019 0x1416ad630
// BSTSingletonImplicit<BSTFactoryManager<unsigned int,IBSTCreator<IAnimationStanceData>,64,BSTSingletonImplicit> >::QInstance


extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

class IAnimationStanceData;
class BSFixedString { const char* m_data; };

// src: PC_PDB_2019 (IBSTCreator<T>)
template <class T>
struct IBSTCreator
{
    virtual ~IBSTCreator();
    virtual T* Create() const = 0;
};

// src: PC_PDB_2019 (BSTScatterTableEntry<Key, const Creator*>)
template <class Key, class Creator>
struct FactoryMapEntry
{
    Key key;                            // 00
    const Creator* value;               // 08
    FactoryMapEntry* next;              // 10
};

// The scatter tables' shared end-of-chain sentinel ("deadbeef").
extern char DAT_14382c0cc;

// src: PC_PDB_2019 (BSTFactoryManager: a BSTStaticHashMap<Key, const Creator*, N>, reduced)
template <class Key, class Creator, int N, template <class> class Singleton>
class BSTFactoryManager
{
public:
    typedef FactoryMapEntry<Key, Creator> Entry;

    BSTFactoryManager() : uiCapacity(0), uiFree(0), uiGood(0), pSentinel((Entry*)&DAT_14382c0cc), pEntries(0) {}
    ~BSTFactoryManager();

    uint64_t uiHashPad;                 // 00
    uint32_t uiPad08;                   // 08
    uint32_t uiCapacity;                // 0c
    uint32_t uiFree;                    // 10
    uint32_t uiGood;                    // 14
    Entry* pSentinel;                   // 18
    Entry staticEntries[(N<=8?8:N<=16?16:N<=32?32:N<=64?64:N<=128?128:N<=256?256:N<=512?512:1024)];             // 20
    Entry* pEntries;                    // 620 (N = 64)
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

typedef BSTFactoryManager<BSFixedString, IBSTCreator<IAnimationStanceData>, 4, BSTSingletonImplicit> FactoryInstance;

extern unsigned int DAT_145b02fc0;
extern uint32_t DAT_145b030b8;
extern FactoryInstance DAT_145b02fd0;
void QInstance_10_destroy_instance();

template <>
FactoryInstance& BSTSingletonImplicit<FactoryInstance>::QInstance()
{
    struct SpinCounter { unsigned int uiCount; };
    unsigned int uiBarrier = DAT_145b02fc0;
    if (uiBarrier != 2)
    {
        uiBarrier = (unsigned int)_InterlockedCompareExchange((long*)&DAT_145b02fc0, 1, 0);
        if (uiBarrier == 1)
        {
            SpinCounter spin = { 0 };
            do
            {
                if (spin.uiCount < 10000)
                {
                    ++spin.uiCount;
                    Sleep(0);
                }
                else
                {
                    Sleep(1);
                }
                uiBarrier = DAT_145b02fc0;
            } while (uiBarrier == 1);
        }
    }

    if (!(DAT_145b030b8 & 1))
    {
        DAT_145b030b8 |= 1;
        new (&DAT_145b02fd0) FactoryInstance;
        atexit(QInstance_10_destroy_instance);
    }

    if (uiBarrier == 0)
    {
        _mm_mfence();
        DAT_145b02fc0 = 2;
    }
    return DAT_145b02fd0;
}
}   // namespace f4m_1416ad630

// @f4 0x1416ad7d0
// BSTScatterTableBase<BSTScatterTableTraits<SubgraphIdentifier,BSTSmartPointer<IAnimationStanceData,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<Sub   bstscattertable.h:916
namespace f4m_1416ad7e0 {
struct MemoryManager
{
	uint8_t unk00[0x10];
};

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
}   // namespace f4m_1416ad7e0

// @f4 0x1416ad8e0
// BSTHashMapBase<BSTHashMapTraits<SubgraphIdentifier,BSTSmartPointer<IAnimationStanceData,BSTSmartPointerIntrusiveRefCount>,BSTDefaultScatterTable<SubgraphIdentifier,BSTSmartPointer<IAnimationStanceData   bsthashmap.h:228
namespace f4m_1416ad8f0 {
// BSTHashMapBase_RemoveAt: hashes a pointer key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table_1416ad8f0
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt(void* a_entries, uint32_t a_hash, void* const& a_key, void* const& a_value);
};

struct Owner_1416ad8f0
{
	void*           vtbl;   // 00
	Table_1416ad8f0 table;  // 08

	void BSTHashMapBase_RemoveAt(void* const& a_key, void* a_value);
};
void Owner_1416ad8f0::BSTHashMapBase_RemoveAt(void* const& a_key, void* a_value)
{
	Table_1416ad8f0* t = &table;
	uint32_t hash;
	BSCRC32_GenerateCRC(&hash, a_key, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt(t->entries, hash, a_key, value);
}
}   // namespace f4m_1416ad8f0

// @f4 0x1416ad940
// BSTScatterTableKernel<BSTScatterTableTraits<SubgraphIdentifier,BSTSmartPointer<IAnimationStanceData,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<S   bstscattertable.h:681
namespace f4m_1416ad950 {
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
}   // namespace f4m_1416ad950

// @f4 0x1416ad970
// BSTScatterTableBase<BSTScatterTableTraits<SubgraphIdentifier,BSTSmartPointer<IAnimationStanceData,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<Sub   bstscattertable.h:1150
namespace f4m_1416ad980 {
struct FUN_1416ad980_Table {
    uint8_t base[0x20];
    void* entries;
};

struct FUN_1416ad980_Hash {
    uint32_t value;
};

void BSCRC32_GenerateCRC(FUN_1416ad980_Hash* result, uint64_t key, int seed);
void* BSTScatterTableKernel_ConditionalRemoveAt(FUN_1416ad980_Table* table, void* entries, uint32_t hash, const uint64_t* key, const uint64_t* value);

// Hashes the key and looks it up in the table's entry storage together with the supplied value.
void* BSTScatterTableBase_RemoveAtImpl(FUN_1416ad980_Table* table, const uint64_t* key, uint64_t value)
{
    FUN_1416ad980_Hash hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    uint64_t pending = value;
    return BSTScatterTableKernel_ConditionalRemoveAt(table, table->entries, hash.value, key, &pending);
}
}   // namespace f4m_1416ad980

// @f4 0x1416ada70
// BSTScatterTableKernel<BSTScatterTableTraits<SubgraphIdentifier,BSTSmartPointer<IAnimationStanceData,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<S   bstscattertable.h:370
namespace f4m_1416ada80 {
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
}   // namespace f4m_1416ada80

// @f4 0x1416adbc0
// BSTScatterTableBase<BSTScatterTableTraits<SubgraphIdentifier,BSTSmartPointer<IAnimationStanceData,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<Sub   bstscattertable.h:1077
namespace f4m_1416adbd0 {
struct HashMap_1416adbd0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_1416adbd0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash(HashMap_1416adbd0* map);

void BSTScatterTableBase_SetAtImpl_3(HashMap_1416adbd0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash(map);
}
}   // namespace f4m_1416adbd0

// @f4 0x142ae0a60
// `anonymous namespace'::`dynamic initializer for 'AnimationStanceDBDataNameSC''   animationstancedatasingleton.cpp:25
namespace f4m_142ae0a70 {
class BSFixedString;
extern BSFixedString AnimationStanceDBDataNameSC_f;

void BSFixedString_ctor_2(BSFixedString* string, const char* value);
void destroy_AnimationStanceDBDataNameSC();
int atexit_f(void (*cleanup)());

// src: reasoned from the "AnimationStanceDBData" string literal.
void InitializeAnimationStanceDBDataFixedString()
{
    BSFixedString_ctor_2(&AnimationStanceDBDataNameSC_f, "AnimationStanceDBData");
    atexit_f(destroy_AnimationStanceDBDataNameSC);
}
}   // namespace f4m_142ae0a70

// @f4 0x142ae0a90
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142ae0aa0 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142ae0aa0

// @f4 0x142ae0ab0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142ae0ac0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142ae0ac0

// @f4 0x142ae0ad0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142ae0ae0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor_2(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor_2(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142ae0ae0

// @f4 0x142ae0ae0
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_142ae0af0 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_142ae0af0

// @f4 0x142ae0b00
// `anonymous namespace'::`dynamic initializer for 'registerAnimationStanceDataSingletonDBData''   animationstancedatasingleton.cpp:185
namespace f4m_142ae0b10 {
extern unsigned char destroy_registerAnimationStanceDataSingletonDBData[];
extern unsigned char DAT_142dc0920[];
extern unsigned char registerAnimationStanceDataSingletonDBData_f[];
extern unsigned char AnimationStanceDBDataNameSC_f[];
unsigned char BSTScatterTableKernel_SetAt_3(__int64, __int64, int, __int64, __int64, __int64);
__int64 BSTSingletonImplicit_QInstance();
void BSTScatterTableBase_Rehash_2(__int64);
void BSCRC32_GenerateCRC(__int64, __int64, int);

void init_registerAnimationStanceDataSingletonDBData(void)
{
    {
        __int64 v1003;
        __int64 v_lh2;
        __int64 v1008;
        __int64 v1017;
        __int64 v1018;
        unsigned int v1019;
        __int64 v1020;
        unsigned int v1034;
        int v_lh1;
        __int64 v1035;
        __int64 v1036;
        __int64 v1037;
        unsigned int v1038;
        __int64 v1039;
        __int64 v1040;
        unsigned char v1045;
        __int64 v1054;
        __int64 v1068;
        __int64 v1069;
        __int64 v1070;
        __int64 v1071;
        unsigned int v1072;
        __int64 v1073;
        unsigned char v1078;
        char v_lh0;
        v1003 = (__int64)((__int64)registerAnimationStanceDataSingletonDBData_f);
        v_lh2 = (__int64)(v1003);
        v1008 = (__int64)BSTSingletonImplicit_QInstance();
        v1017 = (__int64)((__int64)(*(__int64*)AnimationStanceDBDataNameSC_f));
        v1018 = (__int64)((__int64)&v_lh1);
        v1019 = (unsigned int)((unsigned int)0);
        v1020 = (__int64)(v1008 + (__int64)8);
        BSCRC32_GenerateCRC((__int64)(v1018), (__int64)(v1017), (int)((int)(v1019)));
        v1034 = (unsigned int)(v_lh1);
        v1035 = (__int64)(*(__int64*)((char*)(v1020) + 792));
        v1036 = (__int64)((__int64)&v_lh0);
        v1037 = (__int64)((__int64)AnimationStanceDBDataNameSC_f);
        v1038 = (unsigned int)(v1034);
        v1039 = (__int64)((__int64)&v_lh2);
        v1040 = (__int64)(v1020);
        v1045 = (unsigned char)BSTScatterTableKernel_SetAt_3((__int64)(v1040), (__int64)(v1035), (int)((int)(v1038)), (__int64)(v1037), (__int64)(v1039), (__int64)(v1036));
        if (v1045 == (unsigned char)0) {
            do {
                v1054 = (__int64)(v1020);
                BSTScatterTableBase_Rehash_2((__int64)(v1054));
                v1068 = (__int64)(*(__int64*)((char*)(v1020) + 792));
                v1069 = (__int64)((__int64)&v_lh0);
                v1070 = (__int64)((__int64)&v_lh2);
                v1071 = (__int64)((__int64)AnimationStanceDBDataNameSC_f);
                v1072 = (unsigned int)(v1034);
                v1073 = (__int64)(v1020);
                v1078 = (unsigned char)BSTScatterTableKernel_SetAt_3((__int64)(v1073), (__int64)(v1068), (int)((int)(v1072)), (__int64)(v1071), (__int64)(v1070), (__int64)(v1069));
            } while (v1078 == (unsigned char)0);
        }
    }
    __int64 v1087 = (__int64)((__int64)DAT_142dc0920);
    __int64 v1088 = (__int64)((__int64)destroy_registerAnimationStanceDataSingletonDBData);
    *(__int64*)registerAnimationStanceDataSingletonDBData_f = (__int64)(v1087);
    atexit((void (*)())v1088);
}
}   // namespace f4m_142ae0b10

// @f4 0x142bfc670
// `anonymous namespace'::`dynamic atexit destructor for 'AnimationStanceDBDataNameSC''
namespace f4m_142bfc680 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char AnimationStanceDBDataNameSC_f;
void BSFixedString_dtor(void *object);

void destroy_AnimationStanceDBDataNameSC() { BSFixedString_dtor(&AnimationStanceDBDataNameSC_f); }
}   // namespace f4m_142bfc680

// @f4 0x142bfc680
// `BSTSingletonImplicit<BSTFactoryManager<BSFixedString,IBSTCreator<IAnimationStanceData>,4,BSTSingletonImplicit> >::QInstance'::`10'::`dynamic atexit destructor for 'instance''
namespace f4m_142bfc690 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145b02fd8;
void BSTScatterTableBase_dtor(void *object);

void QInstance_10_destroy_instance() { BSTScatterTableBase_dtor(&DAT_145b02fd8); }
}   // namespace f4m_142bfc690

// @f4 0x142bfc690
// `anonymous namespace'::`dynamic atexit destructor for 'registerAnimationStanceDataSingletonDBData''
namespace f4m_142bfc6a0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142db9b48;
extern void* registerAnimationStanceDataSingletonDBData_f;

void destroy_registerAnimationStanceDataSingletonDBData_2()
{
    registerAnimationStanceDataSingletonDBData_f = &DAT_142db9b48;
}
}   // namespace f4m_142bfc6a0
