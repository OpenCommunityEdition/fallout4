#include "f4_common.h"
#include <stdint.h>

// @f4 0x1429a9840
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_1429a9850 {
extern "C" float fBS2HkScaleSC;
extern "C" float vBS2HkScaleSC_f;
extern "C" float DAT_1458d0964;
extern "C" float DAT_1458d0968;

// src: reasoned name - copies the source float into the three component globals.
void bhkConvert_init_vBS2HkScaleSC()
{
    float v = fBS2HkScaleSC;
    vBS2HkScaleSC_f = v;
    DAT_1458d0964 = v;
    DAT_1458d0968 = v;
}
}   // namespace f4m_1429a9850

// @f4 0x1429a9870
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_1429a9880 {
extern "C" float fHk2BSScaleSC;
extern "C" float vHk2BSScaleSC_f;
extern "C" float DAT_1458d0954;
extern "C" float DAT_1458d0958;

// src: reasoned name - copies the source float into the three component globals.
void bhkConvert_init_vHk2BSScaleSC()
{
    float v = fHk2BSScaleSC;
    vHk2BSScaleSC_f = v;
    DAT_1458d0954 = v;
    DAT_1458d0958 = v;
}
}   // namespace f4m_1429a9880
