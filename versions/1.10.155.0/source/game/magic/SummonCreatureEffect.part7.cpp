#include "f4_common.h"
#include <intrin.h>
#include "NiRefObject.h"
#include "TESForm.h"
#include "NiPoint3.h"
#include <stddef.h>
#include <stdint.h>
#include "BSHandleRefObject.h"
#include "Actor.h"
#include <new>
#include "BSFixedString.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include "Setting.h"
#include <atomic>

// @f4 0x140c87d20
// ActiveEffect::QHitEffectController   activeeffect.h:342
namespace f4m_140c87d30 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
};

void* ActiveEffect_QHitEffectController(UnkObject* self) {
    return &self->unk10;
}
}   // namespace f4m_140c87d30

// @f4 0x140c87d70
// SummonCreatureEffect::SetLocation   summoncreatureeffect.h:62
namespace f4m_140c87d80 {
// src: REASONED copies the observed fields in order.
void CopyDword0To98And4To9CAnd8ToA0(uint32_t* dest, const uint32_t* src) {
    dest[38] = src[0];
    dest[39] = src[1];
    dest[40] = src[2];
}
}   // namespace f4m_140c87d80
