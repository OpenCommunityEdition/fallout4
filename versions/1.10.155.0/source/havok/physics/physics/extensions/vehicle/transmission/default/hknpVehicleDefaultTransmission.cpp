#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics/physics/extensions/vehicle/hknpvehicleinstance.h"
#include "havok/physics/physics/extensions/vehicle/transmission/default/hknpvehicledefaulttransmission.h"
#include "havok/physics/physics/extensions/vehicle/transmission/hknpvehicletransmission.h"
#include "havok/source/common/base/container/array/hkarray.h"

hknpVehicleDefaultTransmission::hknpVehicleDefaultTransmission() {
    m_downshiftRPM = 0.0f;
    m_upshiftRPM = 0.0f;
    m_primaryTransmissionRatio = 0.0f;
    m_clutchDelayTime = 0.0f;
    m_reverseGearRatio = 0.0f;
}

float hknpVehicleDefaultTransmission::calculatePrimaryTransmissionRatio(float afValue, float afValue2, float afValue3, float afValue4) {
    return afValue3 / (afValue * 1.609f * 0.2777778f / afValue2 * 60.0f * 0.15915494f) / afValue4;
}

float hknpVehicleDefaultTransmission::calculatePrimaryTransmissionRatioKPH(float afValue, float afValue2, float afValue3, float afValue4) {
    return calculatePrimaryTransmissionRatio(afValue * 0.621f, afValue2, afValue3, afValue4);
}

float hknpVehicleDefaultTransmission::calcMainTransmittedTorque(const hknpVehicleInstance *source,
    hknpVehicleTransmission::TransmissionOutput &holder) const {
    if (holder.m_delayed)
        return 0.0f;
    float scale = source->m_torque;
    float baseScale = const_cast<hknpVehicleDefaultTransmission *>(this)->getCurrentRatio(source, holder);
    return baseScale * scale;
}
