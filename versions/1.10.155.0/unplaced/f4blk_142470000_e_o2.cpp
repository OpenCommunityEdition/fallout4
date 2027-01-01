#include "f4_common.h"
#include <stdint.h>
#include <type_traits>
#include <intrin.h>


// 1.10.163: 0x14247ee70
namespace f4m_14247ee70 {
struct PngState_14247ee70
{
    uint8_t unk000[0x254];   
    uint32_t unk254;         
    uint8_t unk258[0x258];   
    uint32_t unk4b0;         
};

extern char DAT_14302cd50[];

void FUN_14245fc40(void* context, const char* message);
void FUN_14247ecd0(void* context, void* data, uint32_t length);
void FUN_1424654c0(void* context, const void* data, uint64_t length);
void FUN_142458ba0(void* context, const void* data, uint64_t length);

void FUN_14247ee70(PngState_14247ee70* context, void* data, const void* extra, uint64_t length)
{
    if (context == 0)
        return;

    if (length > 0xFFFFFFFFull) {
        FUN_14245fc40(context, DAT_14302cd50);
        __debugbreak();
        __assume(0);
    }

    FUN_14247ecd0(context, data, (uint32_t)length);

    if (extra != 0 && length != 0) {
        FUN_1424654c0(context, extra, length);
        FUN_142458ba0(context, extra, length);
    }

    uint32_t value = context->unk254;
    uint8_t bytes[4];
    bytes[0] = (uint8_t)(value >> 24);
    bytes[1] = (uint8_t)(value >> 16);
    bytes[2] = (uint8_t)(value >> 8);
    bytes[3] = (uint8_t)value;
    context->unk4b0 = 0x82;
    FUN_1424654c0(context, bytes, 4);
}
}   // namespace f4m_14247ee70

// 1.10.163: 0x14247ef30
namespace f4m_14247ef30 {
uint64_t FUN_14247ee70(uint64_t, uint32_t, uint64_t, uint64_t);

uint64_t FUN_14247ef30(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg2 + 0x1);
    const uint8_t value2 = *reinterpret_cast<const uint8_t*>(arg2);
    const uint8_t value3 = *reinterpret_cast<const uint8_t*>(arg2 + 0x2);
    const uint8_t value4 = *reinterpret_cast<const uint8_t*>(arg2 + 0x3);
    return FUN_14247ee70(arg1, (static_cast<uint32_t>(value4) | (((((static_cast<uint32_t>(value2) << 8) | static_cast<uint32_t>(value1)) << 8) | static_cast<uint32_t>(value3)) << 8)), arg3, arg4);
}
}   // namespace f4m_14247ef30
