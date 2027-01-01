#pragma once
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics/physics/extensions/vehicle/brake/hknpvehiclebrake.h"
#include "havok/physics/physics/extensions/vehicle/driverinput/hknpvehicledriverinput.h"
#include "havok/source/common/base/container/array/hkarray.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hknpVehicleInstance;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

class hknpVehicleDefaultBrake : public hknpVehicleBrake {
public:
    struct WheelBrakingProperties {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        static const hkClass & staticClass();
        static const hkInternalClassMember Members[0];
        float m_maxBreakingTorque;  // 0x0
        float m_minPedalInputToBlock;  // 0x4
        hkBool m_isConnectedToHandbrake;  // 0x8
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hknpVehicleDefaultBrake(hkFinishLoadedObjectFlag);
    hknpVehicleDefaultBrake();
    virtual void calcBreakingInfo(const float, const hknpVehicleInstance *, const hknpVehicleDriverInput::FilteredDriverInputOutput &, hknpVehicleBrake::WheelBreakingOutput &);
    static const hkInternalClassMember Members[0];
    hkArray<hknpVehicleDefaultBrake::WheelBrakingProperties, hkContainerHeapAllocator> m_wheelBrakingProperties;  // 0x10
    float m_wheelsMinTimeToBlock;  // 0x20
};
