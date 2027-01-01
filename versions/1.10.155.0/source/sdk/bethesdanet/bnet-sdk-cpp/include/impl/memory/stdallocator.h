#pragma once
#include <limits>
#include <utility>
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/memory.h"

namespace bnet {

namespace _impl {

// The allocator of the SDK for containers of the standard library.
template <class T>
class StdAllocator {
public:
    template <class U>
    struct rebind {
        typedef StdAllocator<U> other;
    };

    typedef T value_type;
    typedef T *pointer;
    typedef const T *const_pointer;
    typedef unsigned __int64 size_type;
    typedef __int64 difference_type;

    StdAllocator() {}
    StdAllocator(const StdAllocator &) {}
    StdAllocator(StdAllocator &&) {}

    StdAllocator &operator=(const StdAllocator &) { return *this; }
    StdAllocator &operator=(StdAllocator &&) { return *this; }

    T *allocate(unsigned __int64 count) {
        return static_cast<T *>(Memory::Allocate(count * sizeof(T)));
    }

    void deallocate(T *ptr, unsigned __int64) {
        Memory::Deallocate(ptr);
    }

    unsigned __int64 max_size() const {
        return std::numeric_limits<unsigned __int64>::max() / sizeof(T);
    }

    bool operator==(const StdAllocator &) const { return true; }
    bool operator!=(const StdAllocator &) const { return false; }

    void construct(T *ptr, const T &other) {
        Memory::PlacementNew<T>(ptr, other);
    }

    void construct(T *ptr, T &&other) {
        Memory::PlacementNew<T>(ptr, std::move(other));
    }

    void destroy(T *ptr) {
        Memory::PlacementDelete(ptr);
    }
};

template <class T>
class StdAllocatorNoConstruct {
public:
    typedef T value_type;
};

}  // namespace _impl

}  // namespace bnet
