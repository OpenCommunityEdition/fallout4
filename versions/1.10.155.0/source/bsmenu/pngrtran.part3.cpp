#include "f4_common.h"
#include <stdint.h>

// @f4 0x14245fe90
// png_set_background_fixed
namespace f4m_14245fea0 {
extern "C" void png_warning(void* self, const void* data);

// Data copied into the record when it is activated.
struct F4Source {
    uint64_t value;
    uint16_t tail;
};

extern const F4Source DAT_14302abb0;

struct F4Record {
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint32_t flags158;
    uint32_t flags15c;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint8_t  byte280;
    uint8_t  unk281;
    uint16_t unk282;
    uint32_t dword284;
    uint64_t qword288;
    uint16_t word290;
    uint16_t unk292;
    uint32_t unk294;
};

void png_set_background_fixed_f(F4Record* self, const F4Source* source, uint32_t kind, uint32_t enable, uint32_t extra)
{
    F4Record* p = self;
    if (!self)
        return;
    if (!kind) {
        png_warning(self, &DAT_14302abb0);
        return;
    }
    uint32_t flags = self->flags15c;
    flags = (flags & ~0x800000u) | 0x40080u;
    p->flags158 &= ~0x2000u;
    p->flags15c = flags;
    p->qword288 = source->value;
    p->word290 = source->tail;
    p->byte280 = (uint8_t)kind;
    p->dword284 = extra;
    if (enable)
        p->flags15c = flags | 0x100u;
    else
        p->flags15c = flags & ~0x100u;
}
}   // namespace f4m_14245fea0

// @f4 0x14245ff20
// png_set_background
namespace f4m_14245ff30 {
struct Tag {};

int png_fixed(void*, double, const char*, int);
void png_set_background_fixed_f(void*, void*, int, int, int);

void png_set_background_f(void* apArg1, void* apArg2, int apArg3, int apArg4, double apArg5, Tag)
{
    png_set_background_fixed_f(apArg1, apArg2, apArg3, apArg4, png_fixed(apArg1, apArg5, "png_set_background", apArg4));
}
}   // namespace f4m_14245ff30

// @f4 0x142464d50
// png_do_expand_16
namespace f4m_142464d60 {
struct PngRowInfo
{
    uint32_t width;
    size_t rowBytes;
    uint8_t colorType;
    uint8_t bitDepth;
    uint8_t channels;
    uint8_t pixelDepth;
};

void png_do_expand_16_f(PngRowInfo* info, uint8_t* row)
{
    const uint8_t paletteColorType = 3;
    if (info->bitDepth == 8 && info->colorType != paletteColorType) {
        uint8_t* source = row + info->rowBytes;
        row = source + info->rowBytes;
        while (row > source) {
            row[-2] = row[-1] = *--source;
            row -= 2;
        }
        info->rowBytes *= 2;
        info->bitDepth = 16;
        info->pixelDepth = info->channels * 16;
    }
}
}   // namespace f4m_142464d60
