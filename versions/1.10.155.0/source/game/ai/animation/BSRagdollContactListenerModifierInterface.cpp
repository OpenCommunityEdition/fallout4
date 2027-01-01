#include "game/ai/animation/bsragdollcontactlistenermodifierinterface.h"

BSRagdollContactListenerModifierInterface::~BSRagdollContactListenerModifierInterface() {}

void BSRagdollContactListenerModifierInterface::ProcessQueue() {}

bool BSRagdollContactListenerModifierInterface::ShouldBodiesCollideImpl(unsigned int uiCollisionFilterInfoA,
                                                                        unsigned int uiCollisionFilterInfoB) {
    return ((uiCollisionFilterInfoA ^ uiCollisionFilterInfoB) & ~0xFFFF) != 0;
}
