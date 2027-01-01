#pragma once
#include "havok/common/base/math/qstransform/hkqstransformf.h"
#include "havok/common/base/math/quaternion/hkquaternionf.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/math/vector/hkvector4f.h"

// Blending and combining of whole arrays of tracks.
namespace hkaBlender {

enum BLEND_MODE {
    NORMAL,
    ADDITIVE,
    SUBTRACTIVE = -1,
};

enum ROTATION_MODE {
    LERP,
    SLERP,
};

void blend(float * __restrict dstOut, const float * __restrict srcL, const float * __restrict srcR, const hkSimdFloat32 & alpha, int n, BLEND_MODE blendMode);
void blend(hkVector4f * __restrict dstOut, const hkVector4f * __restrict srcL, const hkVector4f * __restrict srcR, const hkSimdFloat32 & alpha, int n, BLEND_MODE blendMode);
void blend(hkQuaternionf * __restrict dstOut, const hkQuaternionf * __restrict srcL, const hkQuaternionf * __restrict srcR, const hkSimdFloat32 & alpha, int n, BLEND_MODE blendMode, ROTATION_MODE rotationMode);
void blend(hkQsTransformf * __restrict dstOut, const hkQsTransformf * __restrict srcL, const hkQsTransformf * __restrict srcR, const hkSimdFloat32 & alpha, int n, BLEND_MODE blendMode, ROTATION_MODE rotationMode);
void blend(float * __restrict dstOut, float * __restrict weightsOut, const float * __restrict srcL, const float * __restrict weightsL, const float * __restrict srcR, const float * __restrict weightsR, const hkSimdFloat32 & alpha, int n, BLEND_MODE blendMode);
void blend(hkVector4f * __restrict dstOut, float * __restrict weightsOut, const hkVector4f * __restrict srcL, const float * __restrict weightsL, const hkVector4f * __restrict srcR, const float * __restrict weightsR, const hkSimdFloat32 & alpha, int n, BLEND_MODE blendMode);
void blend(hkQuaternionf * __restrict dstOut, float * __restrict weightsOut, const hkQuaternionf * __restrict srcL, const float * __restrict weightsL, const hkQuaternionf * __restrict srcR, const float * __restrict weightsR, const hkSimdFloat32 & alpha, int n, BLEND_MODE blendMode, ROTATION_MODE rotationMode);
void blend(hkQsTransformf * __restrict dstOut, float * __restrict weightsOut, const hkQsTransformf * __restrict srcL, const float * __restrict weightsL, const hkQsTransformf * __restrict srcR, const float * __restrict weightsR, const hkSimdFloat32 & alpha, int n, BLEND_MODE blendMode, ROTATION_MODE rotationMode);

void mul(float * __restrict dstOut, const float * __restrict srcL, const float * __restrict srcR, int n);
void mul(hkVector4f * __restrict dstOut, const hkVector4f * __restrict srcL, const hkVector4f * __restrict srcR, int n);
void mul(hkQuaternionf * __restrict dstOut, const hkQuaternionf * __restrict srcL, const hkQuaternionf * __restrict srcR, int n);
void mul(hkQsTransformf * __restrict dstOut, const hkQsTransformf * __restrict srcL, const hkQsTransformf * __restrict srcR, int n);
void mulInv(hkQsTransformf * __restrict dstOut, const hkQsTransformf * __restrict srcL, const hkQsTransformf * __restrict srcR, int n);
void mulInv(hkQuaternionf * __restrict dstOut, const hkQuaternionf * __restrict srcL, const hkQuaternionf * __restrict srcR, int n);

void normalize(hkQuaternionf * inOut, int n);
void normalize(hkQsTransformf * inOut, int n);

void rotate(hkVector4f * __restrict dstOut, const hkQuaternionf * __restrict rotation, const hkVector4f * __restrict src, int n);
void rotateInv(hkVector4f * __restrict dstOut, const hkQuaternionf * __restrict rotation, const hkVector4f * __restrict src, int n);
void transform(hkVector4f * __restrict dstOut, const hkQsTransformf * __restrict transform, const hkVector4f * __restrict src, int n);
void transformInv(hkVector4f * __restrict dstOut, const hkQsTransformf * __restrict transform, const hkVector4f * __restrict src, int n);

void localFromModel(hkQsTransformf * localOut, hkQsTransformf * modelIn, const short * parentIndices, int numBones, const hkQsTransformf & rootTransform);
void modelFromLocal(hkQsTransformf * modelOut, hkQsTransformf * localIn, const short * parentIndices, int numBones, const hkQsTransformf & rootTransform);

}  // namespace hkaBlender
