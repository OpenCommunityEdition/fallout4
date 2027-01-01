#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/physics2012/utilities/charactercontrol/statemachine/hkpcharacterstate.h"

class hkpCharacterState;

class hkpCharacterStateManager : public hkReferencedObject {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkpCharacterStateManager);
    hkpCharacterStateManager();
    virtual ~hkpCharacterStateManager();
    void registerState(hkpCharacterState *, hkpCharacterStateType);
    hkpCharacterState *getState(hkpCharacterStateType) const;
private:
    hkpCharacterState *m_registeredState[11];
};
