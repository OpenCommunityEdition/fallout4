#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/math/qstransform/hkqstransformf.h"
#include "havok/common/base/math/quaternion/hkquaternionf.h"
#include "havok/source/animation/animation/animation/hkaanimation.h"
#include "havok/source/animation/animation/animation/mirrored/hkamirroredskeleton.h"
#include "havok/source/animation/animation/rig/hkaskeleton.h"
#include "havok/source/common/base/container/array/hkarray.h"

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

const short *hkaMirroredSkeleton::getBonePairMap() const {
    return m_bonePairMap;
}

const hkQuaternionf *hkaMirroredSkeleton::getInvariants() const {
    return m_boneInvariants;
}

void hkaMirroredSkeleton::computeBonePairingFromNames(const hkArrayBase<hkStringPtr> &arArrayBase, const hkArrayBase<hkStringPtr> &arArrayBase2) {
    computeBonePairingFromNames(arArrayBase, arArrayBase2, m_skeleton, m_bonePairMap);
}

void hkaMirroredSkeleton::computePartitionPairingFromNames(const hkArrayBase<hkStringPtr> &arArrayBase, const hkArrayBase<hkStringPtr> &arArrayBase2) {
    computePartitionPairingFromNames(arArrayBase, arArrayBase2, m_skeleton, m_partitionPairMap);
}

int hkaMirroredSkeleton::getNumDataChunks() {
    return 5;
}

const hkaMirroredSkeleton *hkaMirroredSkeleton::convertDataChunks(hkaAnimation::DataChunk *apDataChunk) {
    return reinterpret_cast<const hkaMirroredSkeleton *>(apDataChunk->m_data);
}
