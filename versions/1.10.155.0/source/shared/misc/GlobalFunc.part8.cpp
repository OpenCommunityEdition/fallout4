#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "BSFixedString.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include <string.h>
#include <type_traits>
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include <stddef.h>
#include <stdlib.h>
#include "BSTArray.h"

// @f4 0x1401d1c00
// NiTextKey::GetText   nitextkey.inl:31
namespace f4m_1401d1c10 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* NiTextKey_GetText(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1401d1c10

// @f4 0x1401d1c20
// NiTextKey::GetTime   nitextkey.inl:26
namespace f4m_1401d1c30 {
struct UnkObject {
    float unk00;
};

float NiTextKey_GetTime(UnkObject* self) {
    return self->unk00;
}
}   // namespace f4m_1401d1c30
