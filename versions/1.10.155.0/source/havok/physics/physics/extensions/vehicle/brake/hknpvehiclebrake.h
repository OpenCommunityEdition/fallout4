#pragma once
#include "havok/common/base/container/array/hkarray.h"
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
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        hkInplaceArray<float, 32, hkContainerHeapAllocator> m_brakingTorque;  // 0x0
        hkInplaceArray<hkBool, 32, hkContainerHeapAllocator> m_isFixed;  // 0x90
        float m_wheelsTimeSinceMaxPedalInput;  // 0xc0
    };
    virtual void calcBreakingInfo(const float, const hknpVehicleInstance *, const hknpVehicleDriverInput::FilteredDriverInputOutput &, hknpVehicleBrake::WheelBreakingOutput &) = 0;
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
protected:
    hknpVehicleBrake();
public:
    hknpVehicleBrake(hkFinishLoadedObjectFlag);
    static const hkInternalClassMember Members[0];
};
