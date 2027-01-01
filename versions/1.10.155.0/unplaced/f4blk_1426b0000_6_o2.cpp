#include "f4_common.h"
#include <atomic>
#include <intrin.h>
#include <string.h>


// 1.10.163: 0x1426b64d0
namespace f4m_1426b64d0 {
struct TargetStruct {
    unsigned char pad0[0x1a5c8];
    std::atomic<uint32_t> flag;
    unsigned char pad1[0x1a658 - 0x1a5c8 - 4];
    uint64_t threshold;
    unsigned char pad2[0x1a668 - 0x1a658 - 8];
    std::atomic<uint32_t> counter;
};

void FUN_1426b64d0(TargetStruct** pp)
{
    TargetStruct* p = *pp;
    if (!p)
        return;
    p->counter.fetch_add(1);
    const uint32_t value = p->counter.load();
    if (static_cast<uint64_t>(value) < p->threshold)
        return;
    p->flag.store(1);
}
}   // namespace f4m_1426b64d0

// 1.10.163: 0x1426b6520
namespace f4m_1426b6520 {
struct Manager
{
    uint8_t unknown000[0x1a5c8];
    std::atomic<uint32_t> flag;
    uint8_t unknown1a5cc[0x8c];
    uint64_t limit;
    uint8_t unknown1a660[8];
    std::atomic<uint32_t> counter;
};

void FUN_1426b6520(Manager* manager)
{
    manager->counter.fetch_add(1);
    if (manager->counter.load() >= manager->limit)
        manager->flag.store(1);
}
}   // namespace f4m_1426b6520

// 1.10.163: 0x1426b6560
namespace f4m_1426b6560 {
// src: REASONED adds to the shared 32-bit value atomically and returns its previous value.
long AtomicAddReturningOldValue(volatile long* value, long delta) {
    return _InterlockedExchangeAdd(value, delta);
}
}   // namespace f4m_1426b6560

// 1.10.163: 0x1426b6570
namespace f4m_1426b6570 {
extern uint8_t DAT_140000000[];

uint32_t FUN_1426b6570(long* value, uint32_t delta, uint32_t mode)
{
    uint32_t result;
    switch (static_cast<int32_t>(mode)) {
    case 0:
        result = _InterlockedExchangeAdd(value, (long)delta);
        break;
    case 1:
        result = _InterlockedExchangeAdd(value, (long)delta);
        break;
    case 2:
        result = _InterlockedExchangeAdd(value, (long)delta);
        break;
    case 3:
        result = _InterlockedExchangeAdd(value, (long)delta);
        break;
    case 4:
        result = _InterlockedExchangeAdd(value, (long)delta);
        break;
    case 5:
        result = _InterlockedExchangeAdd(value, (long)delta);
        break;
    default:
        result = 0;
        break;
    }
    return result;
}
}   // namespace f4m_1426b6570

// 1.10.163: 0x1426b65c0
namespace f4m_1426b65c0 {
// Reads the value atomically.
long FUN_1426b65c0(volatile long* value)
{
    return _InterlockedOr(value, 0);
}
}   // namespace f4m_1426b65c0

// 1.10.163: 0x1426b65d0
namespace f4m_1426b65d0 {
// FUN_1426b65d0: atomic load helper.
__forceinline static long FUN_1426b65d0(std::atomic<long>* p, std::memory_order o){ return p->load(o); }
__forceinline static long lb(std::atomic<long>* p, std::memory_order o){ return p->load(o); }
__forceinline static long lc(std::atomic<long>* p, std::memory_order o){ return p->load(o); }

long caller(long* ptr, std::memory_order mode)
{
    std::atomic<long>* ap = (std::atomic<long>*)ptr;
    switch (mode)
    {
    case 0:  return FUN_1426b65d0(ap, mode);
    case 1:
    case 2:  return lb(ap, mode);
    case 5:  return lc(ap, mode);
    default: return 0;
    }
}
}   // namespace f4m_1426b65d0

// 1.10.163: 0x1426b6620
namespace f4m_1426b6620 {
// Object whose second field is read by the accessor below.
struct Unk1426b6620Obj {
    void* unk00;
    uint64_t unk08;
};

// Returns the 64-bit value stored at offset 8 of the object.
uint64_t FUN_1426b6620(Unk1426b6620Obj* obj) {
    return obj->unk08;
}
}   // namespace f4m_1426b6620

// 1.10.163: 0x1426b6630
namespace f4m_1426b6630 {
struct Optional_1426b6630 {
    uint32_t value;  // 00
    bool set;        // 04
};

// Assigns the value and marks it set.
Optional_1426b6630* FUN_1426b6630(Optional_1426b6630* optional, const uint32_t* value)
{
    if (optional->set) {
        optional->value = *value;
    } else {
        optional->value = *value;
        optional->set = true;
    }
    return optional;
}
}   // namespace f4m_1426b6630

// 1.10.163: 0x1426b6650
namespace f4m_1426b6650 {
struct Optional_1426b6630 {
    uint32_t value;  // 00
    bool set;        // 04
};

// Assigns the value and marks it set.
Optional_1426b6630* FUN_1426b6650(Optional_1426b6630* optional, const uint32_t* value)
{
    if (optional->set) {
        optional->value = *value;
    } else {
        optional->value = *value;
        optional->set = true;
    }
    return optional;
}
}   // namespace f4m_1426b6650
