#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/physics/physics/extensions/vehicle/wheelcollide/hknpvehiclewheelcollide.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hknpVehicleInstance;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

class hknpVehicleSuspension : public hkReferencedObject {
public:
    struct SuspensionWheelParameters {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(SuspensionWheelParameters);
        static const hkClass &staticClass();
        static const hkInternalClassMember Members[];
        hkVector4f m_hardpointChassisSpace;
        hkVector4f m_directionChassisSpace;
        float m_length;
    };
    virtual void calcSuspension(const float, const hknpVehicleInstance *, const hknpVehicleWheelCollide::CollisionDetectionWheelOutput *, float *) = 0;
    HK_DECLARE_CLASS_ALLOCATOR(hknpVehicleSuspension);
    static const hkClass &staticClass();
    hknpVehicleSuspension(hkFinishLoadedObjectFlag flag) : hkReferencedObject(flag), m_wheelParams(flag) {}
    hknpVehicleSuspension();
    static const hkInternalClassMember Members[];
    hkArray<SuspensionWheelParameters, hkContainerHeapAllocator> m_wheelParams;
};
