#pragma once
#include "havok/common/base/object/hkreferencedobject.h"

class hknpCharacterContext;
struct hknpCharacterInput;
struct hknpCharacterOutput;

class hknpCharacterState : public hkReferencedObject {
public:
    enum hknpCharacterStateType {
        HK_CHARACTER_ON_GROUND,
        HK_CHARACTER_JUMPING,
        HK_CHARACTER_IN_AIR,
        HK_CHARACTER_CLIMBING,
        HK_CHARACTER_FLYING,
        HK_CHARACTER_USER_STATE_0,
        HK_CHARACTER_USER_STATE_1,
        HK_CHARACTER_USER_STATE_2,
        HK_CHARACTER_USER_STATE_3,
        HK_CHARACTER_USER_STATE_4,
        HK_CHARACTER_USER_STATE_5,
        HK_CHARACTER_MAX_STATE_ID,
    };
    virtual hknpCharacterState::hknpCharacterStateType getType() const = 0;
    virtual void update(hknpCharacterContext &, const hknpCharacterInput &, hknpCharacterOutput &) = 0;
    virtual void change(hknpCharacterContext &, const hknpCharacterInput &, hknpCharacterOutput &) = 0;
    virtual void enterState(hknpCharacterContext & context, hknpCharacterState::hknpCharacterStateType prevState, const hknpCharacterInput & input, hknpCharacterOutput & output);
    virtual void leaveState(hknpCharacterContext & context, hknpCharacterState::hknpCharacterStateType nextState, const hknpCharacterInput & input, hknpCharacterOutput & output);
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64 nbytes);
    static void operator delete(void * p, void * nbytes);
    static void operator delete(void * p, unsigned __int64 nbytes);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
};
