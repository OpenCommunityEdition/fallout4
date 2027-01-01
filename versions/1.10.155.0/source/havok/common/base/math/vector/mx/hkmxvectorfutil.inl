#pragma once
#include "havok/common/base/math/vector/mx/hkmxunroll.h"

namespace hkMxVectorUtil {

namespace hkMxVectorfUtil_Implementation {

__forceinline void loadHalf4(hkVector4f &v, const hkHalf *__restrict p) {
    v.load<4, HK_IO_NATIVE_ALIGNED>(p);
}

template <int N>
struct loadUnpack2H {
    static __forceinline void apply(const hkHalf *base, hkVector4f *vOut0) {
        hkVector4f v0;
        loadHalf4(v0, base + 4 * (N - 2));
        hkVector4f v1;
        loadHalf4(v1, base + 4 * (N - 1));
        vOut0[N - 2] = v0;
        vOut0[N - 1] = v1;
    }
};

HK_MX_UNROLL_CLASS(gatherUnpackFirstH, int, (const hkHalf *base, hkVector4f *vOut), (base, vOut), loadHalf4(vOut[i], hkAddByteOffsetConst(base, M * i)))

HK_MX_UNROLL_CLASS(gatherUnpackSecondH, int, (const hkHalf *base, hkVector4f *vOut), (base, vOut), loadHalf4(vOut[i], hkAddByteOffsetConst(base + 4, M * i)))

template <int N, int M>
struct gather3WComponentsH {
    static __forceinline void apply(hkVector4f *__restrict v, const void **base) {
        const hkVector4f *ptr0 = static_cast<const hkVector4f *>(hkAddByteOffsetConst(base[N - 1], M));
        gather3WComponentsH<N - 1, M>::apply(v, base);
        v[N - 1].set(ptr0[0].getComponent<3>(), ptr0[1].getComponent<3>(), ptr0[2].getComponent<3>(), ptr0[2].getComponent<3>());
    }
};

template <int M>
struct gather3WComponentsH<0, M> {
    static __forceinline void apply(hkVector4f *, const void **) {}
};

template <int N, int M>
struct gatherUnpackPackedUnitVectorWithOffsetH {
    static __forceinline void apply(hkVector4f *__restrict v, const void **base) {
        const hkPackedUnitVector<4> *ptr0 = static_cast<const hkPackedUnitVector<4> *>(hkAddByteOffsetConst(base[N - 1], M));
        gatherUnpackPackedUnitVectorWithOffsetH<N - 1, M>::apply(v, base);
        ptr0->unpack(v + N - 1);
    }
};

template <int M>
struct gatherUnpackPackedUnitVectorWithOffsetH<0, M> {
    static __forceinline void apply(hkVector4f *, const void **) {}
};

HK_MX_UNROLL(rotateDirH, (const hkQuaternionf *mat, const hkVector4f *vIn, hkVector4f *vOut), (mat, vIn, vOut), vOut[i]._setRotatedDir(mat[i], vIn[i]))

template <int N>
__forceinline void rotateDirH(const hkTransformf *mat, const hkVector4f *vIn, hkVector4f *vOut) {
    rotateDirH<N - 1>(mat, vIn, vOut);
    vOut[N - 1]._setRotatedDir(mat[N - 1].getRotation(), vIn[N - 1]);
}

template <>
__forceinline void rotateDirH<1>(const hkTransformf *mat, const hkVector4f *vIn, hkVector4f *vOut) {
    vOut[0]._setRotatedDir(mat[0].getRotation(), vIn[0]);
}

static __forceinline void rotateDirectionH(const hkMxVectorf<4> &mat, const hkMxVectorf<4> &vIn, hkMxVectorf<4> &vOut) {
    const hkMatrix3f rotation = reinterpret_cast<const hkMatrix3f &>(mat);
    const hkVector4f v0 = vIn.m_vec.v[0];
    const hkVector4f v1 = vIn.m_vec.v[1];
    const hkVector4f v2 = vIn.m_vec.v[2];
    const hkVector4f v3 = vIn.m_vec.v[3];
    vOut.m_vec.v[0]._setRotatedDir(rotation, v0);
    vOut.m_vec.v[1]._setRotatedDir(rotation, v1);
    vOut.m_vec.v[2]._setRotatedDir(rotation, v2);
    vOut.m_vec.v[3]._setRotatedDir(rotation, v3);
}

static __forceinline void rotateInverseDirectionH(const hkMxVectorf<4> &mat, const hkMxVectorf<4> &vIn, hkMxVectorf<4> &vOut) {
    hkRotationf transposed;
    transposed._setTranspose(reinterpret_cast<const hkMatrix3f &>(mat));
    const hkVector4f v0 = vIn.m_vec.v[0];
    const hkVector4f v1 = vIn.m_vec.v[1];
    const hkVector4f v2 = vIn.m_vec.v[2];
    const hkVector4f v3 = vIn.m_vec.v[3];
    vOut.m_vec.v[0]._setRotatedDir(transposed, v0);
    vOut.m_vec.v[1]._setRotatedDir(transposed, v1);
    vOut.m_vec.v[2]._setRotatedDir(transposed, v2);
    vOut.m_vec.v[3]._setRotatedDir(transposed, v3);
}

static __forceinline void rotateInverseDirectionH(const hkMxVectorf<4> &mat, const hkMxVectorf<3> &vIn, hkMxVectorf<3> &vOut) {
    hkRotationf transposed;
    transposed._setTranspose(reinterpret_cast<const hkMatrix3f &>(mat));
    const hkVector4f v0 = vIn.m_vec.v[0];
    const hkVector4f v1 = vIn.m_vec.v[1];
    const hkVector4f v2 = vIn.m_vec.v[2];
    vOut.m_vec.v[0]._setRotatedDir(transposed, v0);
    vOut.m_vec.v[1]._setRotatedDir(transposed, v1);
    vOut.m_vec.v[2]._setRotatedDir(transposed, v2);
}

static __forceinline void rotateInverseDirectionH(const hkMxVectorf<4> &mat, const hkMxVectorf<1> &vIn, hkMxVectorf<1> &vOut) {
    hkRotationf transposed;
    transposed._setTranspose(reinterpret_cast<const hkMatrix3f &>(mat));
    const hkVector4f v0 = vIn.m_vec.v[0];
    vOut.m_vec.v[0]._setRotatedDir(transposed, v0);
}

static __forceinline void transformPositionH(const hkMxVectorf<4> &mat, const hkMxVectorf<4> &vIn, hkMxVectorf<4> &vOut) {
    const hkVector4f c0 = mat.m_vec.v[0];
    const hkVector4f c1 = mat.m_vec.v[1];
    const hkVector4f c2 = mat.m_vec.v[2];
    const hkVector4f c3 = mat.m_vec.v[3];
    const hkVector4f v0 = vIn.m_vec.v[0];
    const hkVector4f v1 = vIn.m_vec.v[1];
    const hkVector4f v2 = vIn.m_vec.v[2];
    const hkVector4f v3 = vIn.m_vec.v[3];
    hkVector4f v;
    v.setAddMul(c3, c0, v0.getComponent<0>());
    v.addMul(c1, v0.getComponent<1>());
    v.addMul(c2, v0.getComponent<2>());
    vOut.m_vec.v[0] = v;
    v.setAddMul(c3, c0, v1.getComponent<0>());
    v.addMul(c1, v1.getComponent<1>());
    v.addMul(c2, v1.getComponent<2>());
    vOut.m_vec.v[1] = v;
    v.setAddMul(c3, c0, v2.getComponent<0>());
    v.addMul(c1, v2.getComponent<1>());
    v.addMul(c2, v2.getComponent<2>());
    vOut.m_vec.v[2] = v;
    v.setAddMul(c3, c0, v3.getComponent<0>());
    v.addMul(c1, v3.getComponent<1>());
    v.addMul(c2, v3.getComponent<2>());
    vOut.m_vec.v[3] = v;
}

}  // namespace hkMxVectorfUtil_Implementation

template <int N>
__forceinline void loadUnpack(const hkHalf *base, hkMxVectorf<N> &vOut) {
    hkMxVectorfUtil_Implementation::loadUnpack2H<N>::apply(base, vOut.m_vec.v);
}

template <int N, int BYTE_ADDRESS_INCREMENT>
__forceinline void gatherUnpackFirst(const hkHalf *base, hkMxVectorf<N> &vOut) {
    hkMxVectorfUtil_Implementation::gatherUnpackFirstH<N, BYTE_ADDRESS_INCREMENT>::apply(base, vOut.m_vec.v);
}

template <int N, int BYTE_ADDRESS_INCREMENT>
__forceinline void gatherUnpackSecond(const hkHalf *base, hkMxVectorf<N> &vOut) {
    hkMxVectorfUtil_Implementation::gatherUnpackSecondH<N, BYTE_ADDRESS_INCREMENT>::apply(base, vOut.m_vec.v);
}

template <int N, int BYTE_OFFSET>
__forceinline void gather3WComponents(const void **const base, hkMxVectorf<N> &vOut) {
    hkMxVectorfUtil_Implementation::gather3WComponentsH<N, BYTE_OFFSET>::apply(vOut.m_vec.v, base);
}

template <int N, int BYTE_OFFSET>
__forceinline void gatherUnpackPackedUnitVectorWithOffset(const void **const base, hkMxVectorf<N> &vOut) {
    hkMxVectorfUtil_Implementation::gatherUnpackPackedUnitVectorWithOffsetH<N, BYTE_OFFSET>::apply(vOut.m_vec.v, base);
}

template <int N>
__forceinline void rotateDirection(const hkMxQuaternionf<N> &mat, const hkMxVectorf<N> &vIn, hkMxVectorf<N> &vOut) {
    hkMxVectorfUtil_Implementation::rotateDirH<N>(reinterpret_cast<const hkQuaternionf *>(mat.m_vec.v), vIn.m_vec.v, vOut.m_vec.v);
}

template <int N>
__forceinline void rotateDirection(const hkTransformf *mat, const hkMxVectorf<N> &vIn, hkMxVectorf<N> &vOut) {
    hkMxVectorfUtil_Implementation::rotateDirH<N>(mat, vIn.m_vec.v, vOut.m_vec.v);
}

template <int N>
__forceinline void rotateDirection(const hkMxVectorf<4> &mat, const hkMxVectorf<N> &vIn, hkMxVectorf<N> &vOut) {
    hkMxVectorfUtil_Implementation::rotateDirectionH(mat, vIn, vOut);
}

template <int N>
__forceinline void rotateInverseDirection(const hkMxVectorf<4> &mat, const hkMxVectorf<N> &vIn, hkMxVectorf<N> &vOut) {
    hkMxVectorfUtil_Implementation::rotateInverseDirectionH(mat, vIn, vOut);
}

template <int N>
__forceinline void transformPosition(const hkMxVectorf<4> &mat, const hkMxVectorf<N> &vIn, hkMxVectorf<N> &vOut) {
    hkMxVectorfUtil_Implementation::transformPositionH(mat, vIn, vOut);
}

}  // namespace hkMxVectorUtil
