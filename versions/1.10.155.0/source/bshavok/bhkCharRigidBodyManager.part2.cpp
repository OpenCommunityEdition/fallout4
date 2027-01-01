#include "f4_common.h"
#include "BSTArray.h"
#include <string.h>
#include <new>

// @f4 0x141dd40b0
// bhkCharRigidBodyManager::~bhkCharRigidBodyManager   bhkcharrigidbodymanager.cpp:83
namespace f4m_141dd40c0 {
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

template <class T>
class BSTArray
{
public:
    ~BSTArray()
    {
        if (allocator.data)
        {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

class BSTAlignedHeapArrayAllocatorBase
{
public:
    void Deallocate();

    void* data;
    unsigned int capacity;
};

void BSTAlignedHeapArrayAllocatorBase_dtor(BSTAlignedHeapArrayAllocatorBase* allocator);

// The aligned allocator and BSTArrayBase with their out-of-line destructors.
struct BSTAlignedHeapArrayAllocatorOwner : BSTAlignedHeapArrayAllocatorBase
{
    ~BSTAlignedHeapArrayAllocatorOwner() { BSTAlignedHeapArrayAllocatorBase_dtor(this); }
};

struct BSTArrayBaseOwner : BSTArrayBase
{
    ~BSTArrayBaseOwner() { BSTArrayBase_dtor(this); }
};

template <class T>
class BSTAlignedArray
{
public:
    ~BSTAlignedArray()
    {
        T* pData = static_cast<T*>(allocator.data);
        if (pData)
        {
            unsigned int uiCount = base.size;
            for (unsigned int i = 0; i < uiCount; ++i)
                pData[i].~T();
            allocator.Deallocate();
            base.size = 0;
        }
    }

    BSTAlignedHeapArrayAllocatorOwner allocator;
    BSTArrayBaseOwner base;
};

class bhkCharRigidBodyController;
class bhkCharRigidBodyControllerIndexTable;
void BSTScatterTableBase_dtor(bhkCharRigidBodyControllerIndexTable* table);

// The scatter table behind BSTHashMap<bhkCharRigidBodyController*, unsigned int>; destructor out of line.
class bhkCharRigidBodyControllerIndexTable
{
public:
    ~bhkCharRigidBodyControllerIndexTable() { BSTScatterTableBase_dtor(this); }

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiGood;
    void* pSentinel;
    void* pAllocator;
    void* pEntries;
};

class bhkCharRigidBodyControllerIndexMap
{
public:
    unsigned __int64 uiPolicy;
    bhkCharRigidBodyControllerIndexTable table;
};

class bhkIWorldStepListener
{
public:
    virtual ~bhkIWorldStepListener() {}

    void* pWorld;
};

class bhkCharRigidBodyManager : public bhkIWorldStepListener
{
public:
    struct ThreadLocalCharRBDeferredCmds
    {
        ~ThreadLocalCharRBDeferredCmds();

        char deferredState[0x48];
    };

    virtual ~bhkCharRigidBodyManager();

    BSTArray<bhkCharRigidBodyController*> RigidBodyControllersA;
    bhkCharRigidBodyControllerIndexMap mRigidBodyControllerIndex;
    BSTAlignedArray<ThreadLocalCharRBDeferredCmds> DeferredCommandsA;
};

// src: PC_PDB_2019 0x141dd40c0
bhkCharRigidBodyManager::~bhkCharRigidBodyManager()
{
}
}   // namespace f4m_141dd40c0

// @f4 0x141dd4cd0
// BSTScatterTableKernel<BSTScatterTableTraits<bhkCharRigidBodyController *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<bhkCharRigidBodyController *>,BSTScatterTableHeap   bstscattertable.h:527
namespace f4m_141dd4ce0 {
struct ScatterEntry_141dd4ce0 {
    uint64_t key;
    uint32_t value;
    ScatterEntry_141dd4ce0* next;
    ScatterEntry_141dd4ce0(const uint64_t& newKey, const uint32_t& newValue, ScatterEntry_141dd4ce0* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_141dd4ce0;
extern ScatterEntry_141dd4ce0* BSTScatterTableKernel_GetNewEntry(ScatterTable_141dd4ce0* table, ScatterEntry_141dd4ce0* entries);
extern void BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable_141dd4ce0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_141dd4ce0* sentinel;
    int SetAtIfNotPresent(ScatterEntry_141dd4ce0* entries, uint32_t hash, const uint64_t* key, const uint32_t* value);
};

// src: PC_PDB_2019 0x141dd4ce0
int ScatterTable_141dd4ce0::SetAtIfNotPresent(ScatterEntry_141dd4ce0* entries, uint32_t hash, const uint64_t* key, const uint32_t* value) {
    int result = 0;
    if (entries) {
        ScatterEntry_141dd4ce0* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_141dd4ce0(*key, *value, sentinel);
            --freeCount;
            result = 1;
        } else {
            ScatterEntry_141dd4ce0* cur = entry;
            do {
                if (cur->key == *key) {
                    result = -1;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_141dd4ce0* freeEntry = BSTScatterTableKernel_GetNewEntry(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key, 0);
                    ScatterEntry_141dd4ce0* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_141dd4ce0(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_141dd4ce0), entry, sizeof(ScatterEntry_141dd4ce0));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_141dd4ce0(*key, *value, sentinel);
                    }
                    result = 1;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_141dd4ce0
