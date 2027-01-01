#include "havok/source/animation/animation/animation/hkaanimationbinding.h"
#include "havok/source/common/base/container/array/hkarray.h"

short hkaAnimationBinding::findTrackIndexFromBoneIndex(short asValue) const {
    return findTrackIndexFromBoneIndex(asValue, m_transformTrackToBoneIndices.getSize(), &m_transformTrackToBoneIndices[0]);
}

short hkaAnimationBinding::findTrackIndexFromSlotIndex(short asValue) const {
    return findTrackIndexFromBoneIndex(asValue, m_floatTrackToFloatSlotIndices.getSize(), &m_floatTrackToFloatSlotIndices[0]);
}
