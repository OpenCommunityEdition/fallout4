#pragma once
#include "havok/animation/animation/animation/splinecompressed/hkasplinecompressedanimation.h"
#include "havok/common/base/hkbase.h"
#include "havok/common/base/math/quaternion/hkquaternionf.h"
#include "havok/common/base/math/vector/hkintvector.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/animation/internal/compression/signedquaternion/hkasignedquaternion.h"

inline void hkaSplineCompressedAnimation::recompose(const hkVector4fComparison & staticMask, const hkVector4fComparison & dynamicMask, const hkVector4f & staticValue, const hkVector4f & dynamicValue, hkVector4f & out) {
    out.setSelect(staticMask, staticValue, out);
    out.setSelect(dynamicMask, dynamicValue, out);
}

inline unsigned char hkaSplineCompressedAnimation::read8(const unsigned char * __restrict & data) { return *data++; }

inline unsigned short hkaSplineCompressedAnimation::read16(const unsigned char * __restrict & data) {
    const unsigned short value = *reinterpret_cast<const unsigned short *>(data);
    data += sizeof(unsigned short);
    return value;
}

inline float hkaSplineCompressedAnimation::readReal(const unsigned char * __restrict & data) {
    const float value = *reinterpret_cast<const float *>(data);
    data += sizeof(float);
    return value;
}

template <int ALIGN>
inline void hkaSplineCompressedAnimation::readAlign(const unsigned char * __restrict & data) {
    data = reinterpret_cast<const unsigned char *>((reinterpret_cast<unsigned __int64>(data) + ALIGN - 1) & ~static_cast<unsigned __int64>(ALIGN - 1));
}

inline void hkaSplineCompressedAnimation::unpack16vec(const hkVector4f & minimum, const hkVector4f & maximum, const unsigned short * __restrict values, hkVector4f & out) {
    hkIntVector packed;
    packed.m_quad = _mm_castpd_si128(_mm_load_sd(reinterpret_cast<const double *>(values)));
    hkIntVector zero;
    zero.setZero();
    packed.setMergeHead16(packed, zero);
    hkSimdFloat32 scale;
    scale.setFromFloat(1.0f / 65535.0f);
    hkVector4f fraction;
    packed.convertS32ToF32(fraction);
    fraction.setMul(scale, fraction);
    hkVector4f range;
    range.setSub(maximum, minimum);
    out.setAddMul(minimum, range, fraction);
}

inline void hkaSplineCompressedAnimation::unpackQuantizationTypes(unsigned char packed, TrackCompressionParams::ScalarQuantization & translation, TrackCompressionParams::RotationQuantization & rotation, TrackCompressionParams::ScalarQuantization & scale) {
    translation = static_cast<TrackCompressionParams::ScalarQuantization>(packed & 0x3);
    rotation = static_cast<TrackCompressionParams::RotationQuantization>((packed >> 2) & 0xf);
    scale = static_cast<TrackCompressionParams::ScalarQuantization>((packed >> 6) & 0x3);
}

inline void hkaSplineCompressedAnimation::unpackMaskAndQuantizationType(unsigned char packed, unsigned char & mask, TrackCompressionParams::ScalarQuantization & quantization) {
    quantization = static_cast<TrackCompressionParams::ScalarQuantization>((packed >> 1) & 0x3);
    mask = packed & 0xf9;
}

inline void hkaSplineCompressedAnimation::unpack8vec(const hkVector4f & minimum, const hkVector4f & maximum, const unsigned char * __restrict values, hkVector4f & out) {
    hkIntVector packed;
    packed.m_quad = _mm_castps_si128(_mm_load_ss(reinterpret_cast<const float *>(values)));
    hkIntVector zero;
    zero.setZero();
    packed.setMergeHead8(packed, zero);
    packed.setMergeHead16(packed, zero);
    hkVector4f fraction;
    packed.convertS32ToF32(fraction);
    fraction.setMul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_255>(), fraction);
    hkVector4f range;
    range.setSub(maximum, minimum);
    out.setAddMul(minimum, range, fraction);
}

