#pragma once

namespace hkbInternal {

namespace ktl {

template <class T>
inline T kmin(T a, T b) { return a < b ? a : b; }

template <class T>
inline T kmax(T a, T b) { return a > b ? a : b; }

template <class T>
inline T kmin(T a, T b, T c) { return kmin(kmin(a, b), c); }

template <class T>
inline void hksSwap(T & a, T & b) {
    T t = a;
    a = b;
    b = t;
}

template <class T>
inline void kreverse(T * array, int size) {
    for (int i = 0; i < size / 2; ++i)
        hksSwap(array[i], array[size - 1 - i]);
}

// Moves the last count elements to the front.
template <class T>
inline void krotate(T * array, int size, int count) {
    kreverse(array, size - count);
    kreverse(array + (size - count), count);
    kreverse(array, size);
}

}  // namespace ktl

}  // namespace hkbInternal
