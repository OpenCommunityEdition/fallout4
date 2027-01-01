#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"

template <class T> class hkSymmetricMatrix3Impl;

template <class T>
class hkSymmetricMatrix3Impl {
public:
    typedef hkSymmetricMatrix3Impl<T> ThisType;
    // TODO operator new: DEPENDENT * operator new(DEPENDENT, DEPENDENT *)
    // TODO operator new: DEPENDENT * operator new(DEPENDENT)
    // TODO operator delete: DEPENDENT operator delete(DEPENDENT *, DEPENDENT *)
    // TODO operator delete: DEPENDENT operator delete(DEPENDENT *, DEPENDENT)
    // TODO operator new[]: DEPENDENT * operator new[](DEPENDENT, DEPENDENT *)
    // TODO operator delete[]: DEPENDENT operator delete[](DEPENDENT *, DEPENDENT *)
    // TODO setMul: DEPENDENT setMul(const hkSimdFloat32 &, const hkSymmetricMatrix3Impl<T> &)
    // TODO mul: DEPENDENT mul(const hkSimdFloat32 &)
    // TODO setAdd: DEPENDENT setAdd(const hkSymmetricMatrix3Impl<T> &, const hkSymmetricMatrix3Impl<T> &)
    // TODO add: DEPENDENT add(const hkSymmetricMatrix3Impl<T> &)
    // TODO setSub: DEPENDENT setSub(const hkSymmetricMatrix3Impl<T> &, const hkSymmetricMatrix3Impl<T> &)
    // TODO sub: DEPENDENT sub(const hkSymmetricMatrix3Impl<T> &)
    // TODO subMul: DEPENDENT subMul(const hkSimdFloat32 &, const hkSymmetricMatrix3Impl<T> &)
    // TODO addDiag: DEPENDENT addDiag(const hkSimdFloat32 &)
    // TODO addDiag: DEPENDENT addDiag(const hkVector4f &)
    // TODO setFromSymmetricMatrix: DEPENDENT setFromSymmetricMatrix(const hkMatrix3f &)
    // TODO getMatrix: DEPENDENT getMatrix(hkMatrix3f &)
    // TODO setDiagonal: DEPENDENT setDiagonal(const hkSimdFloat32 &)
    // TODO setDiagonal: DEPENDENT setDiagonal(const hkVector4f &)
    // TODO setZero: DEPENDENT setZero()
    // TODO setMin: DEPENDENT setMin(const hkSymmetricMatrix3Impl<T> &, const hkSymmetricMatrix3Impl<T> &)
    hkVector4f m_diag;
    hkVector4f m_offDiag;
};
