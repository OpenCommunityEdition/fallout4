#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include <atomic>
#include <stdint.h>
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x141ec3cd0
// hkMath::quadReciprocal   hkssemathfuncs.inl:74
namespace f4m_141ec3ce0 {
// One Newton-Raphson step refining an approximate reciprocal of four floats.
__m128 hkMath_quadReciprocal(const __m128* values)
{
    const __m128 estimate = _mm_rcp_ps(*values);
    const __m128 product = _mm_mul_ps(*values, estimate);
    return _mm_mul_ps(_mm_sub_ps(_mm_set1_ps(2.0f), product), estimate);
}
}   // namespace f4m_141ec3ce0

// @f4 0x141ec3cf0
// hkMath::quadFloor   hkssemathfuncs.inl:948
namespace f4m_141ec3d00 {
extern "C" __m128 two23_f;

extern "C" __m128 hkMath_quadFloor(__m128* self)
{
    __m128 xmm3 = two23_f;
    __m128 xmm4 = *self;
    __m128 xmm2 = _mm_sub_ps(xmm4, xmm3);
    __m128i xmm0i = _mm_slli_epi32(_mm_castps_si128(xmm4), 1);
    xmm0i = _mm_srli_epi32(xmm0i, 1);
    xmm2 = _mm_add_ps(xmm2, xmm3);
    xmm2 = _mm_add_ps(xmm2, xmm3);
    xmm2 = _mm_sub_ps(xmm2, xmm3);
    __m128 xmm0 = _mm_castsi128_ps(xmm0i);
    xmm3 = _mm_cmplt_ps(xmm3, xmm0);
    xmm0 = xmm4;
    xmm4 = _mm_and_ps(xmm4, xmm3);
    xmm0 = _mm_cmplt_ps(xmm0, xmm2);
    __m128 xmm1 = _mm_cvtepi32_ps(_mm_castps_si128(xmm0));
    xmm0 = xmm3;
    xmm1 = _mm_add_ps(xmm1, xmm2);
    xmm0 = _mm_andnot_ps(xmm0, xmm1);
    xmm0 = _mm_or_ps(xmm0, xmm4);
    return xmm0;
}
}   // namespace f4m_141ec3d00

// @f4 0x141ec3d40
// hkaSplineCompressedAnimation::TrackCompressionParams::validQuantization   hkasplinecompressedanimation.cpp:111
namespace f4m_141ec3d50 {
struct Bool_141ec3d50 {
    char value;
    Bool_141ec3d50(bool b) : value(b) {}
};

// Answers (as a one-byte boolean returned by value) whether the kind is at most 5.
Bool_141ec3d50 hkaSplineCompressedAnimation_TrackCompressionParams_validQuantization(uint32_t kind)
{
    return Bool_141ec3d50(kind <= 5);
}
}   // namespace f4m_141ec3d50

// @f4 0x141ec3d60
// hkaSplineCompressedAnimation::TrackCompressionParams::validQuantization   hkasplinecompressedanimation.cpp:124
namespace f4m_141ec3d70 {
struct Bool_141ec3d70 {
    char value;
    Bool_141ec3d70(bool b) : value(b) {}
};

// Answers (as a one-byte boolean returned by value) whether the kind is 0 or 1.
Bool_141ec3d70 hkaSplineCompressedAnimation_TrackCompressionParams_validQuantization_2(uint32_t kind)
{
    return Bool_141ec3d70(kind <= 1);
}
}   // namespace f4m_141ec3d70

// @f4 0x141ec4000
// hkaSplineCompressedAnimation::TrackCompressionParams::approximateQuantizationAccuracy   hkasplinecompressedanimation.cpp:130
namespace f4m_141ec4010 {
float hkaSignedQuaternion_getApproximateAccuracySignedQuaternion32();
float hkaSignedQuaternion_getApproximateAccuracySignedQuaternion48();
float hkaSignedQuaternion_getApproximateAccuracySignedQuaternion16();
float hkaSignedQuaternion_getApproximateAccuracySignedQuaternion128();

class hkaSignedQuaternion
{
public:
    static float getApproximateAccuracySignedQuaternion24();
    static float getApproximateAccuracySignedQuaternion40();
};

class hkaSplineCompressedAnimation
{
public:
    struct TrackCompressionParams
    {
        enum RotationQuantization
        {
            POLAR32 = 0,
            THREECOMP40 = 1,
            THREECOMP48 = 2,
            THREECOMP24 = 3,
            STRAIGHT16 = 4,
            UNCOMPRESSED = 5
        };
        static float approximateQuantizationAccuracy(RotationQuantization type);
    };
};

// src: PC_PDB_2019 0x141ec4010
float hkaSplineCompressedAnimation::TrackCompressionParams::approximateQuantizationAccuracy(RotationQuantization type)
{
    switch (type)
    {
    case STRAIGHT16: return hkaSignedQuaternion_getApproximateAccuracySignedQuaternion16();
    case THREECOMP24: return hkaSignedQuaternion::getApproximateAccuracySignedQuaternion24();
    case POLAR32: return hkaSignedQuaternion_getApproximateAccuracySignedQuaternion32();
    case THREECOMP40: return hkaSignedQuaternion::getApproximateAccuracySignedQuaternion40();
    case THREECOMP48: return hkaSignedQuaternion_getApproximateAccuracySignedQuaternion48();
    case UNCOMPRESSED: return hkaSignedQuaternion_getApproximateAccuracySignedQuaternion128();
    }
    return 0.0f;
}
}   // namespace f4m_141ec4010

// @f4 0x141ec4060
// hkaSplineCompressedAnimation::TrackCompressionParams::approximateQuantizationAccuracy   hkasplinecompressedanimation.cpp:152
namespace f4m_141ec4070 {
extern const float DAT_142c865c4;  // the value for kind 0
extern const float DAT_142e0a4e8;  // the value for kind 1

// Returns the constant for kind 0 or 1, and 0 for every other kind.
float hkaSplineCompressedAnimation_TrackCompressionParams_approximateQuantizationAccuracy(int kind)
{
    switch (kind) {
    case 0:
        return DAT_142c865c4;
    case 1:
        return DAT_142e0a4e8;
    }
    return 0.0f;
}
}   // namespace f4m_141ec4070

// @f4 0x141ec4090
// hkaSplineCompressedAnimation::PerTrackCompressionParams::isOk   hkasplinecompressedanimation.cpp:31
namespace f4m_141ec40a0 {
// One validation record; the callee inspects its scalar fields.
struct ValidationRecord {
    char bytes[0x1c];
};

struct ValidationArray {
    ValidationRecord* records;
    int count;
};

// The callee writes its result through the second argument and returns that pointer.
bool* hkaSplineCompressedAnimation_TrackCompressionParams_isOk(ValidationRecord* record, bool* result);

bool* hkaSplineCompressedAnimation_PerTrackCompressionParams_isOk(ValidationArray* array, bool* out)
{
    for (int i = 0; i < array->count; ++i) {
        bool valid;
        if (!*hkaSplineCompressedAnimation_TrackCompressionParams_isOk(&array->records[i], &valid)) {
            *out = false;
            return out;
        }
    }
    *out = true;
    return out;
}
}   // namespace f4m_141ec40a0

// @f4 0x141ec4110
// hkaSplineCompressedAnimation::sampleTracks   hkasplinecompressedanimation.cpp:243
namespace f4m_141ec4120 {
class hkQsTransformf;

class hkaAnimation
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void sampleTracks(float time, int numTransformTracks, hkQsTransformf* transformTracksOut, int numFloatTracks, float* floatTracksOut) const;
    virtual void sampleTracks(float time, hkQsTransformf* transformTracksOut, float* floatTracksOut) const;
    char pad08[0x10];
    int m_numberOfTransformTracks;
    int m_numberOfFloatTracks;
};

class hkaSplineCompressedAnimation : public hkaAnimation
{
public:
    using hkaAnimation::sampleTracks;
    virtual void sampleTracks(float time, hkQsTransformf* transformTracksOut, float* floatTracksOut) const;
};

// src: PC_PDB_2019 0x141ec4120
void hkaSplineCompressedAnimation::sampleTracks(float time, hkQsTransformf* transformTracksOut, float* floatTracksOut) const
{
    sampleTracks(time, m_numberOfTransformTracks, transformTracksOut, m_numberOfFloatTracks, floatTracksOut);
}
}   // namespace f4m_141ec4120

// @f4 0x141ec4140
// hkaSplineCompressedAnimation::samplePartialTracks   hkasplinecompressedanimation.cpp:258
namespace f4m_141ec4150 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);

typedef unsigned char hkUint8;
typedef unsigned int hkUint32;
typedef unsigned __int64 hkUlong;
typedef float hkReal;
typedef __m128 hkQuadFloat32;

// g_vectorfConstants[HK_QUADREAL_1]: (1, 1, 1, 1)
extern const hkQuadFloat32 DAT_143828480;
// 2^23 in each lane: floats at or above it have no fraction
extern const hkQuadFloat32 two23_f;

// The per-thread stream of timer commands.
class hkMonitorStream {
public:
    struct TimerCommand {
        const char* m_commandAndMonitor;
        hkUint32 m_time0;

        void setTime() { m_time0 = (hkUint32)__rdtsc(); }
    };

    static hkMonitorStream& getInstance() { return *static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance)); }

    bool memoryAvailable() const { return m_end < m_capacityMinus16; }
    void* getEnd() { return m_end; }
    void setEnd(void* end) { m_end = static_cast<char*>(end); }

    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;

    // the thread-local slot of the stream
    static unsigned long hkMonitorStream_m_instance;
};

namespace hkMath {
template <class T>
inline T max2(T x, T y)
{
    return x > y ? x : y;
}

template <class T>
inline T min2(T x, T y)
{
    return x < y ? x : y;
}

inline hkQuadFloat32 quadReciprocal(const hkQuadFloat32& r)
{
    const hkQuadFloat32 rb = _mm_rcp_ps(r);
    // one Newton-Raphson refinement
    const hkQuadFloat32 rbr = _mm_mul_ps(r, rb);
    const hkQuadFloat32 d = _mm_sub_ps(_mm_set1_ps(2.0f), rbr);
    return _mm_mul_ps(rb, d);
}

inline hkQuadFloat32 quadFloor(const hkQuadFloat32& v)
{
    const hkQuadFloat32 b = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(v), 1), 1));
    const hkQuadFloat32 d = _mm_sub_ps(_mm_add_ps(_mm_add_ps(_mm_sub_ps(v, two23_f), two23_f), two23_f), two23_f);
    const hkQuadFloat32 largeMaskE = _mm_cmpgt_ps(b, two23_f);
    const hkQuadFloat32 g = _mm_cmplt_ps(v, d);
    const hkQuadFloat32 h = _mm_cvtepi32_ps(_mm_castps_si128(g));
    const hkQuadFloat32 t = _mm_add_ps(d, h);
    return _mm_or_ps(_mm_and_ps(largeMaskE, v), _mm_andnot_ps(largeMaskE, t));
}
}

class hkVector4fComparison {
public:
    hkQuadFloat32 m_mask;
};

class hkSimdFloat32 {
public:
    hkSimdFloat32() {}
    hkSimdFloat32(const hkQuadFloat32& q) : m_real(q) {}

    static hkSimdFloat32 fromFloat(const hkReal& x)
    {
        hkSimdFloat32 r;
        r.setFromFloat(x);
        return r;
    }
    static hkSimdFloat32 fromInt32(const int& x)
    {
        hkSimdFloat32 r;
        r.setFromInt32(x);
        return r;
    }
    void setFromFloat(const hkReal& x)
    {
        hkQuadFloat32 s = _mm_load_ss(&x);
        m_real = _mm_shuffle_ps(s, s, 0);
    }
    void setFromInt32(const int& x)
    {
        hkQuadFloat32 s = _mm_cvtsi32_ss(_mm_setzero_ps(), x);
        m_real = _mm_shuffle_ps(s, s, 0);
    }
    // a / b with a refined reciprocal estimate
    hkSimdFloat32 operator/(const hkSimdFloat32& o) const { return _mm_mul_ps(m_real, hkMath::quadReciprocal(o.m_real)); }
    void setZero() { m_real = _mm_setzero_ps(); }
    void mul(const hkSimdFloat32& o) { m_real = _mm_mul_ps(m_real, o.m_real); }

    hkSimdFloat32 operator-(const hkSimdFloat32& o) const { return _mm_sub_ps(m_real, o.m_real); }

    void setFloor(const hkSimdFloat32& a) { m_real = hkMath::quadFloor(a.m_real); }
    void setMax(const hkSimdFloat32& a, const hkSimdFloat32& b) { m_real = _mm_max_ps(a.m_real, b.m_real); }

