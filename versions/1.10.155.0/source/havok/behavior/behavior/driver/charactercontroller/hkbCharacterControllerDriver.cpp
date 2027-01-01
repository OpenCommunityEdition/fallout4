#include <xmmintrin.h>
#include "havok/behavior/utilities/physics/interface/hkbcharactercontroller.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/driver/charactercontroller/hkbcharactercontrollerdriver.h"

hkbCharacterControllerDriver::hkbCharacterControllerDriver() : m_expectedPosition(g_vectorfConstants[2]),
    m_horizontalDisplacement(g_vectorfConstants[2]), m_verticalDisplacement(0.0f), m_isSupported(1),
    m_supportingNormal(g_vectorfConstants[2]), m_storedPosition(g_vectorfConstants[2]), m_storedLinearVelocity(g_vectorfConstants[2]),
    m_isEnabled(1) {
}

hkbCharacterControllerDriver::~hkbCharacterControllerDriver() {}

bool hkbCharacterControllerDriver::isEnabled() const {
    return m_isEnabled;
}

void hkbCharacterControllerDriver::setEnabled(bool abValue) {
    if (m_isEnabled != abValue) {
        m_isEnabled = abValue;
        reset();
    }
}

bool hkbCharacterControllerDriver::isIntegratedWithPhysics() const {
    return m_controller && m_controller->isIntegratedWithPhysics();
}

bool hkbCharacterControllerDriver::isSupported() const {
    return m_isSupported;
}

const hkVector4f &hkbCharacterControllerDriver::getSupportingNormal() const {
    return m_supportingNormal;
}

const hkbCharacterController *hkbCharacterControllerDriver::getController() const {
    return m_controller;
}

void hkbCharacterControllerDriver::setCollisionFilterInfo(unsigned int auiValue) {
    if (m_controller)
        m_controller->setCollisionFilterInfo(auiValue);
}