inline void hkaSplineCompressedAnimation::evaluate(float u, int degree, const float * __restrict knots, const hkVector4f * __restrict points, hkVector4f & out) {
    switch (degree) {
    case 1: evaluateSimple1(u, 1, knots, points, out); break;
    case 2: evaluateSimple2(u, 2, knots, points, out); break;
    case 3: evaluateSimple3(u, 3, knots, points, out); break;
    }
}

// The NURBS Book, A2.1.
inline int hkaSplineCompressedAnimation::findSpan(int n, int p, unsigned char u, const unsigned char * knots) {
    if (u >= knots[n + 1])
        return n;
    if (u <= knots[0])
        return p;
    int low = p;
    int high = n + 1;
    int mid = (low + high) / 2;
    while (u < knots[mid] || u >= knots[mid + 1]) {
        if (u < knots[mid])
            high = mid;
        else
            low = mid;
        mid = (low + high) / 2;
    }
    return mid;
}

inline void hkaSplineCompressedAnimation::getBlockAndTime(unsigned int frame, float delta, int & block, float & blockTime, unsigned char & quantizedTime) const {
    block = frame / (m_maxFramesPerBlock - 1);
    block = hkMath::max2(block, 0);
    block = hkMath::min2(block, m_numBlocks - 1);
    const unsigned int firstFrame = block * (m_maxFramesPerBlock - 1);
    blockTime = (static_cast<float>(frame - firstFrame) + delta) * m_frameDuration;
    quantizedTime = static_cast<unsigned char>(blockTime * m_blockInverseDuration * (m_maxFramesPerBlock - 1));
}

inline void hkaSplineCompressedAnimation::readAlignQuaternion(TrackCompressionParams::RotationQuantization quantization, const unsigned char * __restrict & data) {
    switch (quantization) {
    case TrackCompressionParams::POLAR32: readAlign<4>(data); break;
    case TrackCompressionParams::THREECOMP40: readAlign<1>(data); break;
    case TrackCompressionParams::THREECOMP48: readAlign<2>(data); break;
    case TrackCompressionParams::THREECOMP24: readAlign<1>(data); break;
    case TrackCompressionParams::STRAIGHT16: readAlign<2>(data); break;
    case TrackCompressionParams::UNCOMPRESSED: readAlign<4>(data); break;
    }
}

inline int hkaSplineCompressedAnimation::bytesPerQuaternion(TrackCompressionParams::RotationQuantization quantization) {
    switch (quantization) {
    case TrackCompressionParams::POLAR32: return 4;
    case TrackCompressionParams::THREECOMP40: return 5;
    case TrackCompressionParams::THREECOMP48: return 6;
    case TrackCompressionParams::THREECOMP24: return 3;
    case TrackCompressionParams::STRAIGHT16: return 2;
    case TrackCompressionParams::UNCOMPRESSED: return 16;
    }
    return 0;
}

template <>
inline void hkaSplineCompressedAnimation::readAlignQuaternion<hkaSplineCompressedAnimation::TrackCompressionParams::POLAR32>(const unsigned char * __restrict & data) const { readAlign<4>(data); }

template <>
inline void hkaSplineCompressedAnimation::readAlignQuaternion<hkaSplineCompressedAnimation::TrackCompressionParams::THREECOMP40>(const unsigned char * __restrict & data) const { readAlign<1>(data); }

template <>
inline void hkaSplineCompressedAnimation::readAlignQuaternion<hkaSplineCompressedAnimation::TrackCompressionParams::THREECOMP48>(const unsigned char * __restrict & data) const { readAlign<2>(data); }

template <>
inline void hkaSplineCompressedAnimation::readAlignQuaternion<hkaSplineCompressedAnimation::TrackCompressionParams::THREECOMP24>(const unsigned char * __restrict & data) const { readAlign<1>(data); }

