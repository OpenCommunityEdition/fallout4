#include "f4_common.h"
#include <new>

// @f4 0x1427acd70
// BSScript::Internal::ScriptFunction::GetVarNameForStackIndex   bsscriptinternalscriptfunction.cpp:237
namespace f4m_1427acd80 {
extern "C" int __cdecl atexit(void (__cdecl* func)(void));

class BSFixedString
{
public:
    BSFixedString();
    BSFixedString(const char* pString);
    BSFixedString& operator=(const BSFixedString& rhs);
    void* pData;
};

namespace BSScript {

struct VDescEntry_
{
    BSFixedString kName;
    uint64_t kType;
};

}

extern "C" uint32_t DAT_14671e6f8;
extern "C" BSScript::VDescEntry_ DAT_14671e6e8;
extern "C" void __cdecl QEmpty_2_destroy_instance(void);
extern "C" uint32_t DAT_1458d4178;
extern "C" BSFixedString DAT_1458d4170;
extern "C" const char DAT_142c4bb83[];
extern "C" void __cdecl QEmptyString_2_destroy_empty(void);

namespace BSScript {

class IFunction
{
public:
    virtual ~IFunction();
    volatile long uiRefCount;
};

namespace Internal {

class ScriptFunction : public IFunction
{
public:
    virtual bool GetVarNameForStackIndex(unsigned int auiIndex, BSFixedString& asName) const;
    BSFixedString sName;
    BSFixedString sObjName;
    BSFixedString sStateName;
    uint64_t kRetType;
    struct VDescTable_
    {
        const VDescEntry_& GetEntry(unsigned int idx) const;
        VDescEntry_* pEntries;
        uint16_t uiParamCount;
        uint16_t uiTotalEntries;
    } kDescTable;
};

inline const VDescEntry_& ScriptFunction::VDescTable_::GetEntry(unsigned int idx) const
{
    if (idx < uiTotalEntries)
        return pEntries[idx];
    if (!(DAT_14671e6f8 & 1))
    {
        DAT_14671e6f8 |= 1;
        new (&DAT_14671e6e8.kName) BSFixedString();
        DAT_14671e6e8.kType = 0;
        *reinterpret_cast<uint32_t*>(&DAT_14671e6e8.kType) = 0;
        atexit(QEmpty_2_destroy_instance);
    }
    return DAT_14671e6e8;
}

// src: PC_PDB_2019 0x1427acd80
bool ScriptFunction::GetVarNameForStackIndex(unsigned int auiIndex, BSFixedString& asName) const
{
    const bool bValid = auiIndex < kDescTable.uiTotalEntries;
    if (bValid)
    {
        asName = kDescTable.GetEntry(auiIndex).kName;
    }
    else
    {
        if (!(DAT_1458d4178 & 1))
        {
            DAT_1458d4178 |= 1;
            new (&DAT_1458d4170) BSFixedString(DAT_142c4bb83);
            atexit(QEmptyString_2_destroy_empty);
        }
        asName = DAT_1458d4170;
    }
    return bValid;
}

} }
}   // namespace f4m_1427acd80
