#include "havok/animation/animation/animation/util/hkaadditiveanimationutility.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/qstransform/hkqstransformf.h"
#include "havok/common/base/math/quaternion/hkquaternionf.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/animation/animation/animation/hkaanimationbinding.h"
#include "havok/source/animation/animation/mapper/hkaskeletonmapper.h"
#include "havok/source/animation/animation/mapper/hkaskeletonmapperdata.h"
#include "havok/source/animation/animation/rig/hkabone.h"
#include "havok/source/animation/animation/rig/hkaskeleton.h"
#include "havok/source/animation/animation/rig/hkaskeletonutils.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkrefptr.h"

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

void hkaSkeletonMapper::setMulWithScaling(hkaSkeletonMapperData::MappingType type, hkQsTransformf &dst, const hkQsTransformf &map,
    const hkQsTransformf &src) {
    dst.m_translation.setAddMul(map.m_translation, src.m_translation, *reinterpret_cast<const hkSimdFloat32 *>(&map.m_scale));
    dst.m_rotation.setMul(map.m_rotation, src.m_rotation);
    dst.m_scale = src.m_scale;
}

void hkaSkeletonMapper::initializeBindingMaps(const hkaAnimationBinding *binding, hkArray<short,
    hkContainerHeapAllocator> &srcBoneToTrackIndicesOut, hkArray<short, hkContainerHeapAllocator> &dstBoneToTrackIndicesOut,
    hkArray<short, hkContainerHeapAllocator> &dstTrackToBoneIndicesOut) const {
    srcBoneToTrackIndicesOut.clear();
    dstTrackToBoneIndicesOut.clear();
    dstBoneToTrackIndicesOut.clear();
    const hkaSkeleton *skeletonA = m_mapping.m_skeletonA.val();
    const hkaSkeleton *skeletonB = m_mapping.m_skeletonB.val();
    srcBoneToTrackIndicesOut.setSize(skeletonA->m_bones.getSize(), -1);
    for (short t = 0; t < binding->m_transformTrackToBoneIndices.getSize(); ++t)
        srcBoneToTrackIndicesOut[binding->m_transformTrackToBoneIndices[t]] = t;
    dstBoneToTrackIndicesOut.setSize(skeletonB->m_bones.getSize(), -1);
    for (short i = 0; i < m_mapping.m_simpleMappings.getSize(); ++i) {
        if (srcBoneToTrackIndicesOut[m_mapping.m_simpleMappings[i].m_boneA] >= 0) {
            short boneB = m_mapping.m_simpleMappings[i].m_boneB;
            dstTrackToBoneIndicesOut.pushBack(boneB);
        }
    }
    for (short c = 0; c < m_mapping.m_chainMappings.getSize(); ++c) {
        hkArray<short, hkContainerHeapAllocator> chainA;
        hkArray<short, hkContainerHeapAllocator> chainB;
        if (!hkaSkeletonUtils::getBoneChain(*skeletonA, m_mapping.m_chainMappings[c].m_startBoneA,
            m_mapping.m_chainMappings[c].m_endBoneA, chainA))
            continue;
        if (!hkaSkeletonUtils::getBoneChain(*skeletonB, m_mapping.m_chainMappings[c].m_startBoneB,
            m_mapping.m_chainMappings[c].m_endBoneB, chainB))
            continue;
        bool complete = true;
        for (int b = 0; b < chainA.getSize(); ++b) {
            if (srcBoneToTrackIndicesOut[chainA[b]] < 0) {
                complete = false;
                break;
            }
        }
        if (!complete)
            continue;
        for (int iValue = 0; iValue < chainB.getSize(); ++iValue) {
            short bone = chainB[iValue];
            dstTrackToBoneIndicesOut.pushBack(bone);
        }
    }
    dstBoneToTrackIndicesOut.setSize(skeletonB->m_bones.getSize(), -1);
    for (short otherT = 0; otherT < dstTrackToBoneIndicesOut.getSize(); ++otherT)
        dstBoneToTrackIndicesOut[dstTrackToBoneIndicesOut[otherT]] = otherT;
}

void hkaSkeletonMapper::combineSparsePoseWithFullPose(const hkQsTransformf *sparsePose, const hkQsTransformf *fullPose,
    const short *sparsePoseBoneToTrackIndices, int startBoneIndex, int numBones, hkaAnimationBinding::BlendHint additiveHint,
    hkQsTransformf *sparseMulFull_sparseOut) {
    if (!sparsePoseBoneToTrackIndices) {
        for (int i = 0; i < numBones; ++i)
            hkaAdditiveAnimationUtility::applyAdditiveTransform(fullPose[startBoneIndex + i], sparsePose[i], additiveHint,
                sparseMulFull_sparseOut[i]);
    } else {
        hkQsTransformf trackTransform;
        for (int j = 0; j < numBones; ++j) {
            short index = sparsePoseBoneToTrackIndices[j];
            if (index >= 0) {
                trackTransform = sparsePose[index];
                hkaAdditiveAnimationUtility::applyAdditiveTransform(fullPose[j], trackTransform, additiveHint,
                    sparseMulFull_sparseOut[index]);
            }
        }
    }
}

void hkaSkeletonMapper::combinedPoseFromAdditivePoseAndReferencePose(const hkQsTransformf *apQsTransformf,
                                                                     const hkQsTransformf *apQsTransformf2, const short *apValue,
                                                                     int aiValue, int aiValue2, hkaAnimationBinding::BlendHint aeBlendHint,
                                                                     hkQsTransformf *apQsTransformf3) {
    combineSparsePoseWithFullPose(apQsTransformf, apQsTransformf2, apValue, aiValue, aiValue2, aeBlendHint, apQsTransformf3);
}
