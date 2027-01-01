#include "f4_common.h"
#include <math.h>

// @f4 0x141ba98d0
// NiColor::Clamp   nicolor.cpp:47
namespace f4m_141ba98e0 {
struct Color_141ba98e0 {
    float r;
    float g;
    float b;
};

// src: reasoned; clamps each channel to at most 1. Name unknown.
void NiColor_Clamp(Color_141ba98e0* color)
{
    if (color->r > 1.0f) {
        color->r = 1.0f;
    }
    if (color->g > 1.0f) {
        color->g = 1.0f;
    }
    if (color->b > 1.0f) {
        color->b = 1.0f;
    }
}
}   // namespace f4m_141ba98e0