template <>
inline void hkaSplineCompressedAnimation::readAlignQuaternion<hkaSplineCompressedAnimation::TrackCompressionParams::STRAIGHT16>(const unsigned char * __restrict & data) const { readAlign<2>(data); }

template <>
inline void hkaSplineCompressedAnimation::readAlignQuaternion<hkaSplineCompressedAnimation::TrackCompressionParams::UNCOMPRESSED>(const unsigned char * __restrict & data) const { readAlign<4>(data); }

template <>
inline int hkaSplineCompressedAnimation::bytesPerQuaternion<hkaSplineCompressedAnimation::TrackCompressionParams::POLAR32>() const { return 4; }

template <>
inline int hkaSplineCompressedAnimation::bytesPerQuaternion<hkaSplineCompressedAnimation::TrackCompressionParams::THREECOMP40>() const { return 5; }

template <>
inline int hkaSplineCompressedAnimation::bytesPerQuaternion<hkaSplineCompressedAnimation::TrackCompressionParams::THREECOMP48>() const { return 6; }

template <>
inline int hkaSplineCompressedAnimation::bytesPerQuaternion<hkaSplineCompressedAnimation::TrackCompressionParams::THREECOMP24>() const { return 3; }

template <>
inline int hkaSplineCompressedAnimation::bytesPerQuaternion<hkaSplineCompressedAnimation::TrackCompressionParams::STRAIGHT16>() const { return 2; }

template <>
inline int hkaSplineCompressedAnimation::bytesPerQuaternion<hkaSplineCompressedAnimation::TrackCompressionParams::UNCOMPRESSED>() const { return 16; }

template <>
inline void hkaSplineCompressedAnimation::unpackQuaternion<hkaSplineCompressedAnimation::TrackCompressionParams::POLAR32>(const unsigned char * __restrict in, hkQuaternionf * __restrict out) const {
    hkaSignedQuaternion::unpackSignedQuaternion32(in, out);
}

template <>
inline void hkaSplineCompressedAnimation::unpackQuaternion<hkaSplineCompressedAnimation::TrackCompressionParams::THREECOMP40>(const unsigned char * __restrict in, hkQuaternionf * __restrict out) const {
    hkaSignedQuaternion::unpackSignedQuaternion40(in, out);
}

template <>
inline void hkaSplineCompressedAnimation::unpackQuaternion<hkaSplineCompressedAnimation::TrackCompressionParams::THREECOMP48>(const unsigned char * __restrict in, hkQuaternionf * __restrict out) const {
    hkaSignedQuaternion::unpackSignedQuaternion48(in, out);
}

template <>
inline void hkaSplineCompressedAnimation::unpackQuaternion<hkaSplineCompressedAnimation::TrackCompressionParams::THREECOMP24>(const unsigned char * __restrict in, hkQuaternionf * __restrict out) const {
    hkaSignedQuaternion::unpackSignedQuaternion24(in, out);
}

template <>
inline void hkaSplineCompressedAnimation::unpackQuaternion<hkaSplineCompressedAnimation::TrackCompressionParams::STRAIGHT16>(const unsigned char * __restrict in, hkQuaternionf * __restrict out) const {
    hkaSignedQuaternion::unpackSignedQuaternion16(in, out);
}

template <>
inline void hkaSplineCompressedAnimation::unpackQuaternion<hkaSplineCompressedAnimation::TrackCompressionParams::UNCOMPRESSED>(const unsigned char * __restrict in, hkQuaternionf * __restrict out) const {
    hkaSignedQuaternion::unpackSignedQuaternion128(in, out);
}

template <>
inline int hkaSplineCompressedAnimation::bytesPerComponent<hkaSplineCompressedAnimation::TrackCompressionParams::BITS8>() const { return 1; }

template <>
inline int hkaSplineCompressedAnimation::bytesPerComponent<hkaSplineCompressedAnimation::TrackCompressionParams::BITS16>() const { return 2; }
