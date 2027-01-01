#include "havok/physics/physics/extensions/vehicle/aerodynamics/default/hknpvehicledefaultaerodynamics.h"

float hknpVehicleDefaultAerodynamics::calcAerodynamicLift(float afValue) const {
    return m_airDensity * 0.5f * m_liftCoefficient * m_frontalArea * afValue * afValue;
}
