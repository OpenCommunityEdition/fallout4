#pragma once

template <class T>
__forceinline void hkArrayUtil::construct(T *, int, hkTrait::TraitBool<true>) {}

template <class T>
__forceinline void hkArrayUtil::construct(T *t, int n, hkTrait::TraitBool<false>) {
    for (int i = 0; i < n; ++i) {
        ::new (reinterpret_cast<hkPlacementNewArg *>(t + i)) T;
    }
}

template <class T>
__forceinline void hkArrayUtil::constructWithCopy(T *t, int n, const T &tcopy, hkTrait::TraitBool<true>) {
    for (int i = 0; i < n; ++i) {
        t[i] = tcopy;
    }
}

template <class T>
__forceinline void hkArrayUtil::constructWithCopy(T *t, int n, const T &tcopy, hkTrait::TraitBool<false>) {
    for (int i = 0; i < n; ++i) {
        ::new (reinterpret_cast<hkPlacementNewArg *>(t + i)) T(tcopy);
    }
}

template <class T>
__forceinline void hkArrayUtil::constructWithArray(T *t, int n, const T *tcopy, hkTrait::TraitBool<true>) {
    for (int i = 0; i < n; ++i) {
        t[i] = tcopy[i];
    }
}

template <class T>
__forceinline void hkArrayUtil::constructWithArray(T *t, int n, const T *tcopy, hkTrait::TraitBool<false>) {
    for (int i = 0; i < n; ++i) {
        ::new (reinterpret_cast<hkPlacementNewArg *>(t + i)) T(tcopy[i]);
    }
}

template <class T>
__forceinline void hkArrayUtil::destruct(T *, int, hkTrait::TraitBool<true>) {}

template <class T>
__forceinline void hkArrayUtil::destruct(T *t, int n, hkTrait::TraitBool<false>) {
    for (int i = n - 1; i >= 0; --i) {
        t[i].~T();
    }
}
