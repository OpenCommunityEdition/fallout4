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

namespace {

class BehaviorGraphSwapSetupFunctor : public BShkbUtils::SearchAllStateMachineChildrenFunctor {
    BehaviorGraphSwapSetupFunctor(const BehaviorGraphSwapSetupFunctor &);
public:
    BehaviorGraphSwapSetupFunctor(hkbStateMachine &arStateMachine) : rStateMachine(arStateMachine), bFoundSwapGenerator(false) {}
    virtual void operator()(const hkbContext &, hkbGenerator &, BShkbUtils::RecursionParameters &);
private:
    BehaviorGraphSwapSetupFunctor & operator=(const BehaviorGraphSwapSetupFunctor &);
    hkbStateMachine & rStateMachine;  // 0x8
    bool bFoundSwapGenerator;  // 0x10
};

class BehaviorGraphSwapInstanceInitializationFunctor : public BShkbUtils::SearchAllStateMachineChildrenFunctor {
    BehaviorGraphSwapInstanceInitializationFunctor(const BehaviorGraphSwapInstanceInitializationFunctor &);
public:

    BehaviorGraphSwapInstanceInitializationFunctor(BSSpinLock &arInstanceDataLock)
        : rInstanceDataLock(arInstanceDataLock), bFoundSwapGenerator(false) {}

    virtual void operator()(const hkbContext &, hkbGenerator &, BShkbUtils::RecursionParameters &);
    bool QFoundSwapGenerator() const { return bFoundSwapGenerator; }
private:
    BehaviorGraphSwapInstanceInitializationFunctor & operator=(const BehaviorGraphSwapInstanceInitializationFunctor &);
    BSSpinLock & rInstanceDataLock;  // 0x8
    bool bFoundSwapGenerator;  // 0x10
};

struct StateMachineDefaultConstruction : public BSTSingletonSDM<StateMachineDefaultConstruction, BSTSingletonSDMOpStaticBuffer> {
    StateMachineDefaultConstruction() {}
    hkbStateMachine & QSwapStateMachineTemplate() { return SwapStateMachineTemplate; }
    hkbReferencePoseGenerator & QReferencePoseGeneratorTemplate() { return ReferencePoseGenerator; }
private:
    hkbStateMachine SwapStateMachineTemplate;  // 0x8
    hkbReferencePoseGenerator ReferencePoseGenerator;  // 0x150
};

}  // namespace
