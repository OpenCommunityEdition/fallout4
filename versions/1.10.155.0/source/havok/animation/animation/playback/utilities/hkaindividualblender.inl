#pragma once
#include "havok/animation/animation/playback/utilities/hkablender.h"

namespace hkaBlender {

inline void mul(float * __restrict dstOut, const float * __restrict srcL, const float * __restrict srcR, int n) {
    for (int i = 0; i < n; i++)
        dstOut[i] = srcL[i] * srcR[i];
}

inline void mul(hkVector4f * __restrict dstOut, const hkVector4f * __restrict srcL, const hkVector4f * __restrict srcR, int n) {
    for (int i = 0; i < n; i++)
        dstOut[i].setMul(srcL[i], srcR[i]);
}

inline void mul(hkQuaternionf * __restrict dstOut, const hkQuaternionf * __restrict srcL, const hkQuaternionf * __restrict srcR, int n) {
    for (int i = 0; i < n; i++)
        dstOut[i].setMul(srcL[i], srcR[i]);
}

inline void mul(hkQsTransformf * __restrict dstOut, const hkQsTransformf * __restrict srcL, const hkQsTransformf * __restrict srcR, int n) {
    for (int i = 0; i < n; i++)
        dstOut[i].setMul(srcL[i], srcR[i]);
}

inline void mulInv(hkQsTransformf * __restrict dstOut, const hkQsTransformf * __restrict srcL, const hkQsTransformf * __restrict srcR, int n) {
    for (int i = 0; i < n; i++)
        dstOut[i].setMulMulInverse(srcL[i], srcR[i]);
}

inline void mulInv(hkQuaternionf * __restrict dstOut, const hkQuaternionf * __restrict srcL, const hkQuaternionf * __restrict srcR, int n) {
    for (int i = 0; i < n; i++)
        dstOut[i].setMulInverse(srcL[i], srcR[i]);
}

inline void normalize(hkQuaternionf * inOut, int n) {
    for (int i = 0; i < n; i++)
        inOut[i].normalize();
}

inline void normalize(hkQsTransformf * inOut, int n) {
    for (int i = 0; i < n; i++)
        inOut[i].m_rotation.normalize();
}

inline void rotate(hkVector4f * __restrict dstOut, const hkQuaternionf * __restrict rotation, const hkVector4f * __restrict src, int n) {
    for (int i = 0; i < n; i++)
        dstOut[i]._setRotatedDir(rotation[i], src[i]);
}

inline void rotateInv(hkVector4f * __restrict dstOut, const hkQuaternionf * __restrict rotation, const hkVector4f * __restrict src, int n) {
    for (int i = 0; i < n; i++)
        dstOut[i]._setRotatedInverseDir(rotation[i], src[i]);
}

inline void transform(hkVector4f * __restrict dstOut, const hkQsTransformf * __restrict transform, const hkVector4f * __restrict src, int n) {
    for (int i = 0; i < n; i++)
        dstOut[i]._setTransformedPos(transform[i], src[i]);
}

inline void transformInv(hkVector4f * __restrict dstOut, const hkQsTransformf * __restrict transform, const hkVector4f * __restrict src, int n) {
    for (int i = 0; i < n; i++)
        dstOut[i]._setTransformedInversePos(transform[i], src[i]);
}

inline void localFromModel(hkQsTransformf * localOut, hkQsTransformf * modelIn, const short * parentIndices, int numBones, const hkQsTransformf & rootTransform) {
    for (int bone = numBones - 1; bone >= 0; bone--) {
        const int parent = parentIndices[bone];
        const hkQsTransformf model = modelIn[bone];
        const hkQsTransformf parentTransform = parent < 0 ? rootTransform : modelIn[parent];
        localOut[bone].setMulInverseMul(parentTransform, model);
    }
}

inline void modelFromLocal(hkQsTransformf * modelOut, hkQsTransformf * localIn, const short * parentIndices, int numBones, const hkQsTransformf & rootTransform) {
    for (int bone = 0; bone < numBones; bone++) {
        const int parent = parentIndices[bone];
        const hkQsTransformf local = localIn[bone];
        const hkQsTransformf & parentTransform = parent < 0 ? rootTransform : modelOut[parent];
        modelOut[bone].setMul(parentTransform, local);
    }
}

}  // namespace hkaBlender
