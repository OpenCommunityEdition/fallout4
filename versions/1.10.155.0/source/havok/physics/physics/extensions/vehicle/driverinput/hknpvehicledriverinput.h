#pragma once
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hknpVehicleDriverInputStatus;
class hknpVehicleInstance;
struct hkInternalClassMember;

class hknpVehicleDriverInputStatus : public hkReferencedObject {
public:
    virtual hknpVehicleDriverInputStatus * clone() const = 0;
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hknpVehicleDriverInputStatus(hkFinishLoadedObjectFlag);
    hknpVehicleDriverInputStatus();
    virtual ~hknpVehicleDriverInputStatus();
    static const hkInternalClassMember Members[0];
};

class hknpVehicleDriverInput : public hkReferencedObject {
public:
    struct FilteredDriverInputOutput {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        float m_acceleratorPedalInput;  // 0x0
        float m_brakePedalInput;  // 0x4
        float m_steeringWheelInput;  // 0x8
        hkBool m_handbrakeOn;  // 0xc
        hkBool m_tryingToReverse;  // 0xd
    };
    virtual void calcDriverInput(const float, const hknpVehicleInstance *, const hknpVehicleDriverInputStatus *, hknpVehicleDriverInput::FilteredDriverInputOutput &) = 0;
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hknpVehicleDriverInput(hkFinishLoadedObjectFlag);
    hknpVehicleDriverInput();
    static const hkInternalClassMember Members[0];
};
