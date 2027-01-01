#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/physics/physics/extensions/charactercontrol/statemachine/hknpcharactercontext.h"
#include "havok/source/physics/physics/extensions/charactercontrol/statemachine/hknpcharacterstate.h"
#include "havok/source/physics/physics/extensions/charactercontrol/statemachine/hknpcharacterstatemanager.h"

hknpCharacterContext::hknpCharacterContext(const hknpCharacterStateManager *Manager,
    hknpCharacterState::hknpCharacterStateType initialState) : m_characterType(HK_CHARACTER_PROXY), m_stateManager(Manager),
    m_currentState(initialState), m_previousState(initialState), m_filterEnable(true), m_maxLinearAcceleration(625.0f),
    m_maxLinearSpeed(20.0f), m_gain(1.0f) {
    m_previousSurfaceVelocity.setZero();
    m_numUpdatesInCurrentState = 0;
    const_cast<hknpCharacterStateManager *>(m_stateManager)->addReference();
}

hknpCharacterContext::~hknpCharacterContext() {
    m_stateManager->removeReference();
}

hknpCharacterState::hknpCharacterStateType hknpCharacterContext::getState() const {
    return m_currentState;
}

void hknpCharacterContext::setState(hknpCharacterState::hknpCharacterStateType aeHknpCharacterStateType,
                                    const hknpCharacterInput &arHknpCharacterInput, hknpCharacterOutput &arHknpCharacterOutput) {
    hknpCharacterState::hknpCharacterStateType eCurrentState = m_currentState;
    m_stateManager->getState(eCurrentState)->leaveState(*this, aeHknpCharacterStateType, arHknpCharacterInput, arHknpCharacterOutput);
    m_currentState = aeHknpCharacterStateType;
    m_numUpdatesInCurrentState = 0;
    m_stateManager->getState(aeHknpCharacterStateType)->enterState(*this, eCurrentState, arHknpCharacterInput, arHknpCharacterOutput);
}

void hknpCharacterContext::setFilterEnable(hkBool aBool) {
    m_filterEnable = aBool;
}

void hknpCharacterContext::setFilterParameters(float afValue, float afValue2, float afValue3) {
    m_gain = afValue;
    m_maxLinearSpeed = afValue2;
    m_maxLinearAcceleration = afValue3;
}

void hknpCharacterContext::setCharacterType(hknpCharacterContext::CharacterType aeCharacterType) {
    m_characterType = aeCharacterType;
}

int hknpCharacterContext::getNumUpdatesInCurrentState() const {
    return m_numUpdatesInCurrentState;
}

const hkVector4f &hknpCharacterContext::getPreviousSurfaceVelocity() const {
    return m_previousSurfaceVelocity;
}
