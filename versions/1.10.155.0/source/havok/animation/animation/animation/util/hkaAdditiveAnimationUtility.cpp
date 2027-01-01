#include "havok/animation/animation/animation/util/hkaadditiveanimationutility.h"
#include "havok/common/base/math/qstransform/hkqstransformf.h"

void hkaAdditiveAnimationUtility::createAdditiveFromPose(const hkaAdditiveAnimationUtility::Input &input, hkQsTransformf *deltaOut) {
    for (int iValue = input.m_numberOfPoses - 1; iValue >= 0; --iValue) {
        for (int t = 0; t < input.m_numberOfTransformTracks; ++t)
            computeDefaultAdditiveTransform(input.m_originalData[iValue * input.m_numberOfTransformTracks + t], input.m_baseData[t],
                deltaOut[iValue * input.m_numberOfTransformTracks + t]);
    }
}

void hkaAdditiveAnimationUtility::createAdditiveFromAnimation(const hkaAdditiveAnimationUtility::Input &input, hkQsTransformf *deltaOut) {
    for (int iValue = input.m_numberOfPoses - 1; iValue >= 0; --iValue) {
        for (int t = 0; t < input.m_numberOfTransformTracks; ++t)
            computeDefaultAdditiveTransform(input.m_originalData[iValue * input.m_numberOfTransformTracks + t],
                input.m_baseData[iValue * input.m_numberOfTransformTracks + t], deltaOut[iValue * input.m_numberOfTransformTracks + t]);
    }
}
