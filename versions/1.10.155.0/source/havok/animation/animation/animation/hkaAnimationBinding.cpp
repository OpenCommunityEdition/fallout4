#include "havok/source/animation/animation/animation/hkaanimationbinding.h"
#include "havok/source/common/base/container/array/hkarray.h"

short hkaAnimationBinding::findTrackIndexFromBoneIndex(short asValue) const {
    return findTrackIndexFromBoneIndex(asValue, m_transformTrackToBoneIndices.getSize(), &m_transformTrackToBoneIndices[0]);
}

short hkaAnimationBinding::findTrackIndexFromSlotIndex(short asValue) const {
    return findTrackIndexFromBoneIndex(asValue, m_floatTrackToFloatSlotIndices.getSize(), &m_floatTrackToFloatSlotIndices[0]);
}

short hkaAnimationBinding::findTrackIndexFromBoneIndex(short boneIndex, int numTracks, const short *trackToBoneIndices) {
    if (!trackToBoneIndices)
        return boneIndex;
    if (boneIndex < numTracks && trackToBoneIndices[boneIndex] == boneIndex)
        return boneIndex;
    for (short i = 0; i < numTracks; ++i) {
        if (trackToBoneIndices[i] == boneIndex)
            return i;
    }
    return -1;
}

bool hkaAnimationBinding::isMonotonic() const {
    for (int i = 1; i < m_transformTrackToBoneIndices.getSize(); ++i) {
        if (m_transformTrackToBoneIndices[i] <= m_transformTrackToBoneIndices[i - 1])
            return false;
    }
    for (int j = 1; j < m_floatTrackToFloatSlotIndices.getSize(); ++j) {
        if (m_floatTrackToFloatSlotIndices[j] <= m_floatTrackToFloatSlotIndices[j - 1])
            return false;
    }
    return true;
}
