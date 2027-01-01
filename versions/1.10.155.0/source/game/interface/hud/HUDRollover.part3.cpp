#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdio.h>
#include <stdarg.h>
#include <string.h>
#include <stdint.h>
#include "MemoryManager.h"
#include <new>

// @f4 0x140ab34e0
// BSTValueEventSink<HUDRolloverStateEvent>::BSTEventValueData::BSTEventValueData
namespace f4m_140ab34f0 {
// src: reasoned name. An optional 0x28-byte value (flag at +0x28) followed by a byte at +0x30.
struct OptionalWithByte_28_30 {
    char value[0x28];      // 00
    bool present;           // 28
    char unk29[0x7];  // 29
    uint8_t trailing;       // 30
};

void ShowRolloverParameters_ctor(OptionalWithByte_28_30* optional, const OptionalWithByte_28_30* other);  // copy-constructs the value

// src: reasoned name (one instance of a copy constructor, written out as a free function). Copies the optional
// value when the other has one, then the trailing byte; returns the copy.
OptionalWithByte_28_30* BSTValueEventSink_BSTEventValueData_ctor(OptionalWithByte_28_30* optional, const OptionalWithByte_28_30* other)
{
    optional->present = false;
    if (other->present) {
        ShowRolloverParameters_ctor(optional, other);
        optional->present = true;
    }
    optional->trailing = other->trailing;
    return optional;
}
}   // namespace f4m_140ab34f0
