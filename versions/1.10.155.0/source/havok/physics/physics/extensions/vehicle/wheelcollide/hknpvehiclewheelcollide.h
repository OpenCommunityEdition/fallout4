#pragma once
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/physics/contactpoint/hkcontactpoint.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyid.h"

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
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        hkContactPoint m_contactPoint;  // 0x0
        float m_contactFriction;  // 0x20
        hknpBodyId m_contactBodyId;  // 0x24
        unsigned int m_contactShapeKey;  // 0x28
        float m_currentSuspensionLength;  // 0x2c
        float m_suspensionClosingSpeed;  // 0x30
        float m_suspensionScalingFactor;  // 0x34
    };
    virtual void init(const hknpVehicleInstance *) = 0;
    virtual void collideWheels(const float, const hknpVehicleInstance *, hknpVehicleWheelCollide::CollisionDetectionWheelOutput *, hknpWorld *) = 0;
    virtual void updateBeforeCollisionDetection(const hknpVehicleInstance *) = 0;
    virtual void addToWorld(hknpWorld *) = 0;
    virtual void removeFromWorld() = 0;
    virtual void setCollisionFilterInfo(unsigned int) = 0;
    virtual void wheelCollideCallback(const hknpVehicleInstance *, unsigned char, hknpVehicleWheelCollide::CollisionDetectionWheelOutput &);
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
protected:
    hknpVehicleWheelCollide();
public:
    hknpVehicleWheelCollide(hkFinishLoadedObjectFlag);
    virtual ~hknpVehicleWheelCollide();
    hknpVehicleWheelCollide::WheelCollideType getType() const;
    static const hkInternalClassMember Members[0];
    hkBool m_alreadyUsed;  // 0x10
    hkEnum<hknpVehicleWheelCollide::WheelCollideType, unsigned char> m_type;  // 0x11
    unsigned int m_wheelCollisionFilterInfo;  // 0x14
};
