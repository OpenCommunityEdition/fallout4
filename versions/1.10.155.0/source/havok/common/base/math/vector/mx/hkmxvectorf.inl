#pragma once
#include "havok/common/base/math/matrix/hkmatrix4f.h"
#include "havok/common/base/math/vector/mx/hkmxunroll.h"

namespace hkMxVectorf_Implementation {

HK_MX_UNROLL(setBCH, (hkVector4f *v, const hkSimdFloat32 *r), (v, r), v[i].setAll(r[i]))
HK_MX_UNROLL(setBCH, (hkVector4f *v, const hkSimdFloat32 &r), (v, r), v[i].setAll(r))
HK_MX_UNROLL_CLASS(setScalarBroadcastH, int, (hkVector4f *v, const hkVector4f *v0), (v, v0), v[i].setBroadcast<M>(v0[i]))
HK_MX_UNROLL(setConstH, (hkVector4f *v, const hkVector4f &vC), (v, vC), v[i] = vC)
HK_MX_UNROLL(moveH, (hkVector4f *__restrict v, const hkVector4f *__restrict v0), (v, v0), v[i] = v0[i])
HK_MX_UNROLL_CLASS(loadRH, int, (hkVector4f *v, const float *r), (v, r), v[i].load<M>(r + 4 * i))
HK_MX_UNROLL(storeRH, (const hkVector4f *v, float *r), (v, r), v[i].store<4>(r + 4 * i))

template <int N, int M, hkMathAccuracyMode A, hkMathNegSqrtMode S>
struct normalizeH {
    static __forceinline void apply(hkVector4f *v) {
        normalizeH<N - 1, M, A, S>::apply(v);
        v[N - 1].normalize<M, A, S>();
    }
};

template <int M, hkMathAccuracyMode A, hkMathNegSqrtMode S>
struct normalizeH<1, M, A, S> {
    static __forceinline void apply(hkVector4f *v) { v[0].normalize<M, A, S>(); }
};

HK_MX_UNROLL_CLASS(setNegH, int, (hkVector4f *v, const hkVector4f *v0), (v, v0), v[i].setNeg<M>(v0[i]))

template <int N, hkMathAccuracyMode A, hkMathDivByZeroMode D>
struct setDivH {
    static __forceinline void apply(hkVector4f *v, const hkVector4f *v0, const hkVector4f *v1) {
        setDivH<N - 1, A, D>::apply(v, v0, v1);
        v[N - 1].setDiv<A, D>(v0[N - 1], v1[N - 1]);
    }
};

template <hkMathAccuracyMode A, hkMathDivByZeroMode D>
struct setDivH<1, A, D> {
    static __forceinline void apply(hkVector4f *v, const hkVector4f *v0, const hkVector4f *v1) { v[0].setDiv<A, D>(v0[0], v1[0]); }
};


template <int N, hkMathAccuracyMode A, hkMathNegSqrtMode S>
struct setSqrtInverseH {
    static __forceinline void apply(hkVector4f *v, const hkVector4f *v0) {
        setSqrtInverseH<N - 1, A, S>::apply(v, v0);
        v[N - 1].setSqrtInverse<A, S>(v0[N - 1]);
    }
};

template <hkMathAccuracyMode A, hkMathNegSqrtMode S>
struct setSqrtInverseH<1, A, S> {
    static __forceinline void apply(hkVector4f *v, const hkVector4f *v0) { v[0].setSqrtInverse<A, S>(v0[0]); }
};

HK_MX_UNROLL(setZeroH, (hkVector4f *v), (v), v[i].setZero())
HK_MX_UNROLL_CLASS(zeroCompH, int, (hkVector4f *v), (v), v[i].zeroComponent<M>())

HK_MX_UNROLL(setAbsMXV_MXV_MXV, (hkVector4f *v, const hkVector4f *v0), (v, v0), v[i].setAbs(v0[i]))
HK_MX_UNROLL(addMXV_MXV_MXV, (hkVector4f *v, const hkVector4f *v0), (v, v0), v[i].add(v0[i]))
HK_MX_UNROLL(subMXV_MXV_MXV, (hkVector4f *v, const hkVector4f *v0), (v, v0), v[i].sub(v0[i]))
HK_MX_UNROLL(mulMXV_MXV_MXV, (hkVector4f *v, const hkVector4f *v0), (v, v0), v[i].mul(v0[i]))
HK_MX_UNROLL(mulSHR, (hkVector4f *v, const hkSimdFloat32 *r0), (v, r0), v[i].mul(r0[i]))
HK_MX_UNROLL(setWMXV_MXV_MXV, (hkVector4f *v, const hkVector4f *v0), (v, v0), v[i].setW(v0[i]))
HK_MX_UNROLL(setCrossH, (hkVector4f *v, const hkVector4f *v0, const hkVector4f *v1), (v, v0, v1), v[i].setCross(v0[i], v1[i]))
HK_MX_UNROLL(setAddH, (hkVector4f *v, const hkVector4f *v0, const hkVector4f *v1), (v, v0, v1), v[i].setAdd(v0[i], v1[i]))
HK_MX_UNROLL(setSubH, (hkVector4f *v, const hkVector4f *v0, const hkVector4f *v1), (v, v0, v1), v[i].setSub(v0[i], v1[i]))
HK_MX_UNROLL(setMulH, (hkVector4f *v, const hkVector4f *v0, const hkVector4f *v1), (v, v0, v1), v[i].setMul(v0[i], v1[i]))
HK_MX_UNROLL(addMulH, (hkVector4f *v, const hkVector4f *v0, const hkVector4f *v1), (v, v0, v1), v[i].addMul(v0[i], v1[i]))
HK_MX_UNROLL(setMinH, (hkVector4f *v, const hkVector4f *v0, const hkVector4f *v1), (v, v0, v1), v[i].setMin(v0[i], v1[i]))
HK_MX_UNROLL(setMaxH, (hkVector4f *v, const hkVector4f *v0, const hkVector4f *v1), (v, v0, v1), v[i].setMax(v0[i], v1[i]))
HK_MX_UNROLL(addMulSHR2, (hkVector4f *v, const hkSimdFloat32 *r0, const hkVector4f *v1), (v, r0, v1), v[i].addMul(r0[i], v1[i]))
HK_MX_UNROLL(setMulSHR2, (hkVector4f *v, const hkSimdFloat32 *r0, const hkVector4f *v1), (v, r0, v1), v[i].setMul(r0[i], v1[i]))
HK_MX_UNROLL(setAddMulH, (hkVector4f *v, const hkVector4f *v0, const hkVector4f *v1, const hkVector4f *v2), (v, v0, v1, v2), v[i].setAddMul(v0[i], v1[i], v2[i]))
HK_MX_UNROLL(setAddMulS2H, (hkVector4f *v, const hkVector4f *v0, const hkVector4f *v1, const hkVector4f &s2), (v, v0, v1, s2), v[i].setAddMul(v0[i], v1[i], s2))

HK_MX_UNROLL(addSH, (hkVector4f *v, const hkVector4f &s0), (v, s0), v[i].add(s0))
HK_MX_UNROLL(subSH, (hkVector4f *v, const hkVector4f &s0), (v, s0), v[i].sub(s0))
HK_MX_UNROLL(mulSH, (hkVector4f *v, const hkVector4f &s0), (v, s0), v[i].mul(s0))
HK_MX_UNROLL(setWSH, (hkVector4f *v, const hkVector4f &s0), (v, s0), v[i].setW(s0))
HK_MX_UNROLL(addMulSH, (hkVector4f *v, const hkVector4f *v0, const hkVector4f &s1), (v, v0, s1), v[i].addMul(v0[i], s1))
HK_MX_UNROLL(addMulMX_SS, (hkVector4f *v, const hkVector4f &s0, const hkVector4f &s1), (v, s0, s1), v[i].addMul(s0, s1))
HK_MX_UNROLL(setAddSH, (hkVector4f *v, const hkVector4f *v0, const hkVector4f &s1), (v, v0, s1), v[i].setAdd(v0[i], s1))
HK_MX_UNROLL(setSubSH, (hkVector4f *v, const hkVector4f *v0, const hkVector4f &s1), (v, v0, s1), v[i].setSub(v0[i], s1))
HK_MX_UNROLL(setMulSH, (hkVector4f *v, const hkVector4f *v0, const hkVector4f &s1), (v, v0, s1), v[i].setMul(v0[i], s1))
HK_MX_UNROLL(setCrossRSH, (hkVector4f *v, const hkVector4f &s0, const hkVector4f *v1), (v, s0, v1), v[i].setCross(s0, v1[i]))
HK_MX_UNROLL(setMinSH, (hkVector4f *v, const hkVector4f *v0, const hkVector4f &s1), (v, v0, s1), v[i].setMin(v0[i], s1))
HK_MX_UNROLL(setMaxSH, (hkVector4f *v, const hkVector4f *v0, const hkVector4f &s1), (v, v0, s1), v[i].setMax(v0[i], s1))
HK_MX_UNROLL(notEqualCH, (const hkVector4f *v0, const hkVector4f *v1, hkVector4fComparison *mask), (v0, v1, mask), mask[i] = v0[i].notEqual(v1[i]))

// The N results are the components of one vector.
template <int N, int M>
struct hAddH;

template <int N>
struct hAddH<N, 4> {
    static __forceinline void apply(const hkMxVectorf<N> &v, hkVector4f &out) {
        hkMatrix4f t0;
        v.storeTransposed4(t0);
        hkVector4f f;
        f.setAdd(t0.getColumn<0>(), t0.getColumn<1>());
        hkVector4f g;
        g.setAdd(t0.getColumn<2>(), t0.getColumn<3>());
        out.setAdd(f, g);
    }
};

template <int N>
struct hAddH<N, 3> {
    static __forceinline void apply(const hkMxVectorf<N> &v, hkVector4f &out) {
        hkMatrix4f t0;
        v.storeTransposed4(t0);
        hkVector4f f;
        f.setAdd(t0.getColumn<0>(), t0.getColumn<1>());
        out.setAdd(f, t0.getColumn<2>());
    }
};

template <>
struct hAddH<1, 3> {
    static __forceinline void apply(const hkMxVectorf<1> &v, hkVector4f &out) { out.setAll(v.getVector<0>().horizontalAdd<3>()); }
};

template <>
struct hAddH<1, 4> {
    static __forceinline void apply(const hkMxVectorf<1> &v, hkVector4f &out) { out.setAll(v.getVector<0>().horizontalAdd<4>()); }
};

// The N results are the components of one vector.
template <int N, int M>
struct hMinH;

template <int N>
struct hMinH<N, 4> {
    static __forceinline void apply(const hkMxVectorf<N> &v, hkVector4f &out) {
        hkMatrix4f t0;
        v.storeTransposed4(t0);
        hkVector4f f;
        f.setMin(t0.getColumn<0>(), t0.getColumn<1>());
        hkVector4f g;
        g.setMin(t0.getColumn<2>(), t0.getColumn<3>());
        out.setMin(f, g);
    }
};

template <int N>
struct hMinH<N, 3> {
    static __forceinline void apply(const hkMxVectorf<N> &v, hkVector4f &out) {
        hkMatrix4f t0;
        v.storeTransposed4(t0);
        hkVector4f f;
        f.setMin(t0.getColumn<0>(), t0.getColumn<1>());
        out.setMin(f, t0.getColumn<2>());
    }
};

template <>
struct hMinH<1, 3> {
    static __forceinline void apply(const hkMxVectorf<1> &v, hkVector4f &out) { out.setAll(v.getVector<0>().horizontalMin<3>()); }
};

template <>
struct hMinH<1, 4> {
    static __forceinline void apply(const hkMxVectorf<1> &v, hkVector4f &out) { out.setAll(v.getVector<0>().horizontalMin<4>()); }
};

// The N results are the components of one vector.
template <int N, int M>
struct hMaxH;

template <int N>
struct hMaxH<N, 4> {
    static __forceinline void apply(const hkMxVectorf<N> &v, hkVector4f &out) {
        hkMatrix4f t0;
        v.storeTransposed4(t0);
        hkVector4f f;
        f.setMax(t0.getColumn<0>(), t0.getColumn<1>());
        hkVector4f g;
        g.setMax(t0.getColumn<2>(), t0.getColumn<3>());
        out.setMax(f, g);
    }
};

template <int N>
struct hMaxH<N, 3> {
    static __forceinline void apply(const hkMxVectorf<N> &v, hkVector4f &out) {
        hkMatrix4f t0;
        v.storeTransposed4(t0);
        hkVector4f f;
        f.setMax(t0.getColumn<0>(), t0.getColumn<1>());
        out.setMax(f, t0.getColumn<2>());
    }
};

template <>
struct hMaxH<1, 3> {
    static __forceinline void apply(const hkMxVectorf<1> &v, hkVector4f &out) { out.setAll(v.getVector<0>().horizontalMax<3>()); }
};

template <>
struct hMaxH<1, 4> {
    static __forceinline void apply(const hkMxVectorf<1> &v, hkVector4f &out) { out.setAll(v.getVector<0>().horizontalMax<4>()); }
};

template <int N, int M>
struct hAddHS;

template <int M>
struct hAddHS<1, M> {
    static __forceinline void apply(const hkMxVectorf<1> &v, hkSimdFloat32 &out) { out = v.getVector<0>().horizontalAdd<M>(); }
};

template <int N>
__forceinline void reduceAddH(const hkVector4f *v, hkVector4f &addOut) {
    reduceAddH<N - 1>(v, addOut);
    addOut.setAdd(v[N - 1], addOut);
}

template <>
__forceinline void reduceAddH<1>(const hkVector4f *v, hkVector4f &addOut) {
    addOut = v[0];
}

HK_MX_UNROLL_CLASS(dotH, int, (const hkVector4f *v, const hkVector4f *v0, hkSimdFloat32 *dotsOut), (v, v0, dotsOut), dotsOut[i] = v[i].dot<M>(v0[i]))
HK_MX_UNROLL_CLASS(dotHSingle, int, (const hkVector4f *v, const hkVector4f &s0, hkSimdFloat32 *dotsOut), (v, s0, dotsOut), dotsOut[i] = v[i].dot<M>(s0))
HK_MX_UNROLL_CLASS(gatherH, int, (hkVector4f *v, const hkVector4f *__restrict base), (v, base), v[i] = *hkAddByteOffsetConst(base, M * i))
HK_MX_UNROLL_CLASS(gatherUintH, int, (hkVector4f *v, const hkVector4f *__restrict base, const unsigned short *indices), (v, base, indices), v[i] = *hkAddByteOffsetConst(base, static_cast<unsigned int>(M * indices[i])))

template <int N, int M>
struct gatherWithOffsetH {
    static __forceinline void apply(hkVector4f *v, const void **base) {
        const hkVector4f *__restrict ptr0 = static_cast<const hkVector4f *>(hkAddByteOffsetConst(base[N - 1], M));
        gatherWithOffsetH<N - 1, M>::apply(v, base);
        v[N - 1] = *ptr0;
    }
};

template <int M>
struct gatherWithOffsetH<0, M> {
    static __forceinline void apply(hkVector4f *, const void **) {}
};

template <int N, int M>
struct scatterUintH {
    static __forceinline void apply(const hkVector4f *v, hkVector4f *base, const unsigned short *indices) {
        hkVector4f *__restrict ptr0 = hkAddByteOffset(base, static_cast<unsigned int>(M * indices[N - 1]));
        scatterUintH<N - 1, M>::apply(v, base, indices);
        *ptr0 = v[N - 1];
    }
};

template <int M>
struct scatterUintH<1, M> {
    static __forceinline void apply(const hkVector4f *v, hkVector4f *base, const unsigned short *indices) {
        hkVector4f *__restrict ptr0 = hkAddByteOffset(base, static_cast<unsigned int>(M * indices[0]));
        *ptr0 = v[0];
    }
};

template <int N, int M>
struct scatterIntH {
    static __forceinline void apply(const hkVector4f *v, hkVector4f *base, const int *indices) {
        hkVector4f *__restrict ptr0 = hkAddByteOffset(base, static_cast<unsigned int>(M * indices[N - 1]));
        scatterIntH<N - 1, M>::apply(v, base, indices);
        *ptr0 = v[N - 1];
    }
};

template <int M>
struct scatterIntH<1, M> {
    static __forceinline void apply(const hkVector4f *v, hkVector4f *base, const int *indices) {
        hkVector4f *__restrict ptr0 = hkAddByteOffset(base, static_cast<unsigned int>(M * indices[0]));
        *ptr0 = v[0];
    }
};

template <int N, int M>
struct scatterH {
    static __forceinline void apply(const hkVector4f *v, hkVector4f *base) {
        hkVector4f *__restrict ptr0 = hkAddByteOffset(base, M * (N - 1));
        scatterH<N - 1, M>::apply(v, base);
        *ptr0 = v[N - 1];
    }
};

template <int M>
struct scatterH<1, M> {
    static __forceinline void apply(const hkVector4f *v, hkVector4f *base) {
        hkVector4f *__restrict ptr0 = hkAddByteOffset(base, M * (0));
        *ptr0 = v[0];
    }
};

template <int N, int M>
struct scatterWithOffsetH {
    static __forceinline void apply(const hkVector4f *v, void **base) {
        hkVector4f *__restrict ptr0 = static_cast<hkVector4f *>(hkAddByteOffset(base[N - 1], M));
        scatterWithOffsetH<N - 1, M>::apply(v, base);
        *ptr0 = v[N - 1];
    }
};

template <int M>
struct scatterWithOffsetH<1, M> {
    static __forceinline void apply(const hkVector4f *v, void **base) {
        hkVector4f *__restrict ptr0 = static_cast<hkVector4f *>(hkAddByteOffset(base[0], M));
        *ptr0 = v[0];
    }
};

template <int N, int M, hkMathAccuracyMode A, hkMathNegSqrtMode S>
struct lengthH {
    static __forceinline void apply(const hkVector4f *v, hkSimdFloat32 *lensOut) {
        lengthH<N - 1, M, A, S>::apply(v, lensOut);
        lensOut[N - 1] = v[N - 1].length<M, A, S>();
    }
};

template <int M, hkMathAccuracyMode A, hkMathNegSqrtMode S>
struct lengthH<1, M, A, S> {
    static __forceinline void apply(const hkVector4f *v, hkSimdFloat32 *lensOut) { lensOut[0] = v[0].length<M, A, S>(); }
};

HK_MX_UNROLL(selectH, (hkVector4f *v, const hkVector4fComparison *mask, const hkVector4f *trueValue, const hkVector4f *falseValue), (v, mask, trueValue, falseValue), v[i].setSelect(mask[i], trueValue[i], falseValue[i]))

// The last of N + M vectors becomes the first.
template <int N, int M>
struct revertH {
    static __forceinline void apply(hkVector4f *v, const hkVector4f *v0) {
        revertH<N - 1, M + 1>::apply(v, v0);
        v[N - 1] = v0[M];
    }
};

template <int M>
struct revertH<1, M> {
    static __forceinline void apply(hkVector4f *v, const hkVector4f *v0) { v[0] = v0[M]; }
};

HK_MX_UNROLL(leftCH, (hkVector4f *v, const hkVector4f *v0), (v, v0), v[i] = v0[i + 1])
HK_MX_UNROLL(rightCH, (hkVector4f *v, const hkVector4f *v0), (v, v0), v[i + 1] = v0[i])
HK_MX_UNROLL(setAllH, (hkVector4f *v, const hkVector4f &v0), (v, v0), v[i].setBroadcast<i>(v0))

}  // namespace hkMxVectorf_Implementation

