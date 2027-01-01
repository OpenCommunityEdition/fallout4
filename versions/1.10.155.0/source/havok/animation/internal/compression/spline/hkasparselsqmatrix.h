#pragma once
#include "havok/source/common/base/container/array/hkarray.h"

struct hkContainerHeapAllocator;
template <class T> class hkaMatrix;

template <class T>
class hkaSparseLSQMatrix {
    // TODO hkaSparseLSQMatrix: DEPENDENT hkaSparseLSQMatrix(DEPENDENT, DEPENDENT)
    // TODO ~hkaSparseLSQMatrix: DEPENDENT ~hkaSparseLSQMatrix()
    // TODO operator(): T & operator()(DEPENDENT, DEPENDENT)
    // TODO Set: DEPENDENT Set(DEPENDENT, DEPENDENT, T)
    // TODO Height: DEPENDENT Height()
    // TODO Width: DEPENDENT Width()
public:
    hkaMatrix<T> operator*(const hkaMatrix<T> &) const;
    // TODO Multiply: DEPENDENT Multiply(hkaMatrix<T> &, const hkaMatrix<T> &, hkaMatrix<T> &)
    // TODO MultiplyAdd: DEPENDENT MultiplyAdd(hkaMatrix<T> &, const hkaMatrix<T> &, hkaMatrix<T> &)
    // TODO row: its type differs between instantiations, such as ?
    // TODO col: its type differs between instantiations, such as ?
    // TODO m_m: its type differs between instantiations, such as int
    // TODO m_n: its type differs between instantiations, such as int
private:
    hkArray<T, hkContainerHeapAllocator> val;
};
