#pragma once
#include "havok/source/animation/animation/rig/hkaskeleton.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/physics/physics/dynamics/world/hknpworld.h"
#include "havok/source/physics/physics/extensions/physicssystem/hknpphysicssystem.h"

class hkBool;
class hkClass;
class hkFinishLoadedObjectFlag;
class hkQsTransformf;
class hkTransformf;
class hkaSkeleton;
class hknpRagdollData;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
struct hknpBodyId;
struct hknpConstraintIdDiscriminant;
template <class T, class U> class hkFlags;
template <class T, int U, class V> struct hkHandle;
template <class T> class hkArrayBase;

class hknpRagdollData : public hknpPhysicsSystemData {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hknpRagdollData);
    static const hkClass & staticClass();
    hknpRagdollData(const hknpPhysicsSystemData *, const hkaSkeleton *, const hkArrayBase<int> &);
    hknpRagdollData(const hknpPhysicsSystemData *, const hkaSkeleton *);
    hknpRagdollData(hkFinishLoadedObjectFlag flag);
    hknpRagdollData();
    void getReferencePose(hkQsTransformf *) const;
    void copyPhysicsSystemData(const hknpPhysicsSystemData *);
    virtual void checkConsistency() const;
    static const hkInternalClassMember Members[0];
    hkRefPtr<const hkaSkeleton> m_skeleton;  // 0x78
    hkArray<int, hkContainerHeapAllocator> m_boneToBodyMap;  // 0x80
};

class hknpRagdoll : public hknpPhysicsSystem {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hknpRagdoll);
    hknpRagdoll(const hknpRagdollData *, hknpWorld *, const hkTransformf &, hknpWorld::AdditionMode, hkFlags<hknpWorld::AdditionFlagsEnum, unsigned char>, hknpPhysicsSystem::Flags);
    virtual ~hknpRagdoll();
    const hknpRagdollData * getData() const;
    int getNumBones() const { return m_skeleton->m_bones.getSize(); }
    hknpBodyId getBodyOfBone(int boneIdx) const {
        return m_boneToBodyMap[boneIdx] != -1 ?
            hknpBodyId(static_cast<hknpBodyId::Preset>(m_bodyIds[m_boneToBodyMap[boneIdx]].value())) : hknpBodyId(hknpBodyId::INVALID);
    }
    int getBoneIndexOfBody(hknpBodyId) const;
    hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant> getConstraintOfBone(int) const;
    const hkaSkeleton * getSkeleton() const { return m_skeleton; }
    int getParentOfBone(int aiValue) const { return m_skeleton->m_parentIndices[aiValue]; }
    const hkArray<hknpBodyId, hkContainerHeapAllocator> & getBodyArray() const;
    const hkArray<hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>, hkContainerHeapAllocator> & getConstraintArray() const {
        return m_constraintIds;
    }
    hkBool hasNonRigidBodyBones() const;
    void getPoseWorldSpace(hkQsTransformf *, const hkQsTransformf &, const hkQsTransformf *) const;
    void getPoseWorldSpace(hkQsTransformf *) const;
    void setPoseWorldSpace(const hkQsTransformf *);
    void getPoseModelSpace(hkQsTransformf *, const hkQsTransformf &) const;
    void setPoseModelSpace(const hkQsTransformf *, const hkQsTransformf &);
    void setPoseAndVelocitiesModelSpace(const hkQsTransformf *, const hkQsTransformf &, const hkQsTransformf *, const hkQsTransformf &, float);
    void getWorldFromBoneTransform(int, hkQsTransformf &) const;
protected:
    hkRefPtr<const hkaSkeleton> m_skeleton;  // 0x40
    hkArray<int, hkContainerHeapAllocator> m_boneToBodyMap;  // 0x48
};