template <int N>
__forceinline void hkMxVectorf<N>::setBroadcast(const hkMxRealf<N> &r) {
    hkMxVectorf_Implementation::setBCH<N>(m_vec.v, r.m_real.r);
}

template <int N>
__forceinline void hkMxVectorf<N>::setAll(const hkSimdFloat32 &r) {
    hkMxVectorf_Implementation::setBCH<N>(m_vec.v, r);
}

template <int N>
template <int I>
__forceinline void hkMxVectorf<N>::setScalarBroadcast(const hkMxVectorf<N> &v) {
    hkMxVectorf_Implementation::setScalarBroadcastH<N, I>::apply(m_vec.v, v.m_vec.v);
}

template <int N>
template <int I>
__forceinline void hkMxVectorf<N>::setVector(const hkVector4f &v) {
    m_vec.v[I] = v;
}

template <int N>
template <int I>
__forceinline const hkVector4f &hkMxVectorf<N>::getVector() const {
    return m_vec.v[I];
}

template <int N>
template <int I>
__forceinline void hkMxVectorf<N>::getVector(hkVector4f &v) const {
    v = m_vec.v[I];
}

template <int N>
template <int C>
__forceinline void hkMxVectorf<N>::setConstant() {
    hkVector4f vC;
    vC.setConstant<C>();
    hkMxVectorf_Implementation::setConstH<N>(m_vec.v, vC);
}

