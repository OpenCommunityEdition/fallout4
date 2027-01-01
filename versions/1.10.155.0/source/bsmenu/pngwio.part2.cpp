#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <stdio.h>

// @f4 0x1424654b0
// png_write_data
namespace f4m_1424654c0 {
// The writer object with its write-function slot.  src: reasoned name
struct Object
{
    uint8_t pad000[0x120];
    void  (*field120)(Object* self);   // +0x120
};

// Reports a fatal writer error.  src: reasoned name
extern "C" __declspec(noreturn) void png_error_f(Object* self, const char* message);

// Calls the object's write function, or reports a missing one.  src: reasoned name
void png_write_data_f(Object* self)
{
    void (*fn)(Object*) = self->field120;
    if (fn != NULL)
        fn(self);
    else
        png_error_f(self, "Call to NULL write function");
}
}   // namespace f4m_1424654c0

// @f4 0x1424654e0
// png_default_write_data
namespace f4m_1424654f0 {
// libpng links the static C runtime stream functions.
#define _CRTIMP

struct png_struct {
    uint8_t pad000[0x130];
    void* io_ptr;
};

// png_error: reports the message and does not return.
void png_error_f(png_struct* png_ptr, const char* error_message);

// png_default_write_data: writes through the stdio FILE kept in io_ptr.
void png_default_write_data_f(png_struct* png_ptr, unsigned char* data, size_t length) {
    if (png_ptr == 0) {
        return;
    }
    size_t check = fwrite(data, 1, length, static_cast<FILE*>(png_ptr->io_ptr));
    if (check != length) {
        png_error_f(png_ptr, "Write Error");
        __debugbreak();
    }
}
}   // namespace f4m_1424654f0

// @f4 0x142465530
// png_flush
namespace f4m_142465540 {
struct Tag {};

struct Object {
    uint8_t pad[0x2a0];
    void (*func)();
};

void png_flush_f(Object* obj, Tag)
{
    if (obj->func != 0)
    {
        obj->func();
    }
}
}   // namespace f4m_142465540

// @f4 0x142465550
// png_default_flush
namespace f4m_142465560 {
// The object holding the stream.  src: reasoned name
struct Object
{
    uint8_t pad000[0x130];
    void*   field130;   // +0x130
};

// An unused by-value argument carried by the wrapper.  src: reasoned name
struct Arg2
{
    uint8_t a;   // +0x00
};

// The C runtime flush.  src: symbol
extern "C" int fflush(void* stream);

// Flushes the object's stream.  src: reasoned name
void png_default_flush_f(Object* self, Arg2 arg2)
{
    if (self == NULL)
        return;
    fflush(self->field130);
}
}   // namespace f4m_142465560

// @f4 0x142465570
// png_set_write_fn
namespace f4m_142465580 {
// rewrite: tag (insights R1870)

struct Tag {};

// src: PC_PDB_2019 0x142465580 (declaration types; members are read and written at byte offsets)

extern uint8_t png_default_write_data_2[];
extern uint8_t png_default_flush_2[];
extern uint8_t DAT_14302ae60[];
void png_warning(uint8_t*, uint8_t*);

void png_set_write_fn_f(uint8_t* a0, uint64_t a1, uint64_t a2, uint64_t a3, Tag)
{
    uint64_t t0;
    if (((uint64_t)a0 != (uint64_t)0)) {
        *(uint64_t*)(a0 + 0x130) = a1;
        *(uint64_t*)(a0 + 0x120) = ((a2 != (uint64_t)0) ? a2 : (uint64_t)png_default_write_data_2);
        t0 = *(uint64_t*)(a0 + 0x128);
        *(uint64_t*)(a0 + 0x2a0) = ((a3 != (uint64_t)0) ? a3 : (uint64_t)png_default_flush_2);
        if ((t0 != (uint64_t)0)) {
            *(uint64_t*)(a0 + 0x128) = (uint64_t)0;
            png_warning(a0, DAT_14302ae60);
        }
    }
}
}   // namespace f4m_142465580
