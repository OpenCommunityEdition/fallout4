#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <stdint.h>
#include <atomic>
#include <memory>
#include <new>


// 1.10.163: 0x1426624b0
namespace f4m_1426624b0 {
// Reasoned: atomically reads the flag (0x17c) and returns whether it is set.
struct FUN_1426624b0_Object
{
    bool FUN_1426624b0();

    uint8_t       unk00[0x17c];
    volatile long flag; // 0x17c
};

bool FUN_1426624b0_Object::FUN_1426624b0()
{
    return _InterlockedOr(&flag, 0) != 0;
}
}   // namespace f4m_1426624b0

// 1.10.163: 0x142662e10
namespace f4m_142662e10 {
// The block deallocator used by both owned groups below.
extern "C" __declspec(dllimport) void DAT_1465a34c0(void* block);

// A triple of qwords owned by one allocation group: the block and its two counters.
struct OwnedBlockGroup {
    void* block;
    void* firstCount;
    void* secondCount;
};

// An object holding two independent owned block groups.
struct BlockOwner {
    OwnedBlockGroup firstGroup;
    char separator[0x30];
    OwnedBlockGroup secondGroup;
};

// FUN_142662e10: release both owned block groups of the object.
void FUN_142662e10(BlockOwner* owner) {
    if (owner == nullptr) {
        return;
    }

    if (owner->secondGroup.block != nullptr) {
        DAT_1465a34c0(owner->secondGroup.block);
        owner->secondGroup.block = nullptr;
        owner->secondGroup.firstCount = nullptr;
        owner->secondGroup.secondCount = nullptr;
    }

    if (owner->firstGroup.block != nullptr) {
        DAT_1465a34c0(owner->firstGroup.block);
        owner->firstGroup.block = nullptr;
        owner->firstGroup.firstCount = nullptr;
        owner->firstGroup.secondCount = nullptr;
    }
}
}   // namespace f4m_142662e10
