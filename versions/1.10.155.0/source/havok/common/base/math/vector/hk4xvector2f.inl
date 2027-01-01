#pragma once

template <hkVectorPermutation::Permutation P>
__forceinline void hk4xVector2f::setPermutation(const hk4xVector2f &a) {
    m_x.setPermutation<P>(a.m_x);
    m_y.setPermutation<P>(a.m_y);
}

__forceinline void hk4xVector2f::dotPerpendicular(const hk4xVector2f &a, const hk4xVector2f &b, hkVector4f &dotOut) {
    dotOut.setMul(a.m_x, b.m_y);
    dotOut.subMul(a.m_y, b.m_x);
}

__forceinline void hk4xVector2f::dot(const hk4xVector2f &a, const hk4xVector2f &b, hkVector4f &dotOut) {
    dotOut.setMul(a.m_x, b.m_x);
    dotOut.addMul(a.m_y, b.m_y);
}

__forceinline void hk4xVector2f::setAddMul(const hk4xVector2f &a, const hk4xVector2f &b, const hkVector4f &t) {
    m_x.setAddMul(a.m_x, b.m_x, t);
    m_y.setAddMul(a.m_y, b.m_y, t);
}

__forceinline void hk4xVector2f::setMul(const hk4xVector2f &a, const hkVector4f &t) {
    m_x.setMul(a.m_x, t);
    m_y.setMul(a.m_y, t);
}

__forceinline void hk4xVector2f::set(const hkVector4f &uAxis, const hkVector4f &vAxis, const hkVector4f &v0, const hkVector4f &v1, const hkVector4f &v2, const hkVector4f &v3) {
    hkVector4f x;
    hkVector4fUtil::dot3_1vs4(uAxis, v0, v1, v2, v3, x);
    hkVector4f y;
    hkVector4fUtil::dot3_1vs4(vAxis, v0, v1, v2, v3, y);
    m_x = x;
    m_y = y;
}

__forceinline void hk4xVector2f::set(const hkSimdFloat32 &x, const hkSimdFloat32 &y) {
    m_x.setAll(x);
    m_y.setAll(y);
}

template <int M>
__forceinline void hk4xVector2f::setSelect(const hk4xVector2f &a0, const hk4xVector2f &b0) {
    m_x.setSelect<M>(a0.m_x, b0.m_x);
    m_y.setSelect<M>(a0.m_y, b0.m_y);
}

__forceinline void hk4xVector2f::setSelect(const hkVector4fComparison &cmp, const hk4xVector2f &a0, const hk4xVector2f &b0) {
    m_x.setSelect(cmp, a0.m_x, b0.m_x);
    m_y.setSelect(cmp, a0.m_y, b0.m_y);
}

__forceinline void hk4xVector2f::setSub(const hk4xVector2f &a0, const hk4xVector2f &b0) {
    m_x.setSub(a0.m_x, b0.m_x);
    m_y.setSub(a0.m_y, b0.m_y);
}

__forceinline void hk4xVector2f::setDiv(const hk4xVector2f &a, const hk4xVector2f &b) {
    m_x.setDiv(a.m_x, b.m_x);
    m_y.setDiv(a.m_y, b.m_y);
}
