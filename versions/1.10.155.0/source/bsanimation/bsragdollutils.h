#pragma once
#include "bscore/bsthashmap.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/behavior/utilities/physics/interface/hkbragdollinterface.h"

class hkClass;
class hkQsTransformf;
class hkReferencedObject;
class hkaSkeleton;
class hkbPhysicsInterface;
class hkbnpRagdollScaledSkeletonClass;
class hkbnpRagdollSkeletonRemapDataClass;
class hkbnpSerializedRagdollInterfaceClass;
class hknpRagdollData;
struct hkResult;
template <class T, class U> class BSTScrapHashMap;
template <class T, class U> struct BSTDefaultScatterTable;

class hkbnpSerializedRagdollInterfaceClass : public hkClass {
public:
    hkbnpSerializedRagdollInterfaceClass();
    static hkbnpSerializedRagdollInterfaceClass sInstance;
};

class hkbnpSerializedRagdollInterface : public hkbRagdollInterface {
public:
    virtual const hkClass * getClassType() const;
    hkbnpSerializedRagdollInterface(hknpRagdollData *apRagdollData);
    virtual bool isInWorld() const;
    virtual hkbRagdollInterface * clone() const;
    virtual void scaleBy(float);
    virtual hkReferencedObject * getRigidBodyOfBone(int) const;
    virtual hkReferencedObject * getConstraintOfBone(int) const;
    virtual void updateConstraints();
    virtual const hkaSkeleton * getSkeleton() const;
    virtual void setSkeleton(hkaSkeleton *);
    virtual void getPoseWorldSpace(hkQsTransformf *) const;
    virtual void setPoseWorldSpace(const hkQsTransformf *);
    virtual void addToWorld(hkbPhysicsInterface *) const;
    virtual void removeFromWorld() const;
    virtual void setRigidBodyDisabled(hkReferencedObject *, bool);
    virtual bool isRigidBodyDisabled(hkReferencedObject *) const;
    virtual hkResult addRagdollToWorld(hkbPhysicsInterface *);
    virtual void setDisabledRigidBodiesSize(short);
    virtual bool isAnyRigidBodyDisabled() const;
    virtual bool isBoneDisabled(int) const;
    virtual int getDisabledRigidBodySize() const;
private:
    hknpRagdollData * pRagdollData;  // 0x10
};

class hkbnpRagdollSkeletonRemapDataClass : public hkClass {
public:
    hkbnpRagdollSkeletonRemapDataClass();
    static hkbnpRagdollSkeletonRemapDataClass sInstance;
};

class hkbnpRagdollSkeletonRemapData : public hkReferencedObject {
public:
    hkbnpRagdollSkeletonRemapData(const BSTScrapHashMap<short, short> & arRagdollBoneMap);
    virtual const hkClass * getClassType() const;
    const BSTHashMap<short, short, BSTDefaultScatterTable> & QMap() const { return RagdollSkeletonRemapper; }
private:
    BSTHashMap<short, short, BSTDefaultScatterTable> RagdollSkeletonRemapper;  // 0x10
};

class hkbnpRagdollScaledSkeletonClass : public hkClass {
public:
    hkbnpRagdollScaledSkeletonClass();
    static hkbnpRagdollScaledSkeletonClass sInstance;
};

class hkbnpRagdollScaledSkeleton : public hkReferencedObject {
public:
    hkbnpRagdollScaledSkeleton(float afScale);
    virtual const hkClass * getClassType() const;
    float QScale() const;
private:
    float fScale;  // 0x10
};
