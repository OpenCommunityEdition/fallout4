#pragma once
#include "havok/physics/physics/extensions/vehicle/velocitydamper/hknpvehiclevelocitydamper.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hknpVehicleInstance;
struct hkInternalClassMember;

class hknpVehicleDefaultVelocityDamper : public hknpVehicleVelocityDamper {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hknpVehicleDefaultVelocityDamper(hkFinishLoadedObjectFlag);
    hknpVehicleDefaultVelocityDamper();
    virtual void applyVelocityDamping(const float, hknpVehicleInstance &);
    static const hkInternalClassMember Members[0];
    float m_normalSpinDamping;  // 0x10
    float m_collisionSpinDamping;  // 0x14
    float m_collisionThreshold;  // 0x18
};
