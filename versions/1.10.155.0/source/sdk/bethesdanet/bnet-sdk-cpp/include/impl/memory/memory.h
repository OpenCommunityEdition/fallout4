#pragma once
#include <new>
#include <utility>
#include "sdk/bethesdanet/bnet-sdk-cpp/include/allocator.h"

namespace bnet {

namespace _impl {

class UniquePtrFactory;

// The memory of the SDK, which comes from the allocator of the game.
class Memory {
public:
    enum ErrorCode {
        Success,
        ErrorAlreadyInitialized,
    };

    static ErrorCode Initialize(const Allocator &allocator);
    static void Terminate();
    static bool IsInitialized();

    static void *Allocate(unsigned __int64 size) {
        return s_allocator.Allocate(size);
    }

    static void Deallocate(void *ptr) {
        s_allocator.Deallocate(ptr);
    }

    template <class T>
    static void Deleter(T *ptr) {
        Delete(ptr);
    }

    template <class T>
    static T *New() {
        void *ptr = AllocateInstance<T>();
        return new (ptr) T();
    }

    template <class T, class A1>
    static T *New(A1 &&arg1) {
        void *ptr = AllocateInstance<T>();
        return new (ptr) T(std::forward<A1>(arg1));
    }

    template <class T, class A1, class A2>
    static T *New(A1 &&arg1, A2 &&arg2) {
        void *ptr = AllocateInstance<T>();
        return new (ptr) T(std::forward<A1>(arg1), std::forward<A2>(arg2));
    }

    template <class T, class A1, class A2, class A3>
    static T *New(A1 &&arg1, A2 &&arg2, A3 &&arg3) {
        void *ptr = AllocateInstance<T>();
        return new (ptr) T(std::forward<A1>(arg1), std::forward<A2>(arg2), std::forward<A3>(arg3));
    }

    template <class T>
    static T *PlacementNew(void *ptr) {
        return new (ptr) T();
    }

    template <class T, class A1>
    static T *PlacementNew(void *ptr, A1 &&arg1) {
        return new (ptr) T(std::forward<A1>(arg1));
    }

    template <class T>
    static void Delete(T *ptr) {
        if (ptr) {
            ptr->~T();
            DeallocateInstance(ptr);
        }
    }

    template <class T>
    static void PlacementDelete(T *ptr) {
        if (ptr)
            ptr->~T();
    }

private:
    Memory();

    template <class T>
    static void *AllocateInstance() {
        return Allocate(sizeof(T));
    }

    template <class T>
    static void DeallocateInstance(T *ptr) {
        Deallocate(ptr);
    }

    static const int ARRAY_INFO_SIZE;
    static bool s_initialized;
    static Allocator s_allocator;
};

}  // namespace _impl

}  // namespace bnet
