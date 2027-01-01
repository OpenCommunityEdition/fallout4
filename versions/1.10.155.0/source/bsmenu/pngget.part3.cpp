#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x1424656b0
// png_get_valid
namespace f4m_1424656c0 {
struct Object
{
    uint8_t unknown000[8];
    uint32_t value;
};

uint32_t png_get_valid_f(Object* object, const Object* other, uint32_t mask)
{
    if (object == nullptr || other == nullptr)
        return 0;
    return other->value & mask;
}
}   // namespace f4m_1424656c0

// @f4 0x1424656d0
// png_get_rowbytes
namespace f4m_1424656e0 {
struct Object
{
    uint8_t unknown000[0x10];
    void* result;
};

void* png_get_rowbytes_f(Object* object, Object* source)
{
    if (object != nullptr)
    {
        if (source != nullptr)
        {
            return source->result;
        }
    }
    return nullptr;
}
}   // namespace f4m_1424656e0

// @f4 0x1424656f0
// png_get_rows
namespace f4m_142465700 {
struct Source
{
    uint8_t unknown000[0x130];
    void* unknown130;
};

void* png_get_rows_f(void* object, Source* source)
{
    if (object != nullptr && source != nullptr)
        return source->unknown130;
    return nullptr;
}
}   // namespace f4m_142465700

// @f4 0x142465710
// png_get_image_width
namespace f4m_142465720 {
struct Arg1;

struct Arg1
{
	unsigned int u0;
};



unsigned int png_get_image_width_f(unsigned __int64 auiArg0, Arg1* apArg1)
{
	if (auiArg0)
	{
	if (apArg1)
	{
	return apArg1->u0;
	}
	}
	return 0;
}
}   // namespace f4m_142465720

// @f4 0x142465720
// png_get_image_height
namespace f4m_142465730 {
struct Owner;
struct Record {
    uint32_t unk00;
    uint32_t value;
};

// Returns record's value when both owner and record are present, else 0.
uint32_t png_get_image_height_f(const Owner* owner, const Record* record) {
    if (owner && record) {
        return record->value;
    }
    return 0;
}
}   // namespace f4m_142465730

// @f4 0x142465740
// png_get_bit_depth
namespace f4m_142465750 {
struct Object
{
    uint8_t unknown000[0x24];
    bool unknown024;
};

bool png_get_bit_depth_f(Object* object, Object* source)
{
    if (object != nullptr && source != nullptr)
        return source->unknown024;
    return false;
}
}   // namespace f4m_142465750

// @f4 0x142465760
// png_get_color_type
namespace f4m_142465770 {
struct Object
{
    uint8_t unknown000[0x25];
    uint8_t unknown025;
};

uint8_t png_get_color_type_f(void* object, Object* source)
{
    if (object != nullptr && source != nullptr)
        return source->unknown025;
    return 0;
}
}   // namespace f4m_142465770

// @f4 0x142465780
// png_get_filter_type
namespace f4m_142465790 {
struct Data
{
    uint8_t unknown000[0x27];
    uint8_t unknown027;
};

uint8_t png_get_filter_type_f(void* object, Data* data)
{
    if (object != nullptr && data != nullptr)
        return data->unknown027;
    return 0;
}
}   // namespace f4m_142465790

// @f4 0x1424657a0
// png_get_interlace_type
namespace f4m_1424657b0 {
struct Object
{
    uint8_t unknown000[0x28];
    uint8_t unknown028;
};

uint8_t png_get_interlace_type_f(Object* object, Object* source)
{
    if (object != nullptr && source != nullptr)
        return source->unknown028;
    return 0;
}
}   // namespace f4m_1424657b0

// @f4 0x1424657c0
// png_get_compression_type
namespace f4m_1424657d0 {
struct Arg1;

struct Arg1
{
	char pad00[0x26];
	unsigned char u26;
};



unsigned char png_get_compression_type_f(unsigned __int64 auiArg0, Arg1* apArg1)
{
	if (auiArg0)
	{
	if (apArg1)
	{
	return (unsigned char)apArg1->u26;
	}
	}
	return 0;
}
}   // namespace f4m_1424657d0

// @f4 0x1424657e0
// png_get_x_pixels_per_meter
namespace f4m_1424657f0 {
uint32_t png_get_x_pixels_per_meter_f(uint64_t arg1, uint64_t arg2)
{
    if (!(arg1 == 0)) {
        if (!(arg2 == 0)) {
            const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg2 + 0x8);
            if (!((value1 & 0x80) == 0)) {
                const uint8_t value2 = *reinterpret_cast<const uint8_t*>(arg2 + 0x90);
                if (!(value2 != 1)) {
                    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg2 + 0x88);
                    return value3;
                }
                return 0;
            }
            return 0;
        }
        return 0;
    }
    return 0;
}
}   // namespace f4m_1424657f0

