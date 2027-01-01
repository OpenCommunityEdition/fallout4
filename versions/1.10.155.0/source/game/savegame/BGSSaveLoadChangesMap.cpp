#include "f4_common.h"
#include <cstdint>
#include <string.h>
#include <stdint.h>
#include <stdarg.h>
#include <intrin.h>
#include <new>
#include "BSTArray.h"
#include "MemoryManager.h"

// @f4 0x140cd7f60
// BGSSaveLoadChangesMap::BGSSaveLoadChangesMap   bgssaveloadchangesmap.cpp:17
namespace f4m_140cd7f70 {
extern unsigned char DAT_143789860[];
class BSReadWriteLock {
public:
    BSReadWriteLock();
    unsigned int uiWriterThread;
    volatile unsigned int uiLock;
};
class ChangesHashTable {
public:
    unsigned int unknown0, unknown4, unknown8;
    unsigned int size, freeCount, lastFree;
    void* sentinel;
    unsigned int unknown32, unknown36;
    void* table;
    ChangesHashTable() : size(0), freeCount(0), lastFree(0), sentinel(DAT_143789860), table(0) {}
};
class BGSSaveLoadChangesMap : public ChangesHashTable {
public:
    BSReadWriteLock RWLock;
    BGSSaveLoadChangesMap();
};
// src: PC_PDB_2019 0x140cd7f70
BGSSaveLoadChangesMap::BGSSaveLoadChangesMap() : RWLock(BSReadWriteLock()) {}
}   // namespace f4m_140cd7f70

// @f4 0x140cd7fa0
// BGSSaveLoadChangesMap::~BGSSaveLoadChangesMap   bgssaveloadchangesmap.cpp:20
namespace f4m_140cd7fb0 {
extern "C" {
    void BGSSaveLoadChangesMap_RemoveAllChanges(void* param);
    void BSTScatterTableBase_dtor(void* param2);
}

void BGSSaveLoadChangesMap_dtor(void* param) {
    BGSSaveLoadChangesMap_RemoveAllChanges(param);
    BSTScatterTableBase_dtor((uint8_t*)param + 8);
}
}   // namespace f4m_140cd7fb0

// @f4 0x140cd85a0
// BGSSaveLoadChangesMap::SetChangeFlags   bgssaveloadchangesmap.cpp:107
namespace f4m_140cd85b0 {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint32_t auiKey, uint32_t auiSeed);
}

// src: symbol map (scatter table template parameters)
struct BSTScatterTableDefaultKVStorage
{
};

// src: symbol map
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: symbol map (BSTScatterTableEntry<Key, Value, Storage>)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 08
    BSTScatterTableEntry* next;     // 10
};

// src: symbol map
template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

// src: symbol map (BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, N>)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTable;

// src: symbol map (BSTScatterTableBase<Traits>; layout from the code)
template <class Traits>
class BSTScatterTableBase
{
    template <class> friend class BSTScatterTable;

public:
    typedef typename Traits::EntryType Entry;

    static uint32_t CalcHash(const typename Traits::KeyType& arKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, arKey, 0);
        return hash;
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;        // 04
    uint32_t m_freeCount;       // 08
    uint32_t m_freeIndex;       // 0c
    Entry* m_sentinel;          // 10
    uint8_t pad18[0x20 - 0x18];
    Entry* m_entries;           // 20

private:
    void Rehash();
};

// src: symbol map (BSTScatterTableKernel<Traits>)
template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    // src: symbol map
    struct NoOpPreviousValueFunctor
    {
    };

    Entry* GetNewEntry(Entry* apEntries);

    // src: symbol map (body reconstructed from its out-of-line copy; false when the table has to grow first)
    template <class Functor>
    bool SetAt(Entry* apEntries, uint32_t auiHash, const Key& arKey, const Value& arValue, Functor& arFunctor)
    {
        if (!apEntries)
            return false;
        Entry* entry = &apEntries[auiHash & (this->m_capacity - 1)];
        if (!entry->next) {
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
            --this->m_freeCount;
            return true;
        }
        Entry* iter = entry;
        do {
            if (iter->key == arKey) {
                iter->value = arValue;
                return true;
            }
            iter = iter->next;
        } while (iter != this->m_sentinel);
        Entry* free = GetNewEntry(apEntries);
        if (!free)
            return false;
        Entry* home = &apEntries[this->CalcHash(entry->key) & (this->m_capacity - 1)];
        if (entry == home) {
            Entry* next = entry->next;
            free->key = arKey;
            free->value = arValue;
            free->next = next;
            entry->next = free;
        } else {
            Entry* prev = home;
            while (prev->next != entry)
                prev = prev->next;
            memcpy_s(free, sizeof(Entry), entry, sizeof(Entry));
            prev->next = free;
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
        }
        return true;
    }
};

