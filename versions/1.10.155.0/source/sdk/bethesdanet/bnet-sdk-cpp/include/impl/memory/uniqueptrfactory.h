#pragma once
#include <utility>
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/assertion.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/memory.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/uniqueptr.h"

#undef BNET_FILE
#define BNET_FILE "g:\\_f4\\code\\gamesln\\sdk\\bethesdanet\\bnet-sdk-cpp\\include\\impl/memory/UniquePtrFactory.h"

namespace bnet {

namespace _impl {

class UniquePtrFactory {
public:
    template <class T>
    static UniquePtr<T> Create(T *ptr) {
        return UniquePtr<T>(ptr, &Memory::Deleter<T>);
    }

    template <class T, class U>
    static UniquePtr<T> StaticCast(UniquePtr<U> &&ptr) {
        return UniquePtr<U>::template StaticCast<T, U>(std::move(ptr), &Memory::Deleter<T>);
    }

private:
    UniquePtrFactory();
};

}  // namespace _impl

template <class T>
UniquePtr<T>::UniquePtr(T *ptr, Deleter deleter) : m_ptr(ptr), m_deleter(deleter) {
    BNET_ASSERT(90, m_ptr == nullptr || m_deleter != nullptr, "Expected no deleter with null pointer");
}

}  // namespace bnet
