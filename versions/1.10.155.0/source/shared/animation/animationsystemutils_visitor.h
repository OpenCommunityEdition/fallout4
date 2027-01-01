#pragma once
#include "bscore/bscoretypes.h"

class BShkbAnimationGraph;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace AnimationSystemUtils { template <class T> struct VisithkbGraphFunctor; }

namespace AnimationSystemUtils {

template <class T>
struct VisithkbGraphFunctor {
private:
    VisithkbGraphFunctor(const AnimationSystemUtils::VisithkbGraphFunctor<T> & arFunctor);
    // TODO VisithkbGraphFunctor: void VisithkbGraphFunctor(DEPENDENT &)
public:
    BSContainer::ForEachResult operator()(const BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount> & aspGraph) const;
    BSContainer::ForEachResult operator()(BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount> & aspGraph);
private:
    AnimationSystemUtils::VisithkbGraphFunctor<T> & operator=(const AnimationSystemUtils::VisithkbGraphFunctor<T> &);
    // TODO rFunctor: its type differs between instantiations, such as ?
};

}  // namespace AnimationSystemUtils
