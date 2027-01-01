#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/math/matrix/hkrotationf.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics/constraintsolver/vehiclefriction/hkpvehiclefriction.h"
#include "havok/physics/physics/extensions/vehicle/suspension/hknpvehiclesuspension.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkTransformf;
class hknpMotion;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

class hknpVehicleData : public hkReferencedObject {
public:
    struct WheelComponentParams {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(WheelComponentParams);
        static const hkClass &staticClass();
        static const hkInternalClassMember Members[];
        float m_radius;
        float m_mass;
        float m_width;
        float m_friction;
        float m_viscosityFriction;
        float m_maxFriction;
        float m_slipAngle;
        float m_forceFeedbackMultiplier;
        float m_maxContactBodyAcceleration;
        signed char m_axle;
    };
    virtual void init(const hkArray<hknpVehicleSuspension::SuspensionWheelParameters, hkContainerHeapAllocator> &, const hkTransformf &, const hknpMotion &);
    HK_DECLARE_CLASS_ALLOCATOR(hknpVehicleData);
    static const hkClass &staticClass();
    hknpVehicleData(hkFinishLoadedObjectFlag flag) :
        hkReferencedObject(flag),
        m_wheelParams(flag),
        m_numWheelsPerAxle(flag),
        m_frictionDescription(flag) {
    }
    hknpVehicleData();
    static const hkInternalClassMember Members[];
    hkVector4f m_gravity;
    signed char m_numWheels;
    hkRotationf m_chassisOrientation;
    float m_torqueRollFactor;
    float m_torquePitchFactor;
    float m_torqueYawFactor;
    float m_extraTorqueFactor;
    float m_maxVelocityForPositionalFriction;
    float m_chassisUnitInertiaYaw;
    float m_chassisUnitInertiaRoll;
    float m_chassisUnitInertiaPitch;
    float m_frictionEqualizer;
    float m_normalClippingAngleCos;
    float m_maxFrictionSolverMassRatio;
    hkArray<WheelComponentParams, hkContainerHeapAllocator> m_wheelParams;
    hkArray<signed char, hkContainerHeapAllocator> m_numWheelsPerAxle;
    hkpVehicleFrictionDescription m_frictionDescription;
    hkVector4f m_chassisFrictionInertiaInvDiag;
    hkBool m_alreadyInitialised;
};