template <int N>
__forceinline void hkMxVectorf<N>::moveLoad(const hkVector4f *__restrict v) {
    hkMxVectorf_Implementation::moveH<N>(m_vec.v, v);
}

template <int N>
__forceinline void hkMxVectorf<N>::operator=(const hkMxVectorf<N> &v) {
    hkMxVectorf_Implementation::moveH<N>(m_vec.v, v.m_vec.v);
}

template <int N>
template <int L>
__forceinline void hkMxVectorf<N>::load(const float *r) {
    hkMxVectorf_Implementation::loadRH<N, L>::apply(m_vec.v, r);
}

template <int N>
__forceinline void hkMxVectorf<N>::store(float *r) const {
    hkMxVectorf_Implementation::storeRH<N>(m_vec.v, r);
}

template <int N>
template <int L, hkMathAccuracyMode A, hkMathNegSqrtMode S>
__forceinline void hkMxVectorf<N>::normalize() {
    hkMxVectorf_Implementation::normalizeH<N, L, A, S>::apply(m_vec.v);
}

template <int N>
template <int L>
__forceinline void hkMxVectorf<N>::setNeg(const hkMxVectorf<N> &v) {
    hkMxVectorf_Implementation::setNegH<N, L>::apply(m_vec.v, v.m_vec.v);
}

