#pragma once
#include "bscore/bstsingleton.h"

class bhkCharacterCollisionHandler;
class bhkCharacterController;

class bhkCharacterCollisionHandler : public BSTSingletonExplicit<bhkCharacterCollisionHandler> {
public:
    virtual ~bhkCharacterCollisionHandler() {}
    virtual void HandleCharacterCollision(bhkCharacterController &, bhkCharacterController &) = 0;
    bhkCharacterCollisionHandler() {}
};
