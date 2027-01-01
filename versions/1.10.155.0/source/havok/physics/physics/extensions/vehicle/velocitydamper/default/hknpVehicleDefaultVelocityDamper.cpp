#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/physics/physics/extensions/vehicle/hknpvehicleinstance.h"
#include "havok/physics/physics/extensions/vehicle/velocitydamper/default/hknpvehicledefaultvelocitydamper.h"
#include "havok/physics/physics/extensions/vehicle/velocitydamper/hknpvehiclevelocitydamper.h"

hknpVehicleDefaultVelocityDamper::hknpVehicleDefaultVelocityDamper() : m_normalSpinDamping(0.0f), m_collisionSpinDamping(0.0f),
                                                                   m_collisionThreshold(1.0f) {}

void hknpVehicleDefaultVelocityDamper::applyVelocityDamping(float afValue, hknpVehicleInstance &arHknpVehicleInstance) {}
