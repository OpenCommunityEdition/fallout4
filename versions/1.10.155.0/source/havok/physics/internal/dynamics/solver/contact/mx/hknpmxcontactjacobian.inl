#pragma once
#include "havok/common/base/math/vector/hkhalf8util.h"
#include "havok/common/base/math/vector/mx/hkmxhalf8.h"

// Three vectors of four pairs of halves: the x, the y and the z of the two vectors of each pair.
struct hknpContactJacobianCompressedUtil {
    template <int N>
    static void pack(const hkVector4f &v0, const hkVector4f &v1, hkVector4f *__restrict packedHalfArray, int pairIndex);
    static void unpack(const hkVector4f *__restrict packedHalfArray, hkVector4f *__restrict v0, hkVector4f *__restrict v1, int pairIndex);
    static void unpack(const hkVector4f *__restrict packedHalfArray, hkVector4f *__restrict v0, hkVector4f *__restrict v1);
};

template <int N>
inline void hknpContactJacobianCompressedUtil::pack(const hkVector4f &v0, const hkVector4f &v1, hkVector4f *__restrict packedHalfArray, int pairIndex) {
    hkVector4f packed;
    hkHalf8Util::packInterleaved<static_cast<hkMathRoundingMode>(N)>(v0, v1, packed);
    hkVector4f y;
    y.setBroadcast<1>(packed);
    hkVector4f z;
    z.setBroadcast<2>(packed);

    packed.store<1, HK_IO_NATIVE_ALIGNED>(&packedHalfArray[0](pairIndex));
    y.store<1, HK_IO_NATIVE_ALIGNED>(&packedHalfArray[1](pairIndex));
    z.store<1, HK_IO_NATIVE_ALIGNED>(&packedHalfArray[2](pairIndex));
}

inline void hknpContactJacobianCompressedUtil::unpack(const hkVector4f *__restrict packedHalfArray, hkVector4f *__restrict v0, hkVector4f *__restrict v1) {
    hkVector4f x = packedHalfArray[0];
    hkVector4f y = packedHalfArray[1];
    hkVector4f z = packedHalfArray[2];
    hkVector4f w = packedHalfArray[2];
    _MM_TRANSPOSE4_PS(x.m_quad, y.m_quad, z.m_quad, w.m_quad);

    hkHalf8Util::unpackInterleaved(x, v0[0], v1[0]);
    hkHalf8Util::unpackInterleaved(y, v0[1], v1[1]);
    hkHalf8Util::unpackInterleaved(z, v0[2], v1[2]);
    hkHalf8Util::unpackInterleaved(w, v0[3], v1[3]);
}

inline void hknpContactJacobianCompressedUtil::unpack(const hkVector4f *__restrict packedHalfArray, hkVector4f *__restrict v0, hkVector4f *__restrict v1, int pairIndex) {
    hkSimdFloat32 x;
    x.load<1>(&packedHalfArray[0](pairIndex));
    hkSimdFloat32 y;
    y.load<1>(&packedHalfArray[1](pairIndex));
    hkSimdFloat32 z;
    z.load<1>(&packedHalfArray[2](pairIndex));
    hkVector4f packed;
    packed.set(x, y, z, z);
    hkHalf8Util::unpackInterleaved(packed, *v0, *v1);
}

template <int SIZE>
template <int N, int M>
inline void hknpMxContactJacobianBase<SIZE>::packManifoldAngular(int manifoldIndex, int pointIndex, const hkMxVector<1> &angular0, const hkMxVector<1> &angular1) {
    hkVector4f packed;
    hkHalf8Util::pack<HK_ROUND_TRUNCATE, HK_IO_SIMD_ALIGNED>(angular0.template getVector<0>(), angular1.template getVector<0>(), reinterpret_cast<hkHalf *>(&packed));
    *reinterpret_cast<hkVector4f *>(m_contactPointData[pointIndex].m_angular[manifoldIndex]) = packed;
}

template <int SIZE>
inline void hknpMxContactJacobianBase<SIZE>::unpackManifoldAngular(int manifoldIndex, hkMxVector<4> *__restrict angular0, hkMxVector<4> *__restrict angular1) const {
    hkVector4f *__restrict v0 = angular0->m_vec.v;
    hkVector4f *__restrict v1 = angular1->m_vec.v;
    hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(m_contactPointData[0].m_angular[manifoldIndex], v0 + 0, v1 + 0);
    hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(m_contactPointData[1].m_angular[manifoldIndex], v0 + 1, v1 + 1);
    hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(m_contactPointData[2].m_angular[manifoldIndex], v0 + 2, v1 + 2);
    hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(m_contactPointData[3].m_angular[manifoldIndex], v0 + 3, v1 + 3);
}

template <int SIZE>
inline void hknpMxContactJacobianBase<SIZE>::unpackContactPointAngular(int pointIndex, hkMxVector<SIZE> *__restrict angular0, hkMxVector<SIZE> *__restrict angular1) const {
    reinterpret_cast<const hkMxHalf8<SIZE> *>(m_contactPointData[pointIndex].m_angular)->unpack(*angular0, *angular1);
}
