#pragma once
#include "bscore/bscoretypes.h"
#include "bscore/bstscrapstlallocator.h"
#include <functional>
#include <utility>

namespace BSCore {

// A std::function that keeps its functor in the thread's scrap heap: for the same thread, and for a short time.
template <class Signature, class FunctorType>
std::function<Signature> CreateThreadScrapFunction(FunctorType &&aFunctor) {
    return std::function<Signature>(std::allocator_arg, BSTThreadScrapSTLAllocator<void>(), std::forward<FunctorType>(aFunctor));
}

}  // namespace BSCore

// Such a function as a class of its own, so that it cannot be copied to a place where it lasts longer.
template <class Signature>
class BSTThreadScrapFunction {
    BSTThreadScrapFunction(const BSTThreadScrapFunction<Signature> &);

public:
    template <class FunctorType>
    BSTThreadScrapFunction(FunctorType &&aFunctor)
        : Functor(BSCore::CreateThreadScrapFunction<Signature>(std::forward<FunctorType>(aFunctor))) {}

    BSTThreadScrapFunction(BSTThreadScrapFunction<Signature> &&amOther) : Functor(std::move(amOther.Functor)) {}
    ~BSTThreadScrapFunction() { Functor = nullptr; }

private:
    BSTThreadScrapFunction<Signature> &operator=(const BSTThreadScrapFunction<Signature> &);

public:
    BSTThreadScrapFunction<Signature> &operator=(BSTThreadScrapFunction<Signature> &&amOther) {
        Functor = std::move(amOther.Functor);
        return *this;
    }

    operator const std::function<Signature> &() const { return Functor; }

    std::function<Signature> Functor;
};
