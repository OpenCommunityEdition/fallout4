#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "Setting.h"
#include <stdlib.h>
#include <windows.h>
#include "BSTArray.h"
#include <xmmintrin.h>

// @f4 0x141da5800
// DecalCaster::QLargeDecalWidth   decalcaster.cpp:35
namespace f4m_141da5810 {
extern float DAT_142c4b1d0;

float DecalCaster_QLargeDecalWidth()
{
    return DAT_142c4b1d0;
}
}   // namespace f4m_141da5810

// @f4 0x141da5810
// DecalCaster::QSmallDecalWidth   decalcaster.cpp:36
namespace f4m_141da5820 {
extern float DAT_142c66a64;

float DecalCaster_QSmallDecalWidth()
{
    return DAT_142c66a64;
}
}   // namespace f4m_141da5820

// @f4 0x141da5820
// DecalCaster::GenerateDecalLayerCollisions   decalcaster.cpp:46
namespace f4m_141da5830 {
// DecalCaster_GenerateDecalLayerCollisions: choose a bit mask for the given variant and, when requested,
// clear the reserved bit groups from it.
uint64_t DecalCaster_GenerateDecalLayerCollisions(int index, bool filter)
{
    uint64_t mask = 0;
    switch (index)
    {
    case 0:
        mask = 0x20026636ULL;
        break;
    case 1:
        mask = 0x340000100ULL;
        break;
    }

    if (filter)
        return mask & 0xfffffffcfffffeffULL;
    return mask;
}
}   // namespace f4m_141da5830

// @f4 0x142af7e70
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142af7e80 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142af7e80

// @f4 0x142af7e90
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142af7ea0 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_1465441f4;
extern float DAT_1465441f8;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_1465441f4 = fBS2HkScaleSC_f;
	DAT_1465441f8 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142af7ea0
