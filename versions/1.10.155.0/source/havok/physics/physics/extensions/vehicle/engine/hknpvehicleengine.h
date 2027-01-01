#pragma once
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/physics/physics/extensions/vehicle/driverinput/hknpvehicledriverinput.h"
#include "havok/physics/physics/extensions/vehicle/transmission/hknpvehicletransmission.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hknpVehicleInstance;
struct hkInternalClassMember;

class hknpVehicleEngine : public hkReferencedObject {
public:
    struct EngineOutput {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        float m_torque;  // 0x0
        float m_rpm;  // 0x4
    };
    virtual void calcEngineInfo(const float, const hknpVehicleInstance *, const hknpVehicleDriverInput::FilteredDriverInputOutput &, const hknpVehicleTransmission::TransmissionOutput &, hknpVehicleEngine::EngineOutput &) = 0;
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
protected:
    hknpVehicleEngine();
public:
    hknpVehicleEngine(hkFinishLoadedObjectFlag);
    static const hkInternalClassMember Members[0];
};
