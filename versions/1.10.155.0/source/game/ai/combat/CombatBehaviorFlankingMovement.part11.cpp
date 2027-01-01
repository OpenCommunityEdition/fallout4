#include "f4_common.h"
#include <intrin.h>
#include <atomic>
#include <stdint.h>
#include "BSTArray.h"

// @f4 0x141125d60
// CombatPathingGoalPolicyDistract::operator=
namespace f4m_141125d70 {
// Reference-counted object held by a record. The count sits at offset 8, after the vtable pointer; the
// object destroys itself through its second virtual slot when the count reaches zero.
struct RecordTarget {
    virtual void Slot0();
    virtual void Destroy();
    uint32_t refCount;
};

// Record of two 8-byte fields, a 2-byte field, three 4-byte fields and a reference-counted target.
struct Record {
    uint64_t first;
    uint64_t second;
    uint16_t small;
    uint16_t field_12;
    uint32_t field_14;
    uint32_t third;
    uint32_t fourth;
    uint32_t fifth;
    uint32_t field_24;
    RecordTarget* target;
};

// Copy-assigns a record: copies the value fields, then retains the new target before releasing the old one.
Record* CombatPathingGoalPolicyDistract_op_assign(Record* destination, const Record* source) {
    destination->first = source->first;
    destination->second = source->second;
    destination->small = source->small;
    destination->third = source->third;
    destination->fourth = source->fourth;
    destination->fifth = source->fifth;
    RecordTarget* previous = destination->target;
    RecordTarget* next = source->target;
    if (previous != next) {
        if (next) {
            _InterlockedIncrement(reinterpret_cast<long*>(&next->refCount));
        }
        destination->target = next;
        if (previous && _InterlockedDecrement(reinterpret_cast<long*>(&previous->refCount)) == 0) {
            previous->Destroy();
        }
    }
    return destination;
}
}   // namespace f4m_141125d70