template <int N>
template <hkMathAccuracyMode A, hkMathDivByZeroMode D>
__forceinline void hkMxVectorf<N>::setDiv(const hkMxVectorf<N> &v0, const hkMxVectorf<N> &v1) {
    hkMxVectorf_Implementation::setDivH<N, A, D>::apply(m_vec.v, v0.m_vec.v, v1.m_vec.v);
}

template <int N>
__forceinline void hkMxVectorf<N>::setDiv(const hkMxVectorf<N> &v0, const hkMxVectorf<N> &v1) {
    hkMxVectorf_Implementation::setDivH<N, HK_ACC_23_BIT, HK_DIV_IGNORE>::apply(m_vec.v, v0.m_vec.v, v1.m_vec.v);
}

template <int N>
__forceinline void hkMxVectorf<N>::setSqrtInverse(const hkMxVectorf<N> &v) {
    hkMxVectorf_Implementation::setSqrtInverseH<N, HK_ACC_23_BIT, HK_SQRT_SET_ZERO>::apply(m_vec.v, v.m_vec.v);
}

template <int N>
__forceinline void hkMxVectorf<N>::setZero() {
    hkMxVectorf_Implementation::setZeroH<N>(m_vec.v);
}

template <int N>
template <int I>
__forceinline void hkMxVectorf<N>::zeroComponent() {
    hkMxVectorf_Implementation::zeroCompH<N, I>::apply(m_vec.v);
}

