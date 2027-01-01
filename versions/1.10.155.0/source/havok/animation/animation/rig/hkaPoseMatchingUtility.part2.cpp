#include "f4_common.h"
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_f
extern "C" __declspec(align(16)) const int hkVector4fComparison_maskToComparison_f[64];
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1418a56f0
// hkaPoseMatchingUtility::addCandidatePose   hkaposematchingutility.cpp:148
#pragma push_macro("HK_MASKTOCMP_F")
#pragma push_macro("g_intVectorConstants")
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkVector4Comparison_maskToLastIndex")
namespace f4m_1418a5700 {
#define g_vectorfConstants g_vectorfConstants_f
#define g_intVectorConstants g_intVectorConstants_f
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_f
#define hkVector4Comparison_maskToLastIndex hkVector4Comparison_maskToLastIndex_f
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf


class hkaAnimationBinding;
class hkaPoseMatchingUtility {
    struct CandidatePoseInfo {
        hkQuaternionf m_reference;
        struct __declspec(align(16)) BindingSample {
            const hkaAnimationBinding *m_binding;
            float m_time;
        } m_sample;
        CandidatePoseInfo() {}
        CandidatePoseInfo(const CandidatePoseInfo &other) : m_reference(other.m_reference) {
            hkString::memCpy16<sizeof(m_sample)>(&m_sample, &other.m_sample);
        }
    };
    hkArray<CandidatePoseInfo> m_candidatePoses;
    hkVector4f m_rotationAxis;
    short m_rootBoneIdx, m_otherBoneIdx, m_anotherBoneIdx;
    void computeOrientation(const hkQsTransformf*, hkQuaternionf&) const;
public:
    int addCandidatePose(const hkQsTransformf *, const hkaAnimationBinding *, float);
};

int hkaPoseMatchingUtility::addCandidatePose(const hkQsTransformf *poseModelSpace,
    const hkaAnimationBinding *binding, float time) {
    CandidatePoseInfo candidate;
    candidate.m_sample.m_binding = binding;
    candidate.m_sample.m_time = time;
    computeOrientation(poseModelSpace, candidate.m_reference);
    const hkVector4f &rotationAxis = m_rotationAxis;
    const int &axisIndex = (1u << rotationAxis.getIndexOfMaxAbsComponent<3>()) & 3u;
    hkVector4f direction = hkMatrix3f::getIdentity().getColumn(axisIndex);
    direction._setRotatedDir(candidate.m_reference, direction);
    hkVector4f z, x;
    z.setCross(direction, rotationAxis);
    z.normalize<3>();
    x.setCross(rotationAxis, z);
    hkRotationf rotation;
    rotation.setCols(x, rotationAxis, z);
    hkQuaternionf twist, inverse;
    twist.set(rotation);
    inverse.setInverse(twist);
    candidate.m_reference.setMul(inverse, candidate.m_reference);
    m_candidatePoses.pushBack(candidate);
    return m_candidatePoses.getSize() - 1;
}
}   // namespace f4m_1418a5700
#pragma pop_macro("HK_MASKTOCMP_F")
#pragma pop_macro("g_intVectorConstants")
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkVector4Comparison_maskToLastIndex")
