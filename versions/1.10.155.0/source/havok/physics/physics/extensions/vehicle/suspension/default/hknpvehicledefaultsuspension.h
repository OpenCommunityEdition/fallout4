#pragma once
#include "havok/physics/physics/extensions/vehicle/suspension/hknpvehiclesuspension.h"
#include "havok/physics/physics/extensions/vehicle/wheelcollide/hknpvehiclewheelcollide.h"
#include "havok/source/common/base/container/array/hkarray.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hknpVehicleInstance;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

class hknpVehicleDefaultSuspension : public hknpVehicleSuspension {
public:
    struct WheelSpringSuspensionParameters {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        static const hkClass & staticClass();
        static const hkInternalClassMember Members[0];
        float m_strength;  // 0x0
        float m_dampingCompression;  // 0x4
        float m_dampingRelaxation;  // 0x8
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hknpVehicleDefaultSuspension(hkFinishLoadedObjectFlag);
    hknpVehicleDefaultSuspension();
    virtual void calcSuspension(const float, const hknpVehicleInstance *, const hknpVehicleWheelCollide::CollisionDetectionWheelOutput *, float *);
    static const hkInternalClassMember Members[0];
    hkArray<hknpVehicleDefaultSuspension::WheelSpringSuspensionParameters, hkContainerHeapAllocator> m_wheelSpringParams;  // 0x20
};
