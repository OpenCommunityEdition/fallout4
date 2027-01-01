#include "f4_common.h"
#include <cstdint>
#include <new>
#include <intrin.h>
#include <utility>


// 1.10.163: 0x1426176d0
namespace f4m_1426176d0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

void* FUN_1426176d0(UnkObject* self) {
    return self->unk20;
}
}   // namespace f4m_1426176d0

// 1.10.163: 0x1426176e0
namespace f4m_1426176e0 {
// Answers the block's secondary link.
void* FUN_1426176e0(void** block)
{
    return block[1];
}
}   // namespace f4m_1426176e0
