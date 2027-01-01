#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/physics/physics/extensions/vehicle/driverinput/hknpvehicledriverinput.h"
#include "havok/physics/physics/extensions/vehicle/engine/default/hknpvehicledefaultengine.h"
#include "havok/physics/physics/extensions/vehicle/engine/hknpvehicleengine.h"
#include "havok/physics/physics/extensions/vehicle/hknpvehicleinstance.h"
#include "havok/physics/physics/extensions/vehicle/transmission/hknpvehicletransmission.h"

hknpVehicleDefaultEngine::hknpVehicleDefaultEngine() : m_minRPM(1000.0f), m_optRPM(4000.0f), m_maxRPM(6000.0f), m_maxTorque(800.0f),
                                                   m_torqueFactorAtMinRPM(1.0f), m_torqueFactorAtMaxRPM(1.0f),
                                                   m_resistanceFactorAtMinRPM(0.0f), m_resistanceFactorAtOptRPM(0.0f),
                                                   m_resistanceFactorAtMaxRPM(0.0f), m_clutchSlipRPM(2000.0f) {}

void hknpVehicleDefaultEngine::calcEngineInfo(float deltaTime, const hknpVehicleInstance *vehicle,
    const hknpVehicleDriverInput::FilteredDriverInputOutput &filteredDriverInputInfo,
    const hknpVehicleTransmission::TransmissionOutput &transmissionInfo, hknpVehicleEngine::EngineOutput &engineOutput) {
    float rpm = transmissionInfo.m_transmissionRPM;
    engineOutput.m_rpm = rpm;
    float throttle = filteredDriverInputInfo.m_acceleratorPedalInput;
    if (rpm < m_minRPM) {
        float slipStart = m_minRPM * 0.5f;
        float slip = throttle * m_clutchSlipRPM;
        if (rpm < slipStart)
            engineOutput.m_rpm = m_minRPM + slip;
        else
            engineOutput.m_rpm = (rpm - slipStart) * slip / (m_minRPM - slipStart) + m_minRPM;
    }
    float fValue = engineOutput.m_rpm;
    float diff = fValue - m_optRPM;
    float torque;
    float resistance;
    if (diff < 0.0f) {
        float inv = 1.0f / (m_minRPM - m_optRPM);
        resistance = ((m_resistanceFactorAtMinRPM - m_resistanceFactorAtOptRPM) * inv * diff + m_resistanceFactorAtOptRPM) * m_maxTorque;
        torque = ((m_torqueFactorAtMinRPM - 1.0f) * inv * inv * (diff * diff) + 1.0f) * m_maxTorque;
        if (transmissionInfo.m_transmissionRPM < m_minRPM)
            resistance *= transmissionInfo.m_transmissionRPM / m_minRPM;
    } else if (fValue < m_maxRPM) {
        float otherInv = 1.0f / (m_maxRPM - m_optRPM);
        resistance = ((m_resistanceFactorAtMaxRPM - m_resistanceFactorAtOptRPM) * otherInv * diff + m_resistanceFactorAtOptRPM) * m_maxTorque;
        torque = ((m_torqueFactorAtMaxRPM - 1.0f) * otherInv * otherInv * (diff * diff) + 1.0f) * m_maxTorque;
    } else {
        engineOutput.m_rpm = m_maxRPM;
        resistance = m_resistanceFactorAtMaxRPM * m_maxTorque;
        torque = 0.0f;
    }
    engineOutput.m_torque = torque * throttle - resistance;
}
