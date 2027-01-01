#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/havokenums.h"
#include "havok/source/cloth/cloth/action/simplewind/hclsimplewindaction.h"

void hclSimpleWindAction::step(float afValue) {
    m_currentTime = afValue + m_currentTime;
    _updateAirVelocity();
}

const hkVector4f &hclSimpleWindAction::getCurrentAirVelocity() {
    return m_airVelocity;
}

hclActionSpuDispatchId hclSimpleWindAction::getSpuDispatchId() const {
    return HCL_SPU_ACTION_SIMPLE_WIND;
}
