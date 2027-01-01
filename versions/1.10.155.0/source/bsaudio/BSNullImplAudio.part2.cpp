#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <emmintrin.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include <stdint.h>
#include <new>
#include <math.h>
#include <string.h>
#include "hkPlanarPrelude.h"

// @f4 0x141af1130
// BSNullImplAudio::GetSystemName   bsnullimplaudio.cpp:38
namespace f4m_141af1140 {
extern char NullAudioName_f;

class BGSProcedureRangeExecState
{
public:
    const void* BSNullImplAudio_GetSystemName() const;
};

const void* BGSProcedureRangeExecState::BSNullImplAudio_GetSystemName() const
{
    return &NullAudioName_f;
}
}   // namespace f4m_141af1140

// @f4 0x141af1140
// BSNullImplAudio::GetNullImplSystemName   bsnullimplaudio.cpp:31
namespace f4m_141af1150 {
extern char NullAudioName_f;

class BGSProcedureRangeExecState
{
public:
    const void* BSNullImplAudio_GetNullImplSystemName() const;
};

const void* BGSProcedureRangeExecState::BSNullImplAudio_GetNullImplSystemName() const
{
    return &NullAudioName_f;
}
}   // namespace f4m_141af1150
