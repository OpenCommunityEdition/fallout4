#include "f4_common.h"


// @f4 0x14245a370
// png_reciprocal
namespace f4m_14245a380 {
extern const double DAT_14302a3f8;  // 1.0e10
extern const double DAT_142c68000;  // 0.5
extern const double DAT_142db9700;  // 2147483647.0
extern const double DAT_142db9708;  // -2147483648.0

double floor_f(double);

// Rounded integer reciprocal of val, 0 when it does not fit in an int.
// src: PDB 1.10.155
int png_reciprocal(int val)
{
    double recip = floor_f(DAT_14302a3f8 / (double)val + DAT_142c68000);

    if (DAT_142db9700 < recip || recip < DAT_142db9708)
        return 0;

    return (int)recip;
}
}   // namespace f4m_14245a380
