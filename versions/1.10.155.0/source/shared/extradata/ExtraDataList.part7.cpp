#include "f4_common.h"
#include "Setting.h"
#include "NiRefObject.h"
#include <new>
#include "BSSpinLock.h"
#include "BSSimpleList.h"

// @f4 0x140091220
// ExtraDataList::SetOcclusionPlaneLinkedRefData   extradatalist.cpp:10144
namespace f4m_140091220 {
extern char DAT_1438cc980[];          // MemoryManager cbuffer
extern unsigned int DAT_1438cce00;    // MemoryManager uiinitFence

// src: PC_PDB_2019 (member names)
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

protected:
    static void UpdateInitState(char* buffer, unsigned int* initFence);
};

// Files this thread's allocations under a memory context until the end of the scope.
class ScopedMemoryContext {
public:
    explicit ScopedMemoryContext(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~ScopedMemoryContext() { etMemContextS = uiPrevious; }

private:
    uint32_t uiPrevious;
};

enum EXTRA_DATA_TYPE {
    kExtraData_OcclusionPlaneRefData = 0x72
};

class OcclusionPlaneLinkedRefData;

// src: PC_PDB_2019 (class name)
class BSExtraData {
public:
    explicit BSExtraData(uint8_t aeType) : pNext(nullptr), usFlags(0), ucType(aeType) {}
    virtual ~BSExtraData();

    static void* operator new(size_t stSize) { return MemoryManager::GetSingleton().Allocate(stSize, 0, false); }
    static void operator delete(void* pvMem);

    BSExtraData* pNext;
    uint16_t usFlags;
    uint8_t ucType;
};

// src: PC_PDB_2019 (class and member names).  Reasoned field.
class ExtraOcclusionPlaneRefData : public BSExtraData {
public:
    ExtraOcclusionPlaneRefData() : BSExtraData(kExtraData_OcclusionPlaneRefData) {}
    virtual ~ExtraOcclusionPlaneRefData();

    void Clear();

    OcclusionPlaneLinkedRefData* pData;
};

// ExtraDataList::GetByType (bound in the shared symbol map)
BSExtraData* ExtraDataList_GetExtraData(class ExtraDataList* apList, uint8_t aeType);

// src: PC_PDB_2019 (class and member names)
class ExtraDataList {
public:
    BSExtraData* AddExtra(BSExtraData* apExtra);
    bool RemoveExtra(uint8_t aeType);
    void SetOcclusionPlaneLinkedRefData(OcclusionPlaneLinkedRefData* apData);
};

// src: PC_PDB_2019 0x140091220
void ExtraDataList::SetOcclusionPlaneLinkedRefData(OcclusionPlaneLinkedRefData* apData)
{
    ScopedMemoryContext context(94);
    if (apData) {
        ExtraOcclusionPlaneRefData* pExtra = static_cast<ExtraOcclusionPlaneRefData*>(ExtraDataList_GetExtraData(this, kExtraData_OcclusionPlaneRefData));
        if (pExtra) {
            pExtra->Clear();
        } else {
            pExtra = new ExtraOcclusionPlaneRefData();
            AddExtra(pExtra);
        }
        pExtra->pData = apData;
    } else {
        RemoveExtra(kExtraData_OcclusionPlaneRefData);
    }
}
}   // namespace f4m_140091220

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

// @f4 0x140091c30
// ExtraDataList::SetRoomImageSpace   extradatalist.cpp:10253
namespace f4m_140091c30 {
extern char DAT_1438cc980[];          // MemoryManager cbuffer
extern unsigned int DAT_1438cce00;    // MemoryManager uiinitFence

// src: PC_PDB_2019 (member names)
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

protected:
    static void UpdateInitState(char* buffer, unsigned int* initFence);
};

// Files this thread's allocations under a memory context until the end of the scope.
class ScopedMemoryContext {
public:
    explicit ScopedMemoryContext(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~ScopedMemoryContext() { etMemContextS = uiPrevious; }

private:
    uint32_t uiPrevious;
};

enum EXTRA_DATA_TYPE {
    kExtraData_RoomRefData = 0x77
};

class TESImageSpace;
class BGSLightingTemplate;

// A room marker's data: linked rooms, flags and the room's image space.  Reasoned layout.
struct RoomRefData {
    RoomRefData() :
        uiUnk00(0), pUnk08(nullptr), uiUnk10(0), pUnk18(nullptr), bUnk20(false), pUnk28(nullptr), pImageSpace(nullptr)
    {
    }

