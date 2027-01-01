#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/physics/motionstate/hkmotionstate.h"
#include "havok/physics2012/dynamics/phantom/hkpphantom.h"
#include "havok/physics2012/dynamics/world/hkpworldobject.h"

class hkAabb;
class hkClass;
class hkFinishLoadedObjectFlag;
class hkTransformf;
class hkVector4f;
class hkpCdBodyPairCollector;
class hkpCdPointCollector;
class hkpShape;
struct hkInternalClassMember;
struct hkpCollisionInput;
struct hkpLinearCastInput;

class hkpShapePhantom : public hkpPhantom {
public:
    virtual void setPositionAndLinearCast(const hkVector4f &, const hkpLinearCastInput &, hkpCdPointCollector &, hkpCdPointCollector *) = 0;
    virtual void setTransformAndLinearCast(const hkTransformf &, const hkpLinearCastInput &, hkpCdPointCollector &, hkpCdPointCollector *) = 0;
    virtual void getClosestPoints(hkpCdPointCollector &, const hkpCollisionInput *) = 0;
    virtual void getPenetrations(hkpCdBodyPairCollector &, const hkpCollisionInput *) = 0;
    HK_DECLARE_CLASS_ALLOCATOR(hkpShapePhantom);
    static const hkClass &staticClass();
    hkpShapePhantom(hkFinishLoadedObjectFlag);
    hkpShapePhantom(const hkpShape *, const hkTransformf &);
    const hkTransformf &getTransform() const;
    void setTransform(const hkTransformf &);
    void setPosition(const hkVector4f &, float);
    virtual hkWorldOperation::Result setShape(const hkpShape *);
    virtual void calcAabb(hkAabb &);
    virtual hkMotionState *getMotionState();
    virtual void deallocateInternalArrays();
    static const hkInternalClassMember Members[];
    hkMotionState m_motionState;
};
