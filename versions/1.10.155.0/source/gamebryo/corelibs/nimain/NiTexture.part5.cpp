#include "f4_common.h"
#include "NiObject.h"
#include "NiPoint3.h"
#include <stdint.h>
#include <stddef.h>
#include <intrin.h>
#include <string.h>
#include "MemoryManager.h"
#include <windows.h>
#include "BSSpinLock.h"
#include <new>
#include "BSTArray.h"
#include "Setting.h"

// @f4 0x141ba5780
// NiTexture::GetRTTI   nitexture.h:90
namespace f4m_141ba5790 {
extern char NiTexture_ms_RTTI;

class BGSProcedureRangeExecState
{
public:
    const void* NiTexture_GetRTTI() const;
};

const void* BGSProcedureRangeExecState::NiTexture_GetRTTI() const
{
    return &NiTexture_ms_RTTI;
}
}   // namespace f4m_141ba5790
