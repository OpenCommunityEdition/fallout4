#pragma once

class hkSimdFloat32;
class hkVector4f;
template <int T> class hkMxVectorf;

namespace hkMxVectorf_Implementation {

template <int T, int U>
struct setScalarBroadcastH {
    static void apply(hkVector4f * v, const hkVector4f * v0);
};

template <int T, int U>
struct loadRH {
    static void apply(hkVector4f * v, const float * r);
};

template <int T, int U, int V, int W>
struct normalizeH {
    static void apply(hkVector4f * v);
};

template <int T, int U>
struct setNegH {
    static void apply(hkVector4f * v0, const hkVector4f * v1);
};

template <int T, int U, int V>
struct setDivH {
    static void apply(hkVector4f * v0, const hkVector4f * v1, const hkVector4f * v2);
};

template <int T, int U, int V>
struct setSqrtInverseH {
    static void apply(hkVector4f *, const hkVector4f *);
};

template <int T, int U>
struct zeroCompH {
    static void apply(hkVector4f * v);
};

template <int T, int U>
struct hAddH {
    static void apply(const hkMxVectorf<T> & v, hkVector4f & addsOut);
};

template <int T, int U>
struct hAddHS {
    // TODO apply: DEPENDENT apply(const hkMxVectorf<T> &, hkSimdFloat32 &)
};

template <int T, int U>
struct hMinH {
    static void apply(const hkMxVectorf<T> & v, hkVector4f & minsOut);
};

template <int T, int U>
struct hMaxH {
    static void apply(const hkMxVectorf<T> &, hkVector4f &);
};

template <int T, int U>
struct dotH {
    static void apply(const hkVector4f * v, const hkVector4f * v0, hkSimdFloat32 * dotsOut);
};

template <int T, int U>
struct dotHSingle {
    static void apply(const hkVector4f *, const hkVector4f &, hkSimdFloat32 *);
};

template <int T, int U>
struct gatherH {
    static void apply(hkVector4f * v, const hkVector4f * base);
};

template <int T>
struct componentCountToSelectMask {
};

template <int T, int U>
struct gatherUintH {
    static void apply(hkVector4f *, const hkVector4f *, const unsigned short *);
};

template <int T, int U>
struct gatherWithOffsetH {
    static void apply(hkVector4f * v, const void ** base);
};

template <int T, int U>
struct scatterUintH {
    static void apply(const hkVector4f *, hkVector4f *, const unsigned short *);
};

template <int T, int U>
struct scatterIntH {
    static void apply(const hkVector4f * v, hkVector4f * base, const int * indices);
};

template <int T, int U>
struct scatterH {
    // TODO apply: DEPENDENT apply(const hkVector4f *, hkVector4f *)
};

template <int T, int U>
struct scatterWithOffsetH {
    static void apply(const hkVector4f * v, void ** base);
};

template <int T, int U, int V, int W>
struct lengthH {
    static void apply(const hkVector4f *, hkSimdFloat32 *);
};

template <int T, int U>
struct revertH {
    static void apply(hkVector4f *, const hkVector4f *);
};

}  // namespace hkMxVectorf_Implementation
