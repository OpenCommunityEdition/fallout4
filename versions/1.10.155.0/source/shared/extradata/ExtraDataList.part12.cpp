#include "f4_common.h"
#include "BSSimpleList.h"
#include <intrin.h>
#include <type_traits>
#include "BSTArray.h"
#include "MemoryManager.h"
#include <stdint.h>

// @f4 0x14008d590
// ExtraDataList::HasLocationRefType   extradatalist.cpp:9086
namespace f4m_14008d590 {
// src: PC_PDB_2019 (class name)
class BSExtraData {
public:
    virtual ~BSExtraData();

    BSExtraData* pNext;
    uint16_t usFlags;
    uint8_t ucType;
};

// ExtraDataList::GetByType (bound in the shared symbol map)
const BSExtraData* ExtraDataList_GetExtraData(const class ExtraDataList* apList, uint8_t aeType);

class BGSLocationRefType;

// The engine's array as these extras hold it: data, capacity, size.  src: PC_PDB_2019 (class name)
template <class T>
struct ExtraArray : public BSTArrayHeapAllocator, public BSTArrayBase {
    // The index of the first element whose key is akKey, or -1.
    template <class K>
    int Find(const K& akKey) const
    {
        int iIndex = -1;
        for (uint32_t i = 0; i < size && iIndex == -1; ++i) {
            const bool cond326 = static_cast<const T*>(data)[i] == akKey;
            if (cond326) {
                iIndex = static_cast<int>(i);
            }
        }
        return iIndex;
    }

};

// src: PC_PDB_2019 (class name).  Reasoned field.
class ExtraLocationRefType : public BSExtraData {
public:
    ExtraArray<const BGSLocationRefType*> kTypes;
};

enum EXTRA_DATA_TYPE {
    kExtraData_LocationRefType = 0x8b
};

// src: PC_PDB_2019 (class and member names)
class ExtraDataList {
public:
    bool HasLocationRefType(const BGSLocationRefType* apType) const;
};

// src: PC_PDB_2019 0x14008d590
bool ExtraDataList::HasLocationRefType(const BGSLocationRefType* apType) const
{
    const ExtraLocationRefType* pExtra = static_cast<const ExtraLocationRefType*>(ExtraDataList_GetExtraData(this, kExtraData_LocationRefType));
    if (pExtra) {
        if (apType) {
            const int iIndex = pExtra->kTypes.Find(apType);
            const bool bResult = iIndex != -1;
            return bResult;
        }
        return true;
    }
    return false;
}
}   // namespace f4m_14008d590
