#pragma once
#include "havok/physics/physics/extensions/vehicle/hknpvehicledata.h"

inline unsigned char hknpVehicleInstance::getNumWheels() const {
    return m_data->m_numWheels;
}
