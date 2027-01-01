#pragma once
#include "bscore/bstoptional.h"
#include <functional>
#include <type_traits>

// Calls a functor by reference. The name is not the original's: its debug information does not have this function.
#ifdef BETAVERSION
#define CallFunctor(arFunctor) arFunctor()
#else
template <class T>
inline typename std::result_of<T()>::type CallFunctor(const T &arFunctor) { return arFunctor(); }
#endif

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
            BaseType::SetValue(CallFunctor(Functor));
        return BaseType::QValue();
    }

    ValueType &Recalculate() {
        BaseType::SetValue(CallFunctor(Functor));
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
