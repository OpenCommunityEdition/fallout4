#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <cstdint>
#include <string.h>
#include <stdint.h>
#include "MemoryManager.h"
#include <new>
#include "BSSpinLock.h"
#include "BSFixedString.h"
#include <stdlib.h>
#include <xmmintrin.h>
#include <locale.h>
#include <windows.h>
#include "hkPlanarPrelude.h"

// @f4 0x1416ab5a0
// AnimationStanceDataSingleton::GetStanceDataTypeName   animationstancedatasingleton.cpp:203
namespace f4m_1416ab5b0 {
extern char AnimationStanceDBDataNameSC_f;

class BGSProcedureRangeExecState
{
public:
    const void* AnimationStanceDataSingleton_GetStanceDataTypeName() const;
};

const void* BGSProcedureRangeExecState::AnimationStanceDataSingleton_GetStanceDataTypeName() const
{
    return &AnimationStanceDBDataNameSC_f;
}
}   // namespace f4m_1416ab5b0

// @f4 0x1416acfc0
// AnimationStanceDataSingletonDBData::GetDBDataTypeImpl   animationstancedatasingleton.cpp:144
namespace f4m_1416acfd0 {
extern char AnimationStanceDBDataNameSC_f;

class BGSProcedureRangeExecState
{
public:
    const void* AnimationStanceDataSingletonDBData_GetDBDataTypeImpl() const;
};

const void* BGSProcedureRangeExecState::AnimationStanceDataSingletonDBData_GetDBDataTypeImpl() const
{
    return &AnimationStanceDBDataNameSC_f;
}
}   // namespace f4m_1416acfd0