    static void* operator new(size_t stSize) { return MemoryManager::GetSingleton().Allocate(stSize, 0, false); }
    static void operator delete(void* pvMem) { MemoryManager::GetSingleton().Deallocate(pvMem, false); }

    uint32_t uiUnk00;
    void* pUnk08;
    uint32_t uiUnk10;
    void* pUnk18;
    bool bUnk20;
    void* pUnk28;
    TESImageSpace* pImageSpace;
};

// src: PC_PDB_2019 (class name)
class BSExtraData {
public:
    virtual ~BSExtraData();

    static void* operator new(size_t stSize) { return MemoryManager::GetSingleton().Allocate(stSize, 0, false); }
    static void operator delete(void* pvMem);

    BSExtraData* pNext;
    uint16_t usFlags;
    uint8_t ucType;
};

// src: PC_PDB_2019 (class name and constructor).  Reasoned field.
class ExtraRoomRefData : public BSExtraData {
public:
    ExtraRoomRefData();
    virtual ~ExtraRoomRefData();

    RoomRefData* pData;
};

// ExtraDataList::GetByType (bound in the shared symbol map)
BSExtraData* ExtraDataList_GetExtraData(class ExtraDataList* apList, uint8_t aeType);

// src: PC_PDB_2019 (class and member names)
class ExtraDataList {
public:
    BSExtraData* AddExtra(BSExtraData* apExtra);
    void SetRoomImageSpace(TESImageSpace* apImageSpace);
};

// src: PC_PDB_2019 0x140091c30
void ExtraDataList::SetRoomImageSpace(TESImageSpace* apImageSpace)
{
    ScopedMemoryContext context(94);
    if (apImageSpace) {
        ExtraRoomRefData* pExtra = static_cast<ExtraRoomRefData*>(ExtraDataList_GetExtraData(this, kExtraData_RoomRefData));
        if (!pExtra) {
            pExtra = new ExtraRoomRefData();
            pExtra->pData = new RoomRefData();
            AddExtra(pExtra);
        }
        pExtra->pData->pImageSpace = apImageSpace;
    }
}
}   // namespace f4m_140091c30

// @f4 0x140091ee0
// ExtraDataList::SetRoomLinkedRefData   extradatalist.cpp:10224
namespace f4m_140091ee0 {
extern char DAT_1438cc980[];          // MemoryManager cbuffer
extern unsigned int DAT_1438cce00;    // MemoryManager uiinitFence

// src: PC_PDB_2019 (member names)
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

protected:
    static void UpdateInitState(char* buffer, unsigned int* initFence);
};

// Files this thread's allocations under a memory context until the end of the scope.
class ScopedMemoryContext {
public:
    explicit ScopedMemoryContext(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~ScopedMemoryContext() { etMemContextS = uiPrevious; }

private:
    uint32_t uiPrevious;
};

enum EXTRA_DATA_TYPE {
    kExtraData_RoomRefData = 0x77
};

class RoomRefData;

// src: PC_PDB_2019 (class name)
class BSExtraData {
public:
    virtual ~BSExtraData();

    static void* operator new(size_t stSize) { return MemoryManager::GetSingleton().Allocate(stSize, 0, false); }
    static void operator delete(void* pvMem);

    BSExtraData* pNext;
    uint16_t usFlags;
    uint8_t ucType;
};

// src: PC_PDB_2019 (class and member names).  Reasoned field.
class ExtraRoomRefData : public BSExtraData {
public:
    ExtraRoomRefData();
    virtual ~ExtraRoomRefData();

    void Clear();

    RoomRefData* pData;
};

// ExtraDataList::GetByType (bound in the shared symbol map)
BSExtraData* ExtraDataList_GetExtraData(class ExtraDataList* apList, uint8_t aeType);

// src: PC_PDB_2019 (class and member names)
class ExtraDataList {
public:
    BSExtraData* AddExtra(BSExtraData* apExtra);
    bool RemoveExtra(uint8_t aeType);
    void SetRoomLinkedRefData(RoomRefData* apData);
};

// src: PC_PDB_2019 0x140091ee0
void ExtraDataList::SetRoomLinkedRefData(RoomRefData* apData)
{
    ScopedMemoryContext context(94);
    if (apData) {
        ExtraRoomRefData* pExtra = static_cast<ExtraRoomRefData*>(ExtraDataList_GetExtraData(this, kExtraData_RoomRefData));
        if (pExtra) {
            pExtra->Clear();
        } else {
            pExtra = new ExtraRoomRefData();
            AddExtra(pExtra);
        }
        pExtra->pData = apData;
    } else {
        RemoveExtra(kExtraData_RoomRefData);
    }
}
}   // namespace f4m_140091ee0
