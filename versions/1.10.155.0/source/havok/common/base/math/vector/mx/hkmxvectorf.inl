#pragma once

class hkSimdFloat32;
class hkVector4f;
template <int N> class hkMxVectorf;

namespace hkMxVectorf_Implementation {

template <int N, int M>
struct setScalarBroadcastH {
    static void apply(hkVector4f *v, const hkVector4f *v0);
};

template <int N, int M>
struct loadRH {
    static void apply(hkVector4f *v, const float *r);
};

template <int N, int M, int K, int L>
struct normalizeH {
    static void apply(hkVector4f *v);
};

template <int N, int M>
struct setNegH {
    static void apply(hkVector4f *v0, const hkVector4f *v1);
};

template <int N, int M, int K>
struct setDivH {
    static void apply(hkVector4f *v0, const hkVector4f *v1, const hkVector4f *v2);
};

template <int N, int M, int K>
struct setSqrtInverseH {
    static void apply(hkVector4f *, const hkVector4f *);
};

template <int N, int M>
struct zeroCompH {
    static void apply(hkVector4f *v);
};

template <int N, int M>
struct hAddH {
    static void apply(const hkMxVectorf<N> &v, hkVector4f &addsOut);
};

template <int N, int M>
struct hAddHS {
    static void apply(const hkMxVectorf<N> &v, hkSimdFloat32 &addsOut);
};

template <int N, int M>
struct hMinH {
    static void apply(const hkMxVectorf<N> &v, hkVector4f &minsOut);
};

template <int N, int M>
struct hMaxH {
    static void apply(const hkMxVectorf<N> &, hkVector4f &);
};

template <int N, int M>
struct dotH {
    static void apply(const hkVector4f *v, const hkVector4f *v0, hkSimdFloat32 *dotsOut);
};

template <int N, int M>
struct dotHSingle {
    static void apply(const hkVector4f *, const hkVector4f &, hkSimdFloat32 *);
};

template <int N, int M>
struct gatherH {
    static void apply(hkVector4f *v, const hkVector4f *base);
};

template <int N>
struct componentCountToSelectMask {
};

template <int N, int M>
struct gatherUintH {
    static void apply(hkVector4f *, const hkVector4f *, const unsigned short *);
};

template <int N, int M>
struct gatherWithOffsetH {
    static void apply(hkVector4f *v, const void **base);
};

template <int N, int M>
struct scatterUintH {
    static void apply(const hkVector4f *, hkVector4f *, const unsigned short *);
};

template <int N, int M>
struct scatterIntH {
    static void apply(const hkVector4f *v, hkVector4f *base, const int *indices);
};

template <int N, int M>
struct scatterH {
    static void apply(const hkVector4f *v, hkVector4f *base);
};

template <int N, int M>
struct scatterWithOffsetH {
    static void apply(const hkVector4f *v, void **base);
};

template <int N, int M, int K, int L>
struct lengthH {
    static void apply(const hkVector4f *, hkSimdFloat32 *);
};

template <int N, int M>
struct revertH {
    static void apply(hkVector4f *, const hkVector4f *);
};

}  // namespace hkMxVectorf_Implementation
