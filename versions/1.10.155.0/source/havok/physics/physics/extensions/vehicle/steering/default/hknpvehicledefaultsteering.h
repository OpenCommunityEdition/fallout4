#pragma once
#include "havok/physics/physics/extensions/vehicle/driverinput/hknpvehicledriverinput.h"
#include "havok/physics/physics/extensions/vehicle/steering/hknpvehiclesteering.h"
#include "havok/source/common/base/container/array/hkarray.h"

class hkBool;
class hkClass;
class hkFinishLoadedObjectFlag;
class hknpVehicleInstance;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

class hknpVehicleDefaultSteering : public hknpVehicleSteering {
public:
    virtual void calcMainSteeringAngle(const float, const hknpVehicleInstance *, const hknpVehicleDriverInput::FilteredDriverInputOutput &, hknpVehicleSteering::SteeringAnglesOutput &);
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hknpVehicleDefaultSteering(hkFinishLoadedObjectFlag);
    hknpVehicleDefaultSteering();
    virtual void calcSteering(const float, const hknpVehicleInstance *, const hknpVehicleDriverInput::FilteredDriverInputOutput &, hknpVehicleSteering::SteeringAnglesOutput &);
    static const hkInternalClassMember Members[0];
    float m_maxSteeringAngle;  // 0x10
    float m_maxSpeedFullSteeringAngle;  // 0x14
    hkArray<hkBool, hkContainerHeapAllocator> m_doesWheelSteer;  // 0x18
};
