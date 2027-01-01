#include "f4_common.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include <cstdint>
#include "BSScrapArray.h"
#include "BSFixedString.h"
#include "Setting.h"
#include <stdint.h>
#include "BSTArray.h"
#include <type_traits>
#include <stdlib.h>
#include <windows.h>
#include <emmintrin.h>
#include <memory>
#include <functional>
#include <new>
#include "MemoryManager.h"
#include <string.h>
#include "BSTArray_inst.h"
#include <stddef.h>

// @f4 0x1427564a0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmartPointer<BSScript::Stack,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int   bstscattertable.h:438
namespace f4m_1427564b0 {
struct RefCounted_1427564b0 {
    volatile long refCount;
};

extern "C" {
extern uint32_t DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void MemoryManager_UpdateInitState(MemoryManager* mm, uint32_t* state);
void BSScript_Stack_dtor(RefCounted_1427564b0* obj);
}

struct SmartPtr_1427564b0 {
    RefCounted_1427564b0* ptr;

    __forceinline SmartPtr_1427564b0& operator=(const SmartPtr_1427564b0& other) {
        RefCounted_1427564b0* old = ptr;
        RefCounted_1427564b0* p = other.ptr;
        if (p != old) {
            if (p) {
                _InterlockedIncrement(&p->refCount);
            }
            ptr = p;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                BSScript_Stack_dtor(old);
                if (DAT_1438cce00 != 2) {
                    MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                }
                DAT_1438cc980.Deallocate(old, false);
            }
        }
        return *this;
    }

    SmartPtr_1427564b0(const SmartPtr_1427564b0& other) : ptr(other.ptr) {
        if (other.ptr) {
            _InterlockedIncrement(&other.ptr->refCount);
        }
    }
};

struct ScatterEntry_1427564b0 {
    uint32_t key;
    SmartPtr_1427564b0 value;
    ScatterEntry_1427564b0* next;

