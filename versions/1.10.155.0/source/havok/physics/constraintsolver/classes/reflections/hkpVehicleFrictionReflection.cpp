#include "havok/common/base/reflection/hkclass.h"
#include "havok/physics/constraintsolver/vehiclefriction/hkpvehiclefriction.h"

extern hkClass hkpVehicleFrictionDescriptionClass;
extern hkClass hkpVehicleFrictionDescriptionAxisDescriptionClass;
extern hkClass hkpVehicleFrictionStatusClass;
extern hkClass hkpVehicleFrictionStatusAxisStatusClass;

const hkClass &hkpVehicleFrictionDescription::AxisDescription::staticClass() {
    return hkpVehicleFrictionDescriptionAxisDescriptionClass;
}

const hkClass &hkpVehicleFrictionDescription::staticClass() {
    return hkpVehicleFrictionDescriptionClass;
}

const hkClass &hkpVehicleFrictionStatus::AxisStatus::staticClass() {
    return hkpVehicleFrictionStatusAxisStatusClass;
}

const hkClass &hkpVehicleFrictionStatus::staticClass() {
    return hkpVehicleFrictionStatusClass;
}
