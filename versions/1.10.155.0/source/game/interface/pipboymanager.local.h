#pragma once
#include "bscore/bscoretypes.h"
#include "bssystem/bstsmartpointer.h"

class BShkbAnimationGraph;
struct BSAnimationGraphEvent;
template <class T> class BSTEventSink;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

namespace {

struct PipboyListeningFunctor {
private:
    PipboyListeningFunctor(const PipboyListeningFunctor &);
public:
    PipboyListeningFunctor(BSTEventSink<BSAnimationGraphEvent> &, bool);
    BSContainer::ForEachResult operator()(const BSTSmartPointer<BShkbAnimationGraph> &);
private:
    PipboyListeningFunctor & operator=(const PipboyListeningFunctor &);
    BSTEventSink<BSAnimationGraphEvent> &rPipboySink;
    bool bListen;
    bool bThird;
};

}  // namespace
