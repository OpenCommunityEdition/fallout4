#pragma once
#include "havok/common/base/object/hkreferencedobject.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hknpVehicleInstance;
struct hkInternalClassMember;

class hknpVehicleVelocityDamper : public hkReferencedObject {
public:
    virtual void applyVelocityDamping(const float, hknpVehicleInstance &) = 0;
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
protected:
    hknpVehicleVelocityDamper();
public:
    hknpVehicleVelocityDamper(hkFinishLoadedObjectFlag);
    static const hkInternalClassMember Members[0];
};
