#include "f4_common.h"
#include <stdint.h>


// 1.10.163: 0x142468510
namespace f4m_142468510 {
// FUN_142468510: png_set_compression_buffer_size (libpng): replaces the compression buffer,
// clamping the size to 0xFFFFFFFF with a warning, and resets the output stream state.
// src: libpng (string "Attempt to set buffer size beyond max ignored")

struct png_struct_def;

void FUN_1424796f0(png_struct_def* a_png, void* a_ptr);
void* FUN_142479690(png_struct_def* a_png, unsigned long long a_size);
void FUN_14245f8e0(png_struct_def* a_png, const char* a_message);

struct png_struct_def
{
    unsigned char pad000[0x168];
    unsigned int avail_in;
    unsigned char pad16c[0x4];
    unsigned char* next_out;
    unsigned int avail_out;
    unsigned char pad17c[0x3c];
    unsigned char* zbuf;
    unsigned int zbuf_size;
};

void FUN_142468510(png_struct_def* a_png, unsigned long long a_size)
{
    if (a_png == 0) {
        return;
    }
    FUN_1424796f0(a_png, a_png->zbuf);
    if (a_size > 0xffffffff) {
        FUN_14245f8e0(a_png, "Attempt to set buffer size beyond max ignored");
        a_png->zbuf_size = 0xffffffff;
        a_size = 0xffffffff;
    } else {
        a_png->zbuf_size = static_cast<unsigned int>(a_size);
    }
    a_png->zbuf = static_cast<unsigned char*>(FUN_142479690(a_png, a_size));
    a_png->next_out = a_png->zbuf;
    a_png->avail_out = 0;
    a_png->avail_in = 0;
}
}   // namespace f4m_142468510
