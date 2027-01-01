#include "havok/source/physics/physics/extensions/charactercontrol/statemachine/hknpcharacterstate.h"
#include "havok/source/physics/physics/extensions/charactercontrol/statemachine/hknpcharacterstatemanager.h"

hknpCharacterState *hknpCharacterStateManager::getState(hknpCharacterState::hknpCharacterStateType aeHknpCharacterStateType) const {
    return m_states[aeHknpCharacterStateType];
}
