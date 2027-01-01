#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hknpVehicleInstance;
struct hkInternalClassMember;

class hknpVehicleAerodynamics : public hkReferencedObject {
public:
    struct AerodynamicsDragOutput {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(AerodynamicsDragOutput);
        hkVector4f m_aerodynamicsForce;
        hkVector4f m_aerodynamicsTorque;
    };
    virtual void calcAerodynamics(const float, const hknpVehicleInstance *, AerodynamicsDragOutput &) = 0;
    HK_DECLARE_CLASS_ALLOCATOR(hknpVehicleAerodynamics);
    static const hkClass &staticClass();
protected:
    hknpVehicleAerodynamics() {}
public:
    hknpVehicleAerodynamics(hkFinishLoadedObjectFlag flag) : hkReferencedObject(flag) {}
    static const hkInternalClassMember Members[];
};
