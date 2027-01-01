#include "f4_common.h"
#include <intrin.h>
#include <windows.h>
#include <stdint.h>
#include <string.h>
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include <emmintrin.h>
#include <xmmintrin.h>
#include <locale.h>
#include "hkPlanarPrelude.h"
#include "BSTArray.h"

// @f4 0x14164aef0
// AnimationSpeedInformationSingleton::AnimationSpeedInformationDBDataType   animationspeedinformationsingleton.cpp:179
namespace f4m_14164af00 {
extern char AnimationSpeedInformationDBDataNameSC_f;

class BGSProcedureRangeExecState
{
public:
    const void* AnimationSpeedInformationSingleton_AnimationSpeedInformationDBDataType() const;
};

const void* BGSProcedureRangeExecState::AnimationSpeedInformationSingleton_AnimationSpeedInformationDBDataType() const
{
    return &AnimationSpeedInformationDBDataNameSC_f;
}
}   // namespace f4m_14164af00

// @f4 0x14164c160
// AnimationSpeedInformationDBData::GetDBDataTypeImpl   animationspeedinformationsingleton.cpp:123
namespace f4m_14164c170 {
extern char AnimationSpeedInformationDBDataNameSC_f;

class BGSProcedureRangeExecState
{
public:
    const void* AnimationSpeedInformationDBData_GetDBDataTypeImpl() const;
};

const void* BGSProcedureRangeExecState::AnimationSpeedInformationDBData_GetDBDataTypeImpl() const
{
    return &AnimationSpeedInformationDBDataNameSC_f;
}
}   // namespace f4m_14164c170
