#include "f4_common.h"
#include <math.h>

// @f4 0x140293330
// TESRegionNoiseFunction::CosineInterpolate   tesregionnoisefunction.cpp:237
namespace f4m_140293340 {
class TESRegionNoiseFunction {
public:
    virtual ~TESRegionNoiseFunction();
    unsigned short sPersistence;
    unsigned short sOctaves;

private:
    static float CosineInterpolate(float afVal1, float afVal2, float afFrac);
};

// src: PC_PDB_2019 0x140293340
float TESRegionNoiseFunction::CosineInterpolate(float afVal1, float afVal2, float afFrac)
{
    if (afFrac <= 0.0f)
        return afVal1;
    if (afFrac >= 1.0f)
        return afVal2;
    float fFactor = (1.0f - cosf(afFrac * 3.1415927f)) * 0.5f;
    return afVal1 * (1.0f - fFactor) + afVal2 * fFactor;
}
}   // namespace f4m_140293340

// @f4 0x140293790
// TESRegionNoiseFunction::GetValue   tesregionnoisefunction.cpp:52
namespace f4m_1402937a0 {
extern const float DAT_142c48d60;
struct HomogeneousPoint {
  float x;
  float y;
  float z;
};
extern void TESRegionNoiseFunction_GetValue(void *owner, float x, float y, bool first,
                          bool second);
// src: reasoned — normalizes a homogeneous point before forwarding its planar
// coordinates.
void ForwardNormalizedPoint(void *owner, const HomogeneousPoint *point,
                            bool first, bool second) {
  if (point->z != 0.0f) {
    float inverse = DAT_142c48d60 / point->z;
    TESRegionNoiseFunction_GetValue(owner, inverse * point->x, inverse * point->y, first, second);
  } else {
    TESRegionNoiseFunction_GetValue(owner, point->x, point->y, first, second);
  }
}
}   // namespace f4m_1402937a0