    hkVector4fComparison greaterZero() const
    {
        hkVector4fComparison c;
        c.m_mask = _mm_cmplt_ps(_mm_setzero_ps(), m_real);
        return c;
    }
    hkVector4fComparison greater(const hkSimdFloat32& o) const
    {
        hkVector4fComparison c;
        c.m_mask = _mm_cmpgt_ps(m_real, o.m_real);
        return c;
    }
    // Clamps a between minVal and maxVal; a NaN becomes maxVal.
    void setClamped(const hkSimdFloat32& a, const hkSimdFloat32& minVal, const hkSimdFloat32& maxVal)
    {
        const hkVector4fComparison maxValGtA = maxVal.greater(a);
        hkSimdFloat32 clamped;
        clamped.setSelect(maxValGtA, a, maxVal);
        setMax(minVal, clamped);
    }
    void zeroIfFalse(const hkVector4fComparison& c) { m_real = _mm_and_ps(m_real, c.m_mask); }
    void setSelect(const hkVector4fComparison& c, const hkSimdFloat32& t, const hkSimdFloat32& f)
    {
        m_real = _mm_or_ps(_mm_and_ps(c.m_mask, t.m_real), _mm_andnot_ps(c.m_mask, f.m_real));
    }

    void storeSaturateInt32(int* out) const { *out = _mm_cvtsi128_si32(_mm_cvttps_epi32(m_real)); }
    hkReal getReal() const { return _mm_cvtss_f32(m_real); }

    hkQuadFloat32 m_real;
};

class hkVector4f {
public:
    hkQuadFloat32 m_quad;
};

class hkQuaternionf {
public:
    hkVector4f m_vec;
};

class hkQsTransformf {
public:
    hkVector4f m_translation;
    hkQuaternionf m_rotation;
    hkVector4f m_scale;
};

template <class T>
class hkArray {
public:
    T* begin() const { return m_data; }
    T& operator[](int i) const { return m_data[i]; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkaCompression {
    static const hkUint8* computePackedNurbsOffsets(const hkUint8* base, const hkUint32* p, hkUint32 i, hkUint32 d);
};

// The base of animations: sampled at a time to local-space track values.
class hkaAnimation {
public:
    virtual ~hkaAnimation();
    virtual void firstVirtualTableFunction();
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    virtual void sampleTracks(hkReal time, hkQsTransformf* transformTracksOut, hkReal* floatTracksOut) const;
    virtual void samplePartialTracks(hkReal time, hkUint32 maxNumTransformTracks, hkQsTransformf* transformTracksOut, hkUint32 maxNumFloatTracks, hkReal* floatTracksOut) const;
    virtual void sampleIndividualTransformTracks(hkReal time, const short* tracks, hkUint32 numTracks, hkQsTransformf* transformOut) const;
    virtual void sampleIndividualFloatTracks(hkReal time, const short* tracks, hkUint32 numTracks, hkReal* out) const;
    virtual int getSizeInBytes() const;
    virtual int getNumOriginalFrames() const;

    // Converts a time to the frame before it and the fraction towards the next frame.
    __forceinline void getFrameAndDelta(hkReal time, hkUint32& frameOut, hkReal& deltaOut) const
    {
        const hkUint32 maxFrameIndex = getNumOriginalFrames() - 1;
        const hkSimdFloat32 timeS = hkSimdFloat32::fromFloat(time);
        const hkSimdFloat32 duration = hkSimdFloat32::fromFloat(m_duration);
        const hkSimdFloat32 fraction = timeS / duration;
        const hkSimdFloat32 maxFrame = hkSimdFloat32::fromInt32(maxFrameIndex);
        hkSimdFloat32 frameFloat = fraction;
        frameFloat.mul(maxFrame);
        // an animation without duration stays on frame 0
        frameFloat.zeroIfFalse(duration.greaterZero());
        hkSimdFloat32 frame;
        frame.setFloor(frameFloat);
        frame.storeSaturateInt32((int*)&frameOut);
        if (frameOut > maxFrameIndex - 1) {
            frameOut = maxFrameIndex - 1;
            deltaOut = 1.0f;
            return;
        }
        hkSimdFloat32 zero;
        zero.setZero();
        hkSimdFloat32 delta;
        delta.setClamped(frameFloat - frame, zero, hkSimdFloat32(DAT_143828480));
        deltaOut = delta.getReal();
    }

    int m_memSizeAndRefCount;
    int m_pad;
    int m_type;
    hkReal m_duration;
    int m_numberOfTransformTracks;
    int m_numberOfFloatTracks;
    void* m_extractedMotion;
    hkArray<void*> m_annotationTracks;
};

// An animation stored as blocks of quantized spline curves.
class hkaSplineCompressedAnimation : public hkaAnimation {
public:
    virtual void samplePartialTracks(hkReal time, hkUint32 maxNumTransformTracks, hkQsTransformf* transformTracksOut, hkUint32 maxNumFloatTracks, hkReal* floatTracksOut) const;

private:
    template <int N>
    void sampleTranslation(hkReal time, hkUint8 quantizedTime, hkUint8 mask, const hkUint8* __restrict& dataInOut, hkVector4f& out) const;
    template <int N>
    void sampleRotation(hkReal time, hkUint8 quantizedTime, hkUint8 mask, const hkUint8* __restrict& dataInOut, hkQuaternionf& out) const;
    template <int N>
    void sampleScale(hkReal time, hkUint8 quantizedTime, hkUint8 mask, const hkUint8* __restrict& dataInOut, hkVector4f& out) const;
    template <int N>
    void sampleFloat(hkReal time, hkUint8 quantizedTime, hkUint8 mask, const hkUint8* __restrict& dataInOut, hkReal& out) const;

    // Finds the block holding a frame, the time inside it and that time in quantized steps.
    void getBlockAndTime(hkUint32 frame, hkReal delta, int& blockOut, hkReal& blockTimeOut, hkUint8& quantizedTimeOut) const
    {
        blockOut = frame / (m_maxFramesPerBlock - 1);
        blockOut = hkMath::max2(blockOut, 0);
        blockOut = hkMath::min2(blockOut, m_numBlocks - 1);
        const hkUint32 firstFrameOfBlock = blockOut * (m_maxFramesPerBlock - 1);
        const hkReal realFrame = hkReal(frame - firstFrameOfBlock) + delta;
        blockTimeOut = realFrame * m_frameDuration;
        quantizedTimeOut = hkUint8((blockTimeOut * m_blockInverseDuration) * (m_maxFramesPerBlock - 1));
    }

public:
    int m_numFrames;
    int m_numBlocks;
    int m_maxFramesPerBlock;
    int m_maskAndQuantizationSize;
    hkReal m_blockDuration;
    hkReal m_blockInverseDuration;
    hkReal m_frameDuration;
    hkArray<hkUint32> m_blockOffsets;
    hkArray<hkUint32> m_floatBlockOffsets;
    hkArray<hkUint32> m_transformOffsets;
    hkArray<hkUint32> m_floatOffsets;
    hkArray<hkUint8> m_data;
    int m_endian;
};

// src: PC_PDB_2019 0x141ec4150
// Samples the first transform and float tracks at a time: finds the block of the frame, then
// decodes each track's translation, rotation and scale as its mask byte describes.
void hkaSplineCompressedAnimation::samplePartialTracks(hkReal time, hkUint32 maxNumTransformTracks, hkQsTransformf* transformTracksOut, hkUint32 maxNumFloatTracks, hkReal* floatTracksOut) const
{
    hkMonitorStream& stream = hkMonitorStream::getInstance();
    if (stream.memoryAvailable()) {
        hkMonitorStream::TimerCommand* h = static_cast<hkMonitorStream::TimerCommand*>(stream.getEnd());
        h->m_commandAndMonitor = "TtSampleSpline";
        h->setTime();
        stream.setEnd(h + 1);
    }

    hkUint32 frame;
    hkReal delta;
    getFrameAndDelta(time, frame, delta);

    int block;
    hkReal blockTime;
    hkUint8 quantizedTime;
    getBlockAndTime(frame, delta, block, blockTime, quantizedTime);

    const hkUint8* blockData = hkaCompression::computePackedNurbsOffsets(m_data.begin(), m_blockOffsets.begin(), block, m_maskAndQuantizationSize);
    const hkUint8* transformData = blockData;
    const hkUint8* mask = hkaCompression::computePackedNurbsOffsets(m_data.begin(), m_blockOffsets.begin(), block, 0x80000000);

    if (blockData && mask) {
        for (hkUint32 i = 0; i < maxNumTransformTracks; ++i) {
            const hkUint32 quantization = *mask++;
            const int rotationType = (quantization >> 2) & 0xf;
            const int scaleType = quantization >> 6;
            const int translationType = quantization & 3;

            switch (translationType) {
            case 0:
                sampleTranslation<0>(blockTime, quantizedTime, *mask, transformData, transformTracksOut[i].m_translation);
                mask++;
                break;
            case 1:
                sampleTranslation<1>(blockTime, quantizedTime, *mask, transformData, transformTracksOut[i].m_translation);
                mask++;
                break;
            }

            switch (rotationType) {
            case 0:
                sampleRotation<0>(blockTime, quantizedTime, *mask, transformData, transformTracksOut[i].m_rotation);
                mask++;
                break;
            case 1:
                sampleRotation<1>(blockTime, quantizedTime, *mask, transformData, transformTracksOut[i].m_rotation);
                mask++;
                break;
            case 2:
                sampleRotation<2>(blockTime, quantizedTime, *mask, transformData, transformTracksOut[i].m_rotation);
                mask++;
                break;
            case 3:
                sampleRotation<3>(blockTime, quantizedTime, *mask, transformData, transformTracksOut[i].m_rotation);
                mask++;
                break;
            case 4:
                sampleRotation<4>(blockTime, quantizedTime, *mask, transformData, transformTracksOut[i].m_rotation);
                mask++;
                break;
            case 5:
                sampleRotation<5>(blockTime, quantizedTime, *mask, transformData, transformTracksOut[i].m_rotation);
                mask++;
                break;
            }

            switch (scaleType) {
            case 0:
                sampleScale<0>(blockTime, quantizedTime, *mask, transformData, transformTracksOut[i].m_scale);
                mask++;
                break;
            case 1:
                sampleScale<1>(blockTime, quantizedTime, *mask, transformData, transformTracksOut[i].m_scale);
                mask++;
                break;
            }
        }

        const hkUlong blockOffset = m_blockOffsets[block];
        const hkUint8* __restrict& floatData = transformData;
        floatData = m_data.begin() + m_floatBlockOffsets[block] + blockOffset;
        const hkUint8* floatMask = m_data.begin() + 4 * m_numberOfTransformTracks + blockOffset;

        for (hkUint32 i = 0; i < maxNumFloatTracks; ++i) {
            const hkUint8 quantization = *floatMask++;
            const int floatType = (quantization >> 1) & 3;
            const hkUint8 floatBits = quantization & 0xf9;

            switch (floatType) {
            case 0:
                sampleFloat<0>(blockTime, quantizedTime, floatBits, floatData, floatTracksOut[i]);
                break;
            case 1:
                sampleFloat<1>(blockTime, quantizedTime, floatBits, floatData, floatTracksOut[i]);
                break;
            }
        }
    }

    if (stream.memoryAvailable()) {
        hkMonitorStream::TimerCommand* h = static_cast<hkMonitorStream::TimerCommand*>(stream.getEnd());
        h->m_commandAndMonitor = "Et";
        h->setTime();
        stream.setEnd(h + 1);
    }
}
}   // namespace f4m_141ec4150

// @f4 0x141ec4c10
// hkaSplineCompressedAnimation::sampleIndividualFloatTracks   hkasplinecompressedanimation.cpp:457
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
namespace f4m_141ec4c20 {
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define g_vectorfConstants g_vectorfConstants_f

extern const __m128 two23_f;
class hkaAnnotationTrack;
class hkaAnimation : public hkReferencedObject {
public:
  virtual void sampleTracks(float, hkQsTransformf *, float *) const = 0;
  virtual void samplePartialTracks(float, unsigned, hkQsTransformf *, unsigned,
                                   float *) const;
  virtual void sampleIndividualTransformTracks(float, const short *, unsigned,
                                               hkQsTransformf *) const = 0;
  virtual void sampleIndividualFloatTracks(float, const short *, unsigned,
                                           float *) const = 0;
  virtual int getSizeInBytes() const = 0;
  virtual int getNumOriginalFrames() const = 0;
  void getFrameAndDelta(float time, unsigned &frame, float &delta) const;
  int m_type;
  float m_duration;
  int m_numberOfTransformTracks, m_numberOfFloatTracks;
  const class hkaAnimatedReferenceFrame *m_extractedMotion;
  hkArray<hkaAnnotationTrack> m_annotationTracks;
};
__forceinline void hkaAnimation::getFrameAndDelta(float time, unsigned &frame,
                                                  float &delta) const {
  unsigned maxFrameIndex = getNumOriginalFrames() - 1;
  hkSimdFloat32 sampleTime, duration, frameFloat;
  sampleTime.setFromFloat(time);
  duration.load<1>(&m_duration);
  frameFloat.setFromInt32(static_cast<int>(maxFrameIndex));
  frameFloat.mul(sampleTime / duration);
  frameFloat.zeroIfFalse(duration.greaterZero());
  hkSimdFloat32 floorFrame;
  const __m128 &input = frameFloat.m_real;
  const __m128 &wholeLimit = two23_f;
  __m128 magnitude = _mm_castsi128_ps(
      _mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(input), 1), 1));
  __m128 nearest = _mm_sub_ps(
      _mm_add_ps(_mm_add_ps(_mm_sub_ps(input, wholeLimit), wholeLimit),
                 wholeLimit),
      wholeLimit);
  __m128 correction =
      _mm_cvtepi32_ps(_mm_castps_si128(_mm_cmplt_ps(input, nearest)));
  __m128 integral = _mm_cmpgt_ps(magnitude, wholeLimit);
  floorFrame.m_real =
      _mm_or_ps(_mm_and_ps(input, integral),
                _mm_andnot_ps(integral, _mm_add_ps(nearest, correction)));
  int wholeFrame;
  floorFrame.storeSaturateInt32(&wholeFrame);
  frame = static_cast<unsigned>(wholeFrame);
  if (frame > maxFrameIndex - 1) {
    frame = maxFrameIndex - 1;
    delta = 1.0f;
  } else {
    hkSimdFloat32 value = frameFloat - floorFrame;
    value.setClampedZeroOne(value);
    delta = value.getReal();
  }
}

