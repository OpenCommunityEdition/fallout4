#pragma once
#include "havok/common/base/math/matrix/hkmatrix3f.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"

class hkClass;
class hkFinishLoadedObjectFlag;
struct hkInternalClassMember;

struct hkpVehicleStepInfo {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpVehicleStepInfo);
    float m_deltaTime;
    float m_invDeltaTime;
};

class hkpVehicleFrictionDescription : public hkReferencedObject {
public:
    struct Cinfo {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Cinfo);
        hkVector4f m_wheelPosition[2];
        hkVector4f m_chassisCenterOfMass;
        hkVector4f m_directionRight;
        hkVector4f m_directionFront;
        hkVector4f m_directionUp;
        hkMatrix3f m_chassisFrictionInertiaInv;
        float m_chassisMassInv;
        float m_wheelAxleAngularInertia[2];
        float m_wheelRadius[2];
        float m_frictionEqualizer;
    };
    struct AxisDescription {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(AxisDescription);
        static const hkClass &staticClass();
        static const hkInternalClassMember Members[];
        float m_frictionCircleYtab[16];
        float m_xStep;
        float m_xStart;
        float m_wheelSurfaceInertia;
        float m_wheelSurfaceInertiaInv;
        float m_wheelChassisMassRatio;
        float m_wheelRadius;
        float m_wheelRadiusInv;
        float m_wheelDownForceFactor;
        float m_wheelDownForceSumFactor;
    };
    static const hkClass &staticClass();
    HK_DECLARE_CLASS_ALLOCATOR(hkpVehicleFrictionDescription);
    hkpVehicleFrictionDescription(hkFinishLoadedObjectFlag flag) : hkReferencedObject(flag) {}
    hkpVehicleFrictionDescription() {}
    static const hkInternalClassMember Members[];
    float m_wheelDistance;
    float m_chassisMassInv;
    AxisDescription m_axleDescr[2];
};

struct hkpVehicleFrictionStatus {
    struct AxisStatus {
        static const hkClass &staticClass();
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(AxisStatus);
        AxisStatus(hkFinishLoadedObjectFlag) {}
        AxisStatus() {}
        void init() {
            m_forward_slip_velocity = 0.0f;
            m_side_slip_velocity = 0.0f;
            m_skid_energy_density = 0.0f;
            m_side_force = 0.0f;
            m_delayed_forward_impulse = 0.0f;
            m_sideRhs = 0.0f;
            m_forwardRhs = 0.0f;
            m_relativeSideForce = 0.0f;
            m_relativeForwardForce = 0.0f;
        }
        static const hkInternalClassMember Members[];
        float m_forward_slip_velocity;
        float m_side_slip_velocity;
        float m_skid_energy_density;
        float m_side_force;
        float m_delayed_forward_impulse;
        float m_sideRhs;
        float m_forwardRhs;
        float m_relativeSideForce;
        float m_relativeForwardForce;
    };
    static const hkClass &staticClass();
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpVehicleFrictionStatus);
    hkpVehicleFrictionStatus(hkFinishLoadedObjectFlag) {}
    hkpVehicleFrictionStatus() {
        m_axis[0].m_forward_slip_velocity = 0.0f;
        m_axis[0].m_side_slip_velocity = 0.0f;
        m_axis[0].m_skid_energy_density = 0.0f;
        m_axis[0].m_side_force = 0.0f;
        m_axis[0].m_delayed_forward_impulse = 0.0f;
        m_axis[0].m_sideRhs = 0.0f;
        m_axis[0].m_forwardRhs = 0.0f;
        m_axis[0].m_relativeSideForce = 0.0f;
        m_axis[0].m_relativeForwardForce = 0.0f;
        m_axis[1].m_forward_slip_velocity = 0.0f;
        m_axis[1].m_side_slip_velocity = 0.0f;
        m_axis[1].m_skid_energy_density = 0.0f;
        m_axis[1].m_side_force = 0.0f;
        m_axis[1].m_delayed_forward_impulse = 0.0f;
        m_axis[1].m_sideRhs = 0.0f;
        m_axis[1].m_forwardRhs = 0.0f;
        m_axis[1].m_relativeSideForce = 0.0f;
        m_axis[1].m_relativeForwardForce = 0.0f;
    }
    static const hkInternalClassMember Members[];
    AxisStatus m_axis[2];
};
