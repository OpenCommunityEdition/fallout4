#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/math/qstransform/hkqstransformf.h"
#include "havok/common/base/math/quaternion/hkquaternionf.h"
#include "havok/source/animation/animation/animation/hkaanimation.h"
#include "havok/source/animation/animation/animation/mirrored/hkamirroredskeleton.h"
#include "havok/source/animation/animation/rig/hkapose.h"
#include "havok/source/animation/animation/rig/hkaskeleton.h"
#include "havok/source/common/base/container/array/hkarray.h"

namespace hkString { void memCpy(void *, const void *, int); }

const hkaSkeleton::Partition *hkaMirroredSkeleton::getPartitions() const {
    return m_partitions;
}

int hkaMirroredSkeleton::getNumPartitions() const {
    return m_numPartitions;
}

void hkaMirroredSkeleton::mirrorRegularBone(hkQsTransformf &arQsTransformf, int aiValue) const {
    mirrorPairedBone(arQsTransformf, aiValue, false);
}

void hkaMirroredSkeleton::mirrorAdditiveBone(hkQsTransformf &arQsTransformf, int aiValue) const {
    mirrorPairedBone(arQsTransformf, aiValue, true);
}

void hkaMirroredSkeleton::mirrorExtractedMotion(hkQsTransformf &arQsTransformf) const {
    mirrorPairedBone(arQsTransformf, 0, true);
}

void hkaMirroredSkeleton::setPartitionPairMap(const short *apValue, int aiValue) {
    hkString::memCpy(m_partitionPairMap, apValue, aiValue + aiValue);
}

short hkaMirroredSkeleton::getPartitionPair(short asValue) const {
    if (asValue < 0)
        return -1;
    return m_partitionPairMap[asValue];
}

short hkaMirroredSkeleton::getBonePair(short asValue) const {
    if (asValue < 0)
        return -1;
    return m_bonePairMap[asValue];
}

const short *hkaMirroredSkeleton::getBonePairMap() const {
    return m_bonePairMap;
}

const hkQuaternionf *hkaMirroredSkeleton::getInvariants() const {
    return m_boneInvariants;
}

void hkaMirroredSkeleton::setBonePair(short asValue, short asValue2) {
    m_bonePairMap[asValue] = asValue2;
    m_bonePairMap[asValue2] = asValue;
}

void hkaMirroredSkeleton::setBonePairMap(const short *apValue, int aiValue) {
    hkString::memCpy(m_bonePairMap, apValue, aiValue + aiValue);
}

void hkaMirroredSkeleton::computeBonePairingFromNames(const hkArrayBase<hkStringPtr> &arArrayBase,
                                                      const hkArrayBase<hkStringPtr> &arArrayBase2) {
    computeBonePairingFromNames(arArrayBase, arArrayBase2, m_skeleton, m_bonePairMap);
}

void hkaMirroredSkeleton::computePartitionPairingFromNames(const hkArrayBase<hkStringPtr> &arArrayBase,
                                                           const hkArrayBase<hkStringPtr> &arArrayBase2) {
    computePartitionPairingFromNames(arArrayBase, arArrayBase2, m_skeleton, m_partitionPairMap);
}

void hkaMirroredSkeleton::setAllBoneInvariantsFromSymmetricPose(const hkQuaternionf &arQuaternionf, float afValue,
                                                                const hkaPose &arHkaPose) {
    setAllBoneInvariantsFromSymmetricPose(arQuaternionf, afValue, &arHkaPose.getSyncedPoseModelSpace()[0]);
}

const hkQuaternionf &hkaMirroredSkeleton::getBoneInvariant(int aiValue) const {
    return m_boneInvariants[aiValue + 1];
}

int hkaMirroredSkeleton::getBoneParent(int aiValue) const {
    return m_parentIndices[aiValue];
}

int hkaMirroredSkeleton::getNumDataChunks() {
    return 5;
}

const hkaMirroredSkeleton *hkaMirroredSkeleton::convertDataChunks(hkaAnimation::DataChunk *apDataChunk) {
    return reinterpret_cast<const hkaMirroredSkeleton *>(apDataChunk->m_data);
}

int hkaMirroredSkeleton::numBones() const {
    return m_numBones;
}
