#pragma once
#include "bscore/bsassert.h"
#include "bscore/bscoretypes.h"
#include "bscore/bstscrapstlallocator.h"
#include <functional>
#include <utility>

#undef BS_FILE
#define BS_FILE "g:\\_F4\\Code\\GameSln\\BSCore/BSTScrapFunction.h"

extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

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
        : Functor(BSCore::CreateThreadScrapFunction<Signature>(std::forward<FunctorType>(aFunctor))) {
#ifdef BETAVERSION
        uiThreadID = GetCurrentThreadId();
#endif
    }

    BSTThreadScrapFunction(BSTThreadScrapFunction<Signature> &&amOther) : Functor(std::move(amOther.Functor)) {
#ifdef BETAVERSION
        uiThreadID = amOther.uiThreadID;
#endif
    }

    ~BSTThreadScrapFunction() {
        BSASSERT(97, uiThreadID == GetCurrentThreadId(), "Scrap function deallocated in a different thread then it was allocated in");
    }

private:
    BSTThreadScrapFunction<Signature> &operator=(const BSTThreadScrapFunction<Signature> &);

public:
    BSTThreadScrapFunction<Signature> &operator=(BSTThreadScrapFunction<Signature> &&amOther) {
        Functor = std::move(amOther.Functor);
        return *this;
    }

    operator const std::function<Signature> &() const { return Functor; }

    std::function<Signature> Functor;
#ifdef BETAVERSION
    unsigned int uiThreadID;
#endif
};
