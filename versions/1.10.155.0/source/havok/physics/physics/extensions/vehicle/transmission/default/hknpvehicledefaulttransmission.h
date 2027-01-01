#pragma once
#include "havok/physics/physics/extensions/vehicle/transmission/hknpvehicletransmission.h"
#include "havok/source/common/base/container/array/hkarray.h"

class hkBool;
class hkClass;
class hkFinishLoadedObjectFlag;
class hknpVehicleInstance;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

class hknpVehicleDefaultTransmission : public hknpVehicleTransmission {
public:
    virtual float calcMainTransmittedTorque(const hknpVehicleInstance *, hknpVehicleTransmission::TransmissionOutput &) const;
    virtual float calcTransmissionRPM(const hknpVehicleInstance *, hknpVehicleTransmission::TransmissionOutput &) const;
    virtual hkBool calcIsReversing(const hknpVehicleInstance *, hknpVehicleTransmission::TransmissionOutput &) const;
    virtual void updateCurrentGear(const float, const hknpVehicleInstance *, hknpVehicleTransmission::TransmissionOutput &);
    virtual float getCurrentRatio(const hknpVehicleInstance *, hknpVehicleTransmission::TransmissionOutput &) const;
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hknpVehicleDefaultTransmission(hkFinishLoadedObjectFlag);
    hknpVehicleDefaultTransmission();
    virtual void calcTransmission(const float, const hknpVehicleInstance *, hknpVehicleTransmission::TransmissionOutput &);
    static float calculatePrimaryTransmissionRatio(const float, const float, const float, const float);
    static float calculatePrimaryTransmissionRatioKPH(const float, const float, const float, const float);
    static const hkInternalClassMember Members[0];
    float m_downshiftRPM;  // 0x10
    float m_upshiftRPM;  // 0x14
    float m_primaryTransmissionRatio;  // 0x18
    float m_clutchDelayTime;  // 0x1c
    float m_reverseGearRatio;  // 0x20
    hkArray<float, hkContainerHeapAllocator> m_gearsRatio;  // 0x28
    hkArray<float, hkContainerHeapAllocator> m_wheelsTorqueRatio;  // 0x38
};
