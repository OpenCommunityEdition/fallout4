#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1420078b0
// `anonymous namespace'::GetClampedSourceWSCounterActAngle   bsdirectatmodifierutils.cpp:36
namespace f4m_1420078c0 {
float GetClampedSourceWSCounterActAngle_f(float value, float limit)
{
    if (limit > 0.0f)
    {
        if (value < 0.0f)
            return 0.0f;
        if (value > limit)
            return limit;
        return value;
    }
    if (value < limit)
        return limit;
    if (value > 0.0f)
        return 0.0f;
    return value;
}
}   // namespace f4m_1420078c0

// @f4 0x1420078e0
// hkMath::clamp<float,int,float>   hkssemathfuncs.inl:889
namespace f4m_1420078f0 {
float hkMath_clamp(float value, int minValue, float maxValue)
{
    float minFloat = (float)minValue;
    if (value < minFloat)
        return minFloat;
    if (value > maxValue)
        return maxValue;
    return value;
}
}   // namespace f4m_1420078f0

// @f4 0x142007900
// hkMath::clamp<float,float,int>   hkssemathfuncs.inl:889
namespace f4m_142007910 {
float hkMath_clamp_2(float x, float mi, int ma)
{
    if (x < mi)
        return mi;
    float limit = static_cast<float>(ma);
    if (x > limit)
        return limit;
    return x;
}
}   // namespace f4m_142007910

// @f4 0x142007e10
// `anonymous namespace'::WrapForNoYawLimit   bsdirectatmodifierutils.cpp:152
namespace f4m_142007e20 {
class BSDirectAtModifier {
public:
    char modifierState[0xc4];
    float m_headingOffset;
};

extern hkBool HasHeadingLimits(const BSDirectAtModifier& arMod);
namespace BSCustomUtils { void Wrap(float& arVal, float aMinC, float aMaxC); }

// External linkage retains the standalone definition of the unit-local function.
// src: PC_PDB_2019 0x142007e20
hkBool WrapForNoYawLimit(BSDirectAtModifier& arMod, float& aYawTargetOffset)
{
    const float pi = 3.14159265358979323846f;
    hkBool adjusted = false;
    if (!HasHeadingLimits(arMod) &&
        (hkMath::fabs(aYawTargetOffset) > pi / 2 || hkMath::fabs(arMod.m_headingOffset) > pi / 2)) {
        float wrappedHeading = aYawTargetOffset;
        float wrappedOffset = arMod.m_headingOffset;
        BSCustomUtils::Wrap(wrappedHeading, 0.0f, 2 * pi);
        BSCustomUtils::Wrap(wrappedOffset, 0.0f, 2 * pi);
        if (hkMath::fabs(wrappedHeading - wrappedOffset) < pi) {
            aYawTargetOffset = wrappedHeading;
            adjusted = true;
            arMod.m_headingOffset = wrappedOffset;
        }
    }
    return adjusted;
}
}   // namespace f4m_142007e20
