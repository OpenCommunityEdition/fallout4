#include "f4_common.h"
#include <intrin.h>
#include "NiPoint3.h"
#include <new>

// @f4 0x14009aac0
// ExtraDataList::SetMaterialSwap   extradatalist.cpp:17075
namespace f4m_14009aac0 {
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

enum EXTRA_DATA_TYPE {
    kExtraData_MaterialSwap = 0xB9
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

class BGSMaterialSwap;

// src: PC_PDB_2019 (class name).  Reasoned layout.
class ExtraMaterialSwap : public BSExtraData {
public:
    ExtraMaterialSwap() : BSExtraData(kExtraData_MaterialSwap), pSwap(nullptr) {}
    virtual ~ExtraMaterialSwap();

    BGSMaterialSwap* pSwap;  // 18
};

// ExtraDataList::GetByType (bound in the shared symbol map)
BSExtraData* ExtraDataList_GetExtraData(class ExtraDataList* apList, uint8_t aeType);

// src: PC_PDB_2019 (class and member names)
class ExtraDataList {
public:
    BSExtraData* AddExtra(BSExtraData* apExtra);
    bool RemoveExtra(uint8_t aeType);
    void SetMaterialSwap(BGSMaterialSwap* apSwap);
};

// src: PC_PDB_2019 0x14009aac0
void ExtraDataList::SetMaterialSwap(BGSMaterialSwap* apSwap)
{
    if (apSwap) {
        ExtraMaterialSwap* pExtra = static_cast<ExtraMaterialSwap*>(ExtraDataList_GetExtraData(this, kExtraData_MaterialSwap));
        if (!pExtra) {
            pExtra = new ExtraMaterialSwap();
            AddExtra(pExtra);
        }
        pExtra->pSwap = apSwap;
    } else {
        RemoveExtra(kExtraData_MaterialSwap);
    }
}
}   // namespace f4m_14009aac0
