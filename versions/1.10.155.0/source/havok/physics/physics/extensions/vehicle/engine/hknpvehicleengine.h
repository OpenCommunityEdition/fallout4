#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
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
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(EngineOutput);
        float m_torque;
        float m_rpm;
    };
    virtual void calcEngineInfo(const float, const hknpVehicleInstance *, const hknpVehicleDriverInput::FilteredDriverInputOutput &, const hknpVehicleTransmission::TransmissionOutput &, EngineOutput &) = 0;
    HK_DECLARE_CLASS_ALLOCATOR(hknpVehicleEngine);
    static const hkClass &staticClass();
protected:
    hknpVehicleEngine() {}
public:
    hknpVehicleEngine(hkFinishLoadedObjectFlag flag) : hkReferencedObject(flag) {}
    static const hkInternalClassMember Members[];
};
