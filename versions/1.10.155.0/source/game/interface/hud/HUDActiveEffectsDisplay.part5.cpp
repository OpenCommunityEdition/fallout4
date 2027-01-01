#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include <stdint.h>
#include <string.h>

// @f4 0x140a07fd0
// BSTValueEventSink<PlayerActiveEffectIconsEvent>::BSTEventValueData::BSTEventValueData
namespace f4m_140a07fe0 {
// src: reasoned name. An optional 0x20-byte value (flag at +0x20) followed by a byte at +0x28.
struct OptionalWithByte_20_28 {
    char value[0x20];      // 00
    bool present;           // 20
    char unk21[0x7];  // 21
    uint8_t trailing;       // 28
};

void PlayerActiveEffectIcons_ctor(OptionalWithByte_20_28* optional, const OptionalWithByte_20_28* other);  // copy-constructs the value

// src: reasoned name (one instance of a copy constructor, written out as a free function). Copies the optional
// value when the other has one, then the trailing byte; returns the copy.
OptionalWithByte_20_28* BSTValueEventSink_BSTEventValueData_ctor(OptionalWithByte_20_28* optional, const OptionalWithByte_20_28* other)
{
    optional->present = false;
    if (other->present) {
        PlayerActiveEffectIcons_ctor(optional, other);
        optional->present = true;
    }
    optional->trailing = other->trailing;
    return optional;
}
}   // namespace f4m_140a07fe0
