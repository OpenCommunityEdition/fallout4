#include "havok/source/behavior/behavior/character/hkbcharacter.h"
#include "havok/source/behavior/utilities/physics/interface/hkbspatialqueryinterface.h"

void hkbCharacter::setSpatialQueryInterface(hkbSpatialQueryInterface *apHkbSpatialQueryInterface) {
    m_spatialQueryInterface = apHkbSpatialQueryInterface;
}
