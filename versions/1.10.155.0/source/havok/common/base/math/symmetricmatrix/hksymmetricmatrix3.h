#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"

class hkMatrix3f;
class hkSimdFloat32;
template <class T> class hkSymmetricMatrix3Impl;

template <class T>
class hkSymmetricMatrix3Impl {
public:
    typedef hkSymmetricMatrix3Impl<T> ThisType;
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkSymmetricMatrix3Impl);
    void setMul(const hkSimdFloat32 &scale, const hkSymmetricMatrix3Impl<T> &tensor);
    void mul(const hkSimdFloat32 &);
    void setAdd(const hkSymmetricMatrix3Impl<T> &ta, const hkSymmetricMatrix3Impl<T> &tb);
    void add(const hkSymmetricMatrix3Impl<T> &);
    void setSub(const hkSymmetricMatrix3Impl<T> &, const hkSymmetricMatrix3Impl<T> &);
    void sub(const hkSymmetricMatrix3Impl<T> &);
    void subMul(const hkSimdFloat32 &, const hkSymmetricMatrix3Impl<T> &);
    void addDiag(const hkSimdFloat32 &diagA);
    void addDiag(const hkVector4f &diagA);
    void setFromSymmetricMatrix(const hkMatrix3f &);
    void getMatrix(hkMatrix3f &) const;
    void setDiagonal(const hkSimdFloat32 &);
    void setDiagonal(const hkVector4f &);
    void setZero();
    void setMin(const hkSymmetricMatrix3Impl<T> &, const hkSymmetricMatrix3Impl<T> &);
    hkVector4f m_diag;
    hkVector4f m_offDiag;
};
