#include "f4_common.h"


// 1.10.163: 0x14247a8f0
namespace f4m_14247a8f0 {
typedef unsigned char png_byte;
typedef png_byte* png_bytep;
typedef const png_byte* png_const_bytep;
typedef uint32_t png_uint_32;
typedef size_t png_size_t;

typedef struct png_row_info_struct
{
    png_uint_32 width;
    png_size_t rowbytes;
    png_byte color_type;
    png_byte bit_depth;
    png_byte channels;
    png_byte pixel_depth;   // +0x13
} png_row_info, *png_row_infop;

// src: libpng 1.5.13 pngrutil.c
extern "C" void png_read_filter_row_up(png_row_infop row_info, png_bytep row, png_const_bytep prev_row)
{
    png_size_t i;
    png_size_t istop = row_info->rowbytes;
    png_bytep rp = row;
    png_const_bytep pp = prev_row;

    for (i = 0; i < istop; i++) {
        *rp = (png_byte)(((int)(*rp) + (int)(*pp++)) & 0xff);
        rp++;
    }
}
}   // namespace f4m_14247a8f0
