#pragma once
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
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64 nbytes);
    static void operator delete(void * p, void * nbytes);
    static void operator delete(void * p, unsigned __int64 nbytes);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hknpRagdollData(const hknpPhysicsSystemData *, const hkaSkeleton *, const hkArrayBase<int> &);
    hknpRagdollData(const hknpPhysicsSystemData *, const hkaSkeleton *);
    hknpRagdollData(hkFinishLoadedObjectFlag);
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
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hknpRagdoll(const hknpRagdollData *, hknpWorld *, const hkTransformf &, hknpWorld::AdditionMode, hkFlags<hknpWorld::AdditionFlagsEnum, unsigned char>, hknpPhysicsSystem::Flags);
    virtual ~hknpRagdoll();
    const hknpRagdollData * getData() const;
    int getNumBones() const;
    hknpBodyId getBodyOfBone(int boneIdx) const;
    int getBoneIndexOfBody(hknpBodyId) const;
    hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant> getConstraintOfBone(int) const;
    const hkaSkeleton * getSkeleton() const;
    int getParentOfBone(int) const;
    const hkArray<hknpBodyId, hkContainerHeapAllocator> & getBodyArray() const;
    const hkArray<hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>, hkContainerHeapAllocator> & getConstraintArray() const;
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
