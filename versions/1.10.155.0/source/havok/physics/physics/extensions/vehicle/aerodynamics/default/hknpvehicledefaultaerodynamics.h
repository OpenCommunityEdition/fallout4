#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics/physics/extensions/vehicle/aerodynamics/hknpvehicleaerodynamics.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hknpVehicleInstance;
struct hkInternalClassMember;

class hknpVehicleDefaultAerodynamics : public hknpVehicleAerodynamics {
public:
    virtual float calcAerodynamicDrag(float) const;
    virtual float calcAerodynamicLift(float) const;
    HK_DECLARE_CLASS_ALLOCATOR(hknpVehicleDefaultAerodynamics);
    static const hkClass &staticClass();
    hknpVehicleDefaultAerodynamics(hkFinishLoadedObjectFlag flag) : hknpVehicleAerodynamics(flag) {}
    hknpVehicleDefaultAerodynamics();
    virtual void calcAerodynamics(const float, const hknpVehicleInstance *, hknpVehicleAerodynamics::AerodynamicsDragOutput &);
    static const hkInternalClassMember Members[];
    float m_airDensity;
    float m_frontalArea;
    float m_dragCoefficient;
    float m_liftCoefficient;
    hkVector4f m_extraGravityws;
};
