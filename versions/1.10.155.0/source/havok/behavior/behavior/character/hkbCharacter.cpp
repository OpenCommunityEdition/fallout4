#include "havok/behavior/behavior/world/hkbworldlistener.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/character/hkbanimationbindingset.h"
#include "havok/source/behavior/behavior/character/hkbcharacter.h"
#include "havok/source/behavior/behavior/character/hkbcharacterdata.h"
#include "havok/source/behavior/behavior/character/hkbcharactersetup.h"
#include "havok/source/behavior/behavior/character/hkbmirroredskeletoninfo.h"
#include "havok/source/behavior/behavior/driver/charactercontroller/hkbcharactercontrollerdriver.h"
#include "havok/source/behavior/behavior/driver/docking/hkbdockingdriver.h"
#include "havok/source/behavior/behavior/driver/footik/hkbfootikdriver.h"
#include "havok/source/behavior/behavior/driver/footik/hkbfootikdriverinfo.h"
#include "havok/source/behavior/behavior/driver/handik/hkbhandikdriver.h"
#include "havok/source/behavior/behavior/driver/handik/hkbhandikdriverinfo.h"
#include "havok/source/behavior/behavior/driver/ragdoll/hkbragdolldriver.h"
#include "havok/source/behavior/behavior/world/hkbworld.h"
#include "havok/source/behavior/utilities/physics/hkbphysicsbasetypes.h"
#include "havok/source/behavior/utilities/physics/interface/hkbragdollinterface.h"
#include "havok/source/behavior/utilities/physics/interface/hkbspatialqueryinterface.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkrefptr.h"

void hkbCharacter::setWorld(hkbWorld *apHkbWorld) {
    m_world = apHkbWorld;
}

void hkbCharacter::clearUnsupportedBits(int &arValue, bool abValue) const {
    if (!m_ragdollInterface)
        arValue &= ~0x20;
    if (m_setup) {
        const hkbCharacterData *pData = m_setup->getData();
        if (pData) {
            if (!pData->m_characterControllerSetup.m_controllerCinfo)
                arValue &= ~0x10;
            if (!pData->m_footIkDriverInfo)
                arValue &= ~0x40;
            if (!pData->m_handIkDriverInfo)
                arValue &= ~0x8;
            if (!pData->m_mirroredSkeletonInfo)
                arValue &= ~0x2;
        } else {
            arValue &= ~0x5A;
        }
    } else {
        arValue &= ~0x5A;
    }
    if (abValue) {
        ensureDriversSupportCapabilities(arValue);
    } else {
        if (!m_ragdollDriver)
            arValue &= ~0x20;
        if (!m_characterControllerDriver)
            arValue &= ~0x10;
        if (!m_footIkDriver)
            arValue &= ~0x40;
        if (!m_handIkDriver)
            arValue &= ~0x8;
        if (!m_dockingDriver)
            arValue &= ~0x4;
        if (!m_aiControlDriver)
            arValue &= ~0x80;
    }
}

void hkbCharacter::refreshOutput() {
    if (m_generatorOutput)
        allocateOutput();
}

void hkbCharacter::setSpatialQueryInterface(hkbSpatialQueryInterface *apHkbSpatialQueryInterface) {
    m_spatialQueryInterface = apHkbSpatialQueryInterface;
}

void *hkbCharacter::getLuaState() const {
    return m_characterLuaState;
}

void hkbCharacter::setAnimationBindingSet(hkbAnimationBindingSet *apHkbAnimationBindingSet) {
    m_animationBindingSet = apHkbAnimationBindingSet;
}

void hkbCharacter::setCapabilities(int aiValue) {
    int iEffectiveCapabilities = m_effectiveCapabilities;
    m_capabilities = aiValue;
    m_effectiveCapabilities = aiValue;
    ensureDriversSupportCapabilities(aiValue);
    if (iEffectiveCapabilities != m_effectiveCapabilities)
        refreshOutput();
}

void hkbCharacter::optimizeCapabilities() {
    int iEffectiveCapabilities = m_effectiveCapabilities;
    m_effectiveCapabilities = m_capabilities;
    clearUnsupportedBits(m_effectiveCapabilities, true);
    if (iEffectiveCapabilities != m_effectiveCapabilities)
        refreshOutput();
}

void hkbCharacter::setBehavior(hkbBehaviorGraph *newBehavior) {
    hkRefPtr<hkbBehaviorGraph> oldBehavior = m_behaviorGraph;
    m_behaviorGraph = newBehavior;
    if (m_world) {
        for (int i = 0; i < m_world->getListeners().getSize(); ++i)
            m_world->getListeners()[i]->characterBehaviorChangedCallback(this, oldBehavior.val());
    }
    refreshOutput();
}

void hkbCharacter::setRagdollInterface(hkbRagdollInterface *apHkbRagdollInterface) {
    m_ragdollInterface = apHkbRagdollInterface;
    if (m_ragdollDriver)
        m_ragdollDriver->setRagdollInterface(apHkbRagdollInterface);
    refreshOutput();
}