template <int N>
__forceinline void hkMxVectorf<N>::setAbs(const hkMxVectorf<N> &m) {
    hkMxVectorf_Implementation::setAbsMXV_MXV_MXV<N>(m_vec.v, m.m_vec.v);
}

template <int N>
__forceinline void hkMxVectorf<N>::add(const hkMxVectorf<N> &m) {
    hkMxVectorf_Implementation::addMXV_MXV_MXV<N>(m_vec.v, m.m_vec.v);
}

template <int N>
__forceinline void hkMxVectorf<N>::sub(const hkMxVectorf<N> &m) {
    hkMxVectorf_Implementation::subMXV_MXV_MXV<N>(m_vec.v, m.m_vec.v);
}

template <int N>
__forceinline void hkMxVectorf<N>::mul(const hkMxVectorf<N> &m) {
    hkMxVectorf_Implementation::mulMXV_MXV_MXV<N>(m_vec.v, m.m_vec.v);
}

template <int N>
__forceinline void hkMxVectorf<N>::setW(const hkMxVectorf<N> &m) {
    hkMxVectorf_Implementation::setWMXV_MXV_MXV<N>(m_vec.v, m.m_vec.v);
}

template <int N>
__forceinline void hkMxVectorf<N>::mul(const hkMxRealf<N> &r) {
    hkMxVectorf_Implementation::mulSHR<N>(m_vec.v, r.m_real.r);
}

