#pragma once
#include "bsanimation/bshkbanimationgraph.h"
#include "bscore/bscoretypes.h"
#include "bssystem/bstsmartpointer.h"

namespace AnimationSystemUtils {

// Calls a functor for the graphs that are Havok behavior graphs.
template <class T>
struct VisithkbGraphFunctor {
private:
    VisithkbGraphFunctor(const VisithkbGraphFunctor<T> &arFunctor);
public:
    VisithkbGraphFunctor(T &arFunctor) : rFunctor(arFunctor) {}

    BSContainer::ForEachResult operator()(BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount> &aspGraph) {
        BSContainer::ForEachResult eresult = BSContainer::Continue;
        if (aspGraph && aspGraph->GetGraphType() == BShkbAnimationGraph::GraphTypeName)
            eresult = rFunctor(*aspGraph);
        return eresult;
    }

    BSContainer::ForEachResult operator()(const BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount> &aspGraph) const {
        BSContainer::ForEachResult eresult = BSContainer::Continue;
        if (aspGraph != 0 && aspGraph->GetGraphType() == BShkbAnimationGraph::GraphTypeName)
            eresult = rFunctor(*aspGraph);
        return eresult;
    }
private:
    VisithkbGraphFunctor<T> &operator=(const VisithkbGraphFunctor<T> &);
    T &rFunctor;
};

}  // namespace AnimationSystemUtils
