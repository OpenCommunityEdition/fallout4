#include "f4_common.h"
#include <stdint.h>
#include "Setting.h"
#include <string.h>
#include <functional>
#include <utility>
#include <chrono>
#include <type_traits>
#define _VARIADIC_MAX 10

// 1.10.163: 0x1425b2070
namespace f4m_1425b2070 {
extern "C" void FUN_140044040(void* self, void* str, bool flag);
extern "C" void* DAT_1438b0c20;
extern "C" void* DAT_1438b0c28;
extern "C" void* DAT_1438b0c30;
extern "C" void* DAT_1438b0c38;
extern "C" void* DAT_1438b0c48;
extern "C" void* DAT_1438b0c50;
extern "C" uint8_t DAT_1438b0c0a;
extern "C" uint8_t DAT_1438b0c0b;
extern "C" uint32_t DAT_1438b0c40;
extern "C" uint8_t DAT_1465a3261;

struct Cls_1425b2070 {
    uint32_t unk00;
    uint32_t unk04;
    uint8_t unk08[0x10];
    uint8_t unk18[0x10];
    uint32_t unk28;
    uint32_t unk2c;
    uint8_t unk30[0x10];
    uint32_t unk40;
    uint8_t unk44;
    uint8_t unk45[0x3];
    uint32_t unk48;
    uint8_t unk4c;
    uint8_t unk4d;
    uint8_t unk4e[0x2];
    uint8_t unk50[0x10];
    uint8_t unk60[0x10];
};

extern "C" void FUN_1425b2070(Cls_1425b2070* self, bool flag)
{
    self->unk00 = 2;
    void* str = DAT_1438b0c20;
    if (flag) {
        str = DAT_1438b0c28;
    }
    FUN_140044040(&self->unk08, str, false);
    FUN_140044040(&self->unk18, DAT_1438b0c30, false);
    self->unk28 = 5;
    self->unk2c = 8;
    FUN_140044040(&self->unk30, DAT_1438b0c38, false);
    self->unk40 = 0x61;
    self->unk44 = DAT_1438b0c0a;
    self->unk48 = DAT_1438b0c40;
    self->unk4c = DAT_1438b0c0b;
    self->unk4d = DAT_1465a3261;
    FUN_140044040(&self->unk50, DAT_1438b0c48, false);
    FUN_140044040(&self->unk60, DAT_1438b0c50, false);
}
}   // namespace f4m_1425b2070

// 1.10.163: 0x1425b22e0
namespace f4m_1425b22e0 {
uint64_t FUN_140044040(uint64_t, uint64_t, uint32_t);

extern uint64_t DAT_1438b0cc0;
extern uint64_t DAT_1438b0cc8;
extern uint64_t DAT_1438b0cd0;
extern uint64_t DAT_1438b0cd8;
extern uint8_t DAT_1438b0ce0;
extern uint32_t DAT_1438b0ce4;
extern uint8_t DAT_1438b0ce1;
extern uint8_t DAT_1438b0ce2;
extern uint64_t DAT_1438b0ce8;
extern uint64_t DAT_1438b0cf0;

uint64_t FUN_1425b22e0(uint64_t arg1, uint8_t arg2)
{
    *reinterpret_cast<uint32_t*>(arg1) = 6;
    const uint64_t value2 = DAT_1438b0cc0;
    const uint64_t value3 = DAT_1438b0cc8;
    FUN_140044040((arg1 + 8), (static_cast<uint8_t>(static_cast<uint32_t>(arg2)) != 0) ? value3 : value2, 0);
    const uint64_t value5 = DAT_1438b0cd0;
    FUN_140044040(arg1 + 0x18, value5, 0);
    *reinterpret_cast<uint32_t*>(arg1 + 0x28) = 4;
    *reinterpret_cast<uint32_t*>(arg1 + 0x2c) = 6;
    const uint64_t value9 = DAT_1438b0cd8;
    FUN_140044040(arg1 + 0x30, value9, 0);
    *reinterpret_cast<uint32_t*>(arg1 + 0x40) = 0x49;
    const uint8_t value12 = DAT_1438b0ce0;
    *reinterpret_cast<uint8_t*>(arg1 + 0x44) = static_cast<uint8_t>(static_cast<uint32_t>(value12));
    const uint32_t value14 = DAT_1438b0ce4;
    *reinterpret_cast<uint32_t*>(arg1 + 0x48) = value14;
    const uint8_t value16 = DAT_1438b0ce1;
    *reinterpret_cast<uint8_t*>(arg1 + 0x4c) = static_cast<uint8_t>(static_cast<uint32_t>(value16));
    const uint8_t value18 = DAT_1438b0ce2;
    *reinterpret_cast<uint8_t*>(arg1 + 0x4d) = static_cast<uint8_t>(static_cast<uint32_t>(value18));
    const uint64_t value20 = DAT_1438b0ce8;
    FUN_140044040(arg1 + 0x50, value20, 0);
    const uint64_t value22 = DAT_1438b0cf0;
    return FUN_140044040(arg1 + 0x60, value22, 0);
}
}   // namespace f4m_1425b22e0
