#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/physics2012/dynamics/constraint/hkpconstraintinstance.h"
#include "havok/source/animation/animation/rig/hkaskeleton.h"

class hkBool;
class hkClass;
class hkFinishLoadedObjectFlag;
class hkQsTransformf;
class hkpRigidBody;
class hkpWorld;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
struct hkResult;
template <class T> class hkArrayBase;

class hkaRagdollInstance : public hkReferencedObject {
public:
    virtual hkaRagdollInstance *clone(hkpConstraintInstance::CloningMode) const;
    static const hkClass &staticClass();
    HK_DECLARE_CLASS_ALLOCATOR(hkaRagdollInstance);
    hkaRagdollInstance(hkFinishLoadedObjectFlag);
    hkaRagdollInstance(const hkArrayBase<hkpRigidBody *> &, const hkArrayBase<hkpConstraintInstance *> &, const hkaSkeleton *, const hkArrayBase<int> &);
    hkaRagdollInstance(const hkArrayBase<hkpRigidBody *> &, const hkArrayBase<hkpConstraintInstance *> &, const hkaSkeleton *);
    virtual ~hkaRagdollInstance();
    int getNumBones() const;
    hkpRigidBody *getRigidBodyOfBone(int) const;
    int getBoneIndexOfRigidBody(hkpRigidBody *) const;
    hkpConstraintInstance *getConstraintOfBone(int) const;
    const hkaSkeleton *getSkeleton() const;
    int getParentOfBone(int) const;
    const hkArray<hkpRigidBody *, hkContainerHeapAllocator> &getRigidBodyArray() const;
    const hkArray<hkpConstraintInstance *, hkContainerHeapAllocator> &getConstraintArray() const;
    hkBool hasNonRigidBodyBones() const;
    void getPoseWorldSpace(hkQsTransformf *, const hkQsTransformf &, const hkQsTransformf *) const;
    void getPoseWorldSpace(hkQsTransformf *) const;
    void getApproxCurrentPoseWorldSpace(hkQsTransformf *) const;
    void getApproxPoseWorldSpaceAt(float, hkQsTransformf *) const;
    void setPoseWorldSpace(const hkQsTransformf *);
    void getPoseModelSpace(hkQsTransformf *, const hkQsTransformf &) const;
    void setPoseModelSpace(const hkQsTransformf *, const hkQsTransformf &);
    void setPoseAndVelocitiesModelSpace(const hkQsTransformf *, const hkQsTransformf &, const hkQsTransformf *, const hkQsTransformf &, float);
    hkResult addToWorld(hkpWorld *, hkBool) const;
    hkResult removeFromWorld() const;
    hkpWorld *getWorld() const;
    void getWorldFromBoneTransform(int, hkQsTransformf &) const;
    void getApproxWorldFromBoneTransformAt(int, float, hkQsTransformf &) const;
private:
    void commonInit(const hkArrayBase<hkpRigidBody *> &, const hkArrayBase<hkpConstraintInstance *> &, const hkaSkeleton *);
public:
    static const hkInternalClassMember Members[];
    hkArray<hkpRigidBody *, hkContainerHeapAllocator> m_rigidBodies;
    hkArray<hkpConstraintInstance *, hkContainerHeapAllocator> m_constraints;
    hkArray<int, hkContainerHeapAllocator> m_boneToRigidBodyMap;
    hkRefPtr<const hkaSkeleton> m_skeleton;
};
