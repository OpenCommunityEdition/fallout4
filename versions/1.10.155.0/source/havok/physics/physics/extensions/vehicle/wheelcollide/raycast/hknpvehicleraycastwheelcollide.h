#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics/physics/extensions/vehicle/hknpvehicleinstance.h"
#include "havok/physics/physics/extensions/vehicle/wheelcollide/hknpvehiclewheelcollide.h"

class hkAabb;
class hkClass;
class hkFinishLoadedObjectFlag;
class hknpClosestHitCollector;
class hknpCollisionQueryCollector;
class hknpWorld;
struct hkInternalClassMember;

class hknpVehicleRayCastWheelCollide : public hknpVehicleWheelCollide {
public:
    virtual void calcWheelsAABB(const hknpVehicleInstance *, hkAabb &) const;
    virtual void castSingleWheel(const hknpVehicleInstance::WheelInfo &, hknpWorld *const, hknpCollisionQueryCollector *) const;
    virtual void getCollisionOutputFromCastResult(const hknpVehicleInstance *, unsigned char, const hknpClosestHitCollector &, hknpVehicleWheelCollide::CollisionDetectionWheelOutput &, hknpWorld *) const;
    virtual void getCollisionOutputWithoutHit(const hknpVehicleInstance *, unsigned char, hknpVehicleWheelCollide::CollisionDetectionWheelOutput &) const;
    HK_DECLARE_CLASS_ALLOCATOR(hknpVehicleRayCastWheelCollide);
    static const hkClass &staticClass();
    hknpVehicleRayCastWheelCollide(hkFinishLoadedObjectFlag flag) : hknpVehicleWheelCollide(flag) {}
    hknpVehicleRayCastWheelCollide();
    virtual ~hknpVehicleRayCastWheelCollide();
    virtual void init(const hknpVehicleInstance *);
    virtual void updateBeforeCollisionDetection(const hknpVehicleInstance *);
    virtual void addToWorld(hknpWorld *);
    virtual void removeFromWorld();
    virtual void setCollisionFilterInfo(unsigned int);
    virtual void collideWheels(const float, const hknpVehicleInstance *, hknpVehicleWheelCollide::CollisionDetectionWheelOutput *, hknpWorld *);
    static const hkInternalClassMember Members[];
};
