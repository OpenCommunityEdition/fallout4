#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/physics/physics/extensions/charactercontrol/statemachine/hknpcharacterstate.h"

class hknpCharacterStateManager : public hkReferencedObject {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hknpCharacterStateManager);
    hknpCharacterStateManager();
    virtual ~hknpCharacterStateManager();
    void registerState(hknpCharacterState *, hknpCharacterState::hknpCharacterStateType);
    hknpCharacterState *getState(hknpCharacterState::hknpCharacterStateType) const;
private:
    hknpCharacterState *m_states[11];
};
