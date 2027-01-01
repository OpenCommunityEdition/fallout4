#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/physics/physics/extensions/vehicle/aerodynamics/hknpvehicleaerodynamics.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hknpVehicleInstance;
struct hkInternalClassMember;

class hknpVehicleDefaultAerodynamics : public hknpVehicleAerodynamics {
public:
    virtual float calcAerodynamicDrag(float) const;
    virtual float calcAerodynamicLift(float) const;
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hknpVehicleDefaultAerodynamics(hkFinishLoadedObjectFlag);
    hknpVehicleDefaultAerodynamics();
    virtual void calcAerodynamics(const float, const hknpVehicleInstance *, hknpVehicleAerodynamics::AerodynamicsDragOutput &);
    static const hkInternalClassMember Members[0];
    float m_airDensity;  // 0x10
    float m_frontalArea;  // 0x14
    float m_dragCoefficient;  // 0x18
    float m_liftCoefficient;  // 0x1c
    hkVector4f m_extraGravityws;  // 0x20
};
