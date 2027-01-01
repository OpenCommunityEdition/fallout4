#include "f4_common.h"
#include "BSSpinLock.h"
#include "Setting.h"
#include <intrin.h>

// @f4 0x140097c70
// ExtraDataList::SetUniqueID   extradatalist.cpp:16017
namespace f4m_140097c70 {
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
    kExtraData_UniqueID = 0x9F
};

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

// ExtraDataList::GetByType (bound in the shared symbol map)
BSExtraData* ExtraDataList_GetExtraData(class ExtraDataList* apList, uint8_t aeType);

// src: PC_PDB_2019 (class name).  Reasoned layout.
class ExtraUniqueID : public BSExtraData {
public:
    ExtraUniqueID() : BSExtraData(kExtraData_UniqueID), usID(0), uiOwnerFormID(0) {}
    virtual ~ExtraUniqueID();

    uint16_t usID;           // 18
    uint32_t uiOwnerFormID;  // 1C
};

// src: PC_PDB_2019 (class and member names)
class ExtraDataList {
public:
    BSExtraData* AddExtra(BSExtraData* apExtra);
    bool RemoveExtra(uint8_t aeType);
    void SetUniqueID(uint16_t ausID, uint32_t auiOwnerFormID);
};

// src: PC_PDB_2019 0x140097c70
void ExtraDataList::SetUniqueID(uint16_t ausID, uint32_t auiOwnerFormID)
{
    ScopedMemoryContext context(94);
    if (ausID == 0 && auiOwnerFormID == 0) {
        RemoveExtra(kExtraData_UniqueID);
    } else {
        ExtraUniqueID* pExtra = static_cast<ExtraUniqueID*>(ExtraDataList_GetExtraData(this, kExtraData_UniqueID));
        if (!pExtra) {
            pExtra = new ExtraUniqueID();
            AddExtra(pExtra);
        }
        pExtra->usID = ausID;
        pExtra->uiOwnerFormID = auiOwnerFormID;
    }
}
}   // namespace f4m_140097c70

// @f4 0x140097d80
// ExtraDataList::SetHorse   extradatalist.cpp:15850
namespace f4m_140097d80 {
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
    kExtraData_HeadingTarget = 0x45,
    kExtraData_Horse = 0x7b
};


// src: PC_PDB_2019 (class name).  The reference count's low 10 bits count references.
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    volatile long m_uiRefCount;
};

// src: PC_PDB_2019 (class name).  Reasoned layout.
class TESObjectREFR {
public:
    virtual ~TESObjectREFR();

    uint8_t unk08[0x20 - 0x08];
    BSHandleRefObject kHandleRef;

    void DecRefCount() { kHandleRef.DecRefCount(); }
};

// A handle to a reference (BSPointerHandle<TESObjectREFR>).  src: PC_PDB_2019 (class name)
class ObjectRefHandle {
public:
    ObjectRefHandle(const ObjectRefHandle& arHandle) : uiHandle(arHandle.uiHandle) {}

    bool operator==(unsigned int auiHandle) const { return uiHandle == auiHandle; }

    uint32_t uiHandle;
};

extern unsigned int BSUntypedPointerHandle_hNull;  // the null reference handle value

// src: PC_PDB_2019 (class name)
class BSExtraData {
public:
    BSExtraData() : pNext(nullptr) {}
    explicit BSExtraData(uint8_t aeType) : pNext(nullptr), usFlags(0), ucType(aeType) {}
    virtual ~BSExtraData();

    static void* operator new(size_t stSize) { return MemoryManager::GetSingleton().Allocate(stSize, 0, false); }
    static void operator delete(void* pvMem);

    BSExtraData* pNext;
    uint16_t usFlags;
    uint8_t ucType;
};

// src: PC_PDB_2019 (class name).  Reasoned layout.
class ExtraHorse : public BSExtraData {
public:
    explicit ExtraHorse(ObjectRefHandle ahRef) : BSExtraData(kExtraData_Horse), hHorse(ahRef) {}
    virtual ~ExtraHorse();

    void SetHorseRef(ObjectRefHandle ahRef) { hHorse.uiHandle = ahRef.uiHandle; }

    ObjectRefHandle hHorse;
};

// ExtraDataList::GetByType (bound in the shared symbol map)
BSExtraData* ExtraDataList_GetExtraData(class ExtraDataList* apList, uint8_t aeType);

// src: PC_PDB_2019 (class and member names)
class ExtraDataList {
public:
    BSExtraData* AddExtra(BSExtraData* apExtra);
    bool RemoveExtra(uint8_t aeType);
    void SetHorse(ObjectRefHandle ahRef);
};

// src: PC_PDB_2019 0x140097d80
void ExtraDataList::SetHorse(ObjectRefHandle ahRef)
{
    ScopedMemoryContext context(94);
    if (ahRef == BSUntypedPointerHandle_hNull) {
        RemoveExtra(kExtraData_Horse);
    } else {
        ExtraHorse* pExtra =
            static_cast<ExtraHorse*>(ExtraDataList_GetExtraData(this, kExtraData_Horse));
        if (!pExtra) {
            BSExtraData* pNew = new ExtraHorse(ahRef);
            AddExtra(pNew);
        } else {
            pExtra->SetHorseRef(ahRef);
        }
    }
}
}   // namespace f4m_140097d80
