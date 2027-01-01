#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/object/hkreferencedobject.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hknpVehicleInstance;
struct hkInternalClassMember;

class hknpVehicleAerodynamics : public hkReferencedObject {
public:
    struct AerodynamicsDragOutput {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        hkVector4f m_aerodynamicsForce;  // 0x0
        hkVector4f m_aerodynamicsTorque;  // 0x10
    };
    virtual void calcAerodynamics(const float, const hknpVehicleInstance *, hknpVehicleAerodynamics::AerodynamicsDragOutput &) = 0;
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
protected:
    hknpVehicleAerodynamics();
public:
    hknpVehicleAerodynamics(hkFinishLoadedObjectFlag);
    static const hkInternalClassMember Members[0];
};