class hkaSplineCompressedAnimation : public hkaAnimation {
public:
  int m_numFrames, m_numBlocks, m_maxFramesPerBlock, m_maskAndQuantizationSize;
  float m_blockDuration, m_blockInverseDuration, m_frameDuration;
  hkArray<unsigned> m_blockOffsets, m_floatBlockOffsets, m_transformOffsets,
      m_floatOffsets;
  hkArray<unsigned char> m_data;
  int m_endian;
  void sampleIndividualFloatTracks(float, const short *, unsigned,
                                   float *) const;
};
extern unsigned char const *hkaCompression_computePackedNurbsOffsets(unsigned char const *base,
                                          unsigned int const *m_blockOffsets,
                                          unsigned int block,
                                          unsigned int maskAndQuantizationSize);
extern void hkaSplineCompressedAnimation_sampleFloat(hkaSplineCompressedAnimation const *self, float time,
                          unsigned char quantizedTime, unsigned char mask,
                          unsigned char const *__restrict &dataInOut,
                          float &out);
extern void hkaSplineCompressedAnimation_sampleFloat_2(hkaSplineCompressedAnimation const *self, float time,
                          unsigned char quantizedTime, unsigned char mask,
                          unsigned char const *__restrict &dataInOut,
                          float &out);

// src: PC_PDB_2019 0x141ec4c20
void hkaSplineCompressedAnimation::sampleIndividualFloatTracks(
    float time, const short *tracks, unsigned numTracks,
    float *floatTracksOut) const {
  unsigned frame;
  float delta;
  getFrameAndDelta(time, frame, delta);
  int block = frame / (m_maxFramesPerBlock - 1);
  block = hkMath::max2(block, 0);
  block = hkMath::min2(block, m_numBlocks - 1);
  float blockTime = (float(frame - block * (m_maxFramesPerBlock - 1)) + delta) *
                    m_frameDuration;
  unsigned char quantizedTime = static_cast<unsigned char>(
      (blockTime * m_blockInverseDuration) * (m_maxFramesPerBlock - 1));
  for (unsigned i = 0; i < numTracks; ++i) {
    short track = tracks[i];
    if (track < 0 || track >= m_numberOfFloatTracks) {
      floatTracksOut[i] = 0;
      continue;
    }
    const unsigned char *data =
        hkaCompression_computePackedNurbsOffsets(m_data.begin(), m_blockOffsets.begin(), block,
                      m_floatOffsets[block * m_numberOfFloatTracks + track]);
    const unsigned char packed =
        *hkaCompression_computePackedNurbsOffsets(m_data.begin(), m_blockOffsets.begin(), block,
                       4 * m_numberOfTransformTracks + track);
    unsigned char mask = packed & 0xf9;
    int quantization = (packed >> 1) & 3;
    switch (quantization) {
    case 0:
      hkaSplineCompressedAnimation_sampleFloat_2(this, blockTime, quantizedTime, mask, data,
                    floatTracksOut[i]);
      break;
    case 1:
      hkaSplineCompressedAnimation_sampleFloat(this, blockTime, quantizedTime, mask, data,
                    floatTracksOut[i]);
      break;
    }
  }
}
}   // namespace f4m_141ec4c20
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x141ec4ea0
// hkaSplineCompressedAnimation::getNumOriginalFrames   hkasplinecompressedanimation.cpp:166
namespace f4m_141ec4eb0 {
// src: PC_PDB_2019 0x141ec4eb0
class hkaSplineCompressedAnimation {
public:
    virtual int getNumOriginalFrames() const;
};

int hkaSplineCompressedAnimation::getNumOriginalFrames() const
{
    return *reinterpret_cast<const int*>(reinterpret_cast<const char*>(this) + 0x38);
}
}   // namespace f4m_141ec4eb0

// @f4 0x141ec4eb0
// hkaSplineCompressedAnimation::getNumDataChunks   hkasplinecompressedanimation.cpp:179
namespace f4m_141ec4ec0 {
// src: RTTI, NiColorInterpolator, virtual function slot 63.
int hkaSplineCompressedAnimation_getNumDataChunks()
{
    return 3;
}
}   // namespace f4m_141ec4ec0

// @f4 0x141ec4ec0
// hkaSplineCompressedAnimation::getDataChunks   hkasplinecompressedanimation.cpp:186
#pragma push_macro("HK_NEXT_MULTIPLE_OF")
namespace f4m_141ec4ed0 {
// Havok 2014.1 hkBaseDefs.h
#define HK_NEXT_MULTIPLE_OF(ALIGNMENT, VALUE)  ( ((VALUE) + ((ALIGNMENT)-1)) & (~((ALIGNMENT)+(VALUE)*0-1)) )

class hkaAnimatedReferenceFrame;
class hkaAnnotationTrack;

// Havok 2014.1 hkaAnimation.h
class hkaAnimation : public hkReferencedObject
{
public:
	enum AnimationType {};

	struct DataChunk
	{
		inline void setRaw(const hkUint8* data, hkUint32 size)
		{
			m_data = data;
			m_size = size;
		}

		template <class T>
		inline void setObject(const T* x)
		{
			setRaw((const hkUint8*)x, sizeof(T));
		}

		const hkUint8* m_data;
		hkUint32 m_size;
	};

	virtual void getDataChunks(hkUint32 frame, hkReal delta, DataChunk* dataChunks, int m_numDataChunks) const;

protected:
	hkEnum<hkaAnimation::AnimationType, hkInt32> m_type;

public:
	hkReal m_duration;
	int m_numberOfTransformTracks;
	int m_numberOfFloatTracks;

protected:
	hkRefPtr<const hkaAnimatedReferenceFrame> m_extractedMotion;

public:
	hkArray<hkaAnnotationTrack> m_annotationTracks;
};

// Havok 2014.1 hkaSplineCompressedAnimation.h
class hkaSplineCompressedAnimation : public hkaAnimation
{
public:
	virtual void getDataChunks(hkUint32 frame, hkReal delta, DataChunk* dataChunks, int m_numDataChunks) const;

private:
	__forceinline void getBlockAndTime(hkUint32 frame, hkReal delta, int& blockOut, hkReal& blockTimeOut, hkUint8& quantizedTimeOut) const;

	int m_numFrames;
	int m_numBlocks;
	int m_maxFramesPerBlock;
	int m_maskAndQuantizationSize;
	hkReal m_blockDuration;
	hkReal m_blockInverseDuration;
	hkReal m_frameDuration;
	hkArray<hkUint32> m_blockOffsets;
	hkArray<hkUint32> m_floatBlockOffsets;
	hkArray<hkUint32> m_transformOffsets;
	hkArray<hkUint32> m_floatOffsets;
	hkArray<hkUint8> m_data;
	int m_endian;
};

// Havok 2014.1 hkaSplineCompressedAnimation.inl
__forceinline void hkaSplineCompressedAnimation::getBlockAndTime(hkUint32 frame, hkReal delta, int& blockOut, hkReal& blockTimeOut, hkUint8& quantizedTimeOut) const
{
	blockOut = frame / (m_maxFramesPerBlock - 1);
	blockOut = hkMath::max2(blockOut, 0);
	blockOut = hkMath::min2(blockOut, m_numBlocks - 1);
	const hkUint32 firstFrameOfBlock = blockOut * (m_maxFramesPerBlock - 1);
	const hkReal realFrame = hkReal(frame - firstFrameOfBlock) + delta;
	blockTimeOut = realFrame * m_frameDuration;
	quantizedTimeOut = static_cast<hkUint8>((blockTimeOut * m_blockInverseDuration) * (m_maxFramesPerBlock - 1));
}

// src: PC_PDB_2019 0x141ec4ed0
void hkaSplineCompressedAnimation::getDataChunks(hkUint32 frame, hkReal delta, DataChunk* dataChunks, int m_numDataChunks) const
{
	dataChunks[0].setObject(this);

	int block;
	hkReal blockTime;
	hkUint8 quantizedTime;
	getBlockAndTime(frame, delta, block, blockTime, quantizedTime);

	const hkUint32 end = (block == m_numBlocks - 1) ? m_data.getSize() : m_blockOffsets[block + 1];
	hkUint32 size = end - m_blockOffsets[block];
	size = HK_NEXT_MULTIPLE_OF(16, size);
	dataChunks[1].setRaw(m_data.begin() + m_blockOffsets[block], size);

	dataChunks[2].setObject(&m_floatBlockOffsets[block]);
}
}   // namespace f4m_141ec4ed0
#pragma pop_macro("HK_NEXT_MULTIPLE_OF")

// @f4 0x141ec4f50
// hkaSplineCompressedAnimation::getMaxSizeOfCombinedDataChunks   hkasplinecompressedanimation.cpp:216
namespace f4m_141ec4f60 {
// src: PC_PDB_2019 0x141ec4f60
// Largest combined data chunk: walk the per-block offsets backwards from the end of
// the data block, keep the widest span, then round up to 16 and add the chunk header.

template <typename T, typename ALLOC = void>
struct hkArray
{
	T* m_data;              // 0x00
	int m_size;             // 0x08
	int m_capacityAndFlags; // 0x0c

	T& operator[](int i) { return m_data[i]; }
	const T& operator[](int i) const { return m_data[i]; }
};

class hkaSplineCompressedAnimation
{
public:
	virtual int getMaxSizeOfCombinedDataChunks() const;

	char m_pad0[0x30];                                  // 0x008
	int m_numFrames;                                    // 0x038
	int m_numBlocks;                                    // 0x03c
	int m_maxFramesPerBlock;                            // 0x040
	int m_maskAndQuantizationSize;                      // 0x044
	float m_blockDuration;                              // 0x048
	float m_blockInverseDuration;                       // 0x04c
	float m_frameDuration;                              // 0x050
	char m_pad1[4];                                     // 0x054
	hkArray<unsigned int> m_blockOffsets;               // 0x058
	hkArray<unsigned int> m_floatBlockOffsets;          // 0x068
	hkArray<unsigned int> m_transformOffsets;           // 0x078
	hkArray<unsigned int> m_floatOffsets;               // 0x088
	hkArray<unsigned char> m_data;                      // 0x098
	int m_endian;                                       // 0x0a8
};

int hkaSplineCompressedAnimation::getMaxSizeOfCombinedDataChunks() const
{
	int iMaxSize = 0;
	int iEndOffset = m_data.m_size;
	for (int i = m_blockOffsets.m_size - 1; i >= 0; --i)
	{
		iEndOffset -= (int)m_blockOffsets[i];
		iMaxSize = iMaxSize > iEndOffset ? iMaxSize : iEndOffset;
		iEndOffset = (int)m_blockOffsets[i];
	}
	return (int)(((unsigned __int64)(iMaxSize + 0xf) & ~(unsigned __int64)0xf) + 0xc0);
}
}   // namespace f4m_141ec4f60

