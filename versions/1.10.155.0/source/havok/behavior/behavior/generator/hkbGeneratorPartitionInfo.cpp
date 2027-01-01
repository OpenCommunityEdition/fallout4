#include "havok/source/animation/animation/rig/hkaskeleton.h"
#include "havok/source/behavior/behavior/generator/hkbgeneratorpartitioninfo.h"
#include "havok/source/common/base/container/array/hkarray.h"

namespace hkString { void memSet(void *, int, int); }
namespace hkString { void memCpy(void *, const void *, int); }

hkbGeneratorPartitionInfo::hkbGeneratorPartitionInfo() : m_numBones(0), m_numMaxPartitions(0) {
    hkString::memSet(m_partitionMask, 0, 4);
    hkString::memSet(this, 0, 32);
}

hkbGeneratorPartitionInfo::hkbGeneratorPartitionInfo(const hkbGeneratorPartitionInfo &arHkbGeneratorPartitionInfo) :
                                                     m_numBones(arHkbGeneratorPartitionInfo.m_numBones),
                                                     m_numMaxPartitions(arHkbGeneratorPartitionInfo.m_numMaxPartitions) {
    hkString::memCpy(m_partitionMask, arHkbGeneratorPartitionInfo.m_partitionMask, 4);
    hkString::memCpy(this, &arHkbGeneratorPartitionInfo, 32);
}

short hkbGeneratorPartitionInfo::getBoneIndexFromTrackIdx(const hkaSkeleton &skeleton, short trackIndex) const {
    short boneIdxOut = trackIndex;
    const unsigned int *partitionMask = m_partitionMask;
    short numTracks = 0;
    for (int i = 0; i < m_numMaxPartitions; ++i) {
        if (partitionMask[i >> 5] >> (i & 0x1F) & 1) {
            int boneIdx = trackIndex - numTracks + skeleton.m_partitions[i].m_startBoneIndex;
            if (boneIdx >= skeleton.m_partitions[i].m_startBoneIndex
                && boneIdx <= static_cast<short>(skeleton.m_partitions[i].m_startBoneIndex + skeleton.m_partitions[i].m_numBones - 1)) {
                boneIdxOut = boneIdx;
                break;
            }
            numTracks += skeleton.m_partitions[i].m_numBones;
        }
    }
    return boneIdxOut;
}

void hkbGeneratorPartitionInfo::truncateMasksToLOD(const hkaSkeleton &skeleton) {
    int numSet = 0;
    int i = 0;
    do {
        if (numSet == m_numBones)
            break;
        numSet += m_boneMask[i >> 5] >> (i & 0x1F) & 1;
        ++i;
    } while (i < 256);
    truncateBoneMaskToNumBones(i);
    truncatePartitionMaskToNumBones(skeleton, i);
}
