#pragma once
#include "game/ai/processlists.h"

class Actor;
class TESActorBase;

class Reset3DMobIterator : public MobIterOperator {
public:
    virtual void Operate(Actor * apMob);
    TESActorBase * pActorBase;  // 0x10
    unsigned char cFlags;  // 0x18
};