template <int N>
__forceinline void hkMxVectorf<N>::setCross(const hkMxVectorf<N> &v0, const hkMxVectorf<N> &v1) {
    hkMxVectorf_Implementation::setCrossH<N>(m_vec.v, v0.m_vec.v, v1.m_vec.v);
}

template <int N>
__forceinline void hkMxVectorf<N>::setAdd(const hkMxVectorf<N> &v0, const hkMxVectorf<N> &v1) {
    hkMxVectorf_Implementation::setAddH<N>(m_vec.v, v0.m_vec.v, v1.m_vec.v);
}

template <int N>
__forceinline void hkMxVectorf<N>::setSub(const hkMxVectorf<N> &v0, const hkMxVectorf<N> &v1) {
    hkMxVectorf_Implementation::setSubH<N>(m_vec.v, v0.m_vec.v, v1.m_vec.v);
}

template <int N>
__forceinline void hkMxVectorf<N>::setMul(const hkMxVectorf<N> &v0, const hkMxVectorf<N> &v1) {
    hkMxVectorf_Implementation::setMulH<N>(m_vec.v, v0.m_vec.v, v1.m_vec.v);
}

template <int N>
__forceinline void hkMxVectorf<N>::addMul(const hkMxVectorf<N> &v0, const hkMxVectorf<N> &v1) {
    hkMxVectorf_Implementation::addMulH<N>(m_vec.v, v0.m_vec.v, v1.m_vec.v);
}

template <int N>
__forceinline void hkMxVectorf<N>::setMin(const hkMxVectorf<N> &v0, const hkMxVectorf<N> &v1) {
    hkMxVectorf_Implementation::setMinH<N>(m_vec.v, v0.m_vec.v, v1.m_vec.v);
}

template <int N>
__forceinline void hkMxVectorf<N>::setMax(const hkMxVectorf<N> &v0, const hkMxVectorf<N> &v1) {
    hkMxVectorf_Implementation::setMaxH<N>(m_vec.v, v0.m_vec.v, v1.m_vec.v);
}

template <int N>
__forceinline void hkMxVectorf<N>::addMul(const hkMxRealf<N> &r0, const hkMxVectorf<N> &v1) {
    hkMxVectorf_Implementation::addMulSHR2<N>(m_vec.v, r0.m_real.r, v1.m_vec.v);
}

template <int N>
__forceinline void hkMxVectorf<N>::setMul(const hkMxRealf<N> &r0, const hkMxVectorf<N> &v1) {
    hkMxVectorf_Implementation::setMulSHR2<N>(m_vec.v, r0.m_real.r, v1.m_vec.v);
}

template <int N>
__forceinline void hkMxVectorf<N>::setAddMul(const hkMxVectorf<N> &v0, const hkMxVectorf<N> &v1, const hkMxVectorf<N> &v2) {
    hkMxVectorf_Implementation::setAddMulH<N>(m_vec.v, v0.m_vec.v, v1.m_vec.v, v2.m_vec.v);
}

template <int N>
__forceinline void hkMxVectorf<N>::setAddMul(const hkMxVectorf<N> &v0, const hkMxVectorf<N> &v1, const hkMxSinglef<N> &s2) {
    hkMxVectorf_Implementation::setAddMulS2H<N>(m_vec.v, v0.m_vec.v, v1.m_vec.v, s2.m_single.s);
}

template <int N>
__forceinline void hkMxVectorf<N>::add(const hkMxSinglef<N> &s) {
    hkMxVectorf_Implementation::addSH<N>(m_vec.v, s.m_single.s);
}

