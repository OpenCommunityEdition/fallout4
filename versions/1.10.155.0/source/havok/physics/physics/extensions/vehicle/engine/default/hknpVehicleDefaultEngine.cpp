#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/physics/physics/extensions/vehicle/engine/default/hknpvehicledefaultengine.h"
#include "havok/physics/physics/extensions/vehicle/engine/hknpvehicleengine.h"

hknpVehicleDefaultEngine::hknpVehicleDefaultEngine() : m_minRPM(1000.0f), m_optRPM(4000.0f), m_maxRPM(6000.0f), m_maxTorque(800.0f),
                                                   m_torqueFactorAtMinRPM(1.0f), m_torqueFactorAtMaxRPM(1.0f),
                                                   m_resistanceFactorAtMinRPM(0.0f), m_resistanceFactorAtOptRPM(0.0f),
                                                   m_resistanceFactorAtMaxRPM(0.0f), m_clutchSlipRPM(2000.0f) {}