// src: symbol map (BSTScatterTable<Traits>)
template <class Traits>
class BSTScatterTable : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    // BSTScatterTable::SetAt, inlined.  src: reasoned name
    __forceinline void SetAt(const typename Traits::KeyType& arKey, const typename Traits::ValueType& arValue)
    {
        const uint32_t hash = this->CalcHash(arKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->m_entries, hash, arKey, arValue, functor))
            this->Rehash();
    }
    // BSTScatterTable::GetAt, inlined (copies the key's value out when it is there).  src: reasoned name
    __forceinline bool GetAt(const typename Traits::KeyType& arKey, typename Traits::ValueType& arValue) const
    {
        const typename Kernel::Entry* entry = Find(arKey);
        if (entry) {
            arValue = entry->value;
            return true;
        }
        return false;
    }
    // Finds the key's entry.  src: reasoned name
    __forceinline const typename Kernel::Entry* Find(const typename Traits::KeyType& arKey) const
    {
        const uint32_t hash = this->CalcHash(arKey);
        const typename Kernel::Entry* result = 0;
        if (this->m_entries) {
            const typename Kernel::Entry* entry = &this->m_entries[hash & (this->m_capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == arKey) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != this->m_sentinel);
            }
        }
        return result;
    }
    // BSTScatterTable remove, inlined (frees the key's entry).  src: reasoned name
    __forceinline void Remove(const typename Traits::KeyType& arKey)
    {
        const uint64_t hash = this->CalcHash(arKey);
        typename Kernel::Entry* entries = this->m_entries;
        if (entries) {
            typename Kernel::Entry* entry = &entries[hash & (this->m_capacity - 1)];
            if (entry->next) {
                typename Kernel::Entry* prev = 0;
                typename Kernel::Entry* sentinel = this->m_sentinel;
                do {
                    if (entry->key == arKey) {
                        typename Kernel::Entry* next = entry->next;
                        if (next == sentinel) {
                            if (prev)
                                prev->next = sentinel;
                            entry->next = 0;
                        } else {
                            entry->next = 0;
                            memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                            next->next = 0;
                        }
                        ++this->m_freeCount;
                        break;
                    }
                    prev = entry;
                    entry = entry->next;
                } while (entry != sentinel);
            }
        }
    }
};

extern __declspec(thread) uint32_t etMemContextS;  // memory context (form type) of this thread

// Saves the thread's form type and sets a new one.  src: reasoned name
struct FormTypeScope
{
    FormTypeScope(uint32_t type) : m_saved(etMemContextS) { etMemContextS = type; }
    void Restore() { etMemContextS = m_saved; }
    uint32_t m_saved;
};

// src: PC_PDB_2019
class BSReadWriteLock
{
public:
    void LockForWrite();
    void UnlockWrite();

    uint32_t uiWriterThread;    // 00
    volatile long iLock;        // 04
};

// Write-locks a BSReadWriteLock until Release().  src: reasoned name (BSAutoWriteLock)
struct BSAutoWriteLock
{
    BSAutoWriteLock(BSReadWriteLock* apLock) : m_lock(apLock) { m_lock->LockForWrite(); }
    void Release()
    {
        if (m_lock)
            m_lock->UnlockWrite();
    }
    BSReadWriteLock* m_lock;
};

// src: PC_PDB_2019
class BGSChangeFlags
{
public:
    int32_t iFlags;             // 00
};

// src: PC_PDB_2019 (layout from the code)
class BGSFormChanges
{
public:
    BGSFormChanges() : pChangeData(0) {}

    BGSChangeFlags ChangeFlags; // 00
    void* pChangeData;          // 08
};

typedef BSTScatterTableTraits<uint32_t, BGSFormChanges, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<uint32_t>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<uint32_t, BGSFormChanges,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    FormChangesTraits;

// src: PC_PDB_2019 (BSTHashMap<uint32_t, BGSFormChanges, BSTDefaultScatterTable>; layout from the code)
struct FormChangesHashMap
{
    uint8_t pad00[0x08];
    BSTScatterTable<FormChangesTraits> m_table;     // 08
};

// src: PC_PDB_2019
class BGSSaveLoadChangesMap : public FormChangesHashMap
{
public:
    void SetChangeFlags(uint32_t aiFormID, BGSChangeFlags aiChangeFlags);

    BSReadWriteLock RWLock;     // 30
};

