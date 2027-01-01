// The inline functions and templates of headers that the original's compiler wrote out for ActorMediator.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bstsingleton.h"
#include "game/ai/actormediator.h"
#include "game/ai/animation/animationgraph.h"

template BSTSingletonSDM<ActorMediator, BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM<ActorMediator, BSTSingletonSDMOpStaticBuffer>();
template BSTSingletonSDMBase<BSTSDMTraits<ActorMediator, BSTSingletonSDMOpStaticBuffer<ActorMediator>>>::BSTSingletonSDMBase<BSTSDMTraits<ActorMediator, BSTSingletonSDMOpStaticBuffer<ActorMediator>>>();
template BSTSingletonSDMOpStaticBuffer<ActorMediator>::BSTSingletonSDMOpStaticBuffer<ActorMediator>();
template BSTSingletonSDM<ActorMediator, BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM<ActorMediator, BSTSingletonSDMOpStaticBuffer>();
template BSTSingletonSDMBase<BSTSDMTraits<ActorMediator, BSTSingletonSDMOpStaticBuffer<ActorMediator>>>::~BSTSingletonSDMBase<BSTSDMTraits<ActorMediator, BSTSingletonSDMOpStaticBuffer<ActorMediator>>>();
template BSTSingletonSDMOpStaticBuffer<ActorMediator>::~BSTSingletonSDMOpStaticBuffer<ActorMediator>();
template AnimationGraph & BSTSingletonSDM<AnimationGraph, BSTSingletonSDMOpStaticBuffer>::QInstance();
template AnimationGraph & BSTSingletonSDMBase<BSTSDMTraits<AnimationGraph, BSTSingletonSDMOpStaticBuffer<AnimationGraph>>>::QInstance();
template AnimationGraph *& BSTSingletonSDMBase<BSTSDMTraits<AnimationGraph, BSTSingletonSDMOpStaticBuffer<AnimationGraph>>>::QInstancePtr();
