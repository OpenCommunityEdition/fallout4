#pragma once
#include <utility>
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/uniqueptrfactory.h"

namespace bnet {

class CallbackFactory {
public:
    template <class T>
    static UniquePtr<T> Create() {
        return _impl::UniquePtrFactory::Create(_impl::Memory::New<T>());
    }

    template <class T, class A1>
    static UniquePtr<T> Create(A1 &&arg1) {
        return _impl::UniquePtrFactory::Create(_impl::Memory::New<T>(std::forward<A1>(arg1)));
    }

    template <class T, class A1, class A2>
    static UniquePtr<T> Create(A1 &&arg1, A2 &&arg2) {
        return _impl::UniquePtrFactory::Create(_impl::Memory::New<T>(std::forward<A1>(arg1), std::forward<A2>(arg2)));
    }

private:
    CallbackFactory();
};

}  // namespace bnet