// src: PC_PDB_2019 0x140cd85b0
void BGSSaveLoadChangesMap::SetChangeFlags(uint32_t aiFormID, BGSChangeFlags aiChangeFlags)
{
    FormTypeScope scope(0x58);
    BSAutoWriteLock lock(&RWLock);
    BGSFormChanges changes;
    m_table.GetAt(aiFormID, changes);
    changes.ChangeFlags = aiChangeFlags;
    m_table.SetAt(aiFormID, changes);
    lock.Release();
    scope.Restore();
}
}   // namespace f4m_140cd85b0

// @f4 0x140cd8710
// BGSSaveLoadChangesMap::SetChanges   bgssaveloadchangesmap.cpp:119
namespace f4m_140cd8720 {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint32_t auiKey, uint32_t auiSeed);
}

// src: symbol map (scatter table template parameters)
struct BSTScatterTableDefaultKVStorage
{
};

// src: symbol map
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: symbol map (BSTScatterTableEntry<Key, Value, Storage>)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 08
    BSTScatterTableEntry* next;     // 10
};

// src: symbol map
template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

// src: symbol map (BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, N>)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTable;

// src: symbol map (BSTScatterTableBase<Traits>; layout from the code)
template <class Traits>
class BSTScatterTableBase
{
    template <class> friend class BSTScatterTable;

public:
    typedef typename Traits::EntryType Entry;

    static uint32_t CalcHash(const typename Traits::KeyType& arKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, arKey, 0);
        return hash;
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;        // 04
    uint32_t m_freeCount;       // 08
    uint32_t m_freeIndex;       // 0c
    Entry* m_sentinel;          // 10
    uint8_t pad18[0x20 - 0x18];
    Entry* m_entries;           // 20

private:
    void Rehash();
};

// src: symbol map (BSTScatterTableKernel<Traits>)
template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    // src: symbol map
    struct NoOpPreviousValueFunctor
    {
    };

    Entry* GetNewEntry(Entry* apEntries);

    // src: symbol map (body reconstructed from its out-of-line copy; false when the table has to grow first)
    template <class Functor>
    bool SetAt(Entry* apEntries, uint32_t auiHash, const Key& arKey, const Value& arValue, Functor& arFunctor)
    {
        if (!apEntries)
            return false;
        Entry* entry = &apEntries[auiHash & (this->m_capacity - 1)];
        if (!entry->next) {
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
            --this->m_freeCount;
            return true;
        }
        Entry* iter = entry;
        do {
            if (iter->key == arKey) {
                iter->value = arValue;
                return true;
            }
            iter = iter->next;
        } while (iter != this->m_sentinel);
        Entry* free = GetNewEntry(apEntries);
        if (!free)
            return false;
        Entry* home = &apEntries[this->CalcHash(entry->key) & (this->m_capacity - 1)];
        if (entry == home) {
            Entry* next = entry->next;
            free->key = arKey;
            free->value = arValue;
            free->next = next;
            entry->next = free;
        } else {
            Entry* prev = home;
            while (prev->next != entry)
                prev = prev->next;
            memcpy_s(free, sizeof(Entry), entry, sizeof(Entry));
            prev->next = free;
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
        }
        return true;
    }
};

// src: symbol map (BSTScatterTable<Traits>)
template <class Traits>
class BSTScatterTable : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    // BSTScatterTable::SetAt, inlined.  src: reasoned name
    __forceinline void SetAt(const typename Traits::KeyType& arKey, const typename Traits::ValueType& arValue)
    {
        const uint32_t hash = this->CalcHash(arKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->m_entries, hash, arKey, arValue, functor))
            this->Rehash();
    }
    // BSTScatterTable remove, inlined (frees the key's entry).  src: reasoned name
    __forceinline void Remove(const typename Traits::KeyType& arKey)
    {
        const uint64_t hash = this->CalcHash(arKey);
        typename Kernel::Entry* entries = this->m_entries;
        if (entries) {
            typename Kernel::Entry* entry = &entries[hash & (this->m_capacity - 1)];
            if (entry->next) {
                typename Kernel::Entry* prev = 0;
                typename Kernel::Entry* sentinel = this->m_sentinel;
                do {
                    if (entry->key == arKey) {
                        typename Kernel::Entry* next = entry->next;
                        if (next == sentinel) {
                            if (prev)
                                prev->next = sentinel;
                            entry->next = 0;
                        } else {
                            entry->next = 0;
                            memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                            next->next = 0;
                        }
                        ++this->m_freeCount;
                        break;
                    }
                    prev = entry;
                    entry = entry->next;
                } while (entry != sentinel);
            }
        }
    }
};