// @f4 0x141ec4fa0
// hkaSplineCompressedAnimation::samplePartialWithDataChunks   hkasplinecompressedanimation.cpp:1110
namespace f4m_141ec4fb0 {
extern unsigned long hkMonitorStream_m_instance;
extern const char DAT_142c630d0[];
class hkMonitorStream {
  struct TimerCommand {
    const char *m_command;
    unsigned m_time0, m_time1;
  };
  char *m_start, *m_end, *m_capacity, *m_capacityMinus16;

public:
  static hkMonitorStream &getInstance() {
    return *static_cast<hkMonitorStream *>(TlsGetValue(hkMonitorStream_m_instance));
  }
  void timer(const char *label) {
    if (m_end < m_capacityMinus16) {
      TimerCommand *command = reinterpret_cast<TimerCommand *>(m_end);
      command->m_command = label;
      command->m_time0 = static_cast<unsigned>(__rdtsc());
      m_end = reinterpret_cast<char *>(command + 1);
    }
  }
};

class hkaAnimation : public hkReferencedObject {
public:
  struct DataChunk {
    const unsigned char *m_data;
    unsigned m_size;
  };
  int m_type;
  float m_duration;
  int m_numberOfTransformTracks, m_numberOfFloatTracks;
  const class hkaAnimatedReferenceFrame *m_extractedMotion;
  hkArray<class hkaAnnotationTrack> m_annotationTracks;
};

class hkaSplineCompressedAnimation : public hkaAnimation {
public:
  int m_numFrames, m_numBlocks, m_maxFramesPerBlock, m_maskAndQuantizationSize;
  float m_blockDuration, m_blockInverseDuration, m_frameDuration;
  static void samplePartialWithDataChunks(unsigned, float, unsigned,
                                          hkQsTransformf *, unsigned, float *,
                                          const DataChunk *, int);

private:
  template <int Quantization>
  void sampleTranslation(float, unsigned char, unsigned char,
                         const unsigned char *__restrict &, hkVector4f &) const;
  template <int Quantization>
  void sampleRotation(float, unsigned char, unsigned char,
                      const unsigned char *__restrict &, hkQuaternionf &) const;
  template <int Quantization>
  void sampleScale(float, unsigned char, unsigned char,
                   const unsigned char *__restrict &, hkVector4f &) const;
  template <int Quantization>
  void sampleFloat(float, unsigned char, unsigned char,
                   const unsigned char *__restrict &, float &) const;
  __forceinline void sampleTransforms(float time, unsigned char quantizedTime,
                                      unsigned maxNumTransformTracks,
                                      hkQsTransformf *transformTracksOut,
                                      const unsigned char *masks) const {
    const unsigned char *__restrict data = masks + m_maskAndQuantizationSize;
    for (unsigned track = 0; track < maxNumTransformTracks;
         ++track, masks += 4) {
      unsigned char packed = masks[0];
      int rotation = (packed >> 2) & 15;
      int scale = packed >> 6;
      int translation = packed & 3;
      switch (translation) {
      case 0:
        sampleTranslation<0>(time, quantizedTime, masks[1], data,
                             transformTracksOut[track].m_translation);
        break;
      case 1:
        sampleTranslation<1>(time, quantizedTime, masks[1], data,
                             transformTracksOut[track].m_translation);
        break;
      }
      switch (rotation) {
      case 0:
        sampleRotation<0>(time, quantizedTime, masks[2], data,
                          transformTracksOut[track].m_rotation);
        break;
      case 1:
        sampleRotation<1>(time, quantizedTime, masks[2], data,
                          transformTracksOut[track].m_rotation);
        break;
      case 2:
        sampleRotation<2>(time, quantizedTime, masks[2], data,
                          transformTracksOut[track].m_rotation);
        break;
      case 3:
        sampleRotation<3>(time, quantizedTime, masks[2], data,
                          transformTracksOut[track].m_rotation);
        break;
      case 4:
        sampleRotation<4>(time, quantizedTime, masks[2], data,
                          transformTracksOut[track].m_rotation);
        break;
      case 5:
        sampleRotation<5>(time, quantizedTime, masks[2], data,
                          transformTracksOut[track].m_rotation);
        break;
      }
      switch (scale) {
      case 0:
        sampleScale<0>(time, quantizedTime, masks[3], data,
                       transformTracksOut[track].m_scale);
        break;
      case 1:
        sampleScale<1>(time, quantizedTime, masks[3], data,
                       transformTracksOut[track].m_scale);
        break;
      }
    }
  }
  __forceinline void
  sampleFloats(float time, unsigned char quantizedTime,
               unsigned maxNumFloatTracks, float *floatTracksOut,
               const unsigned char *masks,
               const unsigned char *__restrict floatData) const {
    for (unsigned track = 0; track < maxNumFloatTracks; ++track) {
      unsigned char flags = *masks++;
      unsigned quantization = (flags >> 1) & 3;
      unsigned char mask = flags & 0xf9;
      switch (quantization) {
      case 0:
        sampleFloat<0>(time, quantizedTime, mask, floatData,
                       floatTracksOut[track]);
        break;
      case 1:
        sampleFloat<1>(time, quantizedTime, mask, floatData,
                       floatTracksOut[track]);
        break;
      }
    }
  }
};

// src: PC_PDB_2019 0x141ec4fb0
void hkaSplineCompressedAnimation::samplePartialWithDataChunks(
    unsigned frameIndex, float frameDelta, unsigned maxNumTransformTracks,
    hkQsTransformf *transformTracksOut, unsigned maxNumFloatTracks,
    float *floatTracksOut, const DataChunk *dataChunks, int numDataChunks) {
  hkMonitorStream &stream = hkMonitorStream::getInstance();
  stream.timer("TtSampleSplineChunk");
  const hkaSplineCompressedAnimation *anim =
      reinterpret_cast<const hkaSplineCompressedAnimation *>(
          dataChunks[0].m_data);
  const unsigned char *masks = dataChunks[1].m_data;
  int block = static_cast<int>(frameIndex / (anim->m_maxFramesPerBlock - 1));
  block = hkMath::max2(block, 0);
  block = hkMath::min2(block, anim->m_numBlocks - 1);
  float time = (static_cast<float>(frameIndex -
                                   block * (anim->m_maxFramesPerBlock - 1)) +
                frameDelta) *
               anim->m_frameDuration;
  unsigned char quantizedTime = static_cast<unsigned char>(
      time * anim->m_blockInverseDuration * (anim->m_maxFramesPerBlock - 1));
  anim->sampleTransforms(time, quantizedTime, maxNumTransformTracks,
                         transformTracksOut, masks);
  const unsigned char *__restrict floatData =
      dataChunks[1].m_data +
      *reinterpret_cast<const unsigned *>(dataChunks[2].m_data);
  masks = dataChunks[1].m_data + anim->m_numberOfTransformTracks * 4;
  anim->sampleFloats(time, quantizedTime, maxNumFloatTracks, floatTracksOut,
                     masks, floatData);
  stream.timer(DAT_142c630d0);
}
}   // namespace f4m_141ec4fb0

// @f4 0x141ec5440
// hkaSplineCompressedAnimation::getSizeInBytes   hkasplinecompressedanimation.cpp:172
namespace f4m_141ec5450 {
int64_t hkaSplineCompressedAnimation_getSizeInBytes(int64_t argument1)
{
  return (uint64_t)*(uint32_t *)(argument1 + 0xa0) +
         (uint64_t)
         (uint32_t)(*(int *)(argument1 + 0x90) + *(int *)(argument1 + 0x80) + *(int *)(argument1 + 0x60)) * 4
         + 0xb0;
}
}   // namespace f4m_141ec5450

// @f4 0x141ec55e0
// hkaSplineCompressedAnimation::readKnots   hkasplinecompressedanimation.cpp:616
namespace f4m_141ec55f0 {
class hkaSplineCompressedAnimation
{
private:
	static inline hkUint8 read8(const hkUint8* __restrict & dataInOut)
	{
		hkUint8 v = *dataInOut;
		dataInOut += 1;
		return v;
	}

	static inline hkUint16 read16(const hkUint8* __restrict & dataInOut)
	{
		hkUint16 v = *reinterpret_cast<const hkUint16*>(dataInOut);
		dataInOut += 2;
		return v;
	}

	// Binary search for the knot span containing u in the quantized knot vector U[0..n+p+1].
	static inline int findSpan(int n, int p, hkUint8 u, const hkUint8* U)
	{
		if (u >= U[n + 1]) return n;
		if (u <= U[0]) return p;

		int low = p;
		int high = n + 1;
		int mid = (low + high) / 2;
		while (u < U[mid] || u >= U[mid + 1])
		{
			if (u < U[mid]) high = mid;
			else low = mid;
			mid = (low + high) / 2;
		}
		return mid;
	}

	static int readKnots(const hkUint8* __restrict & dataInOut, int* __restrict _n, int* __restrict _p, hkUint8 quantizedTime, hkReal frameDuration, hkReal* __restrict U);
};

// src: PC_PDB_2019 0x141ec55f0
int hkaSplineCompressedAnimation::readKnots(const hkUint8* __restrict & dataInOut, int* __restrict _n, int* __restrict _p, hkUint8 quantizedTime, hkReal frameDuration, hkReal* __restrict U)
{
	int n = read16(dataInOut);
	int p = read8(dataInOut);
	int m = n + p + 1;

	int span = findSpan(n, p, quantizedTime, dataInOut);

	hkSimdFloat32 d;
	d.setFromFloat(frameDuration);

	int i = 0;
	for (; i < 2 * p - 3; i += 4)
	{
		hkIntVector v;
		v.loadNotAligned<1>(reinterpret_cast<const hkUint32*>(&dataInOut[span - p + 1 + i]));
		v.setSplit8To32(v);
		hkVector4f vf;
		v.convertS32ToF32(vf);
		vf.mul(d);
		vf.store<4>(&U[i]);
	}
	for (; i < 2 * p; ++i)
	{
		hkSimdFloat32 f;
		f.setFromUint8(dataInOut[span - p + 1 + i]);
		f.mul(d);
		f.store<1>(&U[i]);
	}

	*_p = p;
	*_n = n;
	dataInOut += m + 1;
	return span;
}
}   // namespace f4m_141ec55f0

// @f4 0x141ec5920
// hkaSplineCompressedAnimation::evaluateSimple1   hkasplinecompressedanimation.cpp:920
#pragma push_macro("hkSse_floatTwo")
namespace f4m_141ec5930 {
#define hkSse_floatTwo hkMath_hkSse_floatTwo
// The shared reciprocal helper reads the float-two vector at this address.
class hkaSplineCompressedAnimation {static void evaluateSimple1(float,int,float const*,hkVector4f const*,hkVector4f&);};
// src: PC_PDB_2019 0x141ec5930
void hkaSplineCompressedAnimation::evaluateSimple1(float uR,int,float const* U,hkVector4f const* P,hkVector4f& out){hkVector4f knots;knots.load<2,HK_IO_NATIVE_ALIGNED>(U);hkSimdFloat32 u=hkSimdFloat32::fromFloat(uR);hkSimdFloat32 left=u-knots.getComponent<0>();hkSimdFloat32 right=knots.getComponent<1>()-u;hkSimdFloat32 width=right+left;hkSimdFloat32 alpha;alpha.setDiv(left,width);out.setInterpolate(P[0],P[1],alpha);}
}   // namespace f4m_141ec5930
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x141ec6240
// hkaSplineCompressedAnimation::readNURBSCurve<0>   hkasplinecompressedanimation.cpp:719
namespace f4m_141ec6250 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_f

class hkaSplineCompressedAnimation {
  static int readKnots(const hkUint8 *__restrict &, int *__restrict, int *__restrict, hkUint8,
                       float, float *__restrict);
  static void evaluateSimple1(float, int, const float *__restrict, const hkVector4f *__restrict,
                              hkVector4f &);
  static void evaluateSimple2(float, int, const float *__restrict, const hkVector4f *__restrict,
                              hkVector4f &);
  static void evaluateSimple3(float, int, const float *__restrict, const hkVector4f *__restrict,
                              hkVector4f &);
  template <int Q>
  void readNURBSCurve(const hkUint8 *__restrict &, hkUint8, float, float, hkUint8,
                      const hkVector4f &, hkVector4f &) const;
};

static inline float readFloat(const hkUint8 *__restrict &data) {
  const float *__restrict &stream = reinterpret_cast<const float *__restrict &>(data);
  return *stream++;
}

template <>
// src: PC_PDB_2019 0x141ec6250
void hkaSplineCompressedAnimation::readNURBSCurve<0>(const hkUint8 *__restrict &dataInOut,
                                                     hkUint8 quantizedTime, float frameDuration,
                                                     float u, hkUint8 mask, const hkVector4f &I,
                                                     hkVector4f &out) const {
  int p, n, span = 0;
  __declspec(align(16)) float U[6];

  // Once the knot count is saved, the aligned word holds one packed control point.
  union __declspec(align(16)) CurveScratch {
    int knotCount;
    hkUint8 packed[4];
  } scratch;
  {
    int degree = 0;
    scratch.knotCount = 0;
    if (mask & 0xf0) {
      span = readKnots(dataInOut, &scratch.knotCount, &degree, quantizedTime, frameDuration, U);
      p = degree;
      n = scratch.knotCount;
    } else {
      n = p = 0;
    }
  }

  dataInOut = reinterpret_cast<const hkUint8 *>((hkUlong(dataInOut) + 3) & ~hkUlong(3));
  hkVector4fComparison statMask, identityMask;
  hkVector4f minp_v, maxp_v, stat_v;
  {
    hkVector4f stat;
    stat.setZero();
    hkVector4f minp;
    minp.setAll(0.f);
    __declspec(align(16)) float maxp[4] = {0.f, 0.f, 0.f, 0.f};
    for (int axis = 0; axis < 3; ++axis) {
      if (mask & (1 << axis))
        stat(axis) = readFloat(dataInOut);
      else if (mask & (16 << axis)) {
        minp(axis) = readFloat(dataInOut);
        maxp[axis] = readFloat(dataInOut);
      }
    }
    stat_v.load<4>(&stat(0));
    statMask.set(hkVector4ComparisonMask::Mask(mask & 15));
    identityMask.set(hkVector4ComparisonMask::Mask((~mask & (~mask >> 4)) & 15));
    if (!(mask & 0xf0)) {
      out.setSelect(statMask, stat_v, out);
      hkVector4f fixed = out;
      out.setSelect(identityMask, I, fixed);
      return;
    }
    minp_v.load<4>(&minp(0));
    maxp_v.load<4>(maxp);
  }

  dataInOut = reinterpret_cast<const hkUint8 *>((hkUlong(dataInOut) + 1) & ~hkUlong(1));
  int dyncomponents;
  {
    const int numDynamicArr[] = {0, 1, 1, 2, 1, 2, 2, 3};
    dyncomponents = numDynamicArr[(mask >> 4) & 7];
  }
  {
    const hkUint8 *control = dataInOut + (span - p) * dyncomponents;
    hkVector4f P[4];
    scratch.packed[0] = scratch.packed[1] = scratch.packed[2] = scratch.packed[3] = 0;
    for (unsigned i = 0; int(i) <= p; ++i) {
      for (int axis = 0; axis < 3; ++axis)
        if (mask & (16 << axis))
          scratch.packed[axis] = *control++;
      hkVector4f values;
      hkIntVector channels;
      channels.load<1>(reinterpret_cast<const hkUint32 *>(scratch.packed));
      channels.setSplit8To32(channels);
      channels.convertS32ToF32(values);
      values.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_255>());
      hkVector4f range;
      range.setSub(maxp_v, minp_v);
      values.setAddMul(minp_v, range, values);
      values.setSelect(statMask, stat_v, values);
      P[i].setSelect(identityMask, I, values);
    }

    switch (p) {
    case 1:
      evaluateSimple1(u, 1, U, P, out);
      break;
    case 2:
      evaluateSimple2(u, 2, U, P, out);
      break;
    case 3:
      evaluateSimple3(u, 3, U, P, out);
      break;
    }
    dataInOut += (n + 1) * dyncomponents;
  }
}
}   // namespace f4m_141ec6250

