#include "f4_common.h"
#include <intrin.h>
#include <cstdint>


// 1.10.163: 0x14265c560
namespace f4m_14265c560 {
// FUN_14265c560: 8-byte field getter at offset 0x28.
// src: reasoned â€” plain qword getter shape.
struct Self14265c560 {
    long long f00, f08, f10, f18, f20;
    long long value;
};

long long FUN_14265c560(Self14265c560* self) {
    return self->value;
}
}   // namespace f4m_14265c560

// 1.10.163: 0x14265c570
namespace f4m_14265c570 {
// Answers the block's secondary link.
void* FUN_14265c570(void** block)
{
    return block[1];
}
}   // namespace f4m_14265c570
