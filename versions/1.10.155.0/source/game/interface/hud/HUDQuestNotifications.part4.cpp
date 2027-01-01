#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>
#include <stdint.h>
#include "MemoryManager.h"
#include <memory>

// @f4 0x140a85db0
// BSTValueEventSink<HUDNotificationDisplayEvent>::BSTEventValueData::BSTEventValueData
namespace f4m_140a85dc0 {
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
}   // namespace f4m_140a85dc0

// @f4 0x140a85e10
// BSTValueEventSink<HUDObjectiveDisplayEvent>::BSTEventValueData::BSTEventValueData
namespace f4m_140a85e20 {
struct FlagsRecordB;

void BSFixedStringCS_ctor(FlagsRecordB* self, const FlagsRecordB* rhs);

struct FlagsRecordB {
    uint64_t unk00;
    uint8_t unk08;
    uint8_t unk09;
    uint8_t unk0a;
    uint8_t unk0b;
    uint32_t unk0c;
    uint8_t hasValue;
    uint8_t unk11;
    uint8_t unk12;
    uint8_t unk13;
    uint8_t unk14;
    uint8_t unk15;
    uint8_t unk16;
    uint8_t unk17;
    uint8_t flag18;
};

static inline void CopyTwoFlags_140a85e20(FlagsRecordB* dst, const FlagsRecordB* src)
{
    dst->unk08 = src->unk08;
    dst->unk09 = src->unk09;
}

FlagsRecordB* BSTValueEventSink_BSTEventValueData_ctor_2(FlagsRecordB* self, const FlagsRecordB* rhs)
{
    uint8_t* present = &self->hasValue;
    *present = 0;
    if (rhs->hasValue != 0)
    {
        BSFixedStringCS_ctor(self, rhs);
        CopyTwoFlags_140a85e20(self, rhs);
        *present = 1;
    }
    self->flag18 = rhs->flag18;
    return self;
}
}   // namespace f4m_140a85e20
