#pragma once
#include "bscore/bscoretypes.h"

class BShkbAnimationGraph;
struct BSAnimationGraphEvent;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> class BSTEventSink;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

namespace `anonymous-namespace' {

struct PipboyListeningFunctor {
private:
    PipboyListeningFunctor(const `anonymous-namespace'::PipboyListeningFunctor &);
public:
    PipboyListeningFunctor(BSTEventSink<BSAnimationGraphEvent> &, bool);
    BSContainer::ForEachResult operator()(const BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount> &);
private:
    `anonymous-namespace'::PipboyListeningFunctor & operator=(const `anonymous-namespace'::PipboyListeningFunctor &);
    BSTEventSink<BSAnimationGraphEvent> & rPipboySink;  // 0x0
    bool bListen;  // 0x8
    bool bThird;  // 0x9
};

}  // namespace `anonymous-namespace'
