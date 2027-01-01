#pragma once
#include "havok/common/base/math/matrix/hkrotationf.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics/constraintsolver/vehiclefriction/hkpvehiclefriction.h"
#include "havok/physics/physics/extensions/vehicle/suspension/hknpvehiclesuspension.h"
#include "havok/source/common/base/container/array/hkarray.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkTransformf;
class hknpMotion;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

class hknpVehicleData : public hkReferencedObject {
public:
    struct WheelComponentParams {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        static const hkClass & staticClass();
        static const hkInternalClassMember Members[0];
        float m_radius;  // 0x0
        float m_mass;  // 0x4
        float m_width;  // 0x8
        float m_friction;  // 0xc
        float m_viscosityFriction;  // 0x10
        float m_maxFriction;  // 0x14
        float m_slipAngle;  // 0x18
        float m_forceFeedbackMultiplier;  // 0x1c
        float m_maxContactBodyAcceleration;  // 0x20
        signed char m_axle;  // 0x24
    };
    virtual void init(const hkArray<hknpVehicleSuspension::SuspensionWheelParameters, hkContainerHeapAllocator> &, const hkTransformf &, const hknpMotion &);
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hknpVehicleData(hkFinishLoadedObjectFlag);
    hknpVehicleData();
    static const hkInternalClassMember Members[0];
    hkVector4f m_gravity;  // 0x10
    signed char m_numWheels;  // 0x20
    hkRotationf m_chassisOrientation;  // 0x30
    float m_torqueRollFactor;  // 0x60
    float m_torquePitchFactor;  // 0x64
    float m_torqueYawFactor;  // 0x68
    float m_extraTorqueFactor;  // 0x6c
    float m_maxVelocityForPositionalFriction;  // 0x70
    float m_chassisUnitInertiaYaw;  // 0x74
    float m_chassisUnitInertiaRoll;  // 0x78
    float m_chassisUnitInertiaPitch;  // 0x7c
    float m_frictionEqualizer;  // 0x80
    float m_normalClippingAngleCos;  // 0x84
    float m_maxFrictionSolverMassRatio;  // 0x88
    hkArray<hknpVehicleData::WheelComponentParams, hkContainerHeapAllocator> m_wheelParams;  // 0x90
    hkArray<signed char, hkContainerHeapAllocator> m_numWheelsPerAxle;  // 0xa0
    hkpVehicleFrictionDescription m_frictionDescription;  // 0xb0
    hkVector4f m_chassisFrictionInertiaInvDiag;  // 0x190
    hkBool m_alreadyInitialised;  // 0x1a0
};
