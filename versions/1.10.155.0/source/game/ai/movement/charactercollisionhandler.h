#pragma once
#include "bscore/bstsingleton.h"
#include "bshavok/bhkcharactercollisionhandler.h"

class CharacterCollisionHandler;
class bhkCharacterController;
template <class T> struct BSTSingletonSDMOpStaticBuffer;

class CharacterCollisionHandler : public bhkCharacterCollisionHandler, public BSTSingletonSDM<CharacterCollisionHandler, BSTSingletonSDMOpStaticBuffer> {
public:
    CharacterCollisionHandler();
    virtual ~CharacterCollisionHandler();
    void EnableCharacterCollisionMessages();
    void DisableCharacterCollisionMessages();
    virtual void HandleCharacterCollision(bhkCharacterController & arFirstController, bhkCharacterController & arSecondController);
private:
    bool bSendMessages;  // 0xa
};
