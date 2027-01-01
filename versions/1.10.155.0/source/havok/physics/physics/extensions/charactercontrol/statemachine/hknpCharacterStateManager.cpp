#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/physics/physics/extensions/charactercontrol/statemachine/hknpcharacterstate.h"
#include "havok/source/physics/physics/extensions/charactercontrol/statemachine/hknpcharacterstatemanager.h"

void hknpCharacterStateManager::registerState(hknpCharacterState *apHknpCharacterState,
                                              hknpCharacterState::hknpCharacterStateType aeHknpCharacterStateType) {
    apHknpCharacterState->addReference();
    if (m_states[aeHknpCharacterStateType])
        m_states[aeHknpCharacterStateType]->removeReference();
    m_states[aeHknpCharacterStateType] = apHknpCharacterState;
}

hknpCharacterState *hknpCharacterStateManager::getState(hknpCharacterState::hknpCharacterStateType aeHknpCharacterStateType) const {
    return m_states[aeHknpCharacterStateType];
}
