#include "f4_common.h"
#include "Setting.h"
#include "NiRefObject.h"
#include <new>
#include "BSSpinLock.h"
#include "BSSimpleList.h"

// @f4 0x140091840
// ExtraDataList::RemoveRoomLinkedRoomRef   extradatalist.cpp:10474
namespace f4m_140091840 {
// Files this thread's allocations under a memory context until the end of the scope.
class ScopedMemoryContext {
public:
    explicit ScopedMemoryContext(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~ScopedMemoryContext() { etMemContextS = uiPrevious; }

private:
    uint32_t uiPrevious;
};

extern char DAT_1438cc980[];          // MemoryManager singleton storage
extern unsigned int DAT_1438cce00;    // MemoryManager init fence (2 = initialised)

// src: PC_PDB_2019 (class and member names)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void* Allocate(size_t size, unsigned int alignment, bool alignedBlock);
    void Deallocate(void* pBlock, bool alignedBlock);
    class ScrapHeap* GetThreadScrapHeap();

    // Temporary scrap-heap allocation released when it goes out of scope.
    class AutoScrapBuffer {
    public:
        AutoScrapBuffer(size_t size, size_t alignment);
        ~AutoScrapBuffer();

        void* pData;
    };

protected:
    static void UpdateInitState(char* buffer, unsigned int* initFence);
};

// src: PC_PDB_2019 (class name)
class BSExtraData {
public:
    BSExtraData() : pNext(nullptr) {}
    virtual ~BSExtraData();

    static void* operator new(size_t stSize) { return MemoryManager::GetSingleton().Allocate(stSize, 0, false); }
    static void operator delete(void* pvMem);

    BSExtraData* pNext;
    uint16_t usFlags;
    uint8_t ucType;
};

// ExtraDataList::GetByType (bound in the shared symbol map)
BSExtraData* ExtraDataList_GetExtraData(class ExtraDataList* apList, uint8_t aeType);

// src: PC_PDB_2019 (class and member names)
class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();
    void LockForWrite();
    void UnlockWrite();

    uint32_t uiWriterThread;
    volatile uint32_t uiLock;
};

// Read-locking policy for BSAutoLock.  src: PC_PDB_2019 (BSAutoReadLockPolicy)
template <class T>
struct BSAutoReadLockPolicy {
    static void Lock(T& lock) { lock.LockForRead(); }
    static void Unlock(T& lock) { lock.UnlockRead(); }
};

// Write-locking policy for BSAutoLock.  src: PC_PDB_2019 (BSAutoWriteLockPolicy)
template <class T>
struct BSAutoWriteLockPolicy {
    static void Lock(T& lock) { lock.LockForWrite(); }
    static void Unlock(T& lock) { lock.UnlockWrite(); }
};

enum EXTRA_DATA_TYPE {
    kExtraData_RoomRefData = 0x77
};

// A handle to a reference (BSPointerHandle<TESObjectREFR>).  src: PC_PDB_2019 (class name)
class ObjectRefHandle {
public:
    ObjectRefHandle() {}
    ObjectRefHandle(const ObjectRefHandle& arHandle) : uiHandle(arHandle.uiHandle) {}

    uint32_t uiHandle;
};

typedef BSSimpleList<ObjectRefHandle> RefHandleList;
typedef void (*RefHandleListFunc)(RefHandleList* apNode, void* apArg);

// BSSimpleList<BSPointerHandle<TESObjectREFR>>::Remove (bound in the shared symbol map)
void BSSimpleList_Remove(RefHandleList* apList, const ObjectRefHandle& arItem, RefHandleListFunc apFunc, void* apArg);

// src: PC_PDB_2019 (class and field names)
struct RoomRefData {
    RefHandleList PortalList;
    RefHandleList RoomList;
};

// src: PC_PDB_2019 (class name).  Reasoned field.
class ExtraRoomRefData : public BSExtraData {
public:
    RoomRefData* pData;
};

// src: PC_PDB_2019 (class and member names)
class BaseExtraList {
public:
    BSExtraData* UnlinkExtra(uint8_t aeType);

    BSExtraData* pHead;
    BSExtraData** ppTail;
    uint8_t* pPresenceBits;
};

// src: PC_PDB_2019 (class and member names)
class ExtraDataList {
public:
    void RemoveRoomLinkedRoomRef(ObjectRefHandle ahRef);

    uint64_t uiRefCount;
    BaseExtraList ExtraData;
    BSReadWriteLock ExtraRWLock;
};

// src: PC_PDB_2019 0x140091840
void ExtraDataList::RemoveRoomLinkedRoomRef(ObjectRefHandle ahRef)
{
    ScopedMemoryContext context(94);
    ExtraRoomRefData* pExtra = static_cast<ExtraRoomRefData*>(ExtraDataList_GetExtraData(this, kExtraData_RoomRefData));
    if (pExtra) {
        RoomRefData* pData = pExtra->pData;
        if (pData) {
            RefHandleList& kRooms = pData->RoomList;
            BSSimpleList_Remove(&kRooms, ahRef, nullptr, nullptr);
            if (!kRooms.m_pkNext && !kRooms.m_item.uiHandle) {
                BSAutoLock<BSReadWriteLock, BSAutoWriteLockPolicy> kLock(ExtraRWLock);
                BSExtraData* pRemoved = ExtraData.UnlinkExtra(pExtra->ucType);
                if (pRemoved) {
                    delete pRemoved;
                }
            }
        }
    }
}
}   // namespace f4m_140091840
