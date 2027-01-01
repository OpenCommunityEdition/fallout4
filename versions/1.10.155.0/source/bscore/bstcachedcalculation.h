#pragma once
#include "bscore/bstoptional.h"

template <class T>
class BSTCachedCalculation : protected BSTOptional<DEPENDENT> {
public:
    typedef T DecayFunctorType;
    // TODO typedef DEPENDENT FunctorReturnType
    // TODO typedef DEPENDENT ValueType
    // TODO typedef BSTOptional<DEPENDENT> BaseType
    BSTCachedCalculation(const T & aFunctor);
    // TODO operator(): DEPENDENT & operator()()
    // TODO Recalculate: DEPENDENT & Recalculate()
    void ClearCachedValue();
    bool QHasCachedValue() const;
private:
    T Functor;
};
