#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <cstdint>

// @f4 0x1418dea10
// hkpConstraintData::isBuildJacobianCallbackRequired   hkpconstraintdata.h:206
namespace f4m_1418dea20 {
struct hkBool
{
    char m_bool;
    hkBool() : m_bool(0) {}
};

class hkpConstraintData
{
public:
    virtual hkBool isBuildJacobianCallbackRequired() const;
};

// src: PC_PDB_2019 0x1418dea20
hkBool hkpConstraintData::isBuildJacobianCallbackRequired() const
{
    hkBool result;
    result.m_bool = 0;
    return result;
}
}   // namespace f4m_1418dea20
