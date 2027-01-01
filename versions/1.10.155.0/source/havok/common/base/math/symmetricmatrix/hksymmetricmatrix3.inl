#pragma once

template <class T>
__forceinline void hkSymmetricMatrix3Impl<T>::setMul(const Scalar &scale, const hkSymmetricMatrix3Impl<T> &tensor) {
    m_diag.setMul(tensor.m_diag, scale);
    m_offDiag.setMul(tensor.m_offDiag, scale);
}

template <class T>
__forceinline void hkSymmetricMatrix3Impl<T>::mul(const Scalar &scale) {
    setMul(scale, *this);
}

template <class T>
__forceinline void hkSymmetricMatrix3Impl<T>::setAdd(const hkSymmetricMatrix3Impl<T> &ta, const hkSymmetricMatrix3Impl<T> &tb) {
    m_diag.setAdd(ta.m_diag, tb.m_diag);
    m_offDiag.setAdd(ta.m_offDiag, tb.m_offDiag);
}

template <class T>
__forceinline void hkSymmetricMatrix3Impl<T>::add(const hkSymmetricMatrix3Impl<T> &t) {
    setAdd(*this, t);
}

template <class T>
__forceinline void hkSymmetricMatrix3Impl<T>::setSub(const hkSymmetricMatrix3Impl<T> &ta, const hkSymmetricMatrix3Impl<T> &tb) {
    m_diag.setSub(ta.m_diag, tb.m_diag);
    m_offDiag.setSub(ta.m_offDiag, tb.m_offDiag);
}

template <class T>
__forceinline void hkSymmetricMatrix3Impl<T>::sub(const hkSymmetricMatrix3Impl<T> &t) {
    setSub(*this, t);
}

template <class T>
__forceinline void hkSymmetricMatrix3Impl<T>::subMul(const Scalar &scale, const hkSymmetricMatrix3Impl<T> &t) {
    m_diag.subMul(scale, t.m_diag);
    m_offDiag.subMul(scale, t.m_offDiag);
}

template <class T>
__forceinline void hkSymmetricMatrix3Impl<T>::addDiag(const Scalar &diagA) {
    m_diag.setAdd(m_diag, diagA);
}

template <class T>
__forceinline void hkSymmetricMatrix3Impl<T>::addDiag(const Vector &diagA) {
    m_diag.add(diagA);
}

template <class T>
__forceinline void hkSymmetricMatrix3Impl<T>::setDiagonal(const Scalar &diag) {
    m_offDiag.setZero();
    m_diag.setAll(diag);
}

template <class T>
__forceinline void hkSymmetricMatrix3Impl<T>::setDiagonal(const Vector &diag) {
    m_offDiag.setZero();
    m_diag = diag;
}

template <class T>
__forceinline void hkSymmetricMatrix3Impl<T>::setZero() {
    m_diag.setZero();
    m_offDiag.setZero();
}

template <class T>
__forceinline void hkSymmetricMatrix3Impl<T>::setMin(const hkSymmetricMatrix3Impl<T> &ta, const hkSymmetricMatrix3Impl<T> &tb) {
    m_diag.setMin(ta.m_diag, tb.m_diag);
    m_offDiag.setMin(ta.m_offDiag, tb.m_offDiag);
}
