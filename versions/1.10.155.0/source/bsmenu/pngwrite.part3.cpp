#include "f4_common.h"
#include <stdint.h>

// @f4 0x14245d8a0
// png_convert_from_time_t
namespace f4m_14245d8b0 {
// The C runtime's broken-down time and its UTC conversion (declared here: <time.h> marks it deprecated).
struct tm
{
	int tm_sec;
	int tm_min;
	int tm_hour;
	int tm_mday;
	int tm_mon;
	int tm_year;
	int tm_wday;
	int tm_yday;
	int tm_isdst;
};

extern "C" tm* _gmtime64(const int64_t* a_time);

// Fills a compact UTC date-time (year, month 1-12, day, hour, minute, second) from a 64-bit time value.

struct DateTime
{
	uint16_t year;   // 00
	uint8_t month;   // 02
	uint8_t day;     // 03
	uint8_t hour;    // 04
	uint8_t minute;  // 05
	uint8_t second;  // 06
};

void png_convert_from_time_t_f(DateTime* a_out, int64_t a_time)
{
	tm* utc = _gmtime64(&a_time);
	a_out->year = (uint16_t)(utc->tm_year + 1900);
	a_out->month = (uint8_t)(utc->tm_mon + 1);
	a_out->day = (uint8_t)utc->tm_mday;
	a_out->hour = (uint8_t)utc->tm_hour;
	a_out->minute = (uint8_t)utc->tm_min;
	a_out->second = (uint8_t)utc->tm_sec;
}
}   // namespace f4m_14245d8b0

// @f4 0x14245dc70
// png_set_filter
namespace f4m_14245dc80 {
struct PngState {
    uint8_t padding_0[0x200];
    size_t rowBytes;
    uint8_t padding_208[0x10];
    uint8_t* previousRow;
    uint8_t* currentRow;
    uint8_t* subRow;
    uint8_t* upRow;
    uint8_t* averageRow;
    uint8_t* paethRow;
    uint8_t padding_248[0x26];
    uint8_t filterMask;
    uint8_t padding_26f[0x1b9];
    uint32_t mngFeatures;
};

void png_warning_f(PngState* state, const char* message);
__declspec(noreturn) void png_error(PngState* state, const char* message);
uint8_t* png_malloc(PngState* state, size_t size);

void png_set_filter_f(PngState* state, int method, int filters)
{
    if (state == 0)
        return;
    if ((state->mngFeatures & 4) != 0 && method == 0x40)
        method = 0;
    if (method != 0)
        png_error(state, "Unknown custom filter method");
    switch (static_cast<uint8_t>(filters)) {
    case 5:
    case 6:
    case 7:
        png_warning_f(state, "Unknown row filter for method 0");
    case 0:
        state->filterMask = 8;
        break;
    case 1:
        state->filterMask = 0x10;
        break;
    case 2:
        state->filterMask = 0x20;
        break;
    case 3:
        state->filterMask = 0x40;
        break;
    case 4:
        state->filterMask = 0x80;
        break;
    default:
        state->filterMask = static_cast<uint8_t>(filters);
        break;
    }
    if (state->currentRow != 0) {
        if ((state->filterMask & 0x10) != 0 && state->subRow == 0) {
            state->subRow = png_malloc(state, state->rowBytes + 1);
            state->subRow[0] = 1;
        }
        if ((state->filterMask & 0x20) != 0 && state->upRow == 0) {
            if (state->previousRow == 0) {
                png_warning_f(state, "Can't add Up filter after starting");
                state->filterMask &= 0xdf;
            } else {
                state->upRow = png_malloc(state, state->rowBytes + 1);
                state->upRow[0] = 2;
            }
        }
        if ((state->filterMask & 0x40) != 0 && state->averageRow == 0) {
            if (state->previousRow == 0) {
                png_warning_f(state, "Can't add Average filter after starting");
                state->filterMask &= 0xbf;
            } else {
                state->averageRow = png_malloc(state, state->rowBytes + 1);
                state->averageRow[0] = 3;
            }
        }
        if ((state->filterMask & 0x80) != 0 && state->paethRow == 0) {
            if (state->previousRow == 0) {
                png_warning_f(state, "Can't add Paeth filter after starting");
                state->filterMask &= 0x7f;
            } else {
                state->paethRow = png_malloc(state, state->rowBytes + 1);
                state->paethRow[0] = 4;
            }
        }
        if (state->filterMask == 0)
            state->filterMask = 8;
    }
}
}   // namespace f4m_14245dc80

// @f4 0x14245e650
// png_set_compression_window_bits
namespace f4m_14245e660 {
uint8_t png_warning_f(int64_t, char *);

void png_set_compression_window_bits_f(int64_t a1,int a2)
{
    char *v1;

    if (a1 == 0) {
        return;
    }
    if (!(a2 <= 0xf)) {
        v1 = "Only compression windows <= 32k supported by PNG";
    }
    else {
        if (8 <= a2) goto LAB_14245e693;
        v1 = "Only compression windows >= 256 supported by PNG";
    }
    png_warning_f(a1,v1);
LAB_14245e693:
    if (a2 == 8) {
        png_warning_f(a1,"Compression window is being reset to 512");
        a2 = 9;
    }
    *(uint32_t *)(a1 + 0x158) = *(uint32_t *)(a1 + 0x158) | 8;
    *(int *)(a1 + 0x1d0) = a2;
    return;
}
}   // namespace f4m_14245e660

