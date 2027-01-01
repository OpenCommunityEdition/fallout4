#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/physics/physics/extensions/vehicle/driverinput/hknpvehicledriverinput.h"

class hkBool;
class hkClass;
class hkFinishLoadedObjectFlag;
class hknpVehicleInstance;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

class hknpVehicleBrake : public hkReferencedObject {
public:
    struct WheelBreakingOutput {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(WheelBreakingOutput);
        hkInplaceArray<float, 32, hkContainerHeapAllocator> m_brakingTorque;
        hkInplaceArray<hkBool, 32, hkContainerHeapAllocator> m_isFixed;
        float m_wheelsTimeSinceMaxPedalInput;
    };
    virtual void calcBreakingInfo(const float, const hknpVehicleInstance *, const hknpVehicleDriverInput::FilteredDriverInputOutput &, WheelBreakingOutput &) = 0;
    HK_DECLARE_CLASS_ALLOCATOR(hknpVehicleBrake);
    static const hkClass &staticClass();
protected:
    hknpVehicleBrake() {}
public:
    hknpVehicleBrake(hkFinishLoadedObjectFlag flag) : hkReferencedObject(flag) {}
    static const hkInternalClassMember Members[];
};
