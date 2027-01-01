#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics/physics/extensions/vehicle/brake/hknpvehiclebrake.h"
#include "havok/physics/physics/extensions/vehicle/driverinput/hknpvehicledriverinput.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hknpVehicleInstance;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

class hknpVehicleDefaultBrake : public hknpVehicleBrake {
public:
    struct WheelBrakingProperties {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(WheelBrakingProperties);
        static const hkClass &staticClass();
        static const hkInternalClassMember Members[];
        float m_maxBreakingTorque;
        float m_minPedalInputToBlock;
        hkBool m_isConnectedToHandbrake;
    };
    HK_DECLARE_CLASS_ALLOCATOR(hknpVehicleDefaultBrake);
    static const hkClass &staticClass();
    hknpVehicleDefaultBrake(hkFinishLoadedObjectFlag flag) : hknpVehicleBrake(flag), m_wheelBrakingProperties(flag) {}
    hknpVehicleDefaultBrake();
    virtual void calcBreakingInfo(const float, const hknpVehicleInstance *, const hknpVehicleDriverInput::FilteredDriverInputOutput &, hknpVehicleBrake::WheelBreakingOutput &);
    static const hkInternalClassMember Members[];
    hkArray<WheelBrakingProperties, hkContainerHeapAllocator> m_wheelBrakingProperties;
    float m_wheelsMinTimeToBlock;
};
