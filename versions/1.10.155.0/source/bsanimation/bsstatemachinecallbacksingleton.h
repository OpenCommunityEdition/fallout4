#pragma once
#include "bscore/bstsingleton.h"
#include "havok/source/behavior/behavior/statemachine/istatemachinecallbacksingleton.h"

class BSStateMachineCallbackSingleton;
class hkbContext;
class hkbStateMachine;
template <class T> struct BSTSingletonSDMOpStaticBuffer;

class BSStateMachineCallbackSingleton : public IStateMachineCallbackSingleton, public BSTSingletonSDM<BSStateMachineCallbackSingleton, BSTSingletonSDMOpStaticBuffer> {
    BSStateMachineCallbackSingleton(const BSStateMachineCallbackSingleton &);
public:
    BSStateMachineCallbackSingleton();
    virtual ~BSStateMachineCallbackSingleton();
    static void InitSDM();
    static void KillSDM();
private:
    virtual void OnActivateImpl(const hkbContext & arContextC, const hkbStateMachine & arStateMachineC);
    virtual void OnDeactivateImpl(const hkbContext & arContextC, const hkbStateMachine & arStateMachineC);
    BSStateMachineCallbackSingleton & operator=(const BSStateMachineCallbackSingleton &);
};
