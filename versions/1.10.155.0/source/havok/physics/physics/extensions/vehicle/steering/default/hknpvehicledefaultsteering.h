#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics/physics/extensions/vehicle/driverinput/hknpvehicledriverinput.h"
#include "havok/physics/physics/extensions/vehicle/steering/hknpvehiclesteering.h"

class hkBool;
class hkClass;
class hkFinishLoadedObjectFlag;
class hknpVehicleInstance;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

class hknpVehicleDefaultSteering : public hknpVehicleSteering {
public:
    virtual void calcMainSteeringAngle(const float, const hknpVehicleInstance *, const hknpVehicleDriverInput::FilteredDriverInputOutput &, hknpVehicleSteering::SteeringAnglesOutput &);
    HK_DECLARE_CLASS_ALLOCATOR(hknpVehicleDefaultSteering);
    static const hkClass &staticClass();
    hknpVehicleDefaultSteering(hkFinishLoadedObjectFlag flag) : hknpVehicleSteering(flag), m_doesWheelSteer(flag) {}
    hknpVehicleDefaultSteering();
    virtual void calcSteering(const float, const hknpVehicleInstance *, const hknpVehicleDriverInput::FilteredDriverInputOutput &, hknpVehicleSteering::SteeringAnglesOutput &);
    static const hkInternalClassMember Members[];
    float m_maxSteeringAngle;
    float m_maxSpeedFullSteeringAngle;
    hkArray<hkBool, hkContainerHeapAllocator> m_doesWheelSteer;
};
