#pragma once
#include "bsanimation/bshkbgraphinspection.h"
#include "bscore/bstsingleton.h"
#include "havok/source/behavior/behavior/generator/referencepose/hkbreferenceposegenerator.h"
#include "havok/source/behavior/behavior/statemachine/hkbstatemachine.h"

class BSSpinLock;
class hkbContext;
class hkbGenerator;
class hkbStateMachine;
template <class T> struct BSTSingletonSDMOpStaticBuffer;
namespace BShkbUtils { struct RecursionParameters; }

namespace `anonymous-namespace' {

class BehaviorGraphSwapSetupFunctor : public BShkbUtils::SearchAllStateMachineChildrenFunctor {
    BehaviorGraphSwapSetupFunctor(const `anonymous-namespace'::BehaviorGraphSwapSetupFunctor &);
public:
    BehaviorGraphSwapSetupFunctor(hkbStateMachine &);
    virtual void operator()(const hkbContext &, hkbGenerator &, BShkbUtils::RecursionParameters &);
private:
    `anonymous-namespace'::BehaviorGraphSwapSetupFunctor & operator=(const `anonymous-namespace'::BehaviorGraphSwapSetupFunctor &);
    hkbStateMachine & rStateMachine;  // 0x8
    bool bFoundSwapGenerator;  // 0x10
};

class BehaviorGraphSwapInstanceInitializationFunctor : public BShkbUtils::SearchAllStateMachineChildrenFunctor {
    BehaviorGraphSwapInstanceInitializationFunctor(const `anonymous-namespace'::BehaviorGraphSwapInstanceInitializationFunctor &);
public:
    BehaviorGraphSwapInstanceInitializationFunctor(BSSpinLock &);
    virtual void operator()(const hkbContext &, hkbGenerator &, BShkbUtils::RecursionParameters &);
    bool QFoundSwapGenerator() const;
private:
    `anonymous-namespace'::BehaviorGraphSwapInstanceInitializationFunctor & operator=(const `anonymous-namespace'::BehaviorGraphSwapInstanceInitializationFunctor &);
    BSSpinLock & rInstanceDataLock;  // 0x8
    bool bFoundSwapGenerator;  // 0x10
};

struct StateMachineDefaultConstruction : public BSTSingletonSDM<StateMachineDefaultConstruction, BSTSingletonSDMOpStaticBuffer> {
    StateMachineDefaultConstruction();
    hkbStateMachine & QSwapStateMachineTemplate();
    hkbReferencePoseGenerator & QReferencePoseGeneratorTemplate();
private:
    hkbStateMachine SwapStateMachineTemplate;  // 0x8
    hkbReferencePoseGenerator ReferencePoseGenerator;  // 0x150
};

}  // namespace `anonymous-namespace'
