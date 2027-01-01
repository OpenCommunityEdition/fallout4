#pragma once
#include "havok/common/base/math/header/hkmathheaderforwarddeclarations.h"
#include "havok/common/base/math/vector/hkvector4d.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"

template <class T>
class hkSymmetricMatrix3Impl {
public:
    typedef hkSymmetricMatrix3Impl<T> ThisType;
    typedef typename hkRealTypes<T>::Vector Vector;
    typedef typename hkRealTypes<T>::Scalar Scalar;
    typedef typename hkRealTypes<T>::Matrix3 Matrix3;
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkSymmetricMatrix3Impl);
    void setMul(const Scalar &scale, const hkSymmetricMatrix3Impl<T> &tensor);
    void mul(const Scalar &);
    void setAdd(const hkSymmetricMatrix3Impl<T> &ta, const hkSymmetricMatrix3Impl<T> &tb);
    void add(const hkSymmetricMatrix3Impl<T> &);
    void setSub(const hkSymmetricMatrix3Impl<T> &, const hkSymmetricMatrix3Impl<T> &);
    void sub(const hkSymmetricMatrix3Impl<T> &);
    void subMul(const Scalar &, const hkSymmetricMatrix3Impl<T> &);
    void addDiag(const Scalar &diagA);
    void addDiag(const Vector &diagA);
    void setFromSymmetricMatrix(const Matrix3 &);
    void getMatrix(Matrix3 &) const;
    void setDiagonal(const Scalar &);
    void setDiagonal(const Vector &);
    void setZero();
    void setMin(const hkSymmetricMatrix3Impl<T> &, const hkSymmetricMatrix3Impl<T> &);
    Vector m_diag;
    Vector m_offDiag;
};

typedef hkSymmetricMatrix3Impl<float> hkSymmetricMatrix3f;
typedef hkSymmetricMatrix3Impl<double> hkSymmetricMatrix3d;
typedef hkSymmetricMatrix3Impl<float> hkSymmetricMatrix3;

#include "havok/common/base/math/symmetricmatrix/hksymmetricmatrix3.inl"
