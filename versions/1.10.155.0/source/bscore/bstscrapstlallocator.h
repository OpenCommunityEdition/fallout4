#pragma once
#include "bscore/bscoretypes.h"
#include <new>
#include <stddef.h>

// An allocator for the standard library that takes memory from the thread's scrap heap.
template <class T>
class BSTThreadScrapSTLAllocator {
public:
    template <class U>
    struct rebind {
        typedef BSTThreadScrapSTLAllocator<U> other;
    };
    typedef T *pointer;
    typedef const T *const_pointer;
    typedef T &reference;
    typedef const T &const_reference;
    typedef T value_type;
    typedef size_t size_type;
    typedef ptrdiff_t difference_type;

    BSTThreadScrapSTLAllocator() {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator<T> &) {}

    template <class U>
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator<U> &) {}

    ~BSTThreadScrapSTLAllocator() {}

    pointer address(reference arValue) const { return &arValue; }
    const_pointer address(const_reference arValue) const { return &arValue; }

    pointer allocate(size_type auiCount, const void *apHint = nullptr) {
        const size_type uiSize = auiCount * sizeof(T);
        return static_cast<pointer>(MemoryManager::Instance().GetThreadScrapHeap()->Allocate(uiSize, __alignof(T)));
    }

    void deallocate(pointer apMem, size_type auiCount) { MemoryManager::Instance().GetThreadScrapHeap()->Deallocate(apMem); }

    size_type max_size() const { return static_cast<size_type>(-1) / sizeof(T); }

    void construct(pointer apMem, const T &arValue) { new (static_cast<void *>(apMem)) T(arValue); }
    void destroy(pointer apMem) { apMem->~T(); }

    bool operator==(const BSTThreadScrapSTLAllocator<T> &) const { return true; }
    bool operator!=(const BSTThreadScrapSTLAllocator<T> &) const { return false; }
};

template <>
class BSTThreadScrapSTLAllocator<void> {
public:
    template <class U>
    struct rebind {
        typedef BSTThreadScrapSTLAllocator<U> other;
    };
    typedef void *pointer;
    typedef const void *const_pointer;
    typedef void value_type;

    BSTThreadScrapSTLAllocator() {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator<void> &) {}
};
