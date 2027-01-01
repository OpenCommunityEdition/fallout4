#pragma once
#include "havok/common/base/math/quaternion/hkquaternionf.h"
#include "havok/common/base/math/vector/hkintvector.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/math/vector/hkvector4f.h"

// The position within its cell, ten bits for each axis.
inline void hknpDeactivationStateUtil::storeReferencePosition(const hkVector4f &position, const hkSimdFloat32 &invCellSize, unsigned int &compressedPosition) {
    static const __declspec(align(16)) unsigned int mask[4] = {0x3FF, 0x3FF, 0x3FF, 0x3FF};
    hkSimdFloat32 scale;
    scale.setFromFloat(1024.0f);
    scale.mul(invCellSize);
    hkVector4f scaled;
    scaled.setMul(position, scale);
    hkIntVector x;
    x.setConvertF32toS32(scaled);
    x.setAnd(x, *reinterpret_cast<const hkIntVector *>(mask));
    hkIntVector y;
    y.setShiftLeft32<10>(x);
    y.setPermutation<hkVectorPermutation::YZWX>(y);
    hkIntVector z;
    z.setShiftLeft32<20>(x);
    z.setPermutation<hkVectorPermutation::ZWXY>(z);
    x.setOr(x, y);
    x.setOr(x, z);
    x.store<1>(&compressedPosition);
}

inline void hknpDeactivationStateUtil::extractReferencePosition(hkVector4f &position, const hkSimdFloat32 &invCellSize, unsigned int &compressedPosition) {
    static const __declspec(align(16)) unsigned int mask[4] = {0x3FF, 0x3FF, 0x3FF, 0x3FF};
    hkSimdFloat32 invScale;
    invScale.setFromFloat(1.0f / 1024.0f);
    hkSimdFloat32 cellSize;
    cellSize.setReciprocal<HK_ACC_23_BIT, HK_DIV_IGNORE>(invCellSize);
    invScale.mul(cellSize);
    hkIntVector x;
    x.load<1>(&compressedPosition);
    hkIntVector y;
    y.setShiftRight32<10>(x);
    hkIntVector z;
    z.setShiftRight32<20>(x);
    x.setAnd(x, *reinterpret_cast<const hkIntVector *>(mask));
    y.setAnd(y, *reinterpret_cast<const hkIntVector *>(mask));
    z.setAnd(z, *reinterpret_cast<const hkIntVector *>(mask));
    x.setMergeHead32(x, z);
    x.setMergeHead32(x, y);
    hkVector4f v;
    x.convertS32ToF32(v);
    position.setMul(v, invScale);
}

inline void hknpDeactivationStateUtil::positionAfterCompression(const hkVector4f &positionIn, hkVector4f &positionOut, const hkSimdFloat32 &invCellSize) {
    static const __declspec(align(16)) unsigned int mask[4] = {0x3FF, 0x3FF, 0x3FF, 0x3FF};
    hkSimdFloat32 scale;
    scale.setFromFloat(1024.0f);
    scale.mul(invCellSize);
    hkSimdFloat32 invScale;
    invScale.setFromFloat(1.0f / 1024.0f);
    hkSimdFloat32 cellSize;
    cellSize.setReciprocal<HK_ACC_23_BIT, HK_DIV_IGNORE>(invCellSize);
    invScale.mul(cellSize);
    hkVector4f scaled;
    scaled.setMul(positionIn, scale);
    hkIntVector x;
    x.setConvertF32toS32(scaled);
    x.setAnd(x, *reinterpret_cast<const hkIntVector *>(mask));
    hkVector4f v;
    x.convertS32ToF32(v);
    positionOut.setMul(v, invScale);
}

