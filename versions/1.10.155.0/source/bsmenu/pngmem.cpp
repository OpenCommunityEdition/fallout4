#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x1424795f0
// png_free_default
namespace f4m_142479600 {
struct Tag {};

void free_f(void*);

void png_free_default_f(void* apThis, void* apArg1, Tag)
{
    if (apThis != 0 && apArg1 != 0)
    {
        free_f(apArg1);
    }
}
}   // namespace f4m_142479600

// @f4 0x142479610
// png_set_mem_fn
namespace f4m_142479620 {
void png_set_mem_fn_f(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    if (!(arg1 == 0)) {
        *reinterpret_cast<uint64_t*>(arg1 + 0x430) = arg2;
        *reinterpret_cast<uint64_t*>(arg1 + 0x438) = arg3;
        *reinterpret_cast<uint64_t*>(arg1 + 0x440) = arg4;
    }
}
}   // namespace f4m_142479620

// @f4 0x142479630
// png_get_mem_ptr
namespace f4m_142479640 {
struct PngReadState;

void* png_get_mem_ptr_f(const PngReadState* png)
{
    if (!png)
        return 0;

    const size_t errorContextOffset = 0x430;
    const unsigned char* state = reinterpret_cast<const unsigned char*>(png);
    return *reinterpret_cast<void* const*>(state + errorContextOffset);
}
}   // namespace f4m_142479640

// @f4 0x142479640
// png_create_struct
namespace f4m_142479650 {
void png_create_struct_2(void*, int, int);

void png_create_struct_f(void* apArg1)
{
    png_create_struct_2(apArg1, 0, 0);
}
}   // namespace f4m_142479650

// @f4 0x142479680
// png_malloc
namespace f4m_142479690 {
struct AllocManager_142479690
{
    uint8_t unk00[0x158];                                           
    uint32_t flags;                                                 
    uint8_t unk15c[0x2dc];                                         
    void* (*customAlloc)(void* manager, size_t size);               
};

extern "C" void* malloc(size_t size);

void png_error(void* manager, const char* message);

void* png_malloc_f(AllocManager_142479690* manager, size_t size)
{
    if (manager == 0 || size == 0)
        return 0;

    void* (*allocator)(void*, size_t) = manager->customAlloc;
    void* result;
    if (allocator != 0)
        result = allocator(manager, size);
    else
        result = malloc(size);

    if (result == 0 && (manager->flags & 0x100000) == 0) {
        png_error(manager, "Out of Memory");
        __assume(0);
    }

    return result;
}
}   // namespace f4m_142479690

// @f4 0x142479710
// png_malloc_warn
namespace f4m_142479720 {
struct Object;

struct Object
{
    uint8_t pad0[0x158];
    int m158;
    uint8_t pad15c[0x2dc];
    void* m438;
};

extern char DAT_14302b5c8[];

void* png_error(void*, const char*);
void* malloc_f(void*);

void* png_malloc_warn_f(Object* apArg1, void* apArg2)
{
    void* value6;
    int value;
    void* result;
    void* result2;
    void* result3;
    if (apArg1 == 0)
    {
        return 0;
    }
    value = apArg1->m158;
    apArg1->m158 = apArg1->m158 | 0x100000;
    if (apArg2 != 0)
    {
        void* value4;
        if (apArg1->m438 != 0)
        {
            result = ((void* (*)(Object*, void*))apArg1->m438)(apArg1, apArg2);
            value4 = result;
        }
        else
        {
            result2 = malloc_f(apArg2);
            value4 = result2;
        }
        if (!(value4 == 0 && (apArg1->m158 & 0x100000) == 0))
        {
            value6 = value4;
            goto L_6d;
        }
        result3 = png_error(apArg1, DAT_14302b5c8);
        __debugbreak();
    }
    value6 = 0;
    L_6d: ;
    apArg1->m158 = value;
    return value6;
}
}   // namespace f4m_142479720
