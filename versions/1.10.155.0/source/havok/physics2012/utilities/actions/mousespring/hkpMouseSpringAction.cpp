#include "havok/physics2012/dynamics/action/hkpunaryaction.h"
#include "havok/physics2012/dynamics/entity/hkpentity.h"
#include "havok/source/physics2012/utilities/actions/mousespring/hkpmousespringaction.h"

void hkpMouseSpringAction::setMaxRelativeForce(float afValue) {
    m_maxRelativeForce = afValue;
}

void hkpMouseSpringAction::entityRemovedCallback(hkpEntity *apEntity) {
    hkpUnaryAction::entityRemovedCallback(apEntity);
    m_entity = 0;
}
