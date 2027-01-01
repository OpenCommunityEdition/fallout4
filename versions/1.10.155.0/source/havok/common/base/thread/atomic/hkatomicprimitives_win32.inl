#pragma once
#include <intrin.h>

namespace hkAtomic {

// The exchange for a value of so many bits.
template <int NUM_BITS>
struct CasImpl {
};

template <>
struct CasImpl<32> {
    typedef long Type;
    static __forceinline bool apply(volatile Type *dest, const Type &oldValue, const Type &newValue) {
        return _InterlockedCompareExchange(dest, newValue, oldValue) == oldValue;
    }
};

template <>
struct CasImpl<64> {
    typedef __int64 Type;
    static __forceinline bool apply(volatile Type *dest, const Type &oldValue, const Type &newValue) {
        return _InterlockedCompareExchange64(dest, newValue, oldValue) == oldValue;
    }
};

// Writes newValue if dest still has oldValue, and tells whether it did.
template <class T>
__forceinline bool compareAndSwap(volatile T *dest, const T &oldValue, const T &newValue) {
    typedef CasImpl<sizeof(T) * 8> Impl;
    return Impl::apply(reinterpret_cast<volatile typename Impl::Type *>(dest), reinterpret_cast<const typename Impl::Type &>(oldValue),
        reinterpret_cast<const typename Impl::Type &>(newValue));
}

}  // namespace hkAtomic
