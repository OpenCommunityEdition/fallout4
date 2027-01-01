#pragma once
#include "havok/common/base/hkbase.h"
#include "havok/common/base/types/hktrait.h"

class hkMemoryAllocator;
struct hkResult;

// What the arrays do that does not depend on more than the size of their elements.
class hkArrayUtil {
public:
    static hkResult _reserve(hkMemoryAllocator &, void *, int, int);
    static void _reserveMore(hkMemoryAllocator &, void *, int);
    static void _reduce(hkMemoryAllocator &, void *, int, char *, int);

    template <class T> static void construct(T *t, int n, hkTrait::TraitBool<true>);
    template <class T> static void construct(T *t, int n, hkTrait::TraitBool<false>);
    template <class T> static void constructWithCopy(T *t, int n, const T &tcopy, hkTrait::TraitBool<true>);
    template <class T> static void constructWithCopy(T *t, int n, const T &tcopy, hkTrait::TraitBool<false>);
    template <class T> static void constructWithArray(T *t, int n, const T *tcopy, hkTrait::TraitBool<true>);
    template <class T> static void constructWithArray(T *t, int n, const T *tcopy, hkTrait::TraitBool<false>);
    template <class T> static void destruct(T *t, int n, hkTrait::TraitBool<true>);
    template <class T> static void destruct(T *t, int n, hkTrait::TraitBool<false>);
};

#include "havok/common/base/container/array/hkarrayutil.inl"
