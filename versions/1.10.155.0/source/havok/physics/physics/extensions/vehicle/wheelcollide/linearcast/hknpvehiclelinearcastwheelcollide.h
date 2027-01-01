#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/math/matrix/hktransformf.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/geometry/aabb/hkaabb.h"
#include "havok/physics/physics/dynamics/body/hknpbodyid.h"
#include "havok/physics/physics/extensions/vehicle/wheelcollide/hknpvehiclewheelcollide.h"

class hkBool;
class hkClass;
class hkFinishLoadedObjectFlag;
class hknpConvexShape;
class hknpShape;
class hknpVehicleInstance;
class hknpWorld;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
struct hknpCollisionResult;

class hknpVehicleLinearCastWheelCollide : public hknpVehicleWheelCollide {
public:
    struct WheelState {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(WheelState);
        static const hkClass &staticClass();
        static const hkInternalClassMember Members[];
        hkAabb m_aabb;
        const hknpShape *m_shape;
        hkTransformf m_transform;
        hkVector4f m_to;
    };
    virtual hkBool castSingleWheel(const hknpVehicleInstance *, unsigned char, hknpWorld *, hknpCollisionResult &) const;
    virtual void getCollisionOutputFromCastResult(const hknpVehicleInstance *, unsigned char, const hknpCollisionResult &, hknpWorld *, hknpVehicleWheelCollide::CollisionDetectionWheelOutput &) const;
    virtual void getCollisionOutputWithoutHit(const hknpVehicleInstance *, unsigned char, hknpVehicleWheelCollide::CollisionDetectionWheelOutput &) const;
    HK_DECLARE_CLASS_ALLOCATOR(hknpVehicleLinearCastWheelCollide);
    static const hkClass &staticClass();
    hknpVehicleLinearCastWheelCollide(hkFinishLoadedObjectFlag flag) :
        hknpVehicleWheelCollide(flag),
        m_wheelStates(flag),
        m_chassisBody(flag) {
    }
    hknpVehicleLinearCastWheelCollide();
    virtual ~hknpVehicleLinearCastWheelCollide();
    virtual void init(const hknpVehicleInstance *);
    hknpConvexShape *createWheelShape(float, float);
    void setWheelShapes(const hknpVehicleInstance *, const hkArray<hknpShape *, hkContainerHeapAllocator> &);
    virtual void updateBeforeCollisionDetection(const hknpVehicleInstance *);
    virtual void addToWorld(hknpWorld *);
    virtual void removeFromWorld();
    virtual void setCollisionFilterInfo(unsigned int);
    virtual void wheelCollideCallback(const hknpVehicleInstance *, unsigned char, hknpVehicleWheelCollide::CollisionDetectionWheelOutput &);
    void centerWheelContactPoint(const hknpVehicleInstance *, unsigned char, hknpVehicleWheelCollide::CollisionDetectionWheelOutput &) const;
    virtual void collideWheels(const float, const hknpVehicleInstance *, hknpVehicleWheelCollide::CollisionDetectionWheelOutput *, hknpWorld *);
    void updateWheelState(const hknpVehicleInstance *, unsigned char);
    void calcAabbOfWheel(const hknpVehicleInstance *, unsigned char, hkAabb &) const;
    static const hkInternalClassMember Members[];
    hkArray<WheelState, hkContainerHeapAllocator> m_wheelStates;
    float m_maxExtraPenetration;
    float m_startPointTolerance;
    hknpBodyId m_chassisBody;
};
