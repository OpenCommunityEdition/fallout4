#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics/physics/extensions/vehicle/suspension/hknpvehiclesuspension.h"
#include "havok/physics/physics/extensions/vehicle/wheelcollide/hknpvehiclewheelcollide.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hknpVehicleInstance;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

class hknpVehicleDefaultSuspension : public hknpVehicleSuspension {
public:
    struct WheelSpringSuspensionParameters {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(WheelSpringSuspensionParameters);
        static const hkClass &staticClass();
        static const hkInternalClassMember Members[];
        float m_strength;
        float m_dampingCompression;
        float m_dampingRelaxation;
    };
    HK_DECLARE_CLASS_ALLOCATOR(hknpVehicleDefaultSuspension);
    static const hkClass &staticClass();
    hknpVehicleDefaultSuspension(hkFinishLoadedObjectFlag flag) : hknpVehicleSuspension(flag), m_wheelSpringParams(flag) {}
    hknpVehicleDefaultSuspension();
    virtual void calcSuspension(const float, const hknpVehicleInstance *, const hknpVehicleWheelCollide::CollisionDetectionWheelOutput *, float *);
    static const hkInternalClassMember Members[];
    hkArray<WheelSpringSuspensionParameters, hkContainerHeapAllocator> m_wheelSpringParams;
};