    ScatterEntry_1427564b0(const uint32_t& newKey, const SmartPtr_1427564b0& newValue, ScatterEntry_1427564b0* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_1427564b0;
extern ScatterEntry_1427564b0* BSTScatterTableKernel_GetNewEntry(ScatterTable_1427564b0* table, ScatterEntry_1427564b0* entries);
extern void BSCRC32_GenerateCRC(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable_1427564b0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1427564b0* sentinel;

    // src: reasoned name (insert key / smart-pointer entry into scatter table without growing)
    bool InsertEntry(ScatterEntry_1427564b0* entries, uint32_t hash, const uint32_t* key, const SmartPtr_1427564b0* value);
};

bool ScatterTable_1427564b0::InsertEntry(ScatterEntry_1427564b0* entries, uint32_t hash, const uint32_t* key, const SmartPtr_1427564b0* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_1427564b0* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_1427564b0(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_1427564b0* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry_1427564b0* freeEntry = BSTScatterTableKernel_GetNewEntry(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key, 0);
                    ScatterEntry_1427564b0* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_1427564b0(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_1427564b0), entry, sizeof(ScatterEntry_1427564b0));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_1427564b0(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1427564b0

// @f4 0x142756a00
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,BSScript::Internal::VirtualMachine::LoadedArrayEntry,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BST   bstscattertable.h:438
namespace f4m_142756a10 {
struct RefObj_142756a10 {
    volatile long refCount;
};

extern "C" {
extern uint32_t DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void MemoryManager_UpdateInitState(MemoryManager* mm, uint32_t* state);
void BSScript_Array_dtor(RefObj_142756a10* obj);
}

struct SmartPtr_142756a10 {
    RefObj_142756a10* ptr;

    __forceinline SmartPtr_142756a10& operator=(const SmartPtr_142756a10& other) {
        RefObj_142756a10* old = ptr;
        RefObj_142756a10* p = other.ptr;
        if (p != old) {
            if (p) { _InterlockedIncrement(&p->refCount); }
            ptr = p;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                BSScript_Array_dtor(old);
                if (DAT_1438cce00 != 2) {
                    MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                }
                DAT_1438cc980.Deallocate(old, false);
            }
        }
        return *this;
    }

    SmartPtr_142756a10(const SmartPtr_142756a10& other) : ptr(other.ptr) {
        if (other.ptr) { _InterlockedIncrement(&other.ptr->refCount); }
    }
};

struct LoadedArrayEntry_142756a10 {
    SmartPtr_142756a10 arr;
    uint32_t flag;
    LoadedArrayEntry_142756a10(const LoadedArrayEntry_142756a10& o) : arr(o.arr), flag(o.flag) {}
    __forceinline LoadedArrayEntry_142756a10& operator=(const LoadedArrayEntry_142756a10& o) {
        arr = o.arr;
        flag = o.flag;
        return *this;
    }
};

struct ScatterEntry_142756a10 {
    uint64_t key;
    LoadedArrayEntry_142756a10 value;
    ScatterEntry_142756a10* next;
    ScatterEntry_142756a10(const uint64_t& newKey, const LoadedArrayEntry_142756a10& newValue, ScatterEntry_142756a10* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_142756a10;
extern ScatterEntry_142756a10* BSTScatterTableKernel_GetNewEntry_4(ScatterTable_142756a10* table, ScatterEntry_142756a10* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable_142756a10 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_142756a10* sentinel;
    bool SetAt(ScatterEntry_142756a10* entries, uint32_t hash, const uint64_t* key, const LoadedArrayEntry_142756a10* value);
};

// src: PC_PDB_2019 0x142756a10
bool ScatterTable_142756a10::SetAt(ScatterEntry_142756a10* entries, uint32_t hash, const uint64_t* key, const LoadedArrayEntry_142756a10* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_142756a10* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_142756a10(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_142756a10* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_142756a10* freeEntry = BSTScatterTableKernel_GetNewEntry_4(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_2(&existingHash, entry->key, 0);
                    ScatterEntry_142756a10* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_142756a10(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_142756a10), entry, sizeof(ScatterEntry_142756a10));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_142756a10(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_142756a10

// @f4 0x142757070
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,BSTSmartPointer<BSScript::Struct,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigne   bstscattertable.h:438
namespace f4m_142757080 {
struct RefObj_142757080 {
    volatile long refCount;
};

extern "C" {
extern uint32_t DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void MemoryManager_UpdateInitState(MemoryManager* mm, uint32_t* state);
void BSScript_Struct_dtor(RefObj_142757080* obj);
}

struct SmartPtr_142757080 {
    RefObj_142757080* ptr;

    __forceinline SmartPtr_142757080& operator=(const SmartPtr_142757080& other) {
        RefObj_142757080* old = ptr;
        RefObj_142757080* p = other.ptr;
        if (p != old) {
            if (p) {
                _InterlockedIncrement(&p->refCount);
            }
            ptr = p;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                BSScript_Struct_dtor(old);
                if (DAT_1438cce00 != 2) {
                    MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                }
                DAT_1438cc980.Deallocate(old, false);
            }
        }
        return *this;
    }

    SmartPtr_142757080(const SmartPtr_142757080& other) : ptr(other.ptr) {
        if (other.ptr) {
            _InterlockedIncrement(&other.ptr->refCount);
        }
    }
};

struct ScatterEntry_142757080 {
    uint64_t key;
    SmartPtr_142757080 value;
    ScatterEntry_142757080* next;

    ScatterEntry_142757080(const uint64_t& newKey, const SmartPtr_142757080& newValue, ScatterEntry_142757080* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_142757080;
extern ScatterEntry_142757080* BSTScatterTableKernel_GetNewEntry_8(ScatterTable_142757080* table, ScatterEntry_142757080* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable_142757080 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_142757080* sentinel;

    bool SetAt(ScatterEntry_142757080* entries, uint32_t hash, const uint64_t* key, const SmartPtr_142757080* value);
};

// src: PC_PDB_2019 0x142757080
bool ScatterTable_142757080::SetAt(ScatterEntry_142757080* entries, uint32_t hash, const uint64_t* key, const SmartPtr_142757080* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_142757080* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_142757080(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_142757080* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry_142757080* freeEntry = BSTScatterTableKernel_GetNewEntry_8(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_2(&existingHash, entry->key, 0);
                    ScatterEntry_142757080* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_142757080(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_142757080), entry, sizeof(ScatterEntry_142757080));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_142757080(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_142757080

// @f4 0x1427592b0
// BSTStaticFreeList<BSScript::Internal::FunctionMessage,1024>::BSTStaticFreeList<BSScript::Internal::FunctionMessage,1024>   bstfreelist.h:350
namespace f4m_1427592c0 {
extern void* DAT_14307d5b0;

struct Node_1427592c0
{
    uint64_t unk00;                    
    uint64_t unk08;                    
    uint64_t unk10;                    
    Node_1427592c0* next;              
};

struct Pool_1427592c0
{
    void* vtable;                      
    long lock;                         
    Node_1427592c0* head;              
    Node_1427592c0 nodes[1024];        
};

Pool_1427592c0* BSTStaticFreeList_ctor(Pool_1427592c0* pool)
{
    pool->vtable = &DAT_14307d5b0;
    Node_1427592c0* first = &pool->nodes[0];
    pool->lock = 0;
    pool->head = 0;

    Node_1427592c0* node = first;
    for (int i = 1023; i >= 0; --i)
    {
        node->next = 0;
        ++node;
    }

    pool->head = first;

    while (_InterlockedCompareExchange((long*)&pool->lock, 1, 0) != 0)
    {
    }
    _mm_mfence();

    Node_1427592c0* current = first;
    for (uint64_t i = 0; i < 1023; ++i)
    {
        current->next = current + 1;
        ++current;
    }
    current->next = 0;

    _mm_mfence();
    _InterlockedCompareExchange((long*)&pool->lock, 0, 1);

    return pool;
}
}   // namespace f4m_1427592c0
