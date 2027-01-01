#pragma once
#include "havok/common/base/container/array/hkarray.h"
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
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        float m_mainSteeringAngle;  // 0x0
        float m_mainSteeringAngleAssumingNoReduction;  // 0x4
        hkInplaceArray<float, 32, hkContainerHeapAllocator> m_wheelsSteeringAngle;  // 0x8
    };
    virtual void calcSteering(const float, const hknpVehicleInstance *, const hknpVehicleDriverInput::FilteredDriverInputOutput &, hknpVehicleSteering::SteeringAnglesOutput &) = 0;
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
protected:
    hknpVehicleSteering();
public:
    hknpVehicleSteering(hkFinishLoadedObjectFlag);
    static const hkInternalClassMember Members[0];
};
