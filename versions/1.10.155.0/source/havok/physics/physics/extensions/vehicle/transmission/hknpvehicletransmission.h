#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hknpVehicleInstance;
struct hkInternalClassMember;

class hknpVehicleTransmission : public hkReferencedObject {
public:
    struct TransmissionOutput {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(TransmissionOutput);
        float m_transmissionRPM;
        float m_mainTransmittedTorque;
        float *m_wheelsTransmittedTorque;
        signed char m_numWheelsTramsmittedTorque;
        hkBool m_isReversing;
        signed char m_currentGear;
        hkBool m_delayed;
        float m_clutchDelayCountdown;
    };
    virtual void calcTransmission(const float, const hknpVehicleInstance *, TransmissionOutput &) = 0;
    HK_DECLARE_CLASS_ALLOCATOR(hknpVehicleTransmission);
    static const hkClass &staticClass();
protected:
    hknpVehicleTransmission() {}
public:
    hknpVehicleTransmission(hkFinishLoadedObjectFlag flag) : hkReferencedObject(flag) {}
    static const hkInternalClassMember Members[];
};
