#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/qstransform/hkqstransformf.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/animation/animation/animation/hkaanimationbinding.h"
#include "havok/source/animation/animation/mapper/hkaskeletonmapper.h"
#include "havok/source/animation/animation/mapper/hkaskeletonmapperdata.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"

hkaSkeletonMapper::hkaSkeletonMapper(const hkaSkeletonMapperData &arHkaSkeletonMapperData) {
    m_mapping = arHkaSkeletonMapperData;
}

hkaSkeletonMapper::~hkaSkeletonMapper() {}

void hkaSkeletonMapper::mapPoseLocalSpace(const hkQsTransformf *apQsTransformf, hkQsTransformf *apQsTransformf2,
                                          hkaAnimationBinding::BlendHint aeBlendHint) const {
    mapPoseLocalSpace(apQsTransformf, apQsTransformf2, 0, 0, aeBlendHint, 0, 0);
}

void hkaSkeletonMapper::mapPoseLocalSpace(const hkQsTransformf *apQsTransformf, hkQsTransformf *apQsTransformf2,
                                          const hkArray<short, hkContainerHeapAllocator> &arArray,
                                          hkaAnimationBinding::BlendHint aeBlendHint, bool abValue, const float *apValue,
                                          float *apValue2) const {
    mapPoseLocalSpaceInternal(m_mapping, apQsTransformf, apQsTransformf2, 0, 0, arArray, aeBlendHint, abValue, apValue, apValue2);
}

void hkaSkeletonMapper::mapPoseLocalSpace(const hkQsTransformf *apQsTransformf, hkQsTransformf *apQsTransformf2, const short *apValue,
                                          const short *apValue2, const hkArray<short, hkContainerHeapAllocator> &arArray,
                                          hkaAnimationBinding::BlendHint aeBlendHint, bool abValue, const float *apValue3,
                                          float *apValue4) const {
    mapPoseLocalSpaceInternal(m_mapping, apQsTransformf, apQsTransformf2, apValue, apValue2, arArray, aeBlendHint, abValue, apValue3,
        apValue4);
}

void hkaSkeletonMapper::mapExtractedMotion(const hkQsTransformf &arQsTransformf, hkQsTransformf &arQsTransformf2) const {
    setMulWithScaling(m_mapping.m_mappingType, arQsTransformf2, m_mapping.m_extractedMotionMapping, arQsTransformf);
}

void hkaSkeletonMapper::combinedPoseFromAdditivePoseAndReferencePose(const hkQsTransformf *apQsTransformf,
                                                                     const hkQsTransformf *apQsTransformf2, const short *apValue,
                                                                     int aiValue, int aiValue2, hkaAnimationBinding::BlendHint aeBlendHint,
                                                                     hkQsTransformf *apQsTransformf3) {
    combineSparsePoseWithFullPose(apQsTransformf, apQsTransformf2, apValue, aiValue, aiValue2, aeBlendHint, apQsTransformf3);
}