// @f4 0x141ec6610
// hkaSplineCompressedAnimation::readNURBSQuaternion<1>   hkasplinecompressedanimation.cpp:671
namespace f4m_141ec6620 {
class hkaSignedQuaternion {
public:
    static void unpackSignedQuaternion40(const hkUint8* __restrict in, hkQuaternionf* __restrict out);
};

class hkaSplineCompressedAnimation {
private:
    static int readKnots(const hkUint8* __restrict& dataInOut, int* __restrict nOut, int* __restrict pOut, hkUint8 mask, float u, float* __restrict U);
    template <int N>
    void readPackedQuaternions(const hkUint8* __restrict& dataInOut, int n, int p, int span, hkQuaternionf* __restrict P) const;
    static void evaluateSimple1(float u, int p, const float* __restrict U, const hkVector4f* __restrict P, hkVector4f& out);
    static void evaluateSimple2(float u, int p, const float* __restrict U, const hkVector4f* __restrict P, hkVector4f& out);
    static void evaluateSimple3(float u, int p, const float* __restrict U, const hkVector4f* __restrict P, hkVector4f& out);

public:
    void hkaSplineCompressedAnimation_readNURBSQuaternion(const hkUint8* __restrict& dataInOut, hkUint8 mask, float u, float u2, hkUint8 flags, hkQuaternionf& out) const;
};

void hkaSplineCompressedAnimation::hkaSplineCompressedAnimation_readNURBSQuaternion(const hkUint8* __restrict& dataInOut, hkUint8 mask, float u, float u2, hkUint8 flags, hkQuaternionf& out) const {
    if (flags & 0xf0) {
        int n;
        int p;
        __declspec(align(16)) float U[6];
        hkQuaternionf P[4];
        int span = readKnots(dataInOut, &n, &p, mask, u, U);
        int deg = p;
        readPackedQuaternions<1>(dataInOut, n, deg, span, P);
        switch (deg) {
        case 1:
            evaluateSimple1(u2, 1, U, reinterpret_cast<const hkVector4f*>(P), out.m_vec);
            break;
        case 2:
            evaluateSimple2(u2, 2, U, reinterpret_cast<const hkVector4f*>(P), out.m_vec);
            break;
        case 3:
            evaluateSimple3(u2, 3, U, reinterpret_cast<const hkVector4f*>(P), out.m_vec);
            break;
        }
    } else if (flags & 0x0f) {
        hkaSignedQuaternion::unpackSignedQuaternion40(dataInOut, &out);
        dataInOut += 5;
    } else {
        out.setIdentity();
    }
}
}   // namespace f4m_141ec6620

// @f4 0x141ec6780
// hkaSplineCompressedAnimation::readNURBSQuaternion<2>   hkasplinecompressedanimation.cpp:671
namespace f4m_141ec6790 {
class hkaSignedQuaternion {
public:
    static void unpackSignedQuaternion48(const hkUint8* in, hkQuaternionf* out);
};

class hkaSplineCompressedAnimation {
private:
    static int readKnots(const hkUint8* __restrict& dataInOut, int* __restrict nOut, int* __restrict pOut, hkUint8 mask, float u, float* __restrict U);
    template <int N>
    void readPackedQuaternions(const hkUint8* __restrict& dataInOut, int n, int p, int span, hkQuaternionf* __restrict P) const;
    static void evaluateSimple1(float u, int p, const float* __restrict U, const hkVector4f* __restrict P, hkVector4f& out);
    static void evaluateSimple2(float u, int p, const float* __restrict U, const hkVector4f* __restrict P, hkVector4f& out);
    static void evaluateSimple3(float u, int p, const float* __restrict U, const hkVector4f* __restrict P, hkVector4f& out);

public:
    void sampleRotation(const hkUint8* __restrict& dataInOut, hkUint8 mask, float u, float u2, hkUint8 flags, hkQuaternionf& out) const;
};

void hkaSplineCompressedAnimation::sampleRotation(const hkUint8* __restrict& dataInOut, hkUint8 mask, float u, float u2, hkUint8 flags, hkQuaternionf& out) const {
    if (flags & 0xf0) {
        int n;
        int p;
        __declspec(align(16)) float U[6];
        hkQuaternionf P[4];
        int span = readKnots(dataInOut, &n, &p, mask, u, U);
        int deg = p;
        readPackedQuaternions<2>(dataInOut, n, deg, span, P);
        switch (deg) {
        case 1:
            evaluateSimple1(u2, 1, U, reinterpret_cast<const hkVector4f*>(P), out.m_vec);
            break;
        case 2:
            evaluateSimple2(u2, 2, U, reinterpret_cast<const hkVector4f*>(P), out.m_vec);
            break;
        case 3:
            evaluateSimple3(u2, 3, U, reinterpret_cast<const hkVector4f*>(P), out.m_vec);
            break;
        }
    } else if (flags & 0x0f) {
        dataInOut = reinterpret_cast<const hkUint8*>((reinterpret_cast<hkUlong>(dataInOut) + 1) & ~(hkUlong)1);
        hkaSignedQuaternion::unpackSignedQuaternion48(dataInOut, &out);
        dataInOut += 6;
    } else {
        out.setIdentity();
    }
}
}   // namespace f4m_141ec6790

// @f4 0x141ec68f0
// hkaSplineCompressedAnimation::readNURBSQuaternion<3>   hkasplinecompressedanimation.cpp:671
namespace f4m_141ec6900 {
class hkaSignedQuaternion {
public:
    static void unpackSignedQuaternion24(const hkUint8* in, hkQuaternionf* out);
};

class hkaSplineCompressedAnimation {
private:
    static int readKnots(const hkUint8* __restrict& dataInOut, int* __restrict nOut, int* __restrict pOut, hkUint8 mask, float u, float* __restrict U);
    template <int N>
    void readPackedQuaternions(const hkUint8* __restrict& dataInOut, int n, int p, int span, hkQuaternionf* __restrict P) const;
    static void evaluateSimple1(float u, int p, const float* __restrict U, const hkVector4f* __restrict P, hkVector4f& out);
    static void evaluateSimple2(float u, int p, const float* __restrict U, const hkVector4f* __restrict P, hkVector4f& out);
    static void evaluateSimple3(float u, int p, const float* __restrict U, const hkVector4f* __restrict P, hkVector4f& out);

public:
    void hkaSplineCompressedAnimation_readNURBSQuaternion_2(const hkUint8* __restrict& dataInOut, hkUint8 mask, float u, float u2, hkUint8 flags, hkQuaternionf& out) const;
};

void hkaSplineCompressedAnimation::hkaSplineCompressedAnimation_readNURBSQuaternion_2(const hkUint8* __restrict& dataInOut, hkUint8 mask, float u, float u2, hkUint8 flags, hkQuaternionf& out) const {
    if (flags & 0xf0) {
        int n;
        int p;
        __declspec(align(16)) float U[6];
        hkQuaternionf P[4];
        int span = readKnots(dataInOut, &n, &p, mask, u, U);
        int deg = p;
        readPackedQuaternions<3>(dataInOut, n, deg, span, P);
        switch (deg) {
        case 1:
            evaluateSimple1(u2, 1, U, reinterpret_cast<const hkVector4f*>(P), out.m_vec);
            break;
        case 2:
            evaluateSimple2(u2, 2, U, reinterpret_cast<const hkVector4f*>(P), out.m_vec);
            break;
        case 3:
            evaluateSimple3(u2, 3, U, reinterpret_cast<const hkVector4f*>(P), out.m_vec);
            break;
        }
    } else if (flags & 0x0f) {
        hkaSignedQuaternion::unpackSignedQuaternion24(dataInOut, &out);
        dataInOut += 3;
    } else {
        out.setIdentity();
    }
}
}   // namespace f4m_141ec6900

// @f4 0x141ec6a60
// hkaSplineCompressedAnimation::readNURBSQuaternion<4>   hkasplinecompressedanimation.cpp:671
namespace f4m_141ec6a70 {
class hkaSignedQuaternion {
public:
    static void unpackSignedQuaternion16(const hkUint8* in, hkQuaternionf* out);
};

class hkaSplineCompressedAnimation {
private:
    static int readKnots(const hkUint8* __restrict& dataInOut, int* __restrict nOut, int* __restrict pOut, hkUint8 mask, float u, float* __restrict U);
    template <int N>
    void readPackedQuaternions(const hkUint8* __restrict& dataInOut, int n, int p, int span, hkQuaternionf* __restrict P) const;
    static void evaluateSimple1(float u, int p, const float* __restrict U, const hkVector4f* __restrict P, hkVector4f& out);
    static void evaluateSimple2(float u, int p, const float* __restrict U, const hkVector4f* __restrict P, hkVector4f& out);
    static void evaluateSimple3(float u, int p, const float* __restrict U, const hkVector4f* __restrict P, hkVector4f& out);

public:
    void hkaSplineCompressedAnimation_readNURBSQuaternion_3(const hkUint8* __restrict& dataInOut, hkUint8 mask, float u, float u2, hkUint8 flags, hkQuaternionf& out) const;
};

void hkaSplineCompressedAnimation::hkaSplineCompressedAnimation_readNURBSQuaternion_3(const hkUint8* __restrict& dataInOut, hkUint8 mask, float u, float u2, hkUint8 flags, hkQuaternionf& out) const {
    if (flags & 0xf0) {
        int n;
        int p;
        __declspec(align(16)) float U[6];
        hkQuaternionf P[4];
        int span = readKnots(dataInOut, &n, &p, mask, u, U);
        int deg = p;
        readPackedQuaternions<4>(dataInOut, n, deg, span, P);
        switch (deg) {
        case 1:
            evaluateSimple1(u2, 1, U, reinterpret_cast<const hkVector4f*>(P), out.m_vec);
            break;
        case 2:
            evaluateSimple2(u2, 2, U, reinterpret_cast<const hkVector4f*>(P), out.m_vec);
            break;
        case 3:
            evaluateSimple3(u2, 3, U, reinterpret_cast<const hkVector4f*>(P), out.m_vec);
            break;
        }
    } else if (flags & 0x0f) {
        dataInOut = reinterpret_cast<const hkUint8*>((reinterpret_cast<hkUlong>(dataInOut) + 1) & ~(hkUlong)1);
        hkaSignedQuaternion::unpackSignedQuaternion16(dataInOut, &out);
        dataInOut += 2;
    } else {
        out.setIdentity();
    }
}
}   // namespace f4m_141ec6a70

// @f4 0x141ec6bd0
// hkaSplineCompressedAnimation::readNURBSQuaternion<5>   hkasplinecompressedanimation.cpp:671
namespace f4m_141ec6be0 {
// src: PC_PDB_2019 0x141ec6be0

extern "C" const __m128 DAT_143828650;   // identity quaternion {0,0,0,1}

class hkaSignedQuaternion
{
public:
    static void __cdecl unpackSignedQuaternion128(const unsigned char* data, hkQuaternionf* out);
};

class hkaSplineCompressedAnimation
{
private:
    template <int N>
    void __cdecl readNURBSQuaternion(const unsigned char* __restrict& dataInOut,
        unsigned char quantizedTime, float frameDuration, float u,
        unsigned char mask, hkQuaternionf& out) const;

    static int __cdecl readKnots(const unsigned char* __restrict& dataInOut,
        int* __restrict n, int* __restrict numKnots, unsigned char quantizedTime,
        float frameDuration, float* __restrict U);

    template <int N>
    void __cdecl readPackedQuaternions(const unsigned char* __restrict& dataInOut,
        int n, int numKnots, int packed, hkQuaternionf* __restrict P) const;

