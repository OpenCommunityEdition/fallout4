#pragma once
#include "havok/common/base/hkbase.h"
#include "havok/source/animation/animation/rig/hkapose.h"
#include "havok/source/animation/animation/rig/hkaskeleton.h"

inline int hkaPose::isFlagOn(int bone, unsigned int flag) const { return m_boneFlags[bone] & flag; }
inline void hkaPose::setFlag(int bone, unsigned int flag) const { m_boneFlags[bone] |= flag; }
inline void hkaPose::clearFlag(int bone, unsigned int flag) const { m_boneFlags[bone] &= ~flag; }
inline int hkaPose::isFlagOnExplicit(unsigned int flags, unsigned int flag) const { return flags & flag; }
inline void hkaPose::setFlagExplicit(unsigned int & flags, unsigned int flag) const { flags |= flag; }
inline void hkaPose::clearFlagExplicit(unsigned int & flags, unsigned int flag) const { flags &= ~flag; }

inline void hkaPose::clearInternalFlags() const {
    const int numBones = m_boneFlags.getSize();
    for (int i = 0; i < numBones; ++i)
        clearFlag(i, 0x1c);
}

inline const hkQsTransformf & hkaPose::getBoneModelSpace(int bone) const {
    if (!isFlagOn(bone, BONE_MODEL_DIRTY))
        return m_modelPose[bone];
    return calculateBoneModelSpace(bone);
}

__forceinline const hkQsTransformf & hkaPose::getBoneLocalSpace(int bone) const {
    if (!isFlagOn(bone, BONE_LOCAL_DIRTY))
        return m_localPose[bone];
    const hkQsTransformf & boneModel = m_modelPose[bone];
    const short parent = m_skeleton->m_parentIndices[bone];
    if (parent != -1)
        m_localPose[bone].setMulInverseMul(getBoneModelSpace(parent), boneModel);
    else
        m_localPose[bone] = boneModel;
    clearFlag(bone, BONE_LOCAL_DIRTY);
    return m_localPose[bone];
}

// Gives all bones below this one a correct local transform, and marks their model transforms as out of date.
__forceinline void hkaPose::makeAllChildrenLocalSpace(int bone) const {
    const int numBones = m_skeleton->m_bones.getSize();
    setFlag(bone, BONE_MARKED);
    for (int i = bone + 1; i < numBones; ++i) {
        const short parent = m_skeleton->m_parentIndices[i];
        if (parent != -1 && isFlagOn(parent, BONE_MARKED)) {
            getBoneLocalSpace(i);
            setFlag(i, BONE_MARKED);
            m_modelInSync = false;
        }
    }
    for (int i = bone + 1; i < numBones; ++i) {
        unsigned int & flags = m_boneFlags[i];
        if (isFlagOnExplicit(flags, BONE_MARKED)) {
            clearFlagExplicit(flags, BONE_MARKED);
            setFlagExplicit(flags, BONE_MODEL_DIRTY);
        }
    }
}

__forceinline void hkaPose::makeFirstChildrenModelSpace(int bone) const {
    const int numBones = m_skeleton->m_bones.getSize();
    for (int i = bone + 1; i < numBones; ++i) {
        if (m_skeleton->m_parentIndices[i] == bone) {
            getBoneModelSpace(i);
            m_boneFlags[i] = BONE_LOCAL_DIRTY;
            m_localInSync = false;
        }
    }
}

inline void hkaPose::setBoneLocalSpace(int bone, const hkQsTransformf & boneLocal) {
    makeAllChildrenLocalSpace(bone);
    m_localPose[bone] = boneLocal;
    m_boneFlags[bone] = BONE_MODEL_DIRTY;
    m_modelInSync = false;
}

inline void hkaPose::setBoneModelSpace(int bone, const hkQsTransformf & boneModel, PropagateOrNot propagate) {
    if (propagate == DONT_PROPAGATE)
        makeFirstChildrenModelSpace(bone);
    else
        makeAllChildrenLocalSpace(bone);
    m_modelPose[bone] = boneModel;
    m_boneFlags[bone] = BONE_LOCAL_DIRTY;
    m_localInSync = false;
}

inline hkaPose::hkaPose(const hkaSkeleton * skeleton) : m_skeleton(skeleton), m_modelInSync(false), m_localInSync(false) {
    const int numBones = m_skeleton->m_bones.getSize();
    const int numBonesAligned = (numBones + 3) & ~3;
    m_modelPose.reserveExactly(numBonesAligned);
    m_localPose.reserveExactly(numBonesAligned);
    m_boneFlags.reserveExactly(numBonesAligned);
    m_modelPose.setSize(numBones);
    m_localPose.setSize(numBones);
    m_boneFlags.setSize(numBones);
    const int numFloats = m_skeleton->m_floatSlots.getSize();
    m_floatSlotValues.reserveExactly((numFloats + 3) & ~3);
    m_floatSlotValues.setSize(numFloats, 0.0f);
}

inline int hkaPose::getRequiredMemorySize(const hkaSkeleton * skeleton) {
    const int numBones = (skeleton->m_bones.getSize() + 3) & ~3;
    const int numFloats = (skeleton->m_floatSlots.getSize() + 3) & ~3;
    return numBones * static_cast<int>(2 * sizeof(hkQsTransformf) + sizeof(unsigned int)) + numFloats * static_cast<int>(sizeof(float));
}

inline hkaPose::hkaPose(const hkaSkeleton * skeleton, void * memory)
    : m_skeleton(skeleton), m_localPose(static_cast<hkQsTransformf *>(memory), skeleton->m_bones.getSize(), skeleton->m_bones.getSize()),
      m_modelPose(static_cast<hkQsTransformf *>(memory) + skeleton->m_bones.getSize(), skeleton->m_bones.getSize(), skeleton->m_bones.getSize()),
      m_boneFlags(reinterpret_cast<unsigned int *>(m_modelPose.begin() + skeleton->m_bones.getSize()), skeleton->m_bones.getSize(), skeleton->m_bones.getSize()),
      m_modelInSync(false), m_localInSync(false),
      m_floatSlotValues(reinterpret_cast<float *>(m_boneFlags.begin() + skeleton->m_bones.getSize()), skeleton->m_floatSlots.getSize(), ((skeleton->m_floatSlots.getSize() + 3) & ~3)) {}
