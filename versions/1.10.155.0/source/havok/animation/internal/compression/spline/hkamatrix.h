#pragma once
#include "havok/source/common/base/container/array/hkarray.h"

struct hkContainerHeapAllocator;
template <class T> class hkaMatrix;

template <class T>
class hkaMatrix {
    // TODO hkaMatrix: DEPENDENT hkaMatrix(const hkaMatrix<T> &)
    // TODO hkaMatrix: DEPENDENT hkaMatrix(DEPENDENT, DEPENDENT, T)
    // TODO hkaMatrix: DEPENDENT hkaMatrix(DEPENDENT, DEPENDENT)
    // TODO ~hkaMatrix: DEPENDENT ~hkaMatrix()
public:
    hkaMatrix<T> & operator=(const hkaMatrix<T> &);
    hkaMatrix<T> & operator+=(const T &);
    hkaMatrix<T> & operator+=(const hkaMatrix<T> &);
    hkaMatrix<T> & operator-=(const T &);
    hkaMatrix<T> & operator-=(const hkaMatrix<T> &);
    hkaMatrix<T> & operator*=(const T &);
    hkaMatrix<T> & operator*=(const hkaMatrix<T> &);
    hkaMatrix<T> & operator%=(const hkaMatrix<T> &);
    hkaMatrix<T> & operator/=(const T &);
    hkaMatrix<T> & operator+(const T &) const;
    hkaMatrix<T> operator+(const hkaMatrix<T> &) const;
    hkaMatrix<T> & operator-(const T &) const;
    hkaMatrix<T> operator-(const hkaMatrix<T> &) const;
    hkaMatrix<T> & operator*(const T &) const;
    hkaMatrix<T> operator*(const hkaMatrix<T> &) const;
    hkaMatrix<T> operator%(const hkaMatrix<T> &) const;
    hkaMatrix<T> & operator/(const T &) const;
    // TODO SetAll: DEPENDENT SetAll(const T &)
    // TODO operator(): T & operator()(DEPENDENT)
    // TODO operator(): T operator()(DEPENDENT)
    // TODO operator(): T & operator()(DEPENDENT, DEPENDENT)
    // TODO operator(): T operator()(DEPENDENT, DEPENDENT)
    hkaMatrix<T> Transpose() const;
    // TODO Size: DEPENDENT Size()
    // TODO Height: DEPENDENT Height()
    // TODO Width: DEPENDENT Width()
    // TODO Swap: DEPENDENT Swap(hkaMatrix<T> &)
    // TODO m_m: its type differs between instantiations, such as int
    // TODO m_n: its type differs between instantiations, such as int
private:
    hkArray<T, hkContainerHeapAllocator> m_data;
};
