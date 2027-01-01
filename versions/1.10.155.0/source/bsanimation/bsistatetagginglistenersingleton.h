#pragma once
#include "bscore/bstsingleton.h"
#include "havok/source/behavior/custom/generator/bsistatetagging/iistatetagginglistenersingleton.h"

class BSiStateTaggingListenerSingleton;
class hkbContext;
class hkbStateMachine;
template <class T> struct BSTSingletonSDMOpStaticBuffer;

class BSiStateTaggingListenerSingleton : public BSTSingletonSDM<BSiStateTaggingListenerSingleton, BSTSingletonSDMOpStaticBuffer>, public IiStateTaggingListenerSingleton {
    BSiStateTaggingListenerSingleton(const BSiStateTaggingListenerSingleton &);
public:
    BSiStateTaggingListenerSingleton();
    virtual ~BSiStateTaggingListenerSingleton();
    static void InitSDM();
    static void KillSDM();
private:
    virtual void OnStateListenerEnterImpl(const hkbContext & arContext, const hkbStateMachine & arStateMachine, int aiState, int aiPriority);
    virtual void OnStateListenerExitImpl(const hkbContext & arContext, const hkbStateMachine & arStateMachine, int aiState, int aiPriority);
    BSiStateTaggingListenerSingleton & operator=(const BSiStateTaggingListenerSingleton &);
};
