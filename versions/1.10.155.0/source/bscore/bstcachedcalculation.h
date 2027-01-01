#pragma once
#include "bscore/bstoptional.h"
#include <functional>
#include <type_traits>

// The result of a function, calculated when it is asked for the first time.
//
//     auto maxHealth = ConstructCachedCalculation([&]() { return pActor->GetMaxHealth(); });
template <class T>
class BSTCachedCalculation : protected BSTOptional<typename std::decay<typename std::result_of<T()>::type>::type> {
public:
    typedef T DecayFunctorType;
    typedef typename std::result_of<T()>::type FunctorReturnType;
    typedef typename std::decay<FunctorReturnType>::type ValueType;
    typedef BSTOptional<ValueType> BaseType;

    BSTCachedCalculation(const T &aFunctor) : Functor(aFunctor) {}

    ValueType &operator()() {
        if (!BaseType::QHasValue())
            BaseType::SetValue(Functor());
        return BaseType::QValue();
    }

    ValueType &Recalculate() {
        BaseType::SetValue(Functor());
        return BaseType::QValue();
    }

    void ClearCachedValue() { BaseType::ClearValue(); }
    bool QHasCachedValue() const { return BaseType::QHasValue(); }

private:
    T Functor;
};

template <class Functor>
BSTCachedCalculation<typename std::decay<Functor>::type> ConstructCachedCalculation(const Functor &aFunctor) {
    return BSTCachedCalculation<typename std::decay<Functor>::type>(aFunctor);
}
