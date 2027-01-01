#include "f4_common.h"
#include <float.h>
#include <math.h>
#include "NiPoint3.h"
#include "BSSpinLock.h"
#include "BSSimpleList.h"
#include "TESForm.h"
#include "NiRefObject.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <xmmintrin.h>

// @f4 0x14010d950
// NiPoint3::UnitizeGetLength   nipoint3.h:534
namespace f4m_14010d960 {
extern const float DAT_142c4b190;
extern const float DAT_142c48d60;

class NiPoint3
{
public:
    float x;
    float y;
    float z;

    float UnitizeGetLength();
};

// src: PC_PDB_2019 0x14010d960
float NiPoint3::UnitizeGetLength()
{
    float length = sqrtf(x * x + y * y + z * z);
    if (length > DAT_142c4b190)
    {
        float scale = DAT_142c48d60 / length;
        x *= scale;
        y *= scale;
        z *= scale;
        return length;
    }
    x = 0.0f;
    y = 0.0f;
    z = 0.0f;
    return 0.0f;
}
}   // namespace f4m_14010d960
