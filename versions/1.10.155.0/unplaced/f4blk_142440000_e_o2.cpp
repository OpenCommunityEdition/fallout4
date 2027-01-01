#include "f4_common.h"


// 1.10.163: 0x14244e0d0
namespace f4m_14244e0d0 {
void FUN_14244df70();

struct Slot {
    void (*handler)(); // 0x00
    uint64_t unk08;
    uint32_t count;    // 0x10
    uint32_t weight;   // 0x14
    uint32_t extra;    // 0x18

    void FUN_14244e0d0();
};

void Slot::FUN_14244e0d0()
{
    weight = 1;
    extra = 0;
    handler = FUN_14244df70;
    memset(&count, 0, 4);
}
}   // namespace f4m_14244e0d0
