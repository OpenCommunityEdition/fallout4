#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics/physics/extensions/vehicle/velocitydamper/hknpvehiclevelocitydamper.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hknpVehicleInstance;
struct hkInternalClassMember;

class hknpVehicleDefaultVelocityDamper : public hknpVehicleVelocityDamper {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hknpVehicleDefaultVelocityDamper);
    static const hkClass &staticClass();
    hknpVehicleDefaultVelocityDamper(hkFinishLoadedObjectFlag flag) : hknpVehicleVelocityDamper(flag) {}
    hknpVehicleDefaultVelocityDamper();
    virtual void applyVelocityDamping(const float, hknpVehicleInstance &);
    static const hkInternalClassMember Members[];
    float m_normalSpinDamping;
    float m_collisionSpinDamping;
    float m_collisionThreshold;
};
