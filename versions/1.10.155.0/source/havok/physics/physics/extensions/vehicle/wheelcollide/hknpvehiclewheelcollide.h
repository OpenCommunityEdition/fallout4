#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/physics/contactpoint/hkcontactpoint.h"
#include "havok/physics/physics/dynamics/body/hknpbodyid.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hknpVehicleInstance;
class hknpWorld;
struct hkInternalClassMember;

class hknpVehicleWheelCollide : public hkReferencedObject {
public:
    enum WheelCollideType {
        INVALID_WHEEL_COLLIDE,
        RAY_CAST_WHEEL_COLLIDE,
        LINEAR_CAST_WHEEL_COLLIDE,
        USER_WHEEL_COLLIDE1,
        USER_WHEEL_COLLIDE2,
        USER_WHEEL_COLLIDE3,
        USER_WHEEL_COLLIDE4,
        USER_WHEEL_COLLIDE5,
    };
    struct CollisionDetectionWheelOutput {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(CollisionDetectionWheelOutput);
        hkContactPoint m_contactPoint;
        float m_contactFriction;
        hknpBodyId m_contactBodyId;
        unsigned int m_contactShapeKey;
        float m_currentSuspensionLength;
        float m_suspensionClosingSpeed;
        float m_suspensionScalingFactor;
    };
    virtual void init(const hknpVehicleInstance *) = 0;
    virtual void collideWheels(const float, const hknpVehicleInstance *, CollisionDetectionWheelOutput *, hknpWorld *) = 0;
    virtual void updateBeforeCollisionDetection(const hknpVehicleInstance *) = 0;
    virtual void addToWorld(hknpWorld *) = 0;
    virtual void removeFromWorld() = 0;
    virtual void setCollisionFilterInfo(unsigned int) = 0;
    virtual void wheelCollideCallback(const hknpVehicleInstance *, unsigned char, hknpVehicleWheelCollide::CollisionDetectionWheelOutput &) {
    }
    HK_DECLARE_CLASS_ALLOCATOR(hknpVehicleWheelCollide);
    static const hkClass &staticClass();
protected:
    hknpVehicleWheelCollide();
public:
    hknpVehicleWheelCollide(hkFinishLoadedObjectFlag flag) : hkReferencedObject(flag) {}
    virtual ~hknpVehicleWheelCollide() {}
    WheelCollideType getType() const;
    static const hkInternalClassMember Members[];
    hkBool m_alreadyUsed;
    hkEnum<WheelCollideType, unsigned char> m_type;
    unsigned int m_wheelCollisionFilterInfo;
};