    static void __cdecl evaluateSimple1(float u, int numKnots,
        const float* __restrict U, const hkVector4f* __restrict P, hkVector4f& out);
    static void __cdecl evaluateSimple2(float u, int numKnots,
        const float* __restrict U, const hkVector4f* __restrict P, hkVector4f& out);
    static void __cdecl evaluateSimple3(float u, int numKnots,
        const float* __restrict U, const hkVector4f* __restrict P, hkVector4f& out);
};

template <>
void hkaSplineCompressedAnimation::readNURBSQuaternion<5>(const unsigned char* __restrict& dataInOut,
    unsigned char quantizedTime, float frameDuration, float u,
    unsigned char mask, hkQuaternionf& out) const
{
    if ((mask & 0xf0) != 0)
    {
        hkVector4f U[2];
        int n;
        int numKnots;
        hkQuaternionf P[3 + 1];

        int packed = readKnots(dataInOut, &n, &numKnots, quantizedTime, frameDuration, reinterpret_cast<float*>(U));
        int k = numKnots;
        readPackedQuaternions<5>(dataInOut, n, numKnots, packed, P);

        switch (k)
        {
        case 1:
            evaluateSimple1(u, k, reinterpret_cast<const float*>(U), reinterpret_cast<const hkVector4f*>(P), out.m_vec);
            break;
        case 2:
            evaluateSimple2(u, k, reinterpret_cast<const float*>(U), reinterpret_cast<const hkVector4f*>(P), out.m_vec);
            break;
        case 3:
            evaluateSimple3(u, k, reinterpret_cast<const float*>(U), reinterpret_cast<const hkVector4f*>(P), out.m_vec);
            break;
        }
    }
    else if ((mask & 0x0f) != 0)
    {
        dataInOut = reinterpret_cast<const unsigned char*>((reinterpret_cast<unsigned long long>(dataInOut) + 3) & ~3ULL);
        hkaSignedQuaternion::unpackSignedQuaternion128(dataInOut, &out);
        dataInOut += 16;
    }
    else
    {
        out.m_vec.m_quad = DAT_143828650;
    }
}
}   // namespace f4m_141ec6be0

// @f4 0x141ec6d40
// hkaSplineCompressedAnimation::readNURBSQuaternion<0>   hkasplinecompressedanimation.cpp:671
namespace f4m_141ec6d50 {
// src: PC_PDB_2019 0x141ec6d50

extern "C" const __m128 DAT_143828650;   // identity quaternion {0,0,0,1}

class hkaSignedQuaternion
{
public:
    static void __cdecl unpackSignedQuaternion32(const unsigned char* data, hkQuaternionf* out);
};

class hkaSplineCompressedAnimation
{
private:
    template <int N>
    void __cdecl readNURBSQuaternion(const unsigned char* __restrict& dataInOut,
        unsigned char quantizedTime, float frameDuration, float u,
        unsigned char mask, hkQuaternionf& out) const;

    static int __cdecl readKnots(const unsigned char* __restrict& dataInOut,
        int* __restrict n, int* __restrict numKnots, unsigned char quantizedTime,
        float frameDuration, float* __restrict U);

    template <int N>
    void __cdecl readPackedQuaternions(const unsigned char* __restrict& dataInOut,
        int n, int numKnots, int packed, hkQuaternionf* __restrict P) const;

    static void __cdecl evaluateSimple1(float u, int numKnots,
        const float* __restrict U, const hkVector4f* __restrict P, hkVector4f& out);
    static void __cdecl evaluateSimple2(float u, int numKnots,
        const float* __restrict U, const hkVector4f* __restrict P, hkVector4f& out);
    static void __cdecl evaluateSimple3(float u, int numKnots,
        const float* __restrict U, const hkVector4f* __restrict P, hkVector4f& out);
};

template <>
void hkaSplineCompressedAnimation::readNURBSQuaternion<0>(const unsigned char* __restrict& dataInOut,
    unsigned char quantizedTime, float frameDuration, float u,
    unsigned char mask, hkQuaternionf& out) const
{
    if ((mask & 0xf0) != 0)
    {
        hkVector4f U[2];
        int n;
        int numKnots;
        hkVector4f P[3 + 1];

        int packed = readKnots(dataInOut, &n, &numKnots, quantizedTime, frameDuration, reinterpret_cast<float*>(U));
        int k = numKnots;
        readPackedQuaternions<0>(dataInOut, n, numKnots, packed, reinterpret_cast<hkQuaternionf*>(P));

        switch (k)
        {
        case 1:
            evaluateSimple1(u, k, reinterpret_cast<const float*>(U), P, out.m_vec);
            break;
        case 2:
            evaluateSimple2(u, k, reinterpret_cast<const float*>(U), P, out.m_vec);
            break;
        case 3:
            evaluateSimple3(u, k, reinterpret_cast<const float*>(U), P, out.m_vec);
            break;
        }
    }
    else if ((mask & 0x0f) != 0)
    {
        dataInOut = reinterpret_cast<const unsigned char*>(
            (reinterpret_cast<unsigned __int64>(dataInOut) + 3) & ~3ull);
        hkaSignedQuaternion::unpackSignedQuaternion32(dataInOut, &out);
        dataInOut += 4;
    }
    else
    {
        out.m_vec.m_quad = DAT_143828650;
    }
}
}   // namespace f4m_141ec6d50

// @f4 0x141ec6eb0
// hkaSplineCompressedAnimation::readPackedQuaternions<1>   hkasplinecompressedanimation.cpp:850
namespace f4m_141ec6ec0 {
struct SourceElement_141ec6ec0
{
    uint64_t unk00;                  
    uint64_t unk08;                  
};

struct BufferState_141ec6ec0
{
    uint8_t* data;                   
};

void hkaSignedQuaternion_unpackSignedQuaternion40(uint8_t* destination, SourceElement_141ec6ec0* source);

void hkaSplineCompressedAnimation_readPackedQuaternions(void* unused, BufferState_141ec6ec0* state, int32_t index, int32_t count, int32_t offset, SourceElement_141ec6ec0* source)
{
    if (count >= 0)
    {
        SourceElement_141ec6ec0* current = source;
        int64_t byteOffset = (offset - count) * 5;
        uint64_t remaining = (uint32_t)count + 1;
        do
        {
            hkaSignedQuaternion_unpackSignedQuaternion40(state->data + byteOffset, current);
            byteOffset += 5;
            ++current;
        } while (--remaining != 0);
    }
    ++index;
    state->data += index * 5;
}
}   // namespace f4m_141ec6ec0

// @f4 0x141ec6f40
// hkaSplineCompressedAnimation::readPackedQuaternions<2>   hkasplinecompressedanimation.cpp:850
namespace f4m_141ec6f50 {
class hkQuaternionf
{
public:
    float m_vec[4];
};

class hkaSignedQuaternion
{
public:
    static void unpackSignedQuaternion48(const unsigned char* in, hkQuaternionf* out);
};

class hkaAnimation
{
public:
    char pad[56];
};

class hkaSplineCompressedAnimation : public hkaAnimation
{
public:
    template <int N>
    void readPackedQuaternions(const unsigned char*& dataInOut, int n, int p, int span, hkQuaternionf* P) const;
};

// src: PC_PDB_2019 0x141ec6f50
template <>
void hkaSplineCompressedAnimation::readPackedQuaternions<2>(const unsigned char*& dataInOut, int n, int p, int span, hkQuaternionf* P) const
{
    dataInOut = (const unsigned char*)(((uintptr_t)dataInOut + 1) & ~(uintptr_t)1);
    if (p >= 0)
    {
        for (int i = 0; i <= p; i++)
            hkaSignedQuaternion::unpackSignedQuaternion48(dataInOut + (span - p + i) * 6, &P[i]);
    }
    dataInOut += (n + 1) * 6;
}
}   // namespace f4m_141ec6f50

// @f4 0x141ec6fe0
// hkaSplineCompressedAnimation::readPackedQuaternions<3>   hkasplinecompressedanimation.cpp:850
namespace f4m_141ec6ff0 {
class hkQuaternionf
{
public:
    float m_vec[4];
};

class hkaSignedQuaternion
{
public:
    static void unpackSignedQuaternion24(const unsigned char* in, hkQuaternionf* out);
};

class hkaAnimation
{
public:
    char pad[56];
};

class hkaSplineCompressedAnimation : public hkaAnimation
{
public:
    template <int N>
    void readPackedQuaternions(const unsigned char*& dataInOut, int n, int p, int span, hkQuaternionf* P) const;
};

// src: PC_PDB_2019 0x141ec6ff0
template <>
void hkaSplineCompressedAnimation::readPackedQuaternions<3>(const unsigned char*& dataInOut, int n, int p, int span, hkQuaternionf* P) const
{
    if (p >= 0)
    {
        for (int i = 0; i <= p; i++)
            hkaSignedQuaternion::unpackSignedQuaternion24(dataInOut + (span - p + i) * 3, &P[i]);
    }
    dataInOut += (n + 1) * 3;
}
}   // namespace f4m_141ec6ff0

// @f4 0x141ec7070
// hkaSplineCompressedAnimation::readPackedQuaternions<4>   hkasplinecompressedanimation.cpp:850
namespace f4m_141ec7080 {
typedef unsigned char hkUint8;

// src: Havok SDK (hkVector4f: one SSE quad)
class hkVector4f
{
public:
    __m128 m_vec;
};

// src: PC_PDB_2019 (hkQuaternionf)
class hkQuaternionf
{
public:
    hkVector4f m_vec;
};

// src: PC_PDB_2019 (hkaSignedQuaternion)
class hkaSignedQuaternion
{
public:
    static void unpackSignedQuaternion16(const hkUint8* data, hkQuaternionf* out);
};

// src: PC_PDB_2019 (hkaSplineCompressedAnimation, reduced)
class hkaSplineCompressedAnimation
{
public:
    template <int N>
    void readPackedQuaternions(const hkUint8*& dataInOut, int n, int p, int span, hkQuaternionf* P) const;
};

// src: PC_PDB_2019 0x141ec7080
template <int N>
void hkaSplineCompressedAnimation::readPackedQuaternions(const hkUint8*& dataInOut, int n, int p, int span, hkQuaternionf* P) const
{
    const int size = 2;

    // 16-bit quaternions are 2-byte aligned
    dataInOut = (const hkUint8*)(((size_t)dataInOut + 1) & ~(size_t)1);

    for (int i = 0; i <= p; i++)
        hkaSignedQuaternion::unpackSignedQuaternion16(dataInOut + (span - p + i) * size, &P[i]);

    dataInOut += size * (n + 1);
}

template void hkaSplineCompressedAnimation::readPackedQuaternions<4>(const hkUint8*&, int, int, int, hkQuaternionf*) const;
}   // namespace f4m_141ec7080

// @f4 0x141ec7110
// hkaSplineCompressedAnimation::readPackedQuaternions<5>   hkasplinecompressedanimation.cpp:850
namespace f4m_141ec7120 {
// src: PC_PDB_2019 0x141ec7120
class hkQuaternionf { public: float m_vec[4]; };

class hkaSignedQuaternion
{
public:
    static void unpackSignedQuaternion128(const unsigned char* data, hkQuaternionf* out);
};

class hkaAnimation
{
public:
    virtual ~hkaAnimation();
};

class hkaSplineCompressedAnimation : public hkaAnimation
{
    template <int TYPE> void readPackedQuaternions(const unsigned char* __restrict& dataInOut, int n, int p, int span, hkQuaternionf* __restrict P) const;
};

template <>
void hkaSplineCompressedAnimation::readPackedQuaternions<5>(const unsigned char* __restrict& dataInOut, int n, int p, int span, hkQuaternionf* __restrict P) const
{
    const int size = 16;
    dataInOut = (const unsigned char*)(((unsigned __int64)dataInOut + 3) & ~(unsigned __int64)3);
    for (int i = 0; i <= p; i++)
        hkaSignedQuaternion::unpackSignedQuaternion128(dataInOut + (span - p + i) * size, &P[i]);
    dataInOut += size * (n + 1);
}
}   // namespace f4m_141ec7120

// @f4 0x141ec71b0
// hkaSplineCompressedAnimation::readPackedQuaternions<0>   hkasplinecompressedanimation.cpp:850
namespace f4m_141ec71c0 {
// src: PC_PDB_2019 0x141ec71c0
class hkQuaternionf { public: float m_vec[4]; };

class hkaSignedQuaternion
{
public:
    static void unpackSignedQuaternion32(const unsigned char* data, hkQuaternionf* out);
};

class hkaAnimation
{
public:
    virtual ~hkaAnimation();
};

class hkaSplineCompressedAnimation : public hkaAnimation
{
    template <int TYPE> void readPackedQuaternions(const unsigned char* __restrict& dataInOut, int n, int p, int span, hkQuaternionf* __restrict P) const;
};

template <>
void hkaSplineCompressedAnimation::readPackedQuaternions<0>(const unsigned char* __restrict& dataInOut, int n, int p, int span, hkQuaternionf* __restrict P) const
{
    const int size = 4;
    dataInOut = (const unsigned char*)(((unsigned __int64)dataInOut + (size - 1)) & ~(unsigned __int64)(size - 1));
    for (int i = 0; i <= p; i++)
        hkaSignedQuaternion::unpackSignedQuaternion32(dataInOut + (span - p + i) * size, &P[i]);
    dataInOut += size * (n + 1);
}
}   // namespace f4m_141ec71c0

