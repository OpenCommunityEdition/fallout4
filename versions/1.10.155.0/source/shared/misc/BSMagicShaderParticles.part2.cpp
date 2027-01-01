#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "BSTArray.h"

// @f4 0x1401cc5a0
// BSMagicShaderParticles::~BSMagicShaderParticles   bsmagicshaderparticles.cpp:128
namespace f4m_1401cc5b0 {

namespace BSModelDB { struct DBTraits {}; }

class NiNode;

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    uint32_t m_uiRefCount;

    void DecRefCount() {
        uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount));
        if (newRefCount == 0)
            DeleteThis();
    }
};

class NiNode : public NiRefObject {};

template <class T> class NiPointer {
public:
    T* m_pObject;
    ~NiPointer() {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject) {
        if (m_pObject != apObject) {
            T* pOld = m_pObject;
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
};

namespace BSResource {
    struct EntryBase;

    template <class T, class A> class Entry {};
    template <class D> class EntryDB;

    template <class D, class DB> struct EntryDBTraits {
        struct CArgs {};
    };

    struct EntryDBBaseUtil {
        static bool ReleaseEntryAction(EntryBase* apEntry);
    };

    template <class T> class EntryQueue {
    public:
        void* pHead;
        void* pTail;
        uint32_t uiCount;
        void Push(T* apEntry);
    };
}

typedef BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs> ModelEntry;

namespace BSResource {
    template <> class EntryDB<BSModelDB::DBTraits> {
    public:
        uint8_t unk000[0x88700];
        EntryQueue<ModelEntry> aQueues[512];
        uint32_t uiQueueIndex;
    };
}

extern "C" BSResource::EntryDB<BSModelDB::DBTraits>* DAT_1458cd0a0;

namespace BSResource {
    template <class T, class DB> class RHandleType {
    public:
        T* pEntry;
        ~RHandleType() {
            T* e = pEntry;
            if (e) {
                DB* pDB = DAT_1458cd0a0;
                if (EntryDBBaseUtil::ReleaseEntryAction((EntryBase*)e)) {
                    // The ring slot before the current one; kept as add/and like the shipped code.
                    const uint64_t& ruiPrev = pDB->uiQueueIndex + 511;
                    pDB->aQueues[ruiPrev & 511].Push(e);
                }
            }
        }
    };
}

class BSMagicShaderParticles {
public:
    ~BSMagicShaderParticles();
    void Remove();

    BSResource::RHandleType<ModelEntry, BSResource::EntryDB<BSModelDB::DBTraits> > spProtoSystem;
    NiPointer<NiNode> spParticlesRoot;
    bool bHasData;
    bool bAttached;
    bool bStopped;
    bool bUseSizeAdjustments;
    void* pFilter;
};

// src: PC_PDB_2019 0x1401cc5b0
BSMagicShaderParticles::~BSMagicShaderParticles() {
    if (bAttached)
        Remove();
    spParticlesRoot = 0;
}
}   // namespace f4m_1401cc5b0

// @f4 0x1401cd530
// NiExtraDataContainer::GetOrCreate<<lambda_13df97d2808a438f42315f1cb1588cd9> >   niextradata.h:166
namespace f4m_1401cd540 {
class BSReadWriteLock
{
public:
    void LockForWrite();
    void UnlockWrite();

    uint32_t threadID;      // 00
    volatile int32_t lockCount; // 04
};

void BSReadWriteLock_LockForWrite(BSReadWriteLock* lock);

struct BSAutoWriteLock
{
    BSReadWriteLock* lock;

    explicit BSAutoWriteLock(BSReadWriteLock* a_lock) : lock(a_lock) { BSReadWriteLock_LockForWrite(lock); }
    ~BSAutoWriteLock()
    {
        if (lock) {
            lock->UnlockWrite();
        }
    }
};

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

struct Entry_1401cd540;
void* BSXFlags_ctor(void* memory);

struct Map_1401cd540
{
    Entry_1401cd540** entries;  // 00
    uint64_t capacity;          // 08
    uint32_t size;              // 10
    uint32_t flags;             // 14
    BSReadWriteLock lock;       // 18

    Entry_1401cd540* NiExtraDataContainer_GetOrCreate(const void* key);
};

int NiExtraDataContainer_FindIndex(Map_1401cd540* map, const void* key);
void BSTArray_Add(Map_1401cd540* map, Entry_1401cd540* entry);
void NiExtraDataContainer_CheckLargeSize(Map_1401cd540* map);

Entry_1401cd540* Map_1401cd540::NiExtraDataContainer_GetOrCreate(const void* key)
{
    BSAutoWriteLock locker(&lock);
    Entry_1401cd540* result;
    int index = NiExtraDataContainer_FindIndex(this, key);
    if (index >= 0) {
        result = entries[(uint32_t)index];
    } else {
        void* memory = GetMemoryManager().Allocate(0x20, 0, false);
        result = memory ? (Entry_1401cd540*)BSXFlags_ctor(memory) : 0;
        if (result) {
            BSTArray_Add(this, result);
            NiExtraDataContainer_CheckLargeSize(this);
        }
    }
    return result;
}
}   // namespace f4m_1401cd540

// @f4 0x1401cdcf0
// NiExtraDataContainer::`scalar deleting destructor'
namespace f4m_1401cdd00 {
class MemoryManager {
protected:
    static void UpdateInitState(char* mem, uint32_t* state);
public:
    void Deallocate(void* ptr, bool aligned);
};

extern "C" char DAT_1438cc980[];
extern "C" uint32_t DAT_1438cce00;

class MemoryManagerHelper : public MemoryManager {
public:
    static __forceinline MemoryManager* Get() {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
};

class BSReadWriteLock {
public:
    void LockForWrite();
    void UnlockWrite();
};

struct BSAutoWriteLock {
    BSReadWriteLock* lk;
    BSAutoWriteLock(BSReadWriteLock* l) : lk(l) { lk->LockForWrite(); }
    ~BSAutoWriteLock() {
        if (lk) lk->UnlockWrite();
    }
};

class NiExtraData;

template <class T>
class NiPointer {
public:
    T* ptr;
};

template <class T, class Alloc = BSTArrayHeapAllocator>
class BSTArray : public Alloc, public BSTArrayBase {
public:
    ~BSTArray();
};

struct ExtraDataHolder {
    BSTArray<NiPointer<NiExtraData>, BSTArrayHeapAllocator> items;
    BSReadWriteLock lock;

    ~ExtraDataHolder() {
        BSAutoWriteLock guard(&lock);
    }
};

ExtraDataHolder* NiExtraDataContainer_scalar_deleting_destructor(ExtraDataHolder* self, uint32_t flags) {
    self->~ExtraDataHolder();
    if (flags & 1) {
        MemoryManagerHelper::Get()->Deallocate(self, false);
    }
    return self;
}
}   // namespace f4m_1401cdd00
