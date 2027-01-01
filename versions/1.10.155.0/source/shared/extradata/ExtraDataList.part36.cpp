#include "f4_common.h"
#include "BSTArray.h"
#include "BSSimpleList.h"
#include "BSSpinLock.h"
#include "Setting.h"

// @f4 0x140089dc0
// ExtraDataList::SetDisplayNameFromInstanceData   extradatalist.cpp:17469
namespace f4m_140089dc0 {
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
    kExtraData_TextDisplayData = 0x99
};

extern const char DAT_142c4bb83[];  // ""

// src: PC_PDB_2019 (class name)
class DynamicMemoryManagementPol {
};

// src: PC_PDB_2019 (class name)
template <class T, int MAX, class Policy>
class BSStringT {
public:
    BSStringT() : pString(nullptr), sLen(0), sMax(0) {}
    ~BSStringT()
    {
        T* pData = pString;
        if (pData) {
            MemoryManager::GetSingleton().Deallocate(pData, false);
        }
    }

    const T* c_str() const { return pString ? pString : DAT_142c4bb83; }

    T* pString;            // 00
    unsigned short sLen;   // 08
    unsigned short sMax;   // 0A
};

typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;

// src: PC_PDB_2019 (class name)
class BSExtraData {
public:
    virtual ~BSExtraData();

    static void* operator new(size_t stSize) { return MemoryManager::GetSingleton().Allocate(stSize, 0, false); }
    static void operator delete(void* pvMem);

    BSExtraData* pNext;  // 08
    uint16_t usFlags;    // 10
    uint8_t ucType;      // 12
};

// src: PC_PDB_2019 (class name).  Reasoned fields.
class ExtraTextDisplayData : public BSExtraData {
public:
    ExtraTextDisplayData();
    virtual ~ExtraTextDisplayData();

    // A name set by the player or a quest wins over a generated one.
    bool HasCustomName() const { return (usFlags & 1) || pDisplayName || pOwnerQuest; }

    char pad18[0x20 - 0x18];
    const char* pDisplayName;  // 20
    void* pOwnerQuest;         // 28
    char pad30[0x48 - 0x30];
};

// ExtraTextDisplayData::SetCustomName (InitializeTextIfEmpty in the symbol map)
void ExtraTextDisplayData_SetCustomName(ExtraTextDisplayData* apExtra, const char* apName);

class TESBoundObject;
class TBO_InstanceData;

// src: PC_PDB_2019 (class name)
template <class T>
struct BSTSmartPointerIntrusiveRefCount {
};

// src: PC_PDB_2019 (class name)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer {
public:
    T* get() const { return pPtr; }

    T* pPtr;
};

// src: PC_PDB_2019 (class name)
class BGSObjectInstanceExtra {
public:
    bool GenerateName(const TESBoundObject& arObject, TBO_InstanceData* apData, BSString& arName);
};

// ExtraDataList::GetByType
BSExtraData* ExtraDataList_GetExtraData(class ExtraDataList* apList, uint8_t aeType);

// src: PC_PDB_2019 (class and member names)
class ExtraDataList {
public:
    BSExtraData* AddExtra(BSExtraData* apExtra);
    bool RemoveExtra(uint8_t aeType);
    void SetDisplayNameFromInstanceData(BGSObjectInstanceExtra* pinstextra, TESBoundObject* apObject,
                                        const BSTSmartPointer<TBO_InstanceData, BSTSmartPointerIntrusiveRefCount>& spdata);
};

// src: PC_PDB_2019 0x140089dc0
void ExtraDataList::SetDisplayNameFromInstanceData(
    BGSObjectInstanceExtra* pinstextra, TESBoundObject* apObject,
    const BSTSmartPointer<TBO_InstanceData, BSTSmartPointerIntrusiveRefCount>& spdata)
{
    ExtraTextDisplayData* pExtra =
        static_cast<ExtraTextDisplayData*>(ExtraDataList_GetExtraData(this, kExtraData_TextDisplayData));
    if (pExtra && pExtra->HasCustomName()) {
        return;
    }

    BSString kName;
    if (pinstextra->GenerateName(*apObject, spdata.get(), kName)) {
        if (!pExtra) {
            pExtra = new ExtraTextDisplayData();
            AddExtra(pExtra);
        }
        ExtraTextDisplayData_SetCustomName(pExtra, kName.c_str());
    } else {
        RemoveExtra(kExtraData_TextDisplayData);
    }
}
}   // namespace f4m_140089dc0
