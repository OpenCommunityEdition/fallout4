#pragma once
#include "havok/common/base/math/qstransform/hkqstransformf.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/container/array/hkarray.h"

class hkAabb;
class hkQsTransformf;
class hkaPose;
class hkaSkeleton;
struct hkContainerHeapAllocator;
template <class T> class hkArrayBase;

class hkaPose {
public:
    enum PoseSpace {
        MODEL_SPACE,
        LOCAL_SPACE,
    };
    enum PropagateOrNot {
        DONT_PROPAGATE,
        PROPAGATE,
    };
    typedef unsigned int hkaPoseFlag;
    enum BoneFlags {
        BONE_LOCAL_DIRTY = 1,
        BONE_MODEL_DIRTY = 2,
        BONE_MARKED = 4,
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkaPose);
    hkaPose(hkaPose::PoseSpace, const hkaSkeleton *, const hkQsTransformf *, int);
    hkaPose(hkaPose::PoseSpace, const hkaSkeleton *, const hkArrayBase<hkQsTransformf> &);
    hkaPose(const hkaSkeleton * skeleton, void * preallocatedMemory);
    hkaPose(const hkaSkeleton *);
    static int getRequiredMemorySize(const hkaSkeleton * skeleton);
    const hkaSkeleton * getSkeleton() const;
    const hkArray<hkQsTransformf, hkContainerHeapAllocator> & getSyncedPoseLocalSpace() const;
    const hkArray<hkQsTransformf, hkContainerHeapAllocator> & getSyncedPoseModelSpace() const;
    hkArray<float, hkContainerHeapAllocator> & getFloatSlotValues();
    const hkArray<float, hkContainerHeapAllocator> & getFloatSlotValues() const;
    void setPoseLocalSpace(const hkArrayBase<hkQsTransformf> &);
    void setPoseModelSpace(const hkArrayBase<hkQsTransformf> &);
    void setFloatSlotValues(const hkArrayBase<float> &);
    const hkQsTransformf & getBoneLocalSpace(int) const;
    const hkQsTransformf & getBoneModelSpace(int boneIdx) const;
    float getFloatSlotValue(int) const;
    void setBoneLocalSpace(int, const hkQsTransformf &);
    void setBoneModelSpace(int, const hkQsTransformf &, hkaPose::PropagateOrNot);
    void setFloatSlotValue(int, float);
    void syncLocalSpace() const;
    void syncModelSpace() const;
    void syncAll() const;
    hkQsTransformf & accessBoneLocalSpace(int);
    hkQsTransformf & accessBoneModelSpace(int, hkaPose::PropagateOrNot);
    hkArray<hkQsTransformf, hkContainerHeapAllocator> & accessSyncedPoseLocalSpace();
    hkArray<hkQsTransformf, hkContainerHeapAllocator> & accessSyncedPoseModelSpace();
    hkArray<hkQsTransformf, hkContainerHeapAllocator> & accessUnsyncedPoseLocalSpace();
    hkArray<hkQsTransformf, hkContainerHeapAllocator> & accessUnsyncedPoseModelSpace();
    void setToReferencePose();
    void enforceSkeletonConstraintsLocalSpace();
    void enforceSkeletonConstraintsModelSpace();
    void getModelSpaceAabb(hkAabb &) const;
    hkaPose & operator=(const hkaPose &);
private:
    void init(hkaPose::PoseSpace, const hkaSkeleton *, const hkArrayBase<hkQsTransformf> &);
    int isFlagOn(int boneIdx, unsigned int enumToCheck) const;
    void setFlag(int, unsigned int) const;
    void clearFlag(int, unsigned int) const;
    int isFlagOnExplicit(unsigned int auiValue, unsigned int auiValue2) const;
    void setFlagExplicit(unsigned int &arValue, unsigned int auiValue) const;
    void clearFlagExplicit(unsigned int &arValue, unsigned int auiValue) const;
    void clearInternalFlags() const;
    void makeAllChildrenLocalSpace(int) const;
    void makeFirstChildrenModelSpace(int) const;
    const hkQsTransformf & calculateBoneModelSpace(int) const;
    void setNonInitializedFlags();
    hkBool checkInternalFlagIsClear(unsigned int) const;
public:
    hkBool checkPoseValidity() const;
    hkBool checkPoseTransformsValidity() const;
private:
    const hkaSkeleton * m_skeleton;  // 0x0
    mutable hkArray<hkQsTransformf, hkContainerHeapAllocator> m_localPose;  // 0x8
    mutable hkArray<hkQsTransformf, hkContainerHeapAllocator> m_modelPose;  // 0x18
    mutable hkArray<unsigned int, hkContainerHeapAllocator> m_boneFlags;  // 0x28
    mutable hkBool m_modelInSync;  // 0x38
    mutable hkBool m_localInSync;  // 0x39
    hkArray<float, hkContainerHeapAllocator> m_floatSlotValues;  // 0x40
};

#include "havok/animation/animation/rig/hkapose.inl"
