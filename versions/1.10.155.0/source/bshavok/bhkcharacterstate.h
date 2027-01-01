#pragma once
#include "havok/source/physics/physics/extensions/charactercontrol/statemachine/hknpcharacterstate.h"

class bhkCharacterController;
class hknpCharacterContext;
struct hknpCharacterInput;
struct hknpCharacterOutput;

class bhkCharacterState : public hknpCharacterState {
public:
    virtual void Update(bhkCharacterController &) = 0;
    bhkCharacterState();
    virtual void update(hknpCharacterContext &, const hknpCharacterInput &, hknpCharacterOutput &);
    virtual void change(hknpCharacterContext &, const hknpCharacterInput &, hknpCharacterOutput &);
};
