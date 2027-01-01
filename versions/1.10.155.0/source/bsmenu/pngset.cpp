#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>

// @f4 0x142466fb0
// png_set_gAMA_fixed
namespace f4m_142466fc0 {
struct Tag {};

struct Object;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    uint8_t padc[0x28];
    int m34; // +0x34
};

void png_warning(void*, const char*, int);

void png_set_gAMA_fixed_f(void* apArg1, Object* apArg2, int apArg3, Tag)
{
    if (apArg1 != 0 && apArg2 != 0)
    {
        if (((unsigned int)(apArg3 - 0x10)) <= 0x2540be30)
        {
            apArg2->m34 = apArg3;
            apArg2->m8 |= 1;
            return;
        }
        png_warning(apArg1, "Out of range gamma value ignored", apArg3);
    }
}
}   // namespace f4m_142466fc0

// @f4 0x142467280
// png_set_oFFs
namespace f4m_142467290 {
void png_set_oFFs_f(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4, uint64_t arg5)
{
    if (arg1 == 0) {
        return;
    }
    if (arg2 == 0) {
        return;
    }
    *reinterpret_cast<uint32_t*>(arg2 + 0x8) = (*reinterpret_cast<const uint32_t*>(arg2 + 0x8) | 0x100);
    *reinterpret_cast<uint32_t*>(arg2 + 0x7c) = static_cast<uint32_t>(arg3);
    *reinterpret_cast<uint8_t*>(arg2 + 0x84) = static_cast<uint8_t>(static_cast<uint32_t>(static_cast<uint8_t>(arg5)));
    *reinterpret_cast<uint32_t*>(arg2 + 0x80) = static_cast<uint32_t>(arg4);
    return;
}
}   // namespace f4m_142467290

// @f4 0x142467820
// png_set_pHYs
namespace f4m_142467830 {
void png_set_pHYs_f(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4, uint64_t arg5)
{
    if (arg1 == 0) {
        return;
    }
    if (arg2 == 0) {
        return;
    }
    *reinterpret_cast<uint32_t*>(arg2 + 0x8) = (*reinterpret_cast<const uint32_t*>(arg2 + 0x8) | 0x80);
    *reinterpret_cast<uint32_t*>(arg2 + 0x88) = static_cast<uint32_t>(arg3);
    *reinterpret_cast<uint8_t*>(arg2 + 0x90) = static_cast<uint8_t>(static_cast<uint32_t>(static_cast<uint8_t>(arg5)));
    *reinterpret_cast<uint32_t*>(arg2 + 0x8c) = static_cast<uint32_t>(arg4);
    return;
}
}   // namespace f4m_142467830

// @f4 0x142467910
// png_set_sBIT
namespace f4m_142467920 {
// name: libpng: caller is png_handle_sBIT (sBIT strings); valid |= PNG_INFO_sBIT

// src: reasoned name (copies a 5-byte value into a target's fields and sets a flag; null-guarded)
void png_set_sBIT(void* owner, void* target, const void* value)
{
    if (owner && target) {
        *reinterpret_cast<uint32_t*>(static_cast<char*>(target) + 0x58) = *reinterpret_cast<const uint32_t*>(value);
        *reinterpret_cast<uint8_t*>(static_cast<char*>(target) + 0x5c) = *reinterpret_cast<const uint8_t*>(static_cast<const char*>(value) + 4);
        *reinterpret_cast<uint32_t*>(static_cast<char*>(target) + 8) |= 2;
    }
}
}   // namespace f4m_142467920

// @f4 0x142467930
// png_set_sRGB
namespace f4m_142467940 {
void png_set_sRGB_f(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    if (arg1 == 0) {
        return;
    }
    if (arg2 == 0) {
        return;
    }
    *reinterpret_cast<uint32_t*>(arg2 + 0x8) = (*reinterpret_cast<const uint32_t*>(arg2 + 0x8) | 0x800);
    *reinterpret_cast<uint8_t*>(arg2 + 0x38) = static_cast<uint8_t>(arg3);
    return;
}
}   // namespace f4m_142467940