// @f4 0x142465810
// png_get_y_pixels_per_meter
namespace f4m_142465820 {
uint32_t png_get_y_pixels_per_meter_f(uint64_t arg1, uint64_t arg2)
{
    if (!(arg1 == 0)) {
        if (!(arg2 == 0)) {
            const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg2 + 0x8);
            if (!((value1 & 0x80) == 0)) {
                const uint8_t value2 = *reinterpret_cast<const uint8_t*>(arg2 + 0x90);
                if (!(value2 != 1)) {
                    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg2 + 0x8c);
                    return value3;
                }
                return 0;
            }
            return 0;
        }
        return 0;
    }
    return 0;
}
}   // namespace f4m_142465820

// @f4 0x142465840
// png_get_pixels_per_meter
namespace f4m_142465850 {
int png_get_pixels_per_meter_f(int64_t argument1,int64_t argument2)



{

  int value1;

  

  if ((((argument1 == 0) || (argument2 == 0)) || ((*(uint8_t *)(argument2 + 8) & 0x80) == 0)) ||

     ((*(char *)(argument2 + 0x90) != '\x01' ||

      (value1 = *(int *)(argument2 + 0x88), value1 != *(int *)(argument2 + 0x8c))))) {

    value1 = 0;

  }

  return value1;

}
}   // namespace f4m_142465850

// @f4 0x1424658b0
// png_get_pixel_aspect_ratio_fixed
namespace f4m_1424658c0 {
struct Arg1;
struct Local8;

struct Arg1
{
	char pad00[0x8];
	unsigned char u8;
	char pad09[0x7f];
	unsigned int u88;
	unsigned int u8c;
};

struct Local8
{
	unsigned int u0;
	char pad04[0x4];
};

unsigned int png_muldiv(void*, unsigned int, unsigned int, unsigned int);

unsigned int png_get_pixel_aspect_ratio_fixed_f(unsigned __int64 auiArg0, Arg1* apArg1)
{
	Local8 kLocal8;
	if (auiArg0)
	{
	if (apArg1)
	{
	if ((apArg1->u8 & 0x80))
	{
	unsigned int v0 = apArg1->u88;
	if (v0)
	{
	unsigned int v1 = apArg1->u8c;
	if (v1)
	{
	if (v0 <= 0x7fffffff)
	{
	if (v1 <= 0x7fffffff)
	{
	unsigned int r0 = png_muldiv(&kLocal8, v1, 0x186a0, v0);
	if ((unsigned int)r0)
	{
	return kLocal8.u0;
	}
	}
	}
	}
	}
	}
	}
	}
	return 0;
}
}   // namespace f4m_1424658c0

// @f4 0x142465a10
// png_get_pixels_per_inch
namespace f4m_142465a20 {
int png_muldiv(__int64, int, int, int);

int png_get_pixels_per_inch_f(__int64 value, __int64 obj)
{
    unsigned int value2;
    __int64 value3;
    if (value == 0) goto done;
    if (obj == 0) goto done;
    if ((*(unsigned char*)((char*)obj + 8) & 128) == 0) goto done;
    if (*(unsigned char*)((char*)obj + 0x90) != 1) goto done;
    value2 = *(int*)((char*)obj + 0x88);
    if (value2 != *(int*)((char*)obj + 0x8c)) goto done;
    if (value2 <= 2147483647) goto done2;
    again:
    return 0;
    done:
    value2 = 0;
    done2:
    if ((unsigned int)png_muldiv((__int64)&value3, value2, 127, 5000) == 0) goto again;
    return (unsigned int)(int)value3;
}
}   // namespace f4m_142465a20

// @f4 0x142465a70
// png_get_x_pixels_per_inch
namespace f4m_142465a80 {
// src: reasoned name (resolves a form value from its runtime state).

extern "C" int32_t png_muldiv(int32_t* result, uint32_t valueId, int32_t minValue,
                                 int32_t maxValue);

struct FormState
{
    uint8_t m_auPad00[0x08];
    uint8_t m_uFlags08;                    // 0x08
    uint8_t m_auPad09[0x88 - 0x09];
    uint32_t m_uValueId88;                 // 0x88
    uint8_t m_auPad8c[0x90 - 0x8c];
    uint8_t m_uMode90;                     // 0x90
};

int32_t png_get_x_pixels_per_inch_f(void* owner, FormState* state)
{
    int32_t value;
    if (owner != 0 && state != 0 && (state->m_uFlags08 & 0x80) != 0 &&
        state->m_uMode90 == 1)
    {
        uint32_t valueId = state->m_uValueId88;
        if (valueId > 0x7fffffff)
            return 0;
        if (!png_muldiv(&value, valueId, 0x7f, 0x1388))
            goto fail;
    }
    else
    {
        if (!png_muldiv(&value, 0, 0x7f, 0x1388))
            goto fail;
    }
    return value;

fail:
    return 0;
}
}   // namespace f4m_142465a80
