#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/physics/physics/extensions/vehicle/driverinput/hknpvehicledriverinput.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hknpVehicleInstance;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

class hknpVehicleSteering : public hkReferencedObject {
public:
    struct SteeringAnglesOutput {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(SteeringAnglesOutput);
        float m_mainSteeringAngle;
        float m_mainSteeringAngleAssumingNoReduction;
        hkInplaceArray<float, 32, hkContainerHeapAllocator> m_wheelsSteeringAngle;
    };
    virtual void calcSteering(const float, const hknpVehicleInstance *, const hknpVehicleDriverInput::FilteredDriverInputOutput &, SteeringAnglesOutput &) = 0;
    HK_DECLARE_CLASS_ALLOCATOR(hknpVehicleSteering);
    static const hkClass &staticClass();
protected:
    hknpVehicleSteering() {}
public:
    hknpVehicleSteering(hkFinishLoadedObjectFlag flag) : hkReferencedObject(flag) {}
    static const hkInternalClassMember Members[];
};
