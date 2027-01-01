#include "f4_common.h"
#include "TESForm.h"
#include <stdint.h>
#include <cstring>
#include <string.h>
#include <ctype.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <wchar.h>
#include <stdarg.h>
#include <stdio.h>
#include "BSSimpleList.h"
#include <intrin.h>

// @f4 0x14006d9f0
// BGSLoadGameBuffer::LoadFormID<EffectSetting>   bgsloadgamebuffer.h:123
namespace f4m_14006d9f0 {
// src: RTTI
class EffectSetting : public TESForm
{
public:
    virtual ~EffectSetting();
};

struct Stream_14006d9f0
{
    bool BGSLoadGameBuffer_LoadFormID(uint32_t* value) throw();
};

TESForm* TESForm_GetFormByNumericID(uint32_t formId) throw();

bool BGSLoadGameBuffer_LoadFormID_2(Stream_14006d9f0* stream, EffectSetting** result)
{
    uint32_t formId = 0;
    bool ok = stream->BGSLoadGameBuffer_LoadFormID(&formId);
    *result = dynamic_cast<EffectSetting*>(TESForm_GetFormByNumericID(formId));
    return ok;
}
}   // namespace f4m_14006d9f0
