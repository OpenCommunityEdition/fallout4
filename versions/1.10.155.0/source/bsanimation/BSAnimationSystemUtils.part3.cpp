#include "f4_common.h"
#include <emmintrin.h>
#include <intrin.h>
#include <limits.h>
#include <stdint.h>
#include <xmmintrin.h>
#include <windows.h>
#include <new>
#include <stddef.h>
#include <stdlib.h>
#include "hkPlanarPrelude.h"
#include "BSTArray.h"

// @f4 0x1414aeb90
// AnimationSystemUtils::GetDirectoryFileID   bsanimationsystemutils.cpp:138
namespace f4m_1414aeba0 {
extern char DirectoryFileSC_f;

class BGSProcedureRangeExecState
{
public:
    const void* AnimationSystemUtils_GetDirectoryFileID() const;
};

const void* BGSProcedureRangeExecState::AnimationSystemUtils_GetDirectoryFileID() const
{
    return &DirectoryFileSC_f;
}
}   // namespace f4m_1414aeba0
