#include "havok/behavior/behavior/modifier/charactercontroller/hkbcharactercontrollermodifier.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/character/hkbcharacter.h"
#include "havok/source/behavior/behavior/context/hkbcontext.h"
#include "havok/source/behavior/behavior/driver/charactercontroller/hkbcharactercontrollerdriver.h"
#include "havok/source/behavior/utilities/physics/interface/hkbphysicsinterface.h"

void hkbCharacterControllerModifier::activate(const hkbContext &arHkbContext) {
    hkbPhysicsInterface *pPhysicsInterface = arHkbContext.getPhysicsInterface();
    if (pPhysicsInterface) {
        pPhysicsInterface->lock();
        pPhysicsInterface->getGravity(m_gravity);
        pPhysicsInterface->unlock();
    }
    m_isInitialVelocityAdded = false;
}

void hkbCharacterControllerModifier::update(const hkbContext &arHkbContext, float afValue) {
    if (arHkbContext.m_character->getCharacterControllerDriver())
        m_isTouchingGround = arHkbContext.m_character->getCharacterControllerDriver()->isSupported();
}
