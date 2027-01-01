#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "gamebryo/corelibs/nimain/nipoint2.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/regions/tesregionnoisefunction.h"
#include "shared/regions/tesregionpoint.h"

TESRegionNoiseFunction::~TESRegionNoiseFunction() {}

float TESRegionNoiseFunction::GetValue(const NiPoint3 &arCheck, bool abInterp, bool abSmooth) {
    if (arCheck.z != 0.0f)
        return GetValue(1.0f / arCheck.z * arCheck.x, 1.0f / arCheck.z * arCheck.y, abInterp, abSmooth);
    return GetValue(arCheck.x, arCheck.y, abInterp, abSmooth);
}

float TESRegionNoiseFunction::GetValue(const NiPoint2 &arCheck, bool abInterp, bool abSmooth) {
    return GetValue(arCheck.x, arCheck.y, abInterp, abSmooth);
}

float TESRegionNoiseFunction::GetValue(TESRegionPoint *arCheck, bool abInterp, bool abSmooth) {
    if (!arCheck)
        return 0.0f;
    return GetValue(arCheck->GetX(), arCheck->GetY(), abInterp, abSmooth);
}

float TESRegionNoiseFunction::CosineInterpolate(float afVal1, float afVal2, float afFrac) {
    if (afFrac <= 0.0f)
        return afVal1;
    if (afFrac >= 1.0f)
        return afVal2;
    float fCosf = cosf(afFrac * 3.1415927f);
    return (1.0f - (1.0f - fCosf) * 0.5f) * afVal1 + (1.0f - fCosf) * 0.5f * afVal2;
}
