#include "f4_common.h"
#include <intrin.h>


// 1.10.163: 0x142681d20
namespace f4m_142681d20 {
extern "C" void FUN_142681d20_28(void* self);

struct Cls_142681d20 {
    void* unk00;
    uint64_t count;
    uint8_t* data;
};

extern "C" void FUN_142681d20(Cls_142681d20* self)
{
    uint8_t* rbp = self->data;
    if (rbp != nullptr) {
        uint64_t rdi = self->count;
        if (rdi != 0) {
            uint8_t* rbx = rbp;
            do {
                if (rbx != nullptr) {
                    FUN_142681d20_28(rbx + 0x28);
                }
                rbx += 0x48;
            } while (--rdi);
        }
        void** vtbl = *reinterpret_cast<void***>(self->unk00);
        reinterpret_cast<void(*)(void*, uint8_t*)>(vtbl[1])(self->unk00, rbp);
        self->data = nullptr;
        self->count = 0;
        return;
    }
    self->data = nullptr;
    self->count = 0;
}
}   // namespace f4m_142681d20
