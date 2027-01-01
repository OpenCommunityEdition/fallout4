#pragma once
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/physics/physics/extensions/charactercontrol/statemachine/hknpcharacterstate.h"

class hknpCharacterStateManager : public hkReferencedObject {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64 nbytes);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hknpCharacterStateManager();
    virtual ~hknpCharacterStateManager();
    void registerState(hknpCharacterState *, hknpCharacterState::hknpCharacterStateType);
    hknpCharacterState * getState(hknpCharacterState::hknpCharacterStateType) const;
private:
    hknpCharacterState * m_states[11];  // 0x10
};