extern __declspec(thread) uint32_t etMemContextS;  // memory context (form type) of this thread

// Saves the thread's form type and sets a new one.  src: reasoned name
struct FormTypeScope
{
    FormTypeScope(uint32_t type) : m_saved(etMemContextS) { etMemContextS = type; }
    void Restore() { etMemContextS = m_saved; }
    uint32_t m_saved;
};

// src: PC_PDB_2019
class BSReadWriteLock
{
public:
    void LockForWrite();
    void UnlockWrite();

    uint32_t uiWriterThread;    // 00
    volatile long iLock;        // 04
};

// Write-locks a BSReadWriteLock until Release().  src: reasoned name (BSAutoWriteLock)
struct BSAutoWriteLock
{
    BSAutoWriteLock(BSReadWriteLock* apLock) : m_lock(apLock) { m_lock->LockForWrite(); }
    void Release()
    {
        if (m_lock)
            m_lock->UnlockWrite();
    }
    BSReadWriteLock* m_lock;
};

// src: PC_PDB_2019
class BGSChangeFlags
{
public:
    int32_t iFlags;             // 00
};

// src: PC_PDB_2019 (layout from the code)
class BGSFormChanges
{
public:
    BGSFormChanges() : pChangeData(0) {}

    BGSChangeFlags ChangeFlags; // 00
    void* pChangeData;          // 08
};

typedef BSTScatterTableTraits<uint32_t, BGSFormChanges, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<uint32_t>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<uint32_t, BGSFormChanges,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    FormChangesTraits;

// src: PC_PDB_2019 (BSTHashMap<uint32_t, BGSFormChanges, BSTDefaultScatterTable>; layout from the code)
struct FormChangesHashMap
{
    uint8_t pad00[0x08];
    BSTScatterTable<FormChangesTraits> m_table;     // 08
};

// src: PC_PDB_2019
class BGSSaveLoadChangesMap : public FormChangesHashMap
{
public:
    void SetChanges(uint32_t aiFormID, const BGSFormChanges& arChanges);

    BSReadWriteLock RWLock;     // 30
};

// src: PC_PDB_2019 0x140cd8720
void BGSSaveLoadChangesMap::SetChanges(uint32_t aiFormID, const BGSFormChanges& arChanges)
{
    FormTypeScope scope(0x58);
    BSAutoWriteLock lock(&RWLock);
    m_table.SetAt(aiFormID, arChanges);
    lock.Release();
    scope.Restore();
}
}   // namespace f4m_140cd8720

// @f4 0x140cd8ac0
// <lambda_02d4c07b276d2e601948cef9ade34f83>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140cd8ad0 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_02d4c07b_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140cd8ad0

// @f4 0x140cd8b50
// <lambda_77f284c4fae208099d45958fc52a60ce>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140cd8b60 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_77f284c4_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140cd8b60

// @f4 0x140cd8b70
// <lambda_77f284c4fae208099d45958fc52a60ce>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140cd8b80 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* apManager, void* apArg);