// A byte for each component.
inline void hknpDeactivationStateUtil::storeReferenceOrientation(const hkQuaternionf &orientation, unsigned int &compressedOrientation) {
    static const __declspec(align(16)) float maxComponent[4] = {1.1f, 1.1f, 1.1f, 1.1f};
    static const __declspec(align(16)) float maxInteger[4] = {128.0f, 128.0f, 128.0f, 128.0f};
    static const __declspec(align(16)) unsigned int offset[4] = {127, 127, 127, 127};
    hkVector4f scale;
    scale.setReciprocal<HK_ACC_23_BIT, HK_DIV_IGNORE>(*reinterpret_cast<const hkVector4f *>(maxComponent));
    scale.mul(*reinterpret_cast<const hkVector4f *>(maxInteger));
    hkVector4f scaled;
    scaled.setMul(orientation.m_vec, scale);
    hkIntVector iv;
    iv.setConvertF32toS32(scaled);
    iv.setAddS32(iv, *reinterpret_cast<const hkIntVector *>(offset));
    iv.setConvertSaturateS32ToS16(iv, iv);
    iv.setConvertSaturateS16ToU8(iv, iv);
    iv.store<1>(&compressedOrientation);
}

inline void hknpDeactivationStateUtil::extractReferenceOrientation(hkQuaternionf &orientation, unsigned int &compressedOrientation) {
    static const __declspec(align(16)) float maxComponent[4] = {1.1f, 1.1f, 1.1f, 1.1f};
    static const __declspec(align(16)) float maxInteger[4] = {128.0f, 128.0f, 128.0f, 128.0f};
    static const __declspec(align(16)) unsigned int offset[4] = {127, 127, 127, 127};
    hkVector4f scale;
    scale.setReciprocal<HK_ACC_23_BIT, HK_DIV_IGNORE>(*reinterpret_cast<const hkVector4f *>(maxInteger));
    scale.mul(*reinterpret_cast<const hkVector4f *>(maxComponent));
    hkIntVector iv;
    iv.load<1>(&compressedOrientation);
    hkIntVector zero;
    zero.setZero();
    iv.setCombineHead8To16(iv, zero);
    iv.setCombineHead16To32(iv, zero);
    iv.setSubS32(iv, *reinterpret_cast<const hkIntVector *>(offset));
    hkVector4f v;
    iv.convertS32ToF32(v);
    orientation.m_vec.setMul(v, scale);
}

inline void hknpDeactivationStateUtil::orientationAfterCompression(const hkQuaternionf &orientationIn, hkQuaternionf &orientationOut) {
    hkSimdFloat32 maxComponent;
    maxComponent.setFromFloat(1.1f);
    hkSimdFloat32 maxInteger;
    maxInteger.setFromFloat(128.0f);
    hkSimdFloat32 scale;
    scale.setReciprocal<HK_ACC_23_BIT, HK_DIV_IGNORE>(maxComponent);
    scale.mul(maxInteger);
    hkSimdFloat32 invScale;
    invScale.setReciprocal<HK_ACC_23_BIT, HK_DIV_IGNORE>(maxInteger);
    invScale.mul(maxComponent);
    hkVector4f scaled;
    scaled.setMul(orientationIn.m_vec, scale);
    hkIntVector iv;
    iv.setConvertF32toS32(scaled);
    hkVector4f v;
    iv.convertS32ToF32(v);
    orientationOut.m_vec.setMul(v, invScale);
}

// Fixed point with 15 bits; the sum does not go beyond the range.
inline void hknpDeactivationStateUtil::accumVelocityChange(const hkSimdFloat32 &velocityChange, short &accumulated) {
    static const __declspec(align(16)) unsigned int mask[4] = {0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF};
    hkIntVector old;
    old.load<1>(reinterpret_cast<const unsigned int *>(&accumulated));
    hkIntVector sum;
    sum.setAnd(old, *reinterpret_cast<const hkIntVector *>(mask));
    hkSimdFloat32 scaled;
    scaled.setFromFloat(32767.0f);
    scaled.mul(velocityChange);
    scaled.add(hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());
    hkIntVector change;
    change.setConvertF32toS32(*reinterpret_cast<const hkVector4f *>(&scaled));
    sum.setShiftLeft32<16>(sum);
    sum.setShiftRightS32<16>(sum);
    sum.setAddS32(sum, change);
    sum.setConvertSaturateS32ToS16(sum, sum);
    hkIntVector rest;
    rest.setAndNot(old, *reinterpret_cast<const hkIntVector *>(mask));
    sum.setAnd(sum, *reinterpret_cast<const hkIntVector *>(mask));
    sum.setOr(sum, rest);
    sum.store<1>(reinterpret_cast<unsigned int *>(&accumulated));
}