// @f4 0x142467950
// png_set_sRGB_gAMA_and_cHRM
namespace f4m_142467960 {
struct Arg1;

struct Arg1
{
	char pad00[0x8];
	unsigned int u8;
	char pad0c[0x28];
	unsigned int u34;
	unsigned char u38;
};

void png_set_cHRM_fixed(unsigned __int64, Arg1*, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int);

void png_set_sRGB_gAMA_and_cHRM_f(unsigned __int64 auiArg0, Arg1* apArg1, unsigned char auiArg2)
{
	if (auiArg0)
	{
	if (apArg1)
	{
	apArg1->u8 = apArg1->u8 | 0x801;
	apArg1->u38 = (unsigned char)auiArg2;
	apArg1->u34 = 0xb18f;
	png_set_cHRM_fixed(auiArg0, apArg1, 0x7a26, 0x8084, 0xfa00, 0x80e8, 0x7530, 0xea60, 0x3a98, 0x1770);
	}
	}
}
}   // namespace f4m_142467960

// @f4 0x142467de0
// png_set_tIME
namespace f4m_142467df0 {
// rewrite: tag (insights R1870)

struct Tag {};

// src: PC_PDB_2019 0x142467df0 (declaration types; members are read and written at byte offsets)

extern uint8_t DAT_14302a008[];
void png_warning(uint8_t*, uint8_t*);

void png_set_tIME_f(uint8_t* a0, uint8_t* a1, uint8_t* a2, Tag)
{
    uint64_t t0;
    if (((uint64_t)a0 != (uint64_t)0)) {
        if (((uint64_t)a1 != (uint64_t)0)) {
            if (((*(uint32_t*)(a0 + 0x154) & 0x200) == 0)) {
                if (((uint8_t)*(uint8_t*)(a2 + 0x2) != (uint8_t)0x0)) {
                    if (((uint8_t)*(uint8_t*)(a2 + 0x2) <= (uint8_t)0xc)) {
                        if (((uint8_t)*(uint8_t*)(a2 + 0x3) != (uint8_t)0x0)) {
                            if (((uint8_t)*(uint8_t*)(a2 + 0x3) <= (uint8_t)0x1f)) {
                                if ((*(uint8_t*)(a2 + 0x4) <= (uint8_t)0x17)) {
                                    if ((*(uint8_t*)(a2 + 0x5) <= (uint8_t)0x3b)) {
                                        if ((*(uint8_t*)(a2 + 0x6) <= (uint8_t)0x3c)) {
                                            t0 = *(uint64_t*)(a2);
                                            *(uint32_t*)(a1 + 0x8) = (*(uint32_t*)(a1 + 0x8) | 0x200);
                                            *(uint64_t*)(a1 + 0x50) = t0;
                                            return;
                                        } else {
                                            png_warning(a0, DAT_14302a008);
                                            return;
                                        }
                                    } else {
                                        png_warning(a0, DAT_14302a008);
                                        return;
                                    }
                                } else {
                                    png_warning(a0, DAT_14302a008);
                                    return;
                                }
                            } else {
                                png_warning(a0, DAT_14302a008);
                                return;
                            }
                        } else {
                            png_warning(a0, DAT_14302a008);
                            return;
                        }
                    } else {
                        png_warning(a0, DAT_14302a008);
                        return;
                    }
                } else {
                    png_warning(a0, DAT_14302a008);
                    return;
                }
            } else {
                return;
            }
        } else {
            return;
        }
    } else {
        return;
    }
}
}   // namespace f4m_142467df0

// @f4 0x1424684a0
// png_set_rows
namespace f4m_1424684b0 {
uint64_t png_free_data(uint64_t, uint64_t, uint32_t, uint32_t);

void png_set_rows_f(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    if (!(arg1 == 0)) {
        if (!(arg2 == 0)) {
            const uint64_t value261 = *reinterpret_cast<const uint64_t*>(arg2 + 0x130);
            if (!(value261 == 0)) {
                if (!(value261 == arg3)) {
                    png_free_data(arg1, arg2, static_cast<uint32_t>(static_cast<uint64_t>(0) + 0x40), 0);
                }
            }
            *reinterpret_cast<uint64_t*>(arg2 + 0x130) = arg3;
            if (!(arg3 == 0)) {
                *reinterpret_cast<uint32_t*>(arg2 + 0x8) = (*reinterpret_cast<const uint32_t*>(arg2 + 0x8) | 0x8000);
            }
        }
    }
}
}   // namespace f4m_1424684b0

// @f4 0x142468620
// png_set_text
namespace f4m_142468630 {
extern "C" void png_error(void* self, const char* message);
extern "C" int  png_set_text_2(void* self, void* a, void* b, uint32_t c);

// src: reasoned name
struct Self;

// src: reasoned name — reports when the store failed.
void png_set_text_f(Self* self, void* a, void* b, uint32_t c)
{
    if (png_set_text_2(self, a, b, c))
    {
        png_error(self, "Insufficient memory to store text");
        __debugbreak();
    }
}
}   // namespace f4m_142468630
