#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <utility>
#include <memory>
#include "BSFixedString.h"
#include <new>
#include <stdint.h>
#include "MemoryManager.h"
#include <emmintrin.h>

// @f4 0x140a417a0
// BSTValueEventSink<HUDQuestVaultBoySwfName>::BSTEventValueData::BSTEventValueData
namespace f4m_140a417b0 {
// src: reasoned name. An optional 0x8-byte value (flag at +0x8) followed by a byte at +0x10.
struct OptionalWithByte_8_10 {
    char value[0x8];      // 00
    bool present;           // 8
    char unk9[0x7];  // 9
    uint8_t trailing;       // 10
};

void BSFixedString_ctor(OptionalWithByte_8_10* optional, const OptionalWithByte_8_10* other);  // copy-constructs the value

// src: reasoned name (one instance of a copy constructor, written out as a free function). Copies the optional
// value when the other has one, then the trailing byte; returns the copy.
OptionalWithByte_8_10* BSTValueEventSink_BSTEventValueData_ctor(OptionalWithByte_8_10* optional, const OptionalWithByte_8_10* other)
{
    optional->present = false;
    if (other->present) {
        BSFixedString_ctor(optional, other);
        optional->present = true;
    }
    optional->trailing = other->trailing;
    return optional;
}
}   // namespace f4m_140a417b0