// @f4 0x14245e6c0
// png_set_compression_method
namespace f4m_14245e6d0 {
extern "C" void png_warning_f(void* self, const char* message);

extern "C" void png_set_compression_method_f(void* self, uint32_t method)
{
    if (self == nullptr) {
        return;
    }
    if (method != 8) {
        png_warning_f(self, "Only compression method 8 is supported by PNG");
    }
    *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x158) |= 0x10;
    *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x1CC) = method;
}
}   // namespace f4m_14245e6d0

// @f4 0x14245e760
// png_set_text_compression_window_bits
namespace f4m_14245e770 {
uint8_t png_warning_f(int64_t, char *);

void png_set_text_compression_window_bits_f(int64_t a1,int a2)
{
    char *v1;

    if (a1 == 0) {
        return;
    }
    if (!(a2 <= 0xf)) {
        v1 = "Only compression windows <= 32k supported by PNG";
    }
    else {
        if (8 <= a2) goto LAB_14245e7a3;
        v1 = "Only compression windows >= 256 supported by PNG";
    }
    png_warning_f(a1,v1);
LAB_14245e7a3:
    if (a2 == 8) {
        png_warning_f(a1,"Text compression window is being reset to 512");
        a2 = 9;
    }
    *(uint32_t *)(a1 + 0x158) = *(uint32_t *)(a1 + 0x158) | 0x8000000;
    *(int *)(a1 + 0x1e4) = a2;
    return;
}
}   // namespace f4m_14245e770

// @f4 0x14245e7d0
// png_set_text_compression_method
namespace f4m_14245e7e0 {
typedef struct png_struct png_struct;

// png_warning(stream, message) // src: HINTS.txt call graph
extern void png_warning_f(png_struct *png_ptr, const char *message);
extern const char DAT_14302aa98[];  // "Only compression method 8 is supported by PNG"

// png_set_text_compression_method_f: sets the compression method on a PNG stream. Only method 8
// (deflate) is valid; anything else goes through png_warning first.
// src: reasoned
void png_set_text_compression_method_f(png_struct *png_ptr, int compression_method)
{
    if (png_ptr == nullptr) {
        return;
    }

    if (compression_method != 8) {
        png_warning_f(png_ptr, DAT_14302aa98);
    }

    *(uint32_t *)((uint8_t *)png_ptr + 0x158) |= 0x10000000u;
    *(uint32_t *)((uint8_t *)png_ptr + 0x1e0) = (uint32_t)compression_method;
}
}   // namespace f4m_14245e7e0

// @f4 0x14245f210
// png_write_png
namespace f4m_14245f220 {
extern "C" void png_write_info(void* self);
extern "C" void png_set_invert_mono(void* self);
extern "C" void png_set_shift(void* self, void* arg);
extern "C" void png_set_packing(void* self);
extern "C" void png_set_swap_alpha(void* self);
extern "C" void png_set_filler(void* self, uint32_t a, uint32_t b);
extern "C" void png_set_bgr(void* self);
extern "C" void png_set_swap(void* self);
extern "C" void png_set_packswap(void* self);
extern "C" void png_set_invert_alpha(void* self);
extern "C" void png_write_image(void* self, void* arg);
extern "C" void png_write_end(void* self, void* arg);

struct Cls_14245f220 {
    uint8_t unk00[8];
    uint32_t flags;
    uint8_t unk0c[0x4c];
    uint8_t unk58[0xd8];
    void* unk130;
};

extern "C" void png_write_png_f(Cls_14245f220* self, Cls_14245f220* other, uint32_t flags)
{
    if (self == nullptr) {
        return;
    }
    if (other == nullptr) {
        return;
    }
    png_write_info(self);
    if (flags & 0x20U) {
        png_set_invert_mono(self);
    }
    if ((flags & 0x40U) && (other->flags & 2U)) {
        png_set_shift(self, &other->unk58);
    }
    if (flags & 4U) {
        png_set_packing(self);
    }
    if (flags & 0x100U) {
        png_set_swap_alpha(self);
    }
    if (flags & 0x1000U) {
        png_set_filler(self, 0, 1);
    } else if (flags & 0x800U) {
        png_set_filler(self, 0, 0);
    }
    if (flags & 0x80U) {
        png_set_bgr(self);
    }
    if (flags & 0x200U) {
        png_set_swap(self);
    }
    if (flags & 8U) {
        png_set_packswap(self);
    }
    if (flags & 0x400U) {
        png_set_invert_alpha(self);
    }
    if (other->flags & 0x8000U) {
        png_write_image(self, other->unk130);
    }
    png_write_end(self, other);
}
}   // namespace f4m_14245f220

// @f4 0x14245f310
// png_create_write_struct
namespace f4m_14245f320 {
void png_create_write_struct_2(void* a, void* b, void* c, void* d, void* e, void* f, void* g);

void png_create_write_struct_f(void* a, void* b, void* c, void* d)
{
    png_create_write_struct_2(a, b, c, d, 0, 0, 0);
}
}   // namespace f4m_14245f320
