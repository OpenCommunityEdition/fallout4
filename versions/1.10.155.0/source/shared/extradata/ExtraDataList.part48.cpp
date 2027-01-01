#include "f4_common.h"
#include "BSSpinLock.h"
#include "Setting.h"
#include <intrin.h>

// @f4 0x140097ec0
// ExtraDataList::SetForcedLandingMarker   extradatalist.cpp:15881
namespace f4m_140097ec0 {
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
    kExtraData_ForcedLandingMarker = 0xa4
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
class ExtraForcedLandingMarker : public BSExtraData {
public:
    explicit ExtraForcedLandingMarker(ObjectRefHandle ahRef) : BSExtraData(kExtraData_ForcedLandingMarker), hMarker(ahRef) {}
    virtual ~ExtraForcedLandingMarker();

    void SetMarker(ObjectRefHandle ahRef) { hMarker.uiHandle = ahRef.uiHandle; }

    ObjectRefHandle hMarker;
};

// ExtraDataList::GetByType (bound in the shared symbol map)
BSExtraData* ExtraDataList_GetExtraData(class ExtraDataList* apList, uint8_t aeType);

// src: PC_PDB_2019 (class and member names)
class ExtraDataList {
public:
    BSExtraData* AddExtra(BSExtraData* apExtra);
    bool RemoveExtra(uint8_t aeType);
    void SetForcedLandingMarker(ObjectRefHandle ahRef);
};

// src: PC_PDB_2019 0x140097ec0
void ExtraDataList::SetForcedLandingMarker(ObjectRefHandle ahRef)
{
    ScopedMemoryContext context(94);
    if (ahRef == BSUntypedPointerHandle_hNull) {
        RemoveExtra(kExtraData_ForcedLandingMarker);
    } else {
        ExtraForcedLandingMarker* pExtra =
            static_cast<ExtraForcedLandingMarker*>(ExtraDataList_GetExtraData(this, kExtraData_ForcedLandingMarker));
        if (!pExtra) {
            BSExtraData* pNew = new ExtraForcedLandingMarker(ahRef);
            AddExtra(pNew);
        } else {
            pExtra->SetMarker(ahRef);
        }
    }
}
}   // namespace f4m_140097ec0
