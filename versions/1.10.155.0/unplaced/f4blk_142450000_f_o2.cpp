#include "f4_common.h"
#include <stdint.h>


// 1.10.163: 0x14245f830
namespace f4m_14245f830 {
struct TargetStruct
{
    uint8_t unk00[0x100];
    void* unk100;
};

extern "C" TargetStruct* FUN_14245f830(TargetStruct* self, void* val, uint64_t r8)
{
    if (self != nullptr)
    {
        if (r8 == 0x100)
        {
            self->unk100 = val;
            return self;
        }
    }

    return nullptr;
}
}   // namespace f4m_14245f830

// 1.10.163: 0x14245f870
namespace f4m_14245f870 {
extern "C" void* FUN_142937654();
extern "C" int FUN_14293765a(void* stream, const char* format, ...);
extern "C" char DAT_142c55330;

extern "C" int FUN_14245f870(const char* msg)
{
    void* stream = FUN_142937654();
    FUN_14293765a(static_cast<char*>(stream) + 0x60, "libpng warning: %s", msg);
    void* stream2 = FUN_142937654();
    return FUN_14293765a(static_cast<char*>(stream2) + 0x60, &DAT_142c55330);
}
}   // namespace f4m_14245f870

// 1.10.163: 0x14245f8b0
namespace f4m_14245f8b0 {
void FUN_14245f8b0(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    if (!(arg1 == 0)) {
        *reinterpret_cast<uint64_t*>(arg1 + 0x118) = arg2;
        *reinterpret_cast<uint64_t*>(arg1 + 0x108) = arg3;
        *reinterpret_cast<uint64_t*>(arg1 + 0x110) = arg4;
    }
}
}   // namespace f4m_14245f8b0

// 1.10.163: 0x14245f8d0
namespace f4m_14245f8d0 {
struct FUN_14245f8d0_Object
{
    uint8_t unk000[0x118];
    void*   data; // 0x118
};

// Reasoned: the object's data, or NULL without an object.
void* FUN_14245f8d0(const FUN_14245f8d0_Object* object)
{
    if (!object)
        return NULL;
    return object->data;
}
}   // namespace f4m_14245f8d0

// 1.10.163: 0x14245fbd0
namespace f4m_14245fbd0 {
extern "C" __declspec(dllimport) __declspec(noreturn) void __stdcall ExitProcess(unsigned int exitCode);

// Statically linked CRT entry points (direct calls in the game).
struct FILE_14245fbd0 { char data[0x30]; };
extern "C" FILE_14245fbd0* __cdecl __iob_func(void);
extern "C" int __cdecl fprintf(FILE_14245fbd0* stream, const char* format, ...);


struct png_struct_14245fbd0
{
    char pad00[0x100];
    void (*longjmp_fn)(png_struct_14245fbd0*, int);   // 0x100
};

extern const char DAT_14302ab48[];   // libpng error format string (the literal does not bind by content)
void FUN_14245fbd0(png_struct_14245fbd0* png_ptr, const char* error_message)
{
    fprintf(&__iob_func()[2], DAT_14302ab48, error_message ? error_message : "undefined");
    fprintf(&__iob_func()[2], "\n");
    if (png_ptr && png_ptr->longjmp_fn)
        png_ptr->longjmp_fn(png_ptr, 1);
    ExitProcess(0);
}
}   // namespace f4m_14245fbd0

// 1.10.163: 0x14245ff90
namespace f4m_14245ff90 {
// src: REASONED sets bit 26 in the optional object's flag word.
void SetOptionalObjectFlag26(void* object) {
    if (object) {
        uint32_t* flags = reinterpret_cast<uint32_t*>(
            static_cast<unsigned char*>(object) + 0x15C);
        *flags |= 0x04000000;
    }
}
}   // namespace f4m_14245ff90

// 1.10.163: 0x14245ffb0
namespace f4m_14245ffb0 {
struct FUN_14245ffb0_Object
{
    uint8_t  unk000[0x15c];
    uint32_t flags; // 0x15c
};

// Reasoned: sets flag 0x400 on the object, if there is one.
void FUN_14245ffb0(FUN_14245ffb0_Object* object)
{
    if (object)
        object->flags |= 0x400;
}
}   // namespace f4m_14245ffb0

// 1.10.163: 0x14245ffd0
namespace f4m_14245ffd0 {
struct FUN_14245ffd0_Object
{
    uint8_t  unk000[0x15c];
    uint32_t flags; // 0x15c
};

// Reasoned: sets flag 0x40000 on the object, if there is one.
void FUN_14245ffd0(FUN_14245ffd0_Object* object)
{
    if (object)
        object->flags |= 0x40000;
}
}   // namespace f4m_14245ffd0

// 1.10.163: 0x14245fff0
namespace f4m_14245fff0 {
extern "C" uint32_t FUN_14245fff0(void* self, uint32_t value, uint32_t flag)
{
    if (value == 0xFFFFFFFF || value == 0xFFFE7960) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x158) |= 0x1000;
        return flag != 0 ? 0x35B60 : 0xB18F;
    }
    if (value == 0xFFFFFFFE || value == 0xFFFF3CB0) {
        return flag != 0 ? 0x250AC : 0x10175;
    }
    return value;
}
}   // namespace f4m_14245fff0
