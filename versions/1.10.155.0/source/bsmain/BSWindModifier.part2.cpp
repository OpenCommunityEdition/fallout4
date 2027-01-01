#include "f4_common.h"
#include "NiObject.h"
#include "NiRefObject.h"

// @f4 0x141cbb9f0
// BSWindModifier::IsEqual   bswindmodifier.cpp:168
namespace f4m_141cbba00 {
// src: PC_PDB_2019 0x141cbba00
// Wind particle modifier equality: the base modifier comparison must pass,
// then the strength values must be equal.

class NiPSysModifier : public NiObject
{
public:
    virtual bool IsEqual(NiObject* pkObject);
    char pad10[0x20];            // 0x10 .. 0x30
};

class BSWindModifier : public NiPSysModifier
{
public:
    virtual bool IsEqual(NiObject* pkObject);
    float fStrength;             // 0x30
};

bool BSWindModifier::IsEqual(NiObject* pkObject)
{
    bool bResult = NiPSysModifier::IsEqual(pkObject);
    if (bResult)
        bResult = fStrength == static_cast<BSWindModifier*>(pkObject)->fStrength;
    return bResult;
}
}   // namespace f4m_141cbba00
