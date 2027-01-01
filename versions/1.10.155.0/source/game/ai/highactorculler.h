#pragma once
#include "bsshader/bsfadenodeculler.h"
#include "game/ai/processlists.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class Actor;
class BSMultiBound;
class BSMultiBoundNode;
class BSMultiBoundSphere;
class NiCamera;

class HighActorCuller : public MobIterOperator {
public:
    HighActorCuller();
    virtual ~HighActorCuller();
    void Init(NiCamera * apCamera);
    virtual void Operate(Actor * apMob);
    void Run(NiCamera * apCamera);
protected:
    BSFadeNodeCuller Culler;  // 0x10
    NiPointer<BSMultiBoundNode> spMBNode;  // 0x130
    NiPointer<BSMultiBound> spMB;  // 0x138
    NiPointer<BSMultiBoundSphere> spMBSphere;  // 0x140
};
