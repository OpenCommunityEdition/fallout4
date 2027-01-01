#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics/physics/extensions/vehicle/transmission/hknpvehicletransmission.h"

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
    HK_DECLARE_CLASS_ALLOCATOR(hknpVehicleDefaultTransmission);
    static const hkClass &staticClass();
    hknpVehicleDefaultTransmission(hkFinishLoadedObjectFlag flag) :
        hknpVehicleTransmission(flag),
        m_gearsRatio(flag),
        m_wheelsTorqueRatio(flag) {
    }
    hknpVehicleDefaultTransmission();
    virtual void calcTransmission(const float, const hknpVehicleInstance *, hknpVehicleTransmission::TransmissionOutput &);
    static float calculatePrimaryTransmissionRatio(const float, const float, const float, const float);
    static float calculatePrimaryTransmissionRatioKPH(const float, const float, const float, const float);
    static const hkInternalClassMember Members[];
    float m_downshiftRPM;
    float m_upshiftRPM;
    float m_primaryTransmissionRatio;
    float m_clutchDelayTime;
    float m_reverseGearRatio;
    hkArray<float, hkContainerHeapAllocator> m_gearsRatio;
    hkArray<float, hkContainerHeapAllocator> m_wheelsTorqueRatio;
};
