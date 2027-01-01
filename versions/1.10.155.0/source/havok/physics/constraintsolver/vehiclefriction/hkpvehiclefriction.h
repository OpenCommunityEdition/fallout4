#pragma once
#include "havok/common/base/math/matrix/hkmatrix3f.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/object/hkreferencedobject.h"

class hkClass;
class hkFinishLoadedObjectFlag;
struct hkInternalClassMember;

struct hkpVehicleStepInfo {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    float m_deltaTime;  // 0x0
    float m_invDeltaTime;  // 0x4
};

class hkpVehicleFrictionDescription : public hkReferencedObject {
public:
    struct Cinfo {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        hkVector4f m_wheelPosition[2];  // 0x0
        hkVector4f m_chassisCenterOfMass;  // 0x20
        hkVector4f m_directionRight;  // 0x30
        hkVector4f m_directionFront;  // 0x40
        hkVector4f m_directionUp;  // 0x50
        hkMatrix3f m_chassisFrictionInertiaInv;  // 0x60
        float m_chassisMassInv;  // 0x90
        float m_wheelAxleAngularInertia[2];  // 0x94
        float m_wheelRadius[2];  // 0x9c
        float m_frictionEqualizer;  // 0xa4
    };
    struct AxisDescription {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        static const hkClass & staticClass();
        static const hkInternalClassMember Members[0];
        float m_frictionCircleYtab[16];  // 0x0
        float m_xStep;  // 0x40
        float m_xStart;  // 0x44
        float m_wheelSurfaceInertia;  // 0x48
        float m_wheelSurfaceInertiaInv;  // 0x4c
        float m_wheelChassisMassRatio;  // 0x50
        float m_wheelRadius;  // 0x54
        float m_wheelRadiusInv;  // 0x58
        float m_wheelDownForceFactor;  // 0x5c
        float m_wheelDownForceSumFactor;  // 0x60
    };
    static const hkClass & staticClass();
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkpVehicleFrictionDescription(hkFinishLoadedObjectFlag);
    hkpVehicleFrictionDescription();
    static const hkInternalClassMember Members[0];
    float m_wheelDistance;  // 0x10
    float m_chassisMassInv;  // 0x14
    hkpVehicleFrictionDescription::AxisDescription m_axleDescr[2];  // 0x18
};

struct hkpVehicleFrictionStatus {
    struct AxisStatus {
        static const hkClass & staticClass();
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        AxisStatus(hkFinishLoadedObjectFlag);
        AxisStatus();
        void init();
        static const hkInternalClassMember Members[0];
        float m_forward_slip_velocity;  // 0x0
        float m_side_slip_velocity;  // 0x4
        float m_skid_energy_density;  // 0x8
        float m_side_force;  // 0xc
        float m_delayed_forward_impulse;  // 0x10
        float m_sideRhs;  // 0x14
        float m_forwardRhs;  // 0x18
        float m_relativeSideForce;  // 0x1c
        float m_relativeForwardForce;  // 0x20
    };
    static const hkClass & staticClass();
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkpVehicleFrictionStatus(hkFinishLoadedObjectFlag);
    hkpVehicleFrictionStatus();
    static const hkInternalClassMember Members[0];
    hkpVehicleFrictionStatus::AxisStatus m_axis[2];  // 0x0
};
