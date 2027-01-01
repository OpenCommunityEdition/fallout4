#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hknpVehicleInstance;
struct hkInternalClassMember;

class hknpVehicleVelocityDamper : public hkReferencedObject {
public:
    virtual void applyVelocityDamping(const float, hknpVehicleInstance &) = 0;
    HK_DECLARE_CLASS_ALLOCATOR(hknpVehicleVelocityDamper);
    static const hkClass &staticClass();
protected:
    hknpVehicleVelocityDamper() {}
public:
    hknpVehicleVelocityDamper(hkFinishLoadedObjectFlag flag) : hkReferencedObject(flag) {}
    static const hkInternalClassMember Members[];
};