template <int N>
__forceinline void hkMxVectorf<N>::sub(const hkMxSinglef<N> &s) {
    hkMxVectorf_Implementation::subSH<N>(m_vec.v, s.m_single.s);
}

template <int N>
__forceinline void hkMxVectorf<N>::mul(const hkMxSinglef<N> &s) {
    hkMxVectorf_Implementation::mulSH<N>(m_vec.v, s.m_single.s);
}

template <int N>
__forceinline void hkMxVectorf<N>::setW(const hkMxSinglef<N> &s) {
    hkMxVectorf_Implementation::setWSH<N>(m_vec.v, s.m_single.s);
}

template <int N>
__forceinline void hkMxVectorf<N>::addMul(const hkMxVectorf<N> &v0, const hkMxSinglef<N> &s1) {
    hkMxVectorf_Implementation::addMulSH<N>(m_vec.v, v0.m_vec.v, s1.m_single.s);
}

template <int N>
__forceinline void hkMxVectorf<N>::addMul(const hkMxSinglef<N> &s0, const hkMxSinglef<N> &s1) {
    hkMxVectorf_Implementation::addMulMX_SS<N>(m_vec.v, s0.m_single.s, s1.m_single.s);
}

template <int N>
__forceinline void hkMxVectorf<N>::setAdd(const hkMxVectorf<N> &v0, const hkMxSinglef<N> &s1) {
    hkMxVectorf_Implementation::setAddSH<N>(m_vec.v, v0.m_vec.v, s1.m_single.s);
}

template <int N>
__forceinline void hkMxVectorf<N>::setSub(const hkMxVectorf<N> &v0, const hkMxSinglef<N> &s1) {
    hkMxVectorf_Implementation::setSubSH<N>(m_vec.v, v0.m_vec.v, s1.m_single.s);
}

template <int N>
__forceinline void hkMxVectorf<N>::setMul(const hkMxVectorf<N> &v0, const hkMxSinglef<N> &s1) {
    hkMxVectorf_Implementation::setMulSH<N>(m_vec.v, v0.m_vec.v, s1.m_single.s);
}

template <int N>
__forceinline void hkMxVectorf<N>::setMin(const hkMxVectorf<N> &v0, const hkMxSinglef<N> &s1) {
    hkMxVectorf_Implementation::setMinSH<N>(m_vec.v, v0.m_vec.v, s1.m_single.s);
}

template <int N>
__forceinline void hkMxVectorf<N>::setMax(const hkMxVectorf<N> &v0, const hkMxSinglef<N> &s1) {
    hkMxVectorf_Implementation::setMaxSH<N>(m_vec.v, v0.m_vec.v, s1.m_single.s);
}

template <int N>
__forceinline void hkMxVectorf<N>::setCross(const hkMxSinglef<N> &s0, const hkMxVectorf<N> &v1) {
    hkMxVectorf_Implementation::setCrossRSH<N>(m_vec.v, s0.m_single.s, v1.m_vec.v);
}

template <int N>
__forceinline void hkMxVectorf<N>::notEqual(const hkMxVectorf<N> &v, hkMxMaskf<N> &mask) const {
    hkMxVectorf_Implementation::notEqualCH<N>(m_vec.v, v.m_vec.v, mask.m_comp.c);
}

template <>
__forceinline void hkMxVectorf<2>::storeTransposed4(hkMatrix4f &matrix4) const {
    matrix4.setRows(m_vec.v[0], m_vec.v[1], m_vec.v[1], m_vec.v[1]);
}

template <>
__forceinline void hkMxVectorf<3>::storeTransposed4(hkMatrix4f &matrix4) const {
    matrix4.setRows(m_vec.v[0], m_vec.v[1], m_vec.v[2], m_vec.v[2]);
}

template <>
__forceinline void hkMxVectorf<4>::storeTransposed4(hkMatrix4f &matrix4) const {
    matrix4.setRows(m_vec.v[0], m_vec.v[1], m_vec.v[2], m_vec.v[3]);
}

template <int N>
template <int L>
__forceinline void hkMxVectorf<N>::horizontalAdd(hkVector4f &addsOut) const {
    hkMxVectorf_Implementation::hAddH<N, L>::apply(*this, addsOut);
}

template <int N>
template <int L>
__forceinline void hkMxVectorf<N>::horizontalAdd(hkSimdFloat32 &addsOut) const {
    hkMxVectorf_Implementation::hAddHS<N, L>::apply(*this, addsOut);
}

template <int N>
template <int L>
__forceinline void hkMxVectorf<N>::horizontalMin(hkVector4f &minsOut) const {
    hkMxVectorf_Implementation::hMinH<N, L>::apply(*this, minsOut);
}

template <int N>
template <int L>
__forceinline void hkMxVectorf<N>::horizontalMax(hkVector4f &maxsOut) const {
    hkMxVectorf_Implementation::hMaxH<N, L>::apply(*this, maxsOut);
}