bool lambda_77f284c4(void* apArg)
{
	BSResource_EntryDB_Force(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_140cd8b80

// @f4 0x140cd8bc0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSFormChanges,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry   bstscattertable.h:606
namespace f4m_140cd8bd0 {
struct Pair16_140cd8bd0 { uint64_t a; uint64_t b; };

struct ScatterEntry_140cd8bd0 {
    uint32_t key;
    Pair16_140cd8bd0 val;
    ScatterEntry_140cd8bd0* next;
};

struct OutFunctor_140cd8bd0 {
    Pair16_140cd8bd0* outVal;
};

struct ScatterTable_140cd8bd0 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    ScatterEntry_140cd8bd0* sentinel;

    bool ConditionalRemoveAt(ScatterEntry_140cd8bd0* entries, uint32_t hash, const uint32_t& key, OutFunctor_140cd8bd0& out);
};

// Removes a matching key from a scatter table bucket chain.
// src: PC_PDB_2019 0x140cd8bd0
bool ScatterTable_140cd8bd0::ConditionalRemoveAt(ScatterEntry_140cd8bd0* entries, uint32_t hash, const uint32_t& key, OutFunctor_140cd8bd0& out) {
    bool removed = false;
    if (entries) {
        ScatterEntry_140cd8bd0* cur = &entries[hash & (capacity - 1)];
        if (cur->next) {
            uint32_t k = key;
            ScatterEntry_140cd8bd0* prev = 0;
            do {
                if (cur->key == k) {
                    removed = true;
                    *out.outVal = cur->val;
                    ScatterEntry_140cd8bd0* next = cur->next;
                    if (next == sentinel) {
                        if (prev) {
                            prev->next = sentinel;
                        }
                        cur->next = 0;
                    } else {
                        cur->next = 0;
                        memcpy_s(cur, sizeof(ScatterEntry_140cd8bd0), next, sizeof(ScatterEntry_140cd8bd0));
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
}   // namespace f4m_140cd8bd0

// @f4 0x140cd8d50
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BGSFormChanges,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<u   bstscattertable.h:962
namespace f4m_140cd8d60 {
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
            if (*reinterpret_cast<void* const*>(table + 24) != nullptr) {
                fn(table, table + 8);
                *reinterpret_cast<void**>(table + 24) = nullptr;
            }
            table += 32;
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
}   // namespace f4m_140cd8d60

// @f4 0x140cd8e10
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BGSFormChanges,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<u   bstscattertable.h:962
namespace f4m_140cd8e20 {
// The process memory manager and its one-time-init state.  src: reasoned name
extern "C" int DAT_1438cce00;
extern "C" char DAT_1438cc980[];
extern "C" void MemoryManager_UpdateInitState(void* pManager, int* pState);
extern "C" void MemoryManager_Deallocate(void* pManager, void* pBlock, bool bAligned);

// One slot of the block table.  src: reasoned name
struct BlockSlot
{
    uint8_t m_auUnk000[0x10];
    void* m_pBlock;       // 0x10
    uint64_t m_uiSize;    // 0x18
};

// A counted block table with cached bounds.  src: reasoned name
struct BlockTable
{
    uint32_t m_uiUnk00;   // 0x00
    uint32_t m_uiCount;   // 0x04
    uint32_t m_uiBegin;   // 0x08
    uint32_t m_uiEnd;     // 0x0c
    uint8_t m_auUnk010[0x10];
    BlockSlot* m_pSlots;  // 0x20
};

// Releases every slot's block and optionally frees the slot array.  src: reasoned name
void BSTScatterTableBase_KillTable_2(BlockTable* self, void* pUnused, bool bFreeSlots)
{
    if (self->m_pSlots != NULL)
    {
        uint32_t i = self->m_uiCount;
        BlockSlot* pSlot = self->m_pSlots;
        while (i > 0)
        {
            --i;
            if (pSlot->m_uiSize != 0)
            {
                void* pBlock = pSlot->m_pBlock;
                if (DAT_1438cce00 != 2)
                    MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
                MemoryManager_Deallocate(DAT_1438cc980, pBlock, false);
                pSlot->m_pBlock = NULL;
                pSlot->m_uiSize = 0;
            }
            ++pSlot;
        }

        if (bFreeSlots)
        {
            void* pSlots = self->m_pSlots;
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(DAT_1438cc980, pSlots, false);
            self->m_uiCount = 0;
            self->m_pSlots = NULL;
        }
    }
    else
    {
        self->m_uiCount = 0;
    }

    self->m_uiBegin = self->m_uiCount;
    self->m_uiEnd = self->m_uiCount;
}
}   // namespace f4m_140cd8e20

// @f4 0x140cd90b0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BGSFormChanges,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<u   bstscattertable.h:1058
namespace f4m_140cd90c0 {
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
}   // namespace f4m_140cd90c0

// @f4 0x140cd9310
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BGSFormChanges,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<u   bstscattertable.h:1024
namespace f4m_140cd9320 {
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
            if (*reinterpret_cast<void**>(entries + 24)) {
                BSTScatterTableKernel_NoOpFunctor(entries, entries + 8);
                *reinterpret_cast<void**>(entries + 24) = nullptr;
            }
            entries += 32;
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
}   // namespace f4m_140cd9320

// @f4 0x140cd9440
// DeleteFormChangesBufferFunctor::operator()   bgssaveloadchangesmap.cpp:25
namespace f4m_140cd9450 {
struct MemoryManager;
struct ReleaseContext;
struct ReleaseEvent;

struct OwnedBuffer
{
    uint64_t metadata;
    void* allocation;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, uint32_t options);

inline void ReleaseAllocation(void* allocation)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(&DAT_1438cc980, allocation, 0);
}

void DeleteFormChangesBufferFunctor_op_call(ReleaseContext* context, const ReleaseEvent* event, OwnedBuffer* buffer)
{
    ReleaseAllocation(buffer->allocation);
    buffer->allocation = 0;
}
}   // namespace f4m_140cd9450

// @f4 0x140cd94a0
// BSTScatterTableEntry<unsigned int,BGSFormChanges,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_140cd94b0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];

void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

struct Object
{
    uint8_t pad0[0x18];
    void* field18;
};

void* BSTScatterTableEntry_scalar_deleting_destructor(Object* apObject, unsigned char apArg2)
{
    apObject->field18 = 0;
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apObject, 0);
    }
    return apObject;
}
}   // namespace f4m_140cd94b0

// @f4 0x140cd94f0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,BGSFormChanges,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_140cd9500 {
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

    const size_t elementSize = 32;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_140cd9500

// @f4 0x140cd9570
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,BGSFormChanges,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_140cd9580 {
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
}   // namespace f4m_140cd9580

// @f4 0x140cd95b0
// BGSUnloadedFormBuffer::DeleteBuffer   bgsunloadedformbuffer.h:76
namespace f4m_140cd95c0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void BGSUnloadedFormBuffer_DeleteBuffer(void* apArg1)
{
    void* lValue = *(void**)apArg1;
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, lValue, 0);
    *(void**)apArg1 = 0;
}
}   // namespace f4m_140cd95c0

// @f4 0x140cd9670
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BGSFormChanges,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<u   bstscattertable.h:1133
namespace f4m_140cd9680 {
// One 0x20-byte chain node: the dword key, two qword payloads and the chain
// link.  src: reasoned name
struct HashEntry {
    uint32_t m_uiKey;    // +0x00
    char pad04[4];       // +0x04
    void* m_pValue0;     // +0x08
    void* m_pValue1;     // +0x10
    HashEntry* m_pNext;  // +0x18
};

// The hash table: the mask at +0x04, the end sentinel at +0x10 and the bucket
// array at +0x20.  src: reasoned name
struct HashTable {
    uint32_t m_uiCount;      // +0x00
    uint32_t m_uiMask;       // +0x04
    char pad08[8];           // +0x08
    HashEntry* m_pSentinel;  // +0x10
    char pad18[8];           // +0x18
    HashEntry* m_pData;      // +0x20
};

// The two qwords copied out of a found node.  src: reasoned name
struct LookupOut {
    void* m_pValue0;  // +0x00
    void* m_pValue1;  // +0x08
};

// Hashes the 32-bit key.  src: reasoned name
extern "C" void BSCRC32_GenerateCRC(uint32_t* puiHash, uint32_t uiKey, uint32_t uiSeed);

// Looks the key up and copies its two payload pointers out.  src: reasoned name
bool BSTScatterTableBase_GetAtImpl(HashTable* pTable, uint32_t* pKey, LookupOut* pOut)
{
    uint32_t uiHash;
    BSCRC32_GenerateCRC(&uiHash, *pKey, 0);

    HashEntry* pFound = NULL;
    HashEntry* pData = pTable->m_pData;
    if (pData != NULL)
    {
        HashEntry* pEntry = &pData[((size_t)(pTable->m_uiMask - 1)) & (size_t)uiHash];
        if (pEntry != NULL && pEntry->m_pNext != NULL)
        {
            while (pEntry != NULL)
            {
                if (pEntry->m_uiKey == *pKey)
                {
                    pFound = pEntry;
                    break;
                }

                pEntry = pEntry->m_pNext;
                if (pEntry == NULL)
                    break;
                if (pEntry == pTable->m_pSentinel)
                    break;
            }
        }
    }

    bool bFound = pFound != NULL;
    if (bFound)
    {
        pOut->m_pValue0 = pFound->m_pValue0;
        pOut->m_pValue1 = pFound->m_pValue1;
    }
    return bFound;
}
}   // namespace f4m_140cd9680

// @f4 0x140cd9710
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSFormChanges,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry   bstscattertable.h:236
namespace f4m_140cd9720 {
struct Entry {
    uint64_t u0, u8, u10;
    Entry* next;
};
struct Table {
    uint32_t u0;
    uint32_t cap;
    uint32_t freeCount;
    uint32_t cursor;
};
Entry* BSTScatterTableKernel_GetNewEntry(Table* t, Entry* entries) {
    Entry* found = 0;
    if (t->freeCount) {
        uint32_t mask = t->cap - 1;
        do {
            t->cursor = (t->cursor - 1) & mask;
            Entry* e = &entries[t->cursor];
            if (!e->next) {
                found = e;
            }
        } while (!found);
        t->freeCount--;
    }
    return found;
}
}   // namespace f4m_140cd9720

// @f4 0x140cd9760
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSFormChanges,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry   bstscattertable.h:217
namespace f4m_140cd9770 {
struct TargetStruct
{
    uint32_t unk00;
    uint32_t unk04;
};

extern "C" uint64_t BSTScatterTableKernel_HashToEntry(TargetStruct* self, uint64_t base, uint32_t mask)
{
    uint32_t val = self->unk04;
    val -= 1;
    uint64_t result = static_cast<uint64_t>(val & mask);
    result <<= 5;
    result += base;

    return result;
}
}   // namespace f4m_140cd9770

// @f4 0x140cd9780
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSFormChanges,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry   bstscattertable.h:215
namespace f4m_140cd9790 {
struct TargetStruct
{
    uint32_t unk00;
    uint32_t unk04;
};

extern "C" uint64_t BSTScatterTableKernel_HashToEntry_2(TargetStruct* self, uint64_t base, uint32_t mask)
{
    uint32_t val = self->unk04;
    val -= 1;
    uint64_t result = static_cast<uint64_t>(val & mask);
    result <<= 5;
    result += base;

    return result;
}
}   // namespace f4m_140cd9790

// @f4 0x140cd97a0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSFormChanges,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry   bstscattertable.h:213
namespace f4m_140cd97b0 {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace f4m_140cd97b0

// @f4 0x140cd97b0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSFormChanges,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry   bstscattertable.h:701
namespace f4m_140cd97c0 {
struct Entry20
{
	void* pA;
	void* pB;
	void* pC;
	void* pD;
};

void BSTScatterTableKernel_InitializeTable(char* apThis, Entry20* apEntries)
{
	if (!apEntries)
		return;
	for (int i = *reinterpret_cast<int*>(apThis + 4); i; --i, ++apEntries)
		apEntries->pD = 0;
}
}   // namespace f4m_140cd97c0

// @f4 0x140cd97d0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSFormChanges,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry   bstscattertable.h:148
namespace f4m_140cd97e0 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor()
{
}
}   // namespace f4m_140cd97e0

// @f4 0x140cd97e0
// BSTHashMapBase<BSTHashMapTraits<unsigned int,BGSFormChanges,BSTDefaultScatterTable<unsigned int,BGSFormChanges> > >::QContainsKey   bsthashmap.h:216
namespace f4m_140cd97f0 {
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
}   // namespace f4m_140cd97f0

// @f4 0x140cd97f0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSFormChanges,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry   bstscattertable.h:360
namespace f4m_140cd9800 {
struct BGSFormChanges;

struct BSTScatterTableDefaultKVStorage {};

template <class T>
struct BSTScatterTableDefaultHashPolicy {};

struct BSTScatterTableEntry_140cd9800 {
    uint32_t key;
    uint8_t pad04[0x14];
    BSTScatterTableEntry_140cd9800* next;
};

template <class T>
struct BSTScatterTableHeapAllocator {};

template <class Traits>
struct BSTScatterTableKernel_140cd9800 {
    uint8_t pad00[0x4];
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    BSTScatterTableEntry_140cd9800* pTerminator;

    bool QContainsKey(BSTScatterTableEntry_140cd9800 const* apTable, uint32_t auiHashValue, uint32_t const& aKey) const;
};

// src: PC_PDB_2019 0x140cd9800
bool BSTScatterTableKernel_140cd9800<int>::QContainsKey(BSTScatterTableEntry_140cd9800 const* apTable, uint32_t auiHashValue, uint32_t const& aKey) const
{
    BSTScatterTableEntry_140cd9800 const* found = 0;
    if (apTable) {
        BSTScatterTableEntry_140cd9800 const* entry = &apTable[auiHashValue & (uiSize - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == aKey) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != pTerminator);
        }
    }
    return found ? true : false;
}
}   // namespace f4m_140cd9800

