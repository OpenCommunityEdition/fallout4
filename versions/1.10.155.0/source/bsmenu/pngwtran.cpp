#include "f4_common.h"
#include <string.h>
#include "BSTArray.h"

// @f4 0x142483590
// png_do_write_transformations
namespace f4m_1424835a0 {
// Forward declarations of callees
void __fastcall png_warning(void* png_ptr, const char* message);
void __fastcall png_do_invert(void* row_info, char* row_buf);
void __fastcall png_do_swap(void* row_info, char* row_buf);
void __fastcall png_do_packswap(void* row_info, unsigned char* row_buf);
void __fastcall png_do_strip_channel(void* row_info, unsigned char* row_buf, unsigned int swap);
void __fastcall png_do_bgr(void* row_info, char* row_buf);
void __fastcall png_do_pack(void* row_info, unsigned char* row_buf, unsigned char sig_bits);
void __fastcall png_do_shift(void* row_info, unsigned char* row_buf, void* shift_ptr);
void __fastcall png_do_write_swap_alpha(void* row_info, unsigned char* row_buf);
void __fastcall png_do_write_invert_alpha(void* row_info, char* row_buf);

extern const char DAT_14302d580[];

// libpng png_struct (minimal fields we access)
struct png_struct_def {
    char pad_0[0x140];           // 0x000 - 0x13F
    void* vtable_fn;             // offset 0x140 (320) - function pointer
    char pad_148[0x10];          // 0x148 - 0x157
    unsigned int flags;          // offset 0x158 (344)
    unsigned int flags_0x15c;    // offset 0x15c (348)
    char pad_160[0xC0];          // 0x160 - 0x21F
    __int64 row_number;          // offset 0x220 (544)
    char pad_228[0x47];          // 0x228 - 0x26E
    unsigned char filler_value;  // offset 0x26f (623)
    unsigned char sig_bits;      // offset 0x270 (624)
    char pad_271[0x84];          // 0x271 - 0x2F4
    char shift_data[1];          // offset 0x2f5 (757)
};

// libpng png_row_info (minimal - we only pass it by pointer)
struct png_row_info_def {
    // fields not accessed directly here
};

void __fastcall png_do_write_transformations_f(png_struct_def* png_ptr, png_row_info_def* row_info)
{
    if (png_ptr != nullptr) {
        if ((png_ptr->flags_0x15c & 0x100000) != 0) {
            __int64 v4 = (__int64)png_ptr->vtable_fn;
            if (v4 != 0) {
                ((void(__fastcall*)(__int64, png_row_info_def*, __int64))v4)(
                    (__int64)png_ptr, row_info, png_ptr->row_number + 1LL);
            }
        }
        if ((png_ptr->flags_0x15c & 0x8000) != 0) {
            if ((png_ptr->filler_value & 5) != 0) {
                png_warning(png_ptr, DAT_14302d580);
                png_ptr->flags_0x15c &= ~0x8000u;
            }
            else {
                unsigned int v8 = png_ptr->flags >> 7;
                v8 = ~v8;
                v8 &= 1;
                png_do_strip_channel(row_info, (unsigned char*)(png_ptr->row_number + 1LL), v8);
            }
        }
        if ((png_ptr->flags_0x15c & 0x10000) != 0) {
            png_do_packswap(row_info, (unsigned char*)(png_ptr->row_number + 1LL));
        }
        if ((png_ptr->flags_0x15c & 4) != 0) {
            png_do_pack(row_info, (unsigned char*)(png_ptr->row_number + 1LL), png_ptr->sig_bits);
        }
        if ((png_ptr->flags_0x15c & 0x10) != 0) {
            png_do_swap(row_info, (char*)(png_ptr->row_number + 1LL));
        }
        if ((png_ptr->flags_0x15c & 8) != 0) {
            png_do_shift(row_info, (unsigned char*)(png_ptr->row_number + 1LL), &png_ptr->shift_data);
        }
        if ((png_ptr->flags_0x15c & 0x20000) != 0) {
            png_do_write_swap_alpha(row_info, (unsigned char*)(png_ptr->row_number + 1LL));
        }
        if ((png_ptr->flags_0x15c & 0x80000) != 0) {
            png_do_write_invert_alpha(row_info, (char*)(png_ptr->row_number + 1LL));
        }
        if ((png_ptr->flags_0x15c & 1) != 0) {
            png_do_bgr(row_info, (char*)(png_ptr->row_number + 1LL));
        }
        if ((png_ptr->flags_0x15c & 0x20) != 0) {
            png_do_invert(row_info, (char*)(png_ptr->row_number + 1LL));
        }
    }
}
}   // namespace f4m_1424835a0
