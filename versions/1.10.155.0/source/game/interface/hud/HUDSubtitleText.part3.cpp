#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "NiObject.h"
#include <intrin.h>
#include <new>
#include <stdint.h>

// @f4 0x140ad6bc0
// BSTValueEventSink<HUDSubtitleDisplayEvent>::BSTEventValueData::BSTEventValueData
namespace f4m_140ad6bd0 {
// src: reasoned name. An optional pair of strings (flag at +0x10) followed by a byte at +0x18.
struct OptionalStringPairWithByte {
    void* first;      // 00
    void* second;     // 08
    bool present;     // 10
    char unk11[7];    // 11
    uint8_t trailing; // 18
};

void BSFixedStringCS_ctor(void* string, const void* other);  // copies one string

// src: reasoned name (one instance of a copy constructor, written out as a free function). Copies both strings when
// the other has a value, then the trailing byte; returns the copy.
OptionalStringPairWithByte* BSTValueEventSink_BSTEventValueData_ctor(OptionalStringPairWithByte* optional, const OptionalStringPairWithByte* other)
{
    optional->present = false;
    if (other->present) {
        BSFixedStringCS_ctor(&optional->first, &other->first);
        BSFixedStringCS_ctor(&optional->second, &other->second);
        optional->present = true;
    }
    optional->trailing = other->trailing;
    return optional;
}
}   // namespace f4m_140ad6bd0
