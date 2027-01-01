#pragma once
#include "bscore/bscoretypes.h"

class BSFixedString;
class BShkbAnimationGraph;
class IAnimationGraphManagerHolder;
struct ResetVariableFunctor;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

struct ResetVariableFunctor {
private:
    ResetVariableFunctor(const ResetVariableFunctor & arHolder);
public:
    ResetVariableFunctor(const IAnimationGraphManagerHolder & arHolder);
    BSContainer::ForEachResult operator()(const BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount> & aspGraph);
    bool QSuccess();
private:
    ResetVariableFunctor & operator=(const ResetVariableFunctor &);
    const IAnimationGraphManagerHolder & rHolder;  // 0x0
    bool bSuccessful;  // 0x8
};

namespace `anonymous-namespace' {

template <class T>
struct GetGraphVariableFunctor {
private:
    GetGraphVariableFunctor(const `anonymous-namespace'::GetGraphVariableFunctor<T> &);
public:
    GetGraphVariableFunctor(const BSFixedString &, T &);
    void operator()(const BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount> &) const;
private:
    `anonymous-namespace'::GetGraphVariableFunctor<T> & operator=(const `anonymous-namespace'::GetGraphVariableFunctor<T> &);
public:
    const BSFixedString & rVariableName;
    T & rVariable;
    bool bSuccessful;
};

}  // namespace `anonymous-namespace'
