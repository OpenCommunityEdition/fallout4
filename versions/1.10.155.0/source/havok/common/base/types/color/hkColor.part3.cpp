#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include "havok_base.h"

// @f4 0x1419cf110
// hkColor::rgbFromFloats   hkcolor.cpp:214
namespace f4m_1419cf120 {
class hkColor
{
public:
    static unsigned int rgbFromChars(unsigned char red, unsigned char green, unsigned char blue, unsigned char alpha);
    static unsigned int rgbFromFloats(float red, float green, float blue, float alpha);
};

// src: PC_PDB_2019 0x1419cf120
unsigned int hkColor::rgbFromFloats(float red, float green, float blue, float alpha)
{
    const hkUint8 redByte = static_cast<hkUint8>(hkMath::hkFloatToInt(red * 255.0f));
    const hkUint8 greenByte = static_cast<hkUint8>(hkMath::hkFloatToInt(green * 255.0f));
    const hkUint8 alphaByte = static_cast<hkUint8>(hkMath::hkFloatToInt(alpha * 255.0f));
    const hkUint8 blueByte = static_cast<hkUint8>(hkMath::hkFloatToInt(blue * 255.0f));
    return rgbFromChars(redByte, greenByte, blueByte, alphaByte);
}
}   // namespace f4m_1419cf120

// @f4 0x1419cf180
// hkColor::rgbFromHSV   hkcolor.cpp:266
namespace f4m_1419cf190 {
__declspec(noalias) void _HSVtoRGB(float& red, float& green, float& blue, float hue, float saturation, float value);

class hkColor
{
public:
    static unsigned int rgbFromFloats(float red, float green, float blue, float alpha);
    static unsigned int rgbFromHSV(float hue, float saturation, float value, float alpha);
};

// src: PC_PDB_2019 0x1419cf190
unsigned int hkColor::rgbFromHSV(float hue, float saturation, float value, float alpha)
{
    float red, green, blue;
    _HSVtoRGB(red, green, blue, hue, saturation, value);
    return rgbFromFloats(red, green, blue, alpha);
}
}   // namespace f4m_1419cf190