// @f4 0x141ec7250
// hkaSplineCompressedAnimation::sampleFloat<1>   hkasplinecompressedanimation.cpp:584
namespace f4m_141ec7260 {
typedef float hkReal;
typedef unsigned char hkUint8;

// src: Havok SDK (hkVector4f: one SSE quad)
class hkVector4f
{
public:
    void setZero() { m_quad = _mm_setzero_ps(); }
    hkReal getComponent0() const { return _mm_cvtss_f32(m_quad); }

    __m128 m_quad;
};

// src: PC_PDB_2019 (hkaSplineCompressedAnimation, reduced to what sampleFloat needs)
class hkaSplineCompressedAnimation
{
public:
    template <int N>
    void sampleFloat(hkReal time, hkUint8 quantizedTime, hkUint8 mask, const hkUint8*& dataInOut, hkReal& out) const;

private:
    template <int N>
    void readNURBSCurve(const hkUint8* __restrict& dataInOut, hkUint8 quantizedTime, hkReal frameDuration, hkReal u,
                        hkUint8 mask, const hkVector4f& I, hkVector4f& valOut) const;

    char m_animationData[0x50];
    hkReal m_frameDuration;   // 50
};

// src: PC_PDB_2019 0x141ec7260
template <int N>
void hkaSplineCompressedAnimation::sampleFloat(hkReal time, hkUint8 quantizedTime, hkUint8 mask, const hkUint8*& dataInOut, hkReal& out) const
{
    if (mask == 0)
    {
        out = 0.0f;
    }
    else
    {
        hkVector4f I;
        I.setZero();
        hkVector4f value;
        value.setZero();
        readNURBSCurve<N>(dataInOut, quantizedTime, m_frameDuration, time, mask, I, value);
        out = value.getComponent0();
    }

    // float tracks are 4-byte aligned
    dataInOut = (const hkUint8*)(((size_t)dataInOut + 3) & ~(size_t)3);
}

template void hkaSplineCompressedAnimation::sampleFloat<1>(hkReal, hkUint8, hkUint8, const hkUint8*&, hkReal&) const;
}   // namespace f4m_141ec7260

// @f4 0x141ec72e0
// hkaSplineCompressedAnimation::sampleFloat<0>   hkasplinecompressedanimation.cpp:584
namespace f4m_141ec72f0 {
class hkVector4f
{
public:
	void setZero() { m_quad = _mm_setzero_ps(); }
	float getComponent0() const { return _mm_cvtss_f32(m_quad); }
	__m128 m_quad;
};

class hkaSplineCompressedAnimation
{
public:
	template <int N> void sampleFloat(float time, unsigned char quantizedTime, unsigned char mask, const unsigned char*& dataInOut, float& out) const;

private:
	template <int N> void readNURBSCurve(const unsigned char* __restrict& dataInOut, unsigned char quantizedTime, float frameDuration, float u, unsigned char mask, const hkVector4f& I, hkVector4f& out) const;

public:
	uint8_t unk00[0x50];
	float m_frameDuration;  // 50
};

// src: PC_PDB_2019 0x141ec72f0
template <>
void hkaSplineCompressedAnimation::sampleFloat<0>(float time, unsigned char quantizedTime, unsigned char mask, const unsigned char*& dataInOut, float& out) const
{
	if (!mask) {
		out = 0.0f;
	} else {
		hkVector4f I;
		I.setZero();
		hkVector4f vout;
		vout.setZero();
		readNURBSCurve<0>(const_cast<const unsigned char* __restrict&>(dataInOut), quantizedTime, m_frameDuration, time, mask, I, vout);
		out = vout.getComponent0();
	}
	dataInOut = reinterpret_cast<const unsigned char*>((reinterpret_cast<uintptr_t>(dataInOut) + 3) & ~static_cast<uintptr_t>(3));
}
}   // namespace f4m_141ec72f0

// @f4 0x141ec7370
// hkaSplineCompressedAnimation::sampleRotation<1>   hkasplinecompressedanimation.cpp:517
namespace f4m_141ec7380 {
class hkQuaternionf;
class hkaAnimatedReferenceFrame;
class hkaAnnotationTrack;
class hkContainerHeapAllocator;

template <class Element, class Allocator>
class hkArray
{
    Element* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

private:
    unsigned int m_memSizeAndRefCount;
};

class hkaAnimation : public hkReferencedObject
{
    int m_type;
    float m_duration;
    int m_numberOfTransformTracks;
    int m_numberOfFloatTracks;
    hkaAnimatedReferenceFrame* m_extractedMotion;
    hkArray<hkaAnnotationTrack, hkContainerHeapAllocator> m_annotationTracks;
};

class hkaSplineCompressedAnimation : public hkaAnimation
{
    template <int Degree>
    void sampleRotation(float time, unsigned char quantizedTime, unsigned char mask,
                        const unsigned char* __restrict& dataInOut, hkQuaternionf& out) const;

    template <int Degree>
    void readNURBSQuaternion(const unsigned char* __restrict& dataInOut, unsigned char quantizedTime,
                             float frameDuration, float time, unsigned char mask, hkQuaternionf& out) const;

    int m_numFrames;
    int m_numBlocks;
    int m_maxFramesPerBlock;
    int m_maskAndQuantizationSize;
    float m_blockDuration;
    float m_blockInverseDuration;
    float m_frameDuration;
};

// src: PC_PDB_2019 0x141ec7380
template <>
void hkaSplineCompressedAnimation::sampleRotation<1>(float time, unsigned char quantizedTime,
                                                      unsigned char mask,
                                                      const unsigned char* __restrict& dataInOut,
                                                      hkQuaternionf& out) const
{
    readNURBSQuaternion<1>(dataInOut, quantizedTime, m_frameDuration, time, mask, out);
    const uintptr_t alignmentMask = 3;
    const uintptr_t address = reinterpret_cast<uintptr_t>(dataInOut);
    dataInOut = reinterpret_cast<const unsigned char*>((address + alignmentMask) & ~alignmentMask);
}
}   // namespace f4m_141ec7380

// @f4 0x141ec73c0
// hkaSplineCompressedAnimation::sampleRotation<2>   hkasplinecompressedanimation.cpp:517
namespace f4m_141ec73d0 {
class hkQuaternionf;
class hkaAnimatedReferenceFrame;
class hkaAnnotationTrack;
class hkContainerHeapAllocator;

template <class Element, class Allocator>
class hkArray
{
    Element* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

private:
    unsigned int m_memSizeAndRefCount;
};

class hkaAnimation : public hkReferencedObject
{
    int m_type;
    float m_duration;
    int m_numberOfTransformTracks;
    int m_numberOfFloatTracks;
    hkaAnimatedReferenceFrame* m_extractedMotion;
    hkArray<hkaAnnotationTrack, hkContainerHeapAllocator> m_annotationTracks;
};

class hkaSplineCompressedAnimation : public hkaAnimation
{
    template <int Degree>
    void sampleRotation(float time, unsigned char quantizedTime, unsigned char mask,
                        const unsigned char* __restrict& dataInOut, hkQuaternionf& out) const;

    template <int Degree>
    void readNURBSQuaternion(const unsigned char* __restrict& dataInOut, unsigned char quantizedTime,
                             float frameDuration, float time, unsigned char mask, hkQuaternionf& out) const;

    int m_numFrames;
    int m_numBlocks;
    int m_maxFramesPerBlock;
    int m_maskAndQuantizationSize;
    float m_blockDuration;
    float m_blockInverseDuration;
    float m_frameDuration;
};

// src: PC_PDB_2019 0x141ec73d0
template <>
void hkaSplineCompressedAnimation::sampleRotation<2>(float time, unsigned char quantizedTime,
                                                      unsigned char mask,
                                                      const unsigned char* __restrict& dataInOut,
                                                      hkQuaternionf& out) const
{
    readNURBSQuaternion<2>(dataInOut, quantizedTime, m_frameDuration, time, mask, out);
    const uintptr_t alignmentMask = 3;
    const uintptr_t address = reinterpret_cast<uintptr_t>(dataInOut);
    dataInOut = reinterpret_cast<const unsigned char*>((address + alignmentMask) & ~alignmentMask);
}
}   // namespace f4m_141ec73d0

// @f4 0x141ec7410
// hkaSplineCompressedAnimation::sampleRotation<3>   hkasplinecompressedanimation.cpp:517
namespace f4m_141ec7420 {
class hkQuaternionf;
class hkaAnimatedReferenceFrame;
class hkaAnnotationTrack;
class hkContainerHeapAllocator;

template <class Element, class Allocator>
class hkArray
{
    Element* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

private:
    unsigned int m_memSizeAndRefCount;
};

class hkaAnimation : public hkReferencedObject
{
    int m_type;
    float m_duration;
    int m_numberOfTransformTracks;
    int m_numberOfFloatTracks;
    hkaAnimatedReferenceFrame* m_extractedMotion;
    hkArray<hkaAnnotationTrack, hkContainerHeapAllocator> m_annotationTracks;
};

class hkaSplineCompressedAnimation : public hkaAnimation
{
    template <int Degree>
    void sampleRotation(float time, unsigned char quantizedTime, unsigned char mask,
                        const unsigned char* __restrict& dataInOut, hkQuaternionf& out) const;

    template <int Degree>
    void readNURBSQuaternion(const unsigned char* __restrict& dataInOut, unsigned char quantizedTime,
                             float frameDuration, float time, unsigned char mask, hkQuaternionf& out) const;

    int m_numFrames;
    int m_numBlocks;
    int m_maxFramesPerBlock;
    int m_maskAndQuantizationSize;
    float m_blockDuration;
    float m_blockInverseDuration;
    float m_frameDuration;
};

// src: PC_PDB_2019 0x141ec7420
template <>
void hkaSplineCompressedAnimation::sampleRotation<3>(float time, unsigned char quantizedTime,
                                                      unsigned char mask,
                                                      const unsigned char* __restrict& dataInOut,
                                                      hkQuaternionf& out) const
{
    readNURBSQuaternion<3>(dataInOut, quantizedTime, m_frameDuration, time, mask, out);
    const uintptr_t alignmentMask = 3;
    const uintptr_t address = reinterpret_cast<uintptr_t>(dataInOut);
    dataInOut = reinterpret_cast<const unsigned char*>((address + alignmentMask) & ~alignmentMask);
}
}   // namespace f4m_141ec7420

// @f4 0x141ec7460
// hkaSplineCompressedAnimation::sampleRotation<4>   hkasplinecompressedanimation.cpp:517
namespace f4m_141ec7470 {
class hkQuaternionf;
class hkaAnimatedReferenceFrame;
class hkaAnnotationTrack;
class hkContainerHeapAllocator;

template <class Element, class Allocator>
class hkArray
{
    Element* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

private:
    unsigned int m_memSizeAndRefCount;
};

class hkaAnimation : public hkReferencedObject
{
    int m_type;
    float m_duration;
    int m_numberOfTransformTracks;
    int m_numberOfFloatTracks;
    hkaAnimatedReferenceFrame* m_extractedMotion;
    hkArray<hkaAnnotationTrack, hkContainerHeapAllocator> m_annotationTracks;
};

class hkaSplineCompressedAnimation : public hkaAnimation
{
    template <int Degree>
    void sampleRotation(float time, unsigned char quantizedTime, unsigned char mask,
                        const unsigned char* __restrict& dataInOut, hkQuaternionf& out) const;

    template <int Degree>
    void readNURBSQuaternion(const unsigned char* __restrict& dataInOut, unsigned char quantizedTime,
                             float frameDuration, float time, unsigned char mask, hkQuaternionf& out) const;

    int m_numFrames;
    int m_numBlocks;
    int m_maxFramesPerBlock;
    int m_maskAndQuantizationSize;
    float m_blockDuration;
    float m_blockInverseDuration;
    float m_frameDuration;
};

// src: PC_PDB_2019 0x141ec7470
template <>
void hkaSplineCompressedAnimation::sampleRotation<4>(float time, unsigned char quantizedTime,
                                                      unsigned char mask,
                                                      const unsigned char* __restrict& dataInOut,
                                                      hkQuaternionf& out) const
{
    readNURBSQuaternion<4>(dataInOut, quantizedTime, m_frameDuration, time, mask, out);
    const uintptr_t alignmentMask = 3;
    const uintptr_t address = reinterpret_cast<uintptr_t>(dataInOut);
    dataInOut = reinterpret_cast<const unsigned char*>((address + alignmentMask) & ~alignmentMask);
}
}   // namespace f4m_141ec7470

