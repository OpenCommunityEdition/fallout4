#include "havok/behavior/utilities/physics/interface/hkbcharactercontroller.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/driver/charactercontroller/hkbcharactercontrollerdriver.h"

bool hkbCharacterControllerDriver::isEnabled() const {
    return m_isEnabled;
}

void hkbCharacterControllerDriver::setEnabled(bool abValue) {
    if (m_isEnabled != abValue) {
        m_isEnabled = abValue;
        reset();
    }
}

const hkbCharacterController *hkbCharacterControllerDriver::getController() const {
    return m_controller;
}

void hkbCharacterControllerDriver::setCollisionFilterInfo(unsigned int auiValue) {
    if (m_controller)
        m_controller->setCollisionFilterInfo(auiValue);
}