// @f4 0x140cd9840
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BGSFormChanges,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<u   bstscattertable.h:1138
namespace f4m_140cd9850 {
extern "C" void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);

struct BGSFormChanges_140cd9850
{
	uint8_t pad0[0x10];
};

struct BSTScatterTableEntry_140cd9850
{
	uint32_t key;
	uint8_t pad04[0x14];
	BSTScatterTableEntry_140cd9850* next;
};

struct BSTScatterTableBase_140cd9850
{
	uint8_t pad0[0x4];
	uint32_t capacity;
	uint8_t pad08[0x8];
	BSTScatterTableEntry_140cd9850* sentinel;
	uint8_t pad18[0x8];
	BSTScatterTableEntry_140cd9850* pTable;

	bool QContainsKeyImpl(const uint32_t& aKey) const;
};

// src: PC_PDB_2019 0x140cd9850
bool BSTScatterTableBase_140cd9850::QContainsKeyImpl(const uint32_t& aKey) const
{
	uint32_t hash;
	BSCRC32_GenerateCRC(&hash, aKey, 0);
	BSTScatterTableEntry_140cd9850* result = 0;
	if (pTable) {
		BSTScatterTableEntry_140cd9850* entry = &pTable[hash & (capacity - 1)];
		if (entry && entry->next) {
			do {
				if (entry->key == aKey) { result = entry; break; }
				entry = entry->next;
			} while (entry && entry != sentinel);
		}
	}
	return result ? true : false;
}
}   // namespace f4m_140cd9850

