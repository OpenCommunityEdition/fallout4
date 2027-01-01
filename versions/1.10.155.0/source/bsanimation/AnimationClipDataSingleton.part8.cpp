#include "f4_common.h"
#include "BSFixedString.h"
#include <float.h>
#include "MemoryManager.h"
#include <stdlib.h>
#include "BSTEventSink.h"
#include <stdint.h>
#include <intrin.h>
#include <new>
#include <windows.h>
#include <string.h>
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "NiObject.h"
#include <utility>
#include "BSSpinLock.h"
#include <stdio.h>
#include <wchar.h>
#include <math.h>
#include "BSTEventSource.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <type_traits>

// @f4 0x14160e030
// AnimationClipDataSingletonUtils::GetSubgraphClipDataDBDataName   animationclipdatasingleton.cpp:106
namespace f4m_14160e040 {
extern char SubgraphClipDataDBDataNameSC_f;

class BGSProcedureRangeExecState
{
public:
    const void* AnimationClipDataSingletonUtils_GetSubgraphClipDataDBDataName() const;
};

const void* BGSProcedureRangeExecState::AnimationClipDataSingletonUtils_GetSubgraphClipDataDBDataName() const
{
    return &SubgraphClipDataDBDataNameSC_f;
}
}   // namespace f4m_14160e040

// @f4 0x141618e30
// SubgraphAndOffsetDBData::GetDBDataTypeImpl   animationclipdatasingleton.cpp:1365
namespace f4m_141618e40 {
extern char SubgraphClipDataDBDataNameSC_f;

class BGSProcedureRangeExecState
{
public:
    const void* SubgraphAndOffsetDBData_GetDBDataTypeImpl() const;
};

const void* BGSProcedureRangeExecState::SubgraphAndOffsetDBData_GetDBDataTypeImpl() const
{
    return &SubgraphClipDataDBDataNameSC_f;
}
}   // namespace f4m_141618e40
