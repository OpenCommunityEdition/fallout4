#include "havok/behavior/behavior/modifier/charactercontroller/hkbcharactercontrollermodifier.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/character/hkbcharacter.h"
#include "havok/source/behavior/behavior/context/hkbcontext.h"
#include "havok/source/behavior/behavior/driver/charactercontroller/hkbcharactercontrollerdriver.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"
#include "havok/source/behavior/utilities/physics/interface/hkbphysicsinterface.h"

hkbNode *hkbCharacterControllerModifier::cloneNode(hkbBehaviorGraph &arHkbBehaviorGraph) const {
    return new hkbCharacterControllerModifier(*this);
}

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