// @f4 0x140cd9910
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BGSFormChanges,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<u   bstscattertable.h:916
namespace f4m_140cd9920 {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC(unsigned int* hash, unsigned int key, unsigned int seed);

struct Entry_FUN_140cd9920
{
    unsigned int key;
    unsigned int pad04;
    void* value;
    void* value2;
    Entry_FUN_140cd9920* next;
};

struct Table_FUN_140cd9920
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_FUN_140cd9920* entries;
};

void BSTScatterTableKernel_SetAt_2(Table_FUN_140cd9920* table, Entry_FUN_140cd9920* entries, unsigned int hash, Entry_FUN_140cd9920* source);

void BSTScatterTableBase_Rehash(Table_FUN_140cd9920* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_FUN_140cd9920* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    Entry_FUN_140cd9920* entries = (Entry_FUN_140cd9920*)MemoryManager_Allocate(&DAT_1438cc980, (size_t)newCapacity * sizeof(Entry_FUN_140cd9920), 0, false);
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->entries = entries;
    table->freeIndex = newCapacity;

    if (entries)
    {
        for (unsigned int n = newCapacity; n; --n)
        {
            entries->next = 0;
            ++entries;
        }
    }

    if (oldEntries)
    {
        Entry_FUN_140cd9920* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC(&hash, e->key, 0);
                BSTScatterTableKernel_SetAt_2(table, table->entries, hash, e);
            }
            ++e;
        }
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_140cd9920

