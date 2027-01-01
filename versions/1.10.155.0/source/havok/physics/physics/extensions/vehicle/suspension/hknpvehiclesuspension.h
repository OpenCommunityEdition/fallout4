#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/physics/physics/extensions/vehicle/wheelcollide/hknpvehiclewheelcollide.h"
#include "havok/source/common/base/container/array/hkarray.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hknpVehicleInstance;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

class hknpVehicleSuspension : public hkReferencedObject {
public:
    struct SuspensionWheelParameters {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        static const hkClass & staticClass();
        static const hkInternalClassMember Members[0];
        hkVector4f m_hardpointChassisSpace;  // 0x0
        hkVector4f m_directionChassisSpace;  // 0x10
        float m_length;  // 0x20
    };
    virtual void calcSuspension(const float, const hknpVehicleInstance *, const hknpVehicleWheelCollide::CollisionDetectionWheelOutput *, float *) = 0;
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hknpVehicleSuspension(hkFinishLoadedObjectFlag);
    hknpVehicleSuspension();
    static const hkInternalClassMember Members[0];
    hkArray<hknpVehicleSuspension::SuspensionWheelParameters, hkContainerHeapAllocator> m_wheelParams;  // 0x10
};
