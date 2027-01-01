#pragma once
#include "bscore/bstsingleton.h"

class AnimationGraph;
class BGSActionData;
template <class T> struct BSTSingletonSDMOpStaticBuffer;

class AnimationGraph : public BSTSingletonSDM<AnimationGraph, BSTSingletonSDMOpStaticBuffer> {
public:
    AnimationGraph();
    ~AnimationGraph();
    bool ProcessEvent(BGSActionData & arData);
};