template <int N>
__forceinline void hkMxVectorf<N>::reduceAdd(hkVector4f &addOut) const {
    hkMxVectorf_Implementation::reduceAddH<N>(m_vec.v, addOut);
}

template <int N>
template <int L>
__forceinline void hkMxVectorf<N>::dot(const hkMxVectorf<N> &v, hkMxRealf<N> &dotsOut) const {
    hkMxVectorf_Implementation::dotH<N, L>::apply(m_vec.v, v.m_vec.v, dotsOut.m_real.r);
}

template <int N>
template <int L>
__forceinline void hkMxVectorf<N>::dot(const hkMxSinglef<N> &v, hkMxRealf<N> &dotsOut) const {
    hkMxVectorf_Implementation::dotHSingle<N, L>::apply(m_vec.v, v.m_single.s, dotsOut.m_real.r);
}

template <int N>
template <int BYTE_ADDRESS_INCREMENT>
__forceinline void hkMxVectorf<N>::gather(const hkVector4f *__restrict base) {
    hkMxVectorf_Implementation::gatherH<N, BYTE_ADDRESS_INCREMENT>::apply(m_vec.v, base);
}

template <int N>
template <int BYTE_ADDRESS_INCREMENT>
__forceinline void hkMxVectorf<N>::gather(const hkVector4f *__restrict base, const unsigned short *indices) {
    hkMxVectorf_Implementation::gatherUintH<N, BYTE_ADDRESS_INCREMENT>::apply(m_vec.v, base, indices);
}

template <int N>
template <int BYTE_OFFSET>
__forceinline void hkMxVectorf<N>::gatherWithOffset(const void **const base) {
    hkMxVectorf_Implementation::gatherWithOffsetH<N, BYTE_OFFSET>::apply(m_vec.v, base);
}

template <int N>
template <int BYTE_ADDRESS_INCREMENT>
__forceinline void hkMxVectorf<N>::scatter(hkVector4f *base, const unsigned short *indices) const {
    hkMxVectorf_Implementation::scatterUintH<N, BYTE_ADDRESS_INCREMENT>::apply(m_vec.v, base, indices);
}

template <int N>
template <int BYTE_ADDRESS_INCREMENT>
__forceinline void hkMxVectorf<N>::scatter(hkVector4f *base, const int *indices) const {
    hkMxVectorf_Implementation::scatterIntH<N, BYTE_ADDRESS_INCREMENT>::apply(m_vec.v, base, indices);
}

template <int N>
template <int BYTE_ADDRESS_INCREMENT>
__forceinline void hkMxVectorf<N>::scatter(hkVector4f *base) const {
    hkMxVectorf_Implementation::scatterH<N, BYTE_ADDRESS_INCREMENT>::apply(m_vec.v, base);
}

template <int N>
template <int BYTE_OFFSET>
__forceinline void hkMxVectorf<N>::scatterWithOffset(void **const base) const {
    hkMxVectorf_Implementation::scatterWithOffsetH<N, BYTE_OFFSET>::apply(m_vec.v, base);
}

template <int N>
template <int L, hkMathAccuracyMode A, hkMathNegSqrtMode S>
__forceinline void hkMxVectorf<N>::length(hkMxRealf<N> &lensOut) const {
    hkMxVectorf_Implementation::lengthH<N, L, A, S>::apply(m_vec.v, lensOut.m_real.r);
}

template <int N>
__forceinline void hkMxVectorf<N>::setSelect(const hkMxMaskf<N> &mask, const hkMxVectorf<N> &trueValue, const hkMxVectorf<N> &falseValue) {
    hkMxVectorf_Implementation::selectH<N>(m_vec.v, mask.m_comp.c, trueValue.m_vec.v, falseValue.m_vec.v);
}

template <int N>
template <hkMxVectorPermutation::Permutation P>
__forceinline void hkMxVectorf<N>::setVectorPermutation(const hkMxVectorf<N> &m) {
    switch (P) {
    case hkMxVectorPermutation::SHIFT_RIGHT_CYCLIC:
        m_vec.v[0] = m.m_vec.v[N - 1];
        hkMxVectorf_Implementation::rightCH<N - 1>(m_vec.v, m.m_vec.v);
        break;
    case hkMxVectorPermutation::SHIFT_LEFT_CYCLIC:
        hkMxVectorf_Implementation::leftCH<N - 1>(m_vec.v, m.m_vec.v);
        m_vec.v[N - 1] = m.m_vec.v[0];
        break;
    default:
        hkMxVectorf_Implementation::revertH<N, 0>::apply(m_vec.v, m.m_vec.v);
        break;
    }
}

template <int N>
__forceinline void hkMxVectorf<N>::setAsBroadcast(const hkVector4f &v) {
    hkMxVectorf_Implementation::setAllH<N>(m_vec.v, v);
}