// @f4 0x140cd9a20
// BSTHashMapBase<BSTHashMapTraits<unsigned int,BGSFormChanges,BSTDefaultScatterTable<unsigned int,BGSFormChanges> > >::RemoveAt   bsthashmap.h:228
namespace f4m_140cd9a30 {
// BSTHashMapBase_RemoveAt: hashes a 32-bit key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);

struct Table_140cd9a30
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* const& a_value);
};

struct Owner_140cd9a30
{
	void*           vtbl;   // 00
	Table_140cd9a30 table;  // 08

	void BSTHashMapBase_RemoveAt(const uint32_t& a_key, void* a_value);
};
void Owner_140cd9a30::BSTHashMapBase_RemoveAt(const uint32_t& a_key, void* a_value)
{
	Table_140cd9a30* t = &table;
	uint32_t hash;
	BSCRC32_GenerateCRC(&hash, a_key, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt(t->entries, hash, a_key, value);
}
}   // namespace f4m_140cd9a30

// @f4 0x140cd9a80
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSFormChanges,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry   bstscattertable.h:681
namespace f4m_140cd9a90 {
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
}   // namespace f4m_140cd9a90

// @f4 0x140cd9ab0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BGSFormChanges,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<u   bstscattertable.h:1150
namespace f4m_140cd9ac0 {
// BSTScatterTableBase_RemoveAtImpl: hashes a 32-bit key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);  // hashes a 32-bit key

struct Table_140cd9ac0
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* const& a_value);
	void BSTScatterTableBase_RemoveAtImpl(const uint32_t& a_key, void* a_value);
};

void Table_140cd9ac0::BSTScatterTableBase_RemoveAtImpl(const uint32_t& a_key, void* a_value)
{
	Table_140cd9ac0* t = this;
	uint32_t hash;
	BSCRC32_GenerateCRC(&hash, a_key, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt(t->entries, hash, a_key, value);
}
}   // namespace f4m_140cd9ac0

// @f4 0x140cd9b20
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSFormChanges,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry   bstscattertable.h:370
namespace f4m_140cd9b30 {
struct SetEntry
{
    uint32_t key;
    uint64_t data[2];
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
}   // namespace f4m_140cd9b30

// @f4 0x140cd9cb0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BGSFormChanges,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<u   bstscattertable.h:1077
namespace f4m_140cd9cc0 {
// A hash map whose entry table sits at +0x20.
struct HashMap_140cd9cc0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_140cd9cc0* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash(HashMap_140cd9cc0* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_2(HashMap_140cd9cc0* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash(map);
    }
}
}   // namespace f4m_140cd9cc0

// @f4 0x142a9c300
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a9c310 {
void destroy_MaxKeyValue();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142a9c310

// @f4 0x142bd7eb0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bd7ec0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bd7ec0