// @f4 0x141ec74b0
// hkaSplineCompressedAnimation::sampleRotation<5>   hkasplinecompressedanimation.cpp:517
namespace f4m_141ec74c0 {
class hkQuaternionf;
class hkaAnimatedReferenceFrame;
class hkaAnnotationTrack;
class hkContainerHeapAllocator;

template <class Element, class Allocator>
class hkArray
{
    Element* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

private:
    unsigned int m_memSizeAndRefCount;
};

class hkaAnimation : public hkReferencedObject
{
    int m_type;
    float m_duration;
    int m_numberOfTransformTracks;
    int m_numberOfFloatTracks;
    hkaAnimatedReferenceFrame* m_extractedMotion;
    hkArray<hkaAnnotationTrack, hkContainerHeapAllocator> m_annotationTracks;
};

class hkaSplineCompressedAnimation : public hkaAnimation
{
    template <int Degree>
    void sampleRotation(float time, unsigned char quantizedTime, unsigned char mask,
                        const unsigned char* __restrict& dataInOut, hkQuaternionf& out) const;

    template <int Degree>
    void readNURBSQuaternion(const unsigned char* __restrict& dataInOut, unsigned char quantizedTime,
                             float frameDuration, float time, unsigned char mask, hkQuaternionf& out) const;

    int m_numFrames;
    int m_numBlocks;
    int m_maxFramesPerBlock;
    int m_maskAndQuantizationSize;
    float m_blockDuration;
    float m_blockInverseDuration;
    float m_frameDuration;
};

// src: PC_PDB_2019 0x141ec74c0
template <>
void hkaSplineCompressedAnimation::sampleRotation<5>(float time, unsigned char quantizedTime,
                                                      unsigned char mask,
                                                      const unsigned char* __restrict& dataInOut,
                                                      hkQuaternionf& out) const
{
    readNURBSQuaternion<5>(dataInOut, quantizedTime, m_frameDuration, time, mask, out);
    const uintptr_t alignmentMask = 3;
    const uintptr_t address = reinterpret_cast<uintptr_t>(dataInOut);
    dataInOut = reinterpret_cast<const unsigned char*>((address + alignmentMask) & ~alignmentMask);
}
}   // namespace f4m_141ec74c0

// @f4 0x141ec7500
// hkaSplineCompressedAnimation::sampleRotation<0>   hkasplinecompressedanimation.cpp:517
namespace f4m_141ec7510 {
class hkQuaternionf;
class hkaAnimatedReferenceFrame;
class hkaAnnotationTrack;
class hkContainerHeapAllocator;

template <class Element, class Allocator>
class hkArray
{
    Element* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

private:
    unsigned int m_memSizeAndRefCount;
};

class hkaAnimation : public hkReferencedObject
{
    int m_type;
    float m_duration;
    int m_numberOfTransformTracks;
    int m_numberOfFloatTracks;
    hkaAnimatedReferenceFrame* m_extractedMotion;
    hkArray<hkaAnnotationTrack, hkContainerHeapAllocator> m_annotationTracks;
};

class hkaSplineCompressedAnimation : public hkaAnimation
{
    template <int Degree>
    void sampleRotation(float time, unsigned char quantizedTime, unsigned char mask,
                        const unsigned char* __restrict& dataInOut, hkQuaternionf& out) const;

    template <int Degree>
    void readNURBSQuaternion(const unsigned char* __restrict& dataInOut, unsigned char quantizedTime,
                             float frameDuration, float time, unsigned char mask, hkQuaternionf& out) const;

    int m_numFrames;
    int m_numBlocks;
    int m_maxFramesPerBlock;
    int m_maskAndQuantizationSize;
    float m_blockDuration;
    float m_blockInverseDuration;
    float m_frameDuration;
};

// src: PC_PDB_2019 0x141ec7510
template <>
void hkaSplineCompressedAnimation::sampleRotation<0>(float time, unsigned char quantizedTime,
                                                      unsigned char mask,
                                                      const unsigned char* __restrict& dataInOut,
                                                      hkQuaternionf& out) const
{
    readNURBSQuaternion<0>(dataInOut, quantizedTime, m_frameDuration, time, mask, out);
    const uintptr_t alignmentMask = 3;
    const uintptr_t address = reinterpret_cast<uintptr_t>(dataInOut);
    dataInOut = reinterpret_cast<const unsigned char*>((address + alignmentMask) & ~alignmentMask);
}
}   // namespace f4m_141ec7510

// @f4 0x141ec7550
// hkaSplineCompressedAnimation::sampleScale<1>   hkasplinecompressedanimation.cpp:560
namespace f4m_141ec7560 {
// src: PC_PDB_2019 0x141ec7560
// Samples a compressed scale track using readNURBSCurve<1> or defaults to (1,1,1,1), then aligns dataInOut to 4 bytes.

class hkVector4f
{
public:
    __m128 m_quad;
};

extern const hkVector4f DAT_143828480;

class hkaSplineCompressedAnimation
{
public:
    uint8_t pad00[0x50];
    float m_frameDuration;

private:
    template <int N>
    void readNURBSCurve(
        const unsigned char* __restrict& dataInOut,
        unsigned char quantizedTime,
        float frameDuration,
        float time,
        unsigned char mask,
        const hkVector4f& defaultVal,
        hkVector4f& out) const;

    template <int N>
    void sampleScale(
        float time,
        unsigned char quantizedTime,
        unsigned char mask,
        const unsigned char* __restrict& dataInOut,
        hkVector4f& out) const;
};

template <>
void hkaSplineCompressedAnimation::sampleScale<1>(
    float time,
    unsigned char quantizedTime,
    unsigned char mask,
    const unsigned char* __restrict& dataInOut,
    hkVector4f& out) const
{
    if (mask == 0)
    {
        out.m_quad = DAT_143828480.m_quad;
    }
    else
    {
        readNURBSCurve<1>(dataInOut, quantizedTime, m_frameDuration, time, mask, DAT_143828480, out);
    }
    dataInOut = reinterpret_cast<const unsigned char*>((reinterpret_cast<uintptr_t>(dataInOut) + 3) & ~static_cast<uintptr_t>(3));
}
}   // namespace f4m_141ec7560

// @f4 0x141ec75b0
// hkaSplineCompressedAnimation::sampleScale<0>   hkasplinecompressedanimation.cpp:560
namespace f4m_141ec75c0 {
class hkVector4f;
extern const hkVector4f DAT_143828480;  // (1,1,1,1)

class hkVector4f
{
public:
	void setZero() { m_quad = _mm_setzero_ps(); }
	float getComponent0() const { return _mm_cvtss_f32(m_quad); }
	__m128 m_quad;
};

class hkaSplineCompressedAnimation
{
public:
	template <int N> void sampleScale(float time, unsigned char quantizedTime, unsigned char mask, const unsigned char*& dataInOut, hkVector4f& out) const;

private:
	template <int N> void readNURBSCurve(const unsigned char* __restrict& dataInOut, unsigned char quantizedTime, float frameDuration, float u, unsigned char mask, const hkVector4f& I, hkVector4f& out) const;

public:
	uint8_t unk00[0x50];
	float m_frameDuration;  // 50
};

// src: PC_PDB_2019 0x141ec75c0
template <>
void hkaSplineCompressedAnimation::sampleScale<0>(float time, unsigned char quantizedTime, unsigned char mask, const unsigned char*& dataInOut, hkVector4f& out) const
{
	if (!mask)
		out = DAT_143828480;
	else
		readNURBSCurve<0>(const_cast<const unsigned char* __restrict&>(dataInOut), quantizedTime, m_frameDuration, time, mask, DAT_143828480, out);
	dataInOut = reinterpret_cast<const unsigned char*>((reinterpret_cast<uintptr_t>(dataInOut) + 3) & ~static_cast<uintptr_t>(3));
}
}   // namespace f4m_141ec75c0

// @f4 0x141ec7610
// hkaSplineCompressedAnimation::sampleTranslation<1>   hkasplinecompressedanimation.cpp:532
namespace f4m_141ec7620 {
// src: PC_PDB_2019 0x141ec7620 (declaration types; members are read and written at byte offsets)

void hkaSplineCompressedAnimation_readNURBSCurve(uint8_t*, uint8_t*, uint8_t, float, float, uint8_t, uint8_t*, uint8_t*);

void hkaSplineCompressedAnimation_sampleTranslation(uint8_t* self, float a1, uint8_t a2, uint8_t a3, uint8_t* a4, uint8_t* a5)
{
    __m128 l18;
    float t0;
    if ((a3 == (uint8_t)0x0)) {
        *(__m128*)((uint8_t*)(uint8_t*)a5) = _mm_setzero_ps();
    } else {
        t0 = *(float*)(self + 0x50);
        l18 = _mm_setzero_ps();
        hkaSplineCompressedAnimation_readNURBSCurve(self, (uint8_t*)a4, a2, t0, a1, a3, (uint8_t*)(uint8_t*)&l18, (uint8_t*)a5);
    }
    *(uint64_t*)((uint8_t*)(uint8_t*)a4) = ((*(uint64_t*)((uint8_t*)(uint8_t*)a4) + (uint64_t)3) & 0xfffffffffffffffcull);
}
}   // namespace f4m_141ec7620

// @f4 0x141ec7680
// hkaSplineCompressedAnimation::sampleTranslation<0>   hkasplinecompressedanimation.cpp:532
namespace f4m_141ec7690 {
class hkVector4f
{
public:
    __m128 m_quad;
};

class hkaAnimation
{
public:
    char pad[56];
};

class hkaSplineCompressedAnimation : public hkaAnimation
{
private:
    int m_numFrames;
    int m_numBlocks;
    int m_maxFramesPerBlock;
    int m_maskAndQuantizationSize;
    float m_blockDuration;
    float m_blockInverseDuration;
    float m_frameDuration;

    template <int N>
    void readNURBSCurve(const unsigned char* __restrict& dataInOut, unsigned char quantizedTime, float frameDuration, float u, unsigned char mask, const hkVector4f& I, hkVector4f& out) const;
    template <int N>
    void sampleTranslation(float time, unsigned char quantizedTime, unsigned char mask, const unsigned char* __restrict& dataInOut, hkVector4f& out) const;
};

// src: PC_PDB_2019 0x141ec7690
template <>
void hkaSplineCompressedAnimation::sampleTranslation<0>(float time, unsigned char quantizedTime, unsigned char mask, const unsigned char* __restrict& dataInOut, hkVector4f& out) const
{
    if (mask == 0)
        out.m_quad = _mm_setzero_ps();
    else
    {
        hkVector4f I;
        I.m_quad = _mm_setzero_ps();
        readNURBSCurve<0>(dataInOut, quantizedTime, m_frameDuration, time, mask, I, out);
    }
    dataInOut = (const unsigned char*)(((size_t)dataInOut + 3) & ~(size_t)3);
}
}   // namespace f4m_141ec7690

// @f4 0x141ec78d0
// hkaAnimation::getFrameAndDelta   hkaanimation.inl:23
namespace f4m_141ec78e0 {
class hkaAnimatedReferenceFrame;
class hkaAnnotationTrack;

// src: PC_PDB_2019 0x141ec78e0
class hkaAnimation : public hkReferencedObject
{
public:
    virtual ~hkaAnimation();
    virtual void sampleTracks(float time, hkQsTransformf* transforms, float* floats) const = 0;
    virtual void samplePartialTracks(float time, unsigned int transformCount, hkQsTransformf* transforms,
                                     unsigned int floatCount, float* floats) const;
    virtual void sampleIndividualTransformTracks(float time, const short* tracks, unsigned int trackCount,
                                                 hkQsTransformf* transforms) const = 0;
    virtual void sampleIndividualFloatTracks(float time, const short* tracks, unsigned int trackCount,
                                             float* floats) const = 0;
    virtual int getSizeInBytes() const = 0;
    virtual int getNumOriginalFrames() const = 0;

    void getFrameAndDelta(float time, unsigned int& frameOut, float& deltaOut) const;

protected:
    enum AnimationType : int;

    hkEnum<AnimationType, int> m_type;
    float m_duration;
    int m_numberOfTransformTracks;
    int m_numberOfFloatTracks;
    hkRefPtr<const hkaAnimatedReferenceFrame> m_extractedMotion;
    hkArray<hkaAnnotationTrack, hkContainerHeapAllocator> m_annotationTracks;
};

// src: PC_PDB_2019 0x141ec78e0
void hkaAnimation::getFrameAndDelta(float time, unsigned int& frameOut, float& deltaOut) const
{
    const int lastFrame = getNumOriginalFrames() - 1;

    const hkSimdFloat32 sampleTime = hkSimdFloat32::fromFloat(time);
    const hkSimdFloat32 duration = hkSimdFloat32::fromFloat(m_duration);
    hkSimdFloat32 frame;
    frame.setFromInt32(lastFrame);
    frame.mul(sampleTime / duration);
    frame.zeroIfFalse(duration.greaterZero());

    hkSimdFloat32 wholeFrame = frame;
    wholeFrame.setFloor(wholeFrame);
    wholeFrame.storeSaturateInt32(reinterpret_cast<int*>(&frameOut));

    const unsigned int lastInterval = lastFrame - 1;
    if (frameOut > lastInterval) {
        frameOut = lastInterval;
        deltaOut = 1.0f;
    } else {
        hkSimdFloat32 delta;
        delta.setClampedZeroOne(frame - wholeFrame);
        deltaOut = delta.getReal();
    }
}
}   // namespace f4m_141ec78e0
