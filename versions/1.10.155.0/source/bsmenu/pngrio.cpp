#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x1424655d0
// png_read_data
namespace f4m_1424655e0 {
extern "C" __declspec(noreturn) void png_error(void* self, const char* message);

// src: reasoned name
struct Self;

typedef int (*ReadFunc)(Self* self, void* buffer, uint32_t size, uint32_t offset);

// src: reasoned name
struct Self
{
    uint8_t  m_auGap000[0x128];
    ReadFunc m_pReadFunction;  // 0x128
};

// src: reasoned name — calls the installed read function.
int png_read_data_f(Self* self, void* buffer, uint32_t size, uint32_t offset)
{
    if (!self->m_pReadFunction)
    {
        png_error(self, "Call to NULL read function");
        __debugbreak();
    }

    return self->m_pReadFunction(self, buffer, size, offset);
}
}   // namespace f4m_1424655e0

// @f4 0x142465600
// png_default_read_data
namespace f4m_142465610 {
struct Object;

struct Object
{
    uint8_t pad0[0x130];
    void* m130;
};

extern "C" size_t __cdecl fread(void*, size_t, size_t, void*);
void png_error(Object*, const char*);
extern char DAT_14302aec8[];

void png_default_read_data_f(Object* apArg1, void* apArg2, void* apArg3)
{
    if (apArg1 != 0)
    {
        if (fread(apArg2, 1, (size_t)apArg3, apArg1->m130) != (size_t)apArg3)
        {
            png_error(apArg1, DAT_14302aec8);
            __debugbreak();
        }
    }
}
}   // namespace f4m_142465610

// @f4 0x142465650
// png_set_read_fn
namespace f4m_142465660 {
uint64_t png_warning(uint64_t, uint64_t);

extern unsigned char png_default_read_data_2[];
extern unsigned char DAT_14302ae60[];

void png_set_read_fn_f(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    if (!(arg1 == 0)) {
        const uint64_t value271 = *reinterpret_cast<const uint64_t*>(arg1 + 0x120);
        *reinterpret_cast<uint64_t*>(arg1 + 0x130) = arg2;
        *reinterpret_cast<uint64_t*>(arg1 + 0x128) = (arg3 != 0) ? arg3 : reinterpret_cast<uintptr_t>(png_default_read_data_2);
        if (!(value271 == 0)) {
            *reinterpret_cast<uint64_t*>(arg1 + 0x120) = 0;
            png_warning(arg1, reinterpret_cast<uintptr_t>(DAT_14302ae60));
        }
        *reinterpret_cast<uint64_t*>(arg1 + 0x2a0) = 0;
    }
}
}   // namespace f4m_142465660
