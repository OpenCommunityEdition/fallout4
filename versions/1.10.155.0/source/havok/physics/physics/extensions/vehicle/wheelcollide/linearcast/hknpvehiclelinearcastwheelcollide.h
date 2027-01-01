#pragma once
#include "havok/common/base/math/matrix/hktransformf.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/physics/physics/extensions/vehicle/wheelcollide/hknpvehiclewheelcollide.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/geometry/aabb/hkaabb.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyid.h"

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
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        static const hkClass & staticClass();
        static const hkInternalClassMember Members[0];
        hkAabb m_aabb;  // 0x0
        const hknpShape * m_shape;  // 0x20
        hkTransformf m_transform;  // 0x30
        hkVector4f m_to;  // 0x70
    };
    virtual hkBool castSingleWheel(const hknpVehicleInstance *, unsigned char, hknpWorld *, hknpCollisionResult &) const;
    virtual void getCollisionOutputFromCastResult(const hknpVehicleInstance *, unsigned char, const hknpCollisionResult &, hknpWorld *, hknpVehicleWheelCollide::CollisionDetectionWheelOutput &) const;
    virtual void getCollisionOutputWithoutHit(const hknpVehicleInstance *, unsigned char, hknpVehicleWheelCollide::CollisionDetectionWheelOutput &) const;
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hknpVehicleLinearCastWheelCollide(hkFinishLoadedObjectFlag);
    hknpVehicleLinearCastWheelCollide();
    virtual ~hknpVehicleLinearCastWheelCollide();
    virtual void init(const hknpVehicleInstance *);
    hknpConvexShape * createWheelShape(float, float);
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
    static const hkInternalClassMember Members[0];
    hkArray<hknpVehicleLinearCastWheelCollide::WheelState, hkContainerHeapAllocator> m_wheelStates;  // 0x18
    float m_maxExtraPenetration;  // 0x28
    float m_startPointTolerance;  // 0x2c
    hknpBodyId m_chassisBody;  // 0x30
};
