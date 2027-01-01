#include "f4_common.h"
#include "NiPoint3.h"
#include <new>
#include "BSTArray.h"
#include <cstdint>
#include <float.h>
#include <stdint.h>
#include <memory>
#include "BSSpinLock.h"
#include <string.h>
#include "havok_base.h"

// @f4 0x14256be90
// BSPlatform::BSBNetAccountInfo::Clear   bsbnetaccountinfo.cpp:72
namespace f4m_14256bea0 {
// src: PC_PDB_2019 0x14256bea0
// void BSPlatform::BSBNetAccountInfo::Clear() (BSPlatform/BSBNetAccountInfo.cpp): empties the account details.

extern const char DAT_142c4bb83[];   // ""

// src: PC_PDB_2019 (DynamicMemoryManagementPol<T,N>)
template <class T, int N>
class DynamicMemoryManagementPol
{
};

// src: PC_PDB_2019 (BSStringT<char,-1,DynamicMemoryManagementPol>)
template <class T, int N, template <class, int> class Pol>
class BSStringT : public Pol<T, N>
{
public:
    bool Set(const T* string, uint64_t maxLength = 0);

    T* pString;         // 00
    uint16_t sLen;      // 08
    uint16_t sMaxLen;   // 0a
};

// The heap array of accepted legal documents (BSTArray<int, BSTArrayHeapAllocator>).
struct IntArray14256bea0 : BSTArrayHeapAllocator, BSTArrayBase
{
    void Clear(bool abFreeMemory)
    {
        if (data) {
            if (abFreeMemory)
                Deallocate();
            size = 0;
        }
    }
};

namespace BSPlatform {

// src: PC_PDB_2019 (BSPlatform::BSBNetAccountInfo)
class BSBNetAccountInfo
{
public:
    void Clear();

    BSStringT<char, -1, DynamicMemoryManagementPol> sEmailAddress;   // 00
    BSStringT<char, -1, DynamicMemoryManagementPol> sUsername;       // 10
    bool bNewsOptIn;                                                 // 20
    bool bCoppaCompliant;                                            // 21
    IntArray14256bea0 AcceptedLegalDocuments;                        // 28
};

void BSBNetAccountInfo::Clear()
{
    sEmailAddress.Set(DAT_142c4bb83);
    sUsername.Set(DAT_142c4bb83);
    bNewsOptIn = false;
    bCoppaCompliant = false;
    AcceptedLegalDocuments.Clear(true);
}

}   // namespace BSPlatform
}   // namespace f4m_14256bea0

// @f4 0x14256bef0
// BSPlatform::BSBNetAccountInfo::ValidForQuickCreate   bsbnetaccountinfo.cpp:87
namespace f4m_14256bf00 {
// Answers whether the 16-bit count at offset 0x8 is non-zero and the flag at offset 0x21 is set.
bool BSPlatform_BSBNetAccountInfo_ValidForQuickCreate(const char* object)
{
    return *reinterpret_cast<const unsigned short*>(object + 0x8) != 0 && object[0x21] != 0;
}
}   // namespace f4m_14256bf00
