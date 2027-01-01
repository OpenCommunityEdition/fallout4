#pragma once
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hknpVehicleInstance;
struct hkInternalClassMember;

class hknpVehicleTransmission : public hkReferencedObject {
public:
    struct TransmissionOutput {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        float m_transmissionRPM;  // 0x0
        float m_mainTransmittedTorque;  // 0x4
        float * m_wheelsTransmittedTorque;  // 0x8
        signed char m_numWheelsTramsmittedTorque;  // 0x10
        hkBool m_isReversing;  // 0x11
        signed char m_currentGear;  // 0x12
        hkBool m_delayed;  // 0x13
        float m_clutchDelayCountdown;  // 0x14
    };
    virtual void calcTransmission(const float, const hknpVehicleInstance *, hknpVehicleTransmission::TransmissionOutput &) = 0;
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
protected:
    hknpVehicleTransmission();
public:
    hknpVehicleTransmission(hkFinishLoadedObjectFlag);
    static const hkInternalClassMember Members[0];
};
