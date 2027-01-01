#include "f4_common.h"
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "hkPlanarPrelude.h"

// @f4 0x14198aa00
// hkaAdditiveAnimationUtility::applyAdditiveTransform<1>   hkaadditiveanimationutility.inl:33
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_14198aa10 {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkaAdditiveAnimationUtility {
public:
    template <int T>
    static void applyAdditiveTransform(const hkQsTransformf& poseTransform, const hkQsTransformf& additiveTransform, hkQsTransformf& resultOut);
};

// src: PC_PDB_2019 0x14198aa10
template <>
void hkaAdditiveAnimationUtility::applyAdditiveTransform<1>(const hkQsTransformf& poseTransform, const hkQsTransformf& additiveTransform, hkQsTransformf& resultOut)
{
    hkVector4f extraTrans;
    extraTrans._setRotatedDir(additiveTransform.m_rotation, poseTransform.m_translation);
    resultOut.m_translation.setAdd(additiveTransform.m_translation, extraTrans);
    resultOut.m_rotation.setMul(additiveTransform.m_rotation, poseTransform.m_rotation);
    resultOut.m_scale.setMul(additiveTransform.m_scale, poseTransform.m_scale);
}
}   // namespace f4m_14198aa10
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14198ab00
// hkaAdditiveAnimationUtility::applyAdditiveTransform<2>   hkaadditiveanimationutility.inl:33
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_14198ab10 {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkaAdditiveAnimationUtility {
public:
    template <int T>
    static void applyAdditiveTransform(const hkQsTransformf& poseTransform, const hkQsTransformf& additiveTransform, hkQsTransformf& resultOut);
};

// src: PC_PDB_2019 0x14198ab10
template <>
void hkaAdditiveAnimationUtility::applyAdditiveTransform<2>(const hkQsTransformf& poseTransform, const hkQsTransformf& additiveTransform, hkQsTransformf& resultOut)
{
    hkVector4f extraTrans;
    extraTrans._setRotatedDir(poseTransform.m_rotation, additiveTransform.m_translation);
    resultOut.m_translation.setAdd(poseTransform.m_translation, extraTrans);
    resultOut.m_rotation.setMul(poseTransform.m_rotation, additiveTransform.m_rotation);
    resultOut.m_scale.setMul(poseTransform.m_scale, additiveTransform.m_scale);
}
}   // namespace f4m_14198ab10
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

