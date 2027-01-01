#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"

class hkpCharacterContext;
struct hkpCharacterInput;
struct hkpCharacterOutput;

enum hkpCharacterStateType {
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

class hkpCharacterState : public hkReferencedObject {
public:
    virtual hkpCharacterStateType getType() const = 0;
    virtual void enterState(hkpCharacterContext &, hkpCharacterStateType, const hkpCharacterInput &, hkpCharacterOutput &);
    virtual void leaveState(hkpCharacterContext &, hkpCharacterStateType, const hkpCharacterInput &, hkpCharacterOutput &);
    virtual void update(hkpCharacterContext &, const hkpCharacterInput &, hkpCharacterOutput &) = 0;
    virtual void change(hkpCharacterContext &, const hkpCharacterInput &, hkpCharacterOutput &) = 0;
    HK_DECLARE_CLASS_ALLOCATOR(hkpCharacterState);
};
