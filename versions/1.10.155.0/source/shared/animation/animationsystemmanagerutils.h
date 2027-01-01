#pragma once
#include "bscore/bscoretypes.h"

class BShkbAnimationGraph;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> class BSScrapArray;
template <class T> class BSTEventSource;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace AnimationSystemUtils { template <class T> struct GetEventSourcePointersFunctor; }

namespace AnimationSystemUtils {

template <class T>
struct GetEventSourcePointersFunctor {
private:
    GetEventSourcePointersFunctor(const AnimationSystemUtils::GetEventSourcePointersFunctor<T> & arEventSourceA);
public:
    GetEventSourcePointersFunctor(BSScrapArray<BSTEventSource<T> *> & arEventSourceA);
    BSContainer::ForEachResult operator()(const BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount> & aspGraph);
private:
    AnimationSystemUtils::GetEventSourcePointersFunctor<T> & operator=(const AnimationSystemUtils::GetEventSourcePointersFunctor<T> &);
public:
    BSScrapArray<BSTEventSource<T> *> & rEventSourceA;
    bool bSuccessful;
};

}  // namespace AnimationSystemUtils
