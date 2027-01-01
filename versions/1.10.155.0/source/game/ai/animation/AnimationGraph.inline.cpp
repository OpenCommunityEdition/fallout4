// The inline functions and templates of headers that the original's compiler wrote out for AnimationGraph.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bstsingleton.h"
#include "game/ai/animation/animationgraph.h"

template BSTSingletonSDM<AnimationGraph, BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<AnimationGraph, BSTSingletonSDMOpStaticBuffer<AnimationGraph>>>::BSTSingletonSDMBase<BSTSDMTraits<AnimationGraph, BSTSingletonSDMOpStaticBuffer<AnimationGraph>>>();
template BSTSingletonSDMOpStaticBuffer<AnimationGraph>::BSTSingletonSDMOpStaticBuffer();
template BSTSingletonSDM<AnimationGraph, BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<AnimationGraph, BSTSingletonSDMOpStaticBuffer<AnimationGraph>>>::~BSTSingletonSDMBase<BSTSDMTraits<AnimationGraph, BSTSingletonSDMOpStaticBuffer<AnimationGraph>>>();
template BSTSingletonSDMOpStaticBuffer<AnimationGraph>::~BSTSingletonSDMOpStaticBuffer();
