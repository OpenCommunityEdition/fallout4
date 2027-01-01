#include "f4_common.h"
#include <xmmintrin.h>
#include <stdint.h>
#include "hkPlanarPrelude.h"
#include <emmintrin.h>
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x141ec7b70
// hkaSplineCompressedAnimation::TrackCompressionParams::TrackCompressionParams   hkasplinecompressedanimationctor.cpp:20
namespace f4m_141ec7b80 {
struct Object;

struct Object
{
    int m0; // +0x0
    int m4; // +0x4
    int m8; // +0x8
    int mc; // +0xc
    int m10; // +0x10
    int m14; // +0x14
    int m18; // +0x18
};


Object* hkaSplineCompressedAnimation_TrackCompressionParams_ctor(Object* apArg1)
{
    apArg1->mc = 0x3a83126f;
    apArg1->m8 = 0x3a83126f;
    apArg1->m4 = 0x3a83126f;
    apArg1->m0 = 0x3a83126f;
    apArg1->m14 = 0x30003;
    apArg1->m10 = 0x30003;
    apArg1->m18 = 0x1010101;
    return apArg1;
}
}   // namespace f4m_141ec7b80

// @f4 0x141ec7bb0
// hkaSplineCompressedAnimation::AnimationCompressionParams::AnimationCompressionParams   hkasplinecompressedanimationctor.cpp:32
namespace f4m_141ec7bc0 {
// src: PC_PDB_2019 0x141ec7bc0 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

struct hkBool
{
    hkBool() : unk00(0) {}

    uint8_t unk00;   // 00
    uint8_t pad01[0x1];
};

namespace hkaSplineCompressedAnimation {
class AnimationCompressionParams
{
public:
    AnimationCompressionParams();

    unsigned short m_maxFramesPerBlock;   // 00
    hkBool m_enableSampleSingleTracks;   // 02 hkBool
};
}


hkaSplineCompressedAnimation::AnimationCompressionParams::AnimationCompressionParams()
    : m_maxFramesPerBlock((unsigned short)0x100), m_enableSampleSingleTracks()
{
}
}   // namespace f4m_141ec7bc0

// @f4 0x141ec7bd0
// hkaSplineCompressedAnimation::hkaSplineCompressedAnimation   hkasplinecompressedanimationctor.cpp:40
namespace f4m_141ec7be0 {
extern "C" void* DAT_142e46528;
extern "C" void hkaAnimation_ctor(void* self, const void* other);
extern "C" void hkaSplineCompressedAnimation_TrackCompressionParams_ctor(void* self);
extern "C" void hkaSplineCompressedAnimation_AnimationCompressionParams_ctor(void* self);
extern "C" void hkaSplineCompressedAnimation_initialize(void* self, const void* anim, const void* trackParams, const void* animParams);

struct hkArray {
    void* m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;

    hkArray()
        : m_data(0)
        , m_size(0)
        , m_capacityAndFlags(0x80000000)
    {
    }

    hkArray(int)
        : m_data(0)
        , m_size(0)
        , m_capacityAndFlags(0x80000000)
    {
    }
};

struct TrackCompressionParams {
    uint8_t data[0x20];

    TrackCompressionParams()
    {
        hkaSplineCompressedAnimation_TrackCompressionParams_ctor(this);
    }
};

struct AnimationCompressionParams {
    uint8_t data[0x8];

    AnimationCompressionParams()
    {
        hkaSplineCompressedAnimation_AnimationCompressionParams_ctor(this);
    }
};

struct hkaAnimation {
    void* vftable;
    uint8_t pad8[0x50];

    hkaAnimation(const void* other)
    {
        hkaAnimation_ctor(this, other);
    }
};

struct hkaSplineCompressedAnimation : hkaAnimation {
    hkArray m_58;
    hkArray m_68;
    hkArray m_78;
    hkArray m_88;
    hkArray m_98;

    hkaSplineCompressedAnimation(const void* anim);
};

hkaSplineCompressedAnimation::hkaSplineCompressedAnimation(const void* anim)
    : hkaAnimation(anim)
    , m_58((vftable = &DAT_142e46528, 0))
    , m_68()
    , m_78()
    , m_88()
    , m_98()
{
    TrackCompressionParams trackParams;
    AnimationCompressionParams animParams;
    hkaSplineCompressedAnimation_initialize(this, anim, &trackParams, &animParams);
}
}   // namespace f4m_141ec7be0

// @f4 0x141ec7c90
// hkaSplineCompressedAnimation::hkaSplineCompressedAnimation   hkasplinecompressedanimationctor.cpp:55
namespace f4m_141ec7ca0 {
extern "C" unsigned char DAT_142e46528[];

struct hkArray {
    void* data;
    int32_t size;
    uint32_t capacityAndFlags;

    void init() {
        data = 0;
        size = 0;
        capacityAndFlags = 0x80000000;
    }
};

struct hkaAnimation {
    void* vptr;
    uint64_t f08;
    uint64_t f10;
    uint64_t f18;
    uint64_t f20;
    uint64_t f28;
    uint64_t f30;
    uint64_t f38;
    uint64_t f40;
    uint64_t f48;
    uint64_t f50;
};

struct hkaInterleavedUncompressedAnimation;

struct hkaSplineCompressedAnimation : public hkaAnimation {
    struct TrackCompressionParams;
    struct AnimationCompressionParams;

    hkArray a1;
    hkArray a2;
    hkArray a3;
    hkArray a4;
    hkArray a5;

    hkaSplineCompressedAnimation* ctor(const hkaInterleavedUncompressedAnimation& a, const TrackCompressionParams& b, const AnimationCompressionParams& c);
};

extern "C" void hkaAnimation_ctor(hkaAnimation* self, const hkaAnimation& other);
extern "C" void hkaSplineCompressedAnimation_initialize(hkaSplineCompressedAnimation* self, const hkaInterleavedUncompressedAnimation& a, const hkaSplineCompressedAnimation::TrackCompressionParams& b, const hkaSplineCompressedAnimation::AnimationCompressionParams& c);

struct hkaInterleavedUncompressedAnimation : public hkaAnimation {};

hkaSplineCompressedAnimation* hkaSplineCompressedAnimation::ctor(const hkaInterleavedUncompressedAnimation& a, const TrackCompressionParams& b, const AnimationCompressionParams& c)
{
    hkaAnimation_ctor(this, a);
    vptr = DAT_142e46528;
    a1.init();
    a2.init();
    a3.init();
    a4.init();
    a5.init();
    hkaSplineCompressedAnimation_initialize(this, a, b, c);
    return this;
}
}   // namespace f4m_141ec7ca0

// @f4 0x141ec7e30
// hkaSplineCompressedAnimation::write8   hkasplinecompressedanimationctor.cpp:717
namespace f4m_141ec7e40 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    int mc; // +0xc
};

struct Object2
{
    unsigned char m0; // +0x0
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];
void* hkArrayUtil_reserveMore(void*, Object*, int);

Object2* hkaSplineCompressedAnimation_write8(unsigned char apArg1, Object* apArg2)
{
    if (apArg2->m8 == (apArg2->mc & 0x3fffffff))
    {
        hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, apArg2, 1);
    }
    Object2* sub = (Object2*)((uint8_t*)apArg2->m0 + (__int64)apArg2->m8);
    sub->m0 = apArg1;
    ++apArg2->m8;
    return sub;
}
}   // namespace f4m_141ec7e40

// @f4 0x141ec7e80
// hkaSplineCompressedAnimation::write16   hkasplinecompressedanimationctor.cpp:725
namespace f4m_141ec7e90 {
struct Object_141ec7e90 {
    uint16_t* data;   
    uint32_t size;    
};

void hkaSplineCompressedAnimation_writeZeros(int count);

void hkaSplineCompressedAnimation_write16(uint16_t value, Object_141ec7e90* buffer)
{
    hkaSplineCompressedAnimation_writeZeros(2);
    int index = buffer->size - 2;
    *(uint16_t*)((char*)buffer->data + index) = value;
}
}   // namespace f4m_141ec7e90

// @f4 0x141ec7ec0
// hkaSplineCompressedAnimation::writeReal   hkasplinecompressedanimationctor.cpp:738
namespace f4m_141ec7ed0 {
typedef float hkReal;
typedef unsigned char hkUint8;

template <class T>
class hkArrayBase {
public:
    int getSize() const { return m_size; }
    T& operator[](int i) { return m_data[i]; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkContainerHeapAllocator {};

template <class T, class Allocator>
class hkArray : public hkArrayBase<T> {
};

class hkaSplineCompressedAnimation {
private:
    static void writeZeros(int n, hkArray<hkUint8, hkContainerHeapAllocator>& data);
    static void writeReal(hkReal f, hkArray<hkUint8, hkContainerHeapAllocator>& data);
};

// src: PC_PDB_2019 0x141ec7ed0
void hkaSplineCompressedAnimation::writeReal(hkReal f, hkArray<hkUint8, hkContainerHeapAllocator>& data) {
    writeZeros(sizeof(hkReal), data);
    *reinterpret_cast<hkReal*>(&data[static_cast<int>(data.getSize() - sizeof(hkReal))]) = f;
}
}   // namespace f4m_141ec7ed0

// @f4 0x141ec7f00
// hkaSplineCompressedAnimation::writeZeros   hkasplinecompressedanimationctor.cpp:752
namespace f4m_141ec7f10 {
// Havok 2014.1 hkaSplineCompressedAnimation.h

class hkaSplineCompressedAnimation
{
	private:
		static void writeZeros( int, hkArray< hkUint8 >& );
};

// src: PC_PDB_2019 0x141ec7f10
void hkaSplineCompressedAnimation::writeZeros( int n, hkArray< hkUint8 >& dataInOut )
{
	for ( int i = 0; i < n; i++ )
	{
		dataInOut.pushBack( 0 );
	}
}
}   // namespace f4m_141ec7f10

// @f4 0x141ec7f60
// hkaSplineCompressedAnimation::writeAlign   hkasplinecompressedanimationctor.cpp:763
namespace f4m_141ec7f70 {
// Havok 2014.1 hkaSplineCompressedAnimation.h

class hkaSplineCompressedAnimation
{
	public:
		static void writeAlign( int, hkArray< hkUint8 >& );
};

// src: PC_PDB_2019 0x141ec7f70
void hkaSplineCompressedAnimation::writeAlign( int align, hkArray< hkUint8 >& dataInOut )
{
	while ( dataInOut.getSize() & ( align - 1 ) )
	{
		dataInOut.pushBack( 0 );
	}
}
}   // namespace f4m_141ec7f70

// @f4 0x141ec7fd0
// hkaSplineCompressedAnimation::writeAlignQuaternion   hkasplinecompressedanimationctor.cpp:778
namespace f4m_141ec7fe0 {
// Havok 2014.1 hkaSplineCompressedAnimation.h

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
		};

	private:
		static void writeAlignQuaternion( TrackCompressionParams::RotationQuantization type, hkArray< hkUint8 >& );
};

// byte alignment mask per rotation quantization type (local table of writeAlignQuaternion)
extern "C" const int s_writeAlignQuaternion_mask[];

// src: PC_PDB_2019 0x141ec7fe0
void hkaSplineCompressedAnimation::writeAlignQuaternion( TrackCompressionParams::RotationQuantization type, hkArray< hkUint8 >& dataInOut )
{
	while ( dataInOut.getSize() & s_writeAlignQuaternion_mask[type] )
	{
		dataInOut.pushBack( 0 );
	}
}
}   // namespace f4m_141ec7fe0

// @f4 0x141ec8040
// hkaSplineCompressedAnimation::writeKnots   hkasplinecompressedanimationctor.cpp:683
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141ec8050 {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkaSplineCompressedAnimation {
    static void write16(hkUint16 v, hkArray<hkUint8, hkContainerHeapAllocator>& out);
    static void write8(hkUint8 v, hkArray<hkUint8, hkContainerHeapAllocator>& out);

public:
    char pad[0x14];
    float m_duration;
    char pad2[0x38 - 0x18];
    int m_numFrames;
    char pad3[0x98 - 0x3c];
    hkArray<hkUint8> m_data;

    void hkaSplineCompressedAnimation_writeKnots(int a, int b, const hkArray<float>& knots);
};

void hkaSplineCompressedAnimation::hkaSplineCompressedAnimation_writeKnots(int a, int b, const hkArray<float>& knots) {
    int n = a + b + 1;
    write16((hkUint16)a, m_data);
    write8((hkUint8)b, m_data);
    hkSimdFloat32 dur;
    dur.load<1>(&m_duration);
    hkSimdFloat32 invDur;
    invDur.setReciprocal<HK_ACC_FULL, HK_DIV_SET_ZERO>(dur);
    hkSimdFloat32 numFrames;
    numFrames.setFromInt32(m_numFrames - 1);
    hkSimdFloat32 scale;
    scale.setMul(numFrames, invDur);
    for (int i = 0; i <= n; ++i) {
        hkSimdFloat32 k;
        k.load<1>(&knots[i]);
        k.mul(scale);
        k.add(hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());
        int idx = _mm_cvtsi128_si32(_mm_cvttps_epi32(k.m_real));
        m_data.pushBack((hkUint8)idx);
    }
}
}   // namespace f4m_141ec8050
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141ec8150
// hkaSplineCompressedAnimation::writeRotation   hkasplinecompressedanimationctor.cpp:526
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_141ec8160 {
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf

class hkaAnnotationTrack;
class hkaAnimation : public hkReferencedObject {
public:
  int m_type;
  float m_duration;
  int m_numberOfTransformTracks, m_numberOfFloatTracks;
  const class hkaAnimatedReferenceFrame *m_extractedMotion;
  hkArray<hkaAnnotationTrack> m_annotationTracks;
};
class hkaSplineCompressedAnimation : public hkaAnimation {
public:
  int m_numFrames, m_numBlocks, m_maxFramesPerBlock, m_maskAndQuantizationSize;
  float m_blockDuration, m_blockInverseDuration, m_frameDuration;
  hkArray<unsigned> m_blockOffsets, m_floatBlockOffsets, m_transformOffsets,
      m_floatOffsets;
  hkArray<unsigned char> m_data;
  int m_endian;
  struct TrackCompressionParams {
    enum RotationQuantization {
      POLAR32,
      THREECOMP40,
      THREECOMP48,
      THREECOMP24,
      STRAIGHT16,
      UNCOMPRESSED
    };
  };

private:
  void writeRotation(unsigned char mask,
                     TrackCompressionParams::RotationQuantization type,
                     const hkVector4f &mean, int n,
                     const hkArray<hkVector4f> &P);
};
extern void hkaSplineCompressedAnimation_writeAlignQuaternion(int type, void *data);
extern void hkaSplineCompressedAnimation_writeZeros(int n, void *data);
extern void hkaSplineCompressedAnimation_packQuaternion(int type, const hkQuaternionf *in,
                          unsigned char *out);

// src: PC_PDB_2019 0x141ec8160
void hkaSplineCompressedAnimation::writeRotation(
    unsigned char mask, TrackCompressionParams::RotationQuantization type,
    const hkVector4f &mean, int n, const hkArray<hkVector4f> &P) {
  if (mask & 0xf0) {
    hkaSplineCompressedAnimation_writeAlignQuaternion(type, &m_data);
    int size;
    switch (type) {
    case TrackCompressionParams::POLAR32:
      size = 4;
      break;
    case TrackCompressionParams::THREECOMP40:
      size = 5;
      break;
    case TrackCompressionParams::THREECOMP48:
      size = 6;
      break;
    case TrackCompressionParams::THREECOMP24:
      size = 3;
      break;
    case TrackCompressionParams::STRAIGHT16:
      size = 2;
      break;
    case TrackCompressionParams::UNCOMPRESSED:
      size = 16;
      break;
    default:
      size = 0;
      break;
    }
    for (int i = 0; i <= n; ++i) {
      hkQuaternionf normalized;
      normalized.m_vec = P[i];
      normalized.normalize();
      hkaSplineCompressedAnimation_writeZeros(size, &m_data);
      hkaSplineCompressedAnimation_packQuaternion(type, &normalized,
                    m_data.begin() + (m_data.getSize() - size));
    }
  } else if (mask & 0xf) {
    hkaSplineCompressedAnimation_writeAlignQuaternion(type, &m_data);
    int size;
    switch (type) {
    case TrackCompressionParams::POLAR32:
      size = 4;
      break;
    case TrackCompressionParams::THREECOMP40:
      size = 5;
      break;
    case TrackCompressionParams::THREECOMP48:
      size = 6;
      break;
    case TrackCompressionParams::THREECOMP24:
      size = 3;
      break;
    case TrackCompressionParams::STRAIGHT16:
      size = 2;
      break;
    case TrackCompressionParams::UNCOMPRESSED:
      size = 16;
      break;
    default:
      size = 0;
      break;
    }
    hkQuaternionf normalized;
    normalized.m_vec = mean;
    normalized.normalize();
    hkaSplineCompressedAnimation_writeZeros(size, &m_data);
    hkaSplineCompressedAnimation_packQuaternion(type, &normalized,
                  m_data.begin() + (m_data.getSize() - size));
  }
}
}   // namespace f4m_141ec8160
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x141ec83a0
// hkaSplineCompressedAnimation::writePoints   hkasplinecompressedanimationctor.cpp:575
namespace f4m_141ec83b0 {
// Base animation class: only its size (56 bytes) is known here.
class hkaAnimation : public hkReferencedObject
{
public:
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
    uint64_t uiUnknown20;   // meaning unknown
    uint64_t uiUnknown28;   // meaning unknown
    uint64_t uiUnknown30;   // meaning unknown
};

class hkaSplineCompressedAnimation : public hkaAnimation
{
public:
    struct TrackCompressionParams
    {
        // Enumerator names are guesses (not in symbols); 0 selects the 8-bit packing.
        enum ScalarQuantization
        {
            kQuantize8,
            kQuantize16
        };
    };

private:
    void writePoints(unsigned char mask, TrackCompressionParams::ScalarQuantization type, const hkVector4f& mean,
                     const hkVector4f& minp, const hkVector4f& maxp, int n, hkArray<hkVector4f, hkContainerHeapAllocator>& P);

    static void write8(unsigned char value, hkArray<unsigned char, hkContainerHeapAllocator>& data);
    static void write16(unsigned short value, hkArray<unsigned char, hkContainerHeapAllocator>& data);
    static void writeReal(float value, hkArray<unsigned char, hkContainerHeapAllocator>& data);
    static void writeAlign(int alignment, hkArray<unsigned char, hkContainerHeapAllocator>& data);
    static unsigned char pack8(float minValue, float maxValue, float value);
    static unsigned short pack16(float minValue, float maxValue, float value);

public:
    int m_numFrames;
    int m_numBlocks;
    int m_maxFramesPerBlock;
    int m_maskAndQuantizationSize;
    float m_blockDuration;
    float m_blockInverseDuration;
    float m_frameDuration;
    hkArray<unsigned int, hkContainerHeapAllocator> m_blockOffsets;
    hkArray<unsigned int, hkContainerHeapAllocator> m_floatBlockOffsets;
    hkArray<unsigned int, hkContainerHeapAllocator> m_transformOffsets;
    hkArray<unsigned int, hkContainerHeapAllocator> m_floatOffsets;
    hkArray<unsigned char, hkContainerHeapAllocator> m_data;
    int m_endian;
};

// src: PC_PDB_2019 0x141ec83b0
void hkaSplineCompressedAnimation::writePoints(unsigned char mask, TrackCompressionParams::ScalarQuantization type,
                                               const hkVector4f& mean, const hkVector4f& minp, const hkVector4f& maxp,
                                               int n, hkArray<hkVector4f, hkContainerHeapAllocator>& P)
{
    writeAlign(4, m_data);

    // Ranged components store their bounds; static components store only their mean.
    for (int i = 0; i < 3; i++)
    {
        if (mask & (1 << (i + 4)))
        {
            writeReal(minp(i), m_data);
            writeReal(maxp(i), m_data);
        }
        else if (mask & (1 << i))
        {
            writeReal(mean(i), m_data);
        }
    }

    if (mask & 0xf0)
    {
        for (int point = 0; point <= n; point++)
        {
            for (int i = 0; i < 3; i++)
            {
                if (mask & (1 << (i + 4)))
                {
                    if (type == TrackCompressionParams::kQuantize8)
                    {
                        write8(pack8(minp(i), maxp(i), P[point](i)), m_data);
                    }
                    else
                    {
                        write16(pack16(minp(i), maxp(i), P[point](i)), m_data);
                    }
                }
            }
        }
    }
}
}   // namespace f4m_141ec83b0

// @f4 0x141ec95f0
// hkaSplineCompressedAnimation::deinterleaveTransform   hkasplinecompressedanimationctor.cpp:404
namespace f4m_141ec9600 {
class hkaSplineCompressedAnimation
{
private:
    static void deinterleaveTransform(const hkQsTransformf* xform, int numTracks, int numFrames,
        int offset, int track, hkArray<hkVector4f, hkContainerHeapAllocator>& tOut,
        hkArray<hkVector4f, hkContainerHeapAllocator>& qOut,
        hkArray<hkVector4f, hkContainerHeapAllocator>& sOut);
};

// src: PC_PDB_2019 0x141ec9600
void hkaSplineCompressedAnimation::deinterleaveTransform(
    const hkQsTransformf* xform, int numTracks, int numFrames, int offset, int track,
    hkArray<hkVector4f, hkContainerHeapAllocator>& tOut,
    hkArray<hkVector4f, hkContainerHeapAllocator>& qOut,
    hkArray<hkVector4f, hkContainerHeapAllocator>& sOut)
{
    for (int frame = 0; frame < numFrames; ++frame)
    {
        int index = numTracks * offset + track + frame * numTracks;
        tOut[frame] = xform[index].m_translation;
        tOut[frame].zeroComponent<3>();
        qOut[frame] = xform[index].m_rotation.m_vec;
        sOut[frame] = xform[index].m_scale;
        sOut[frame].zeroComponent<3>();
    }
}
}   // namespace f4m_141ec9600

// @f4 0x141ec96c0
// hkaSplineCompressedAnimation::deinterleaveFloat   hkasplinecompressedanimationctor.cpp:431
namespace f4m_141ec96d0 {
// Copies one track's channel out of interleaved frame data into the x lane of each output vector,
// clearing the other lanes.
void hkaSplineCompressedAnimation_deinterleaveFloat(const float* data, int numTracks, int numFrames, int offset, int track,
                   hkArray<hkVector4f, hkContainerHeapAllocator>& out)
{
    for (int frame = 0; frame < numFrames; frame++)
    {
        hkSimdFloat32 value;
        value.load<1>(&data[(offset + frame) * numTracks + track]);
        out[frame].setZero();
        out[frame].setComponent<0>(value);
    }
}
}   // namespace f4m_141ec96d0

// @f4 0x141ec9730
// hkaSplineCompressedAnimation::packQuantizationTypes   hkasplinecompressedanimationctor.cpp:792
namespace f4m_141ec9740 {
// The spline-compressed animation type; the shared headers do not carry it yet.
class hkaSplineCompressedAnimation
{
public:
    struct TrackCompressionParams
    {
        enum ScalarQuantization
        {
            SCALAR_QUANTIZATION_8 = 0
        };

        enum RotationQuantization
        {
            ROTATION_QUANTIZATION_32 = 0
        };
    };

private:
    static unsigned char packQuantizationTypes(TrackCompressionParams::ScalarQuantization translation,
                                               TrackCompressionParams::RotationQuantization rotation,
                                               TrackCompressionParams::ScalarQuantization scale);
};

// src: PC_PDB_2019 0x141ec9740
unsigned char hkaSplineCompressedAnimation::packQuantizationTypes(
    hkaSplineCompressedAnimation::TrackCompressionParams::ScalarQuantization translation,
    hkaSplineCompressedAnimation::TrackCompressionParams::RotationQuantization rotation,
    hkaSplineCompressedAnimation::TrackCompressionParams::ScalarQuantization scale)
{
    return static_cast<unsigned char>((((scale << 4) | rotation) << 2) | translation);
}
}   // namespace f4m_141ec9740

// @f4 0x141ec9750
// hkaSplineCompressedAnimation::packMaskAndQuantizationType   hkasplinecompressedanimationctor.cpp:804
namespace f4m_141ec9760 {
class hkaSplineCompressedAnimation
{
public:
    struct TrackCompressionParams
    {
        enum ScalarQuantization
        {
            BITS8 = 0,
            BITS16 = 1
        };
    };

    static unsigned char packMaskAndQuantizationType(unsigned char mask, TrackCompressionParams::ScalarQuantization floatQuatization);
};

// Packs a track mask and its float quantization type into one byte:
// the quantization type is shifted up one bit and OR-ed with the mask.
// src: PC_PDB_2019 0x141ec9760
unsigned char hkaSplineCompressedAnimation::packMaskAndQuantizationType(unsigned char mask, TrackCompressionParams::ScalarQuantization floatQuatization)
{
    return (unsigned char)(mask | ((unsigned char)floatQuatization << 1));
}
}   // namespace f4m_141ec9760

// @f4 0x141ec9760
// hkaSplineCompressedAnimation::pack8   hkasplinecompressedanimationctor.cpp:843
namespace f4m_141ec9770 {
class hkaSplineCompressedAnimation
{
    static hkUint8 pack8(float minp, float maxp, float val);
};

// src: PC_PDB_2019 0x141ec9770
hkUint8 hkaSplineCompressedAnimation::pack8(float minp, float maxp, float val)
{
    const hkSimdFloat32 low = hkSimdFloat32::fromFloat(minp);
    const hkSimdFloat32 high = hkSimdFloat32::fromFloat(maxp);
    const hkSimdFloat32 value = hkSimdFloat32::fromFloat(val);
    const hkSimdFloat32 normalized = (value - low) / (high - low);
    const hkSimdFloat32 scaled = normalized * hkSimdFloat32::getConstant<HK_QUADREAL_255>();
    int result;
    scaled.storeSaturateInt32(&result);
    return static_cast<hkUint8>(result);
}
}   // namespace f4m_141ec9770

// @f4 0x141ec97d0
// hkaSplineCompressedAnimation::pack16   hkasplinecompressedanimationctor.cpp:863
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141ec97e0 {
// hkaSplineCompressedAnimation::pack16  // src: PC_PDB_2019 0x141ec97e0
// Written after the Havok 2014.1.0 SDK (Animation/Animation/Animation/SplineCompressed/hkaSplineCompressedAnimation.h).
// Quantizes val within [minp, maxp] to 16 bits.
#define HK_DISABLE_MATH_CONSTRUCTORS   // this unit's own setting; the shared header asks such a unit to define it first

// src: Havok 2014.1.0 SDK, Animation/Animation/Animation/SplineCompressed/hkaSplineCompressedAnimation.h (the member
// this file defines); a private stand-in until include/ has the class
class hkaSplineCompressedAnimation
{
	private:
		static hkUint16 pack16( hkReal minp, hkReal maxp, hkReal val );
};

// src: Havok 2014.1.0 SDK, hkaAnimation.lib (hkaSplineCompressedAnimationCtor.obj): the .cpp is not shipped; the body
// follows its debug build (statement order, calls and variable names)
hkUint16 hkaSplineCompressedAnimation::pack16( hkReal minp, hkReal maxp, hkReal val )
{
	hkSimdReal mi = hkSimdReal::fromFloat( minp );
	hkSimdReal ma = hkSimdReal::fromFloat( maxp );
	hkSimdReal v = hkSimdReal::fromFloat( val );

	hkSimdReal d = ( v - mi ) / ( ma - mi ) * hkSimdReal::fromFloat( 65535.0f );
	hkUint16 i; d.storeSaturateUint16( &i );

	return i;
}
}   // namespace f4m_141ec97e0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141ec9850
// hkaSplineCompressedAnimation::packQuaternion   hkasplinecompressedanimationctor.cpp:818
namespace f4m_141ec9860 {
void hkaSignedQuaternion_packSignedQuaternion32(void* a, void* b);
void hkaSignedQuaternion_packSignedQuaternion40(void* a, void* b);
void hkaSignedQuaternion_packSignedQuaternion48(void* a, void* b);
void hkaSignedQuaternion_packSignedQuaternion24(void* a, void* b);
void hkaSignedQuaternion_packSignedQuaternion16(void* a, void* b);
void hkaSignedQuaternion_packSignedQuaternion128(void* a, void* b);

void hkaSplineCompressedAnimation_packQuaternion(int kind, void* a, void* b)
{
    switch (kind)
    {
    case 0: hkaSignedQuaternion_packSignedQuaternion32(a, b); break;
    case 1: hkaSignedQuaternion_packSignedQuaternion40(a, b); break;
    case 2: hkaSignedQuaternion_packSignedQuaternion48(a, b); break;
    case 3: hkaSignedQuaternion_packSignedQuaternion24(a, b); break;
    case 4: hkaSignedQuaternion_packSignedQuaternion16(a, b); break;
    case 5: hkaSignedQuaternion_packSignedQuaternion128(a, b); break;
    }
}
}   // namespace f4m_141ec9860

// @f4 0x141ec98e0
// hkaSplineCompressedAnimation::handleEndianQuaternion   hkasplinecompressedanimationctor.cpp:916
namespace f4m_141ec98f0 {
void hkaSignedQuaternion_handleEndianSignedQuaternion32(void* arg);
void hkaSignedQuaternion_handleEndianSignedQuaternion40(void* arg);
void hkaSignedQuaternion_handleEndianSignedQuaternion48(void* arg);
void hkaSignedQuaternion_handleEndianSignedQuaternion24(void* arg);
void hkaSignedQuaternion_handleEndianSignedQuaternion16(void* arg);
void hkaSignedQuaternion_handleEndianSignedQuaternion128(void* arg);

void hkaSplineCompressedAnimation_handleEndianQuaternion(int index, void* arg)
{
    switch (index)
    {
    case 0: hkaSignedQuaternion_handleEndianSignedQuaternion32(arg); break;
    case 1: hkaSignedQuaternion_handleEndianSignedQuaternion40(arg); break;
    case 2: hkaSignedQuaternion_handleEndianSignedQuaternion48(arg); break;
    case 3: hkaSignedQuaternion_handleEndianSignedQuaternion24(arg); break;
    case 4: hkaSignedQuaternion_handleEndianSignedQuaternion16(arg); break;
    case 5: hkaSignedQuaternion_handleEndianSignedQuaternion128(arg); break;
    }
}
}   // namespace f4m_141ec98f0

// @f4 0x141ec9950
// hkaSplineCompressedAnimation::isStatic   hkasplinecompressedanimationctor.cpp:451
namespace f4m_141ec9960 {
// src: PC_PDB_2019 0x141ec9960
class hkVector4f
{
public:
    __m128 m_quad;
};

__forceinline __m128 quadFabs_141ec9960(__m128 v)
{
    return _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(v), 1), 1));
}

class hkaSplineCompressedAnimation
{
private:
    static unsigned char isStatic(const hkVector4f& mean, const hkVector4f& minp, const hkVector4f& maxp, float tol, const hkVector4f& I);
};

unsigned char hkaSplineCompressedAnimation::isStatic(const hkVector4f& mean, const hkVector4f& minp, const hkVector4f& maxp, float tol, const hkVector4f& I)
{
    __m128 t = _mm_set1_ps(tol);
    __m128 dI = quadFabs_141ec9960(_mm_sub_ps(mean.m_quad, I.m_quad));
    __m128 dMin = quadFabs_141ec9960(_mm_sub_ps(mean.m_quad, minp.m_quad));
    __m128 dMax = quadFabs_141ec9960(_mm_sub_ps(mean.m_quad, maxp.m_quad));
    int staticMask = _mm_movemask_ps(_mm_and_ps(_mm_cmple_ps(dMin, t), _mm_cmple_ps(dMax, t)));
    int nonIdentityMask = _mm_movemask_ps(_mm_cmplt_ps(t, dI));
    unsigned char mask = 0;
    for (int i = 0; i < 4; i++)
    {
        if (staticMask & (1 << i))
        {
            if (nonIdentityMask & (1 << i))
                mask |= (unsigned char)(1 << i);
        }
        else
        {
            mask |= (unsigned char)(1 << (i + 4));
        }
    }
    return mask;
}
}   // namespace f4m_141ec9960

// @f4 0x141ec9a70
// hkaSplineCompressedAnimation::getMin   hkasplinecompressedanimationctor.cpp:646
namespace f4m_141ec9a80 {
class hkVector4f {
public:
    void setMin(const hkVector4f& a, const hkVector4f& b) { m_quad = _mm_min_ps(a.m_quad, b.m_quad); }

    __m128 m_quad;
};

template <class T>
class hkArrayBase {
public:
    int getSize() const { return m_size; }
    const T& operator[](int i) const { return m_data[i]; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkContainerHeapAllocator {};

template <class T, class Allocator>
class hkArray : public hkArrayBase<T> {
};

class hkaSplineCompressedAnimation {
private:
    static hkVector4f getMax(const hkArray<hkVector4f, hkContainerHeapAllocator>& P);
};

// src: PC_PDB_2019 0x141ec9a80
hkVector4f hkaSplineCompressedAnimation::getMax(const hkArray<hkVector4f, hkContainerHeapAllocator>& P) {
    hkVector4f r = P[0];
    for (int i = 1; i < P.getSize(); i++) {
        r.setMin(r, P[i]);
    }
    return r;
}
}   // namespace f4m_141ec9a80

// @f4 0x141ec9ab0
// hkaSplineCompressedAnimation::getMax   hkasplinecompressedanimationctor.cpp:663
namespace f4m_141ec9ac0 {
class hkVector4f {
public:
    void setMax(const hkVector4f& a, const hkVector4f& b) { m_quad = _mm_max_ps(a.m_quad, b.m_quad); }

    __m128 m_quad;
};

template <class T>
class hkArrayBase {
public:
    int getSize() const { return m_size; }
    const T& operator[](int i) const { return m_data[i]; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkContainerHeapAllocator {};

template <class T, class Allocator>
class hkArray : public hkArrayBase<T> {
};

class hkaSplineCompressedAnimation {
private:
    static hkVector4f hkaSplineCompressedAnimation_getMax(const hkArray<hkVector4f, hkContainerHeapAllocator>& P);
};

// getMax in the 2019 symbols; that name is currently bound to 0x141ec9a80, so the placeholder is kept until it is rebound.
hkVector4f hkaSplineCompressedAnimation::hkaSplineCompressedAnimation_getMax(const hkArray<hkVector4f, hkContainerHeapAllocator>& P) {
    hkVector4f r = P[0];
    for (int i = 1; i < P.getSize(); i++) {
        r.setMax(r, P[i]);
    }
    return r;
}
}   // namespace f4m_141ec9ac0

// @f4 0x141ec9af0
// hkaSplineCompressedAnimation::handleEndian   hkasplinecompressedanimationctor.cpp:934
namespace f4m_141ec9b00 {
void hkaSplineCompressedAnimation_handleEndianScalar(uint8_t, uint32_t, uint8_t * *);
void hkaSplineCompressedAnimation_handleEndianRotation(uint8_t, uint32_t, uint8_t * *);

void hkaSplineCompressedAnimation_handleEndian(uint8_t *self)
{
    if (*(int *)(self + 0xa8) != 0) {
        for (int i = 0; i < *(int *)(self + 0x3c); i++) {
            uint8_t *p = (*(uint32_t **)(self + 0x58))[i] + *(uint8_t **)(self + 0x98);
            uint8_t *out = p + *(int *)(self + 0x44);
            for (int j = 0; j < *(int *)(self + 0x18); j++) {
                uint8_t b = *p++;
                hkaSplineCompressedAnimation_handleEndianScalar(*p++, b & 3, &out);
                hkaSplineCompressedAnimation_handleEndianRotation(*p++, b >> 2 & 0xf, &out);
                hkaSplineCompressedAnimation_handleEndianScalar(*p++, b >> 6, &out);
            }
            for (int j = 0; j < *(int *)(self + 0x1c); j++) {
                uint8_t b = *p++;
                hkaSplineCompressedAnimation_handleEndianScalar(b & 0xf9, b >> 1 & 3, &out);
            }
        }
        *(uint32_t *)(self + 0xa8) = 0;
    }
}
}   // namespace f4m_141ec9b00

// @f4 0x141ec9c30
// hkaSplineCompressedAnimation::reverseEndian   hkasplinecompressedanimationctor.cpp:882
namespace f4m_141ec9c40 {
namespace hkAlgorithm { template <class T> inline void swap(T& a, T& b) { T t = a; a = b; b = t; } }
class hkaSplineCompressedAnimation {
    static void reverseEndian(int bytes, unsigned char*& dataInOut);
};

// src: PC_PDB_2019 0x141ec9c40
void hkaSplineCompressedAnimation::reverseEndian(int bytes, unsigned char*& dataInOut) {
    if (bytes == 1) {
    } else if (bytes == 2) {
        hkAlgorithm::swap(dataInOut[0], dataInOut[1]);
    } else if (bytes == 4) {
        hkAlgorithm::swap(dataInOut[0], dataInOut[3]);
        hkAlgorithm::swap(dataInOut[1], dataInOut[2]);
    } else if (bytes == 8) {
        hkAlgorithm::swap(dataInOut[0], dataInOut[7]);
        hkAlgorithm::swap(dataInOut[1], dataInOut[6]);
        hkAlgorithm::swap(dataInOut[2], dataInOut[5]);
        hkAlgorithm::swap(dataInOut[3], dataInOut[4]);
    }
    dataInOut += bytes;
}
}   // namespace f4m_141ec9c40

// @f4 0x141ec9ce0
// hkaSplineCompressedAnimation::handleEndianScalar   hkasplinecompressedanimationctor.cpp:990
namespace f4m_141ec9cf0 {
int hkaSplineCompressedAnimation_handleEndianKnots(uint8_t flag, void* arg);
void hkaSplineCompressedAnimation_handleEndianScalarControlPoints(uint8_t flag, int value, int count, void* out);

void hkaSplineCompressedAnimation_handleEndianScalar(uint8_t flag, int count, uint64_t* out)
{
    if (!flag)
        return;

    int value = hkaSplineCompressedAnimation_handleEndianKnots(flag, out);
    hkaSplineCompressedAnimation_handleEndianScalarControlPoints(flag, value, count, out);

    *out = (*out + 3) & ~(uint64_t)3;
}
}   // namespace f4m_141ec9cf0

// @f4 0x141ec9d40
// hkaSplineCompressedAnimation::handleEndianRotation   hkasplinecompressedanimationctor.cpp:1009
namespace f4m_141ec9d50 {
int hkaSplineCompressedAnimation_handleEndianKnots(uint8_t flag, void* arg);
void hkaSplineCompressedAnimation_handleEndianRotationControlPoints(uint8_t flag, int value, int count, void* out);

void hkaSplineCompressedAnimation_handleEndianRotation(uint8_t flag, int count, uint64_t* out)
{
    if (!flag)
        return;

    int value = hkaSplineCompressedAnimation_handleEndianKnots(flag, out);
    hkaSplineCompressedAnimation_handleEndianRotationControlPoints(flag, value, count, out);

    *out = (*out + 3) & ~(uint64_t)3;
}
}   // namespace f4m_141ec9d50

// @f4 0x141ec9da0
// hkaSplineCompressedAnimation::handleEndianKnots   hkasplinecompressedanimationctor.cpp:1028
namespace f4m_141ec9db0 {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    unsigned short m0; // +0x0
    unsigned char m2; // +0x2
    unsigned char m3; // +0x3
};

void hkaSplineCompressedAnimation_reverseEndian(int, void*);

int hkaSplineCompressedAnimation_handleEndianKnots(unsigned char apArg1, Object* apArg2)
{
    if ((apArg1 & 0xf0) != 0)
    {
        hkaSplineCompressedAnimation_reverseEndian(2, apArg2);
        int value = ((Object2*)((uint8_t*)apArg2->m0 - 0x2))->m0;
        apArg2->m0 = (Object2*)((uint8_t*)(&((Object2*)((uint8_t*)apArg2->m0 - 0x2))->m3) + ((__int64)(((((Object2*)((uint8_t*)apArg2->m0 - 0x2))->m2) + 2) + (((Object2*)((uint8_t*)apArg2->m0 - 0x2))->m0))));
        return value;
    }
    return -1;
}
}   // namespace f4m_141ec9db0

// @f4 0x141ec9df0
// hkaSplineCompressedAnimation::handleEndianScalarControlPoints   hkasplinecompressedanimationctor.cpp:1063
namespace f4m_141ec9e00 {
// src: PC_PDB_2019 0x141ec9e00
class hkaSplineCompressedAnimation
{
public:
    struct TrackCompressionParams
    {
        // src: Reasoned names for the one-byte and two-byte quantization formats.
        enum ScalarQuantization
        {
            BITS8,
            BITS16
        };
    };

private:
    // src: PC_PDB_2019 0x141ec9c40
    static void reverseEndian(int size, unsigned char*& dataInOut);
    static void handleEndianScalarControlPoints(
        unsigned char mask, int n, TrackCompressionParams::ScalarQuantization type, unsigned char*& dataInOut);
};

// src: PC_PDB_2019 0x141ec9e00
void hkaSplineCompressedAnimation::handleEndianScalarControlPoints(
    unsigned char mask, int n, TrackCompressionParams::ScalarQuantization type, unsigned char*& dataInOut)
{
    if (mask == 0)
        return;

    dataInOut = reinterpret_cast<unsigned char*>((reinterpret_cast<uintptr_t>(dataInOut) + 3) & ~uintptr_t(3));

    int splineChannelCount = 0;
    for (int channel = 0; channel < 3; ++channel)
    {
        if (mask & (1 << (channel + 4)))
        {
            reverseEndian(4, dataInOut);
            reverseEndian(4, dataInOut);
            ++splineChannelCount;
        }
        else if (mask & (1 << channel))
        {
            reverseEndian(4, dataInOut);
        }
    }

    if (splineChannelCount != 0)
    {
        const int controlPointSize = type == TrackCompressionParams::BITS8 ? 1 : 2;
        for (int point = 0; point <= n; ++point)
        {
            for (int channel = 0; channel < splineChannelCount; ++channel)
                reverseEndian(controlPointSize, dataInOut);
        }
    }
}
}   // namespace f4m_141ec9e00

// @f4 0x141ec9ef0
// hkaSplineCompressedAnimation::handleEndianRotationControlPoints   hkasplinecompressedanimationctor.cpp:1119
namespace f4m_141ec9f00 {
enum RotationQuantization_141ec9f00 {
    RQ_POLAR_BITS8_141ec9f00,
    RQ_POLAR_BITS16_141ec9f00,
    RQ_SINGLE_FLOAT_141ec9f00,
    RQ_DOUBLE_FLOAT_141ec9f00,
    RQ_QUATERNION8_141ec9f00,
    RQ_QUATERNION16_141ec9f00
};

static inline void KeepCase_141ec9f00(int) {}

void hkaSplineCompressedAnimation_handleEndianQuaternion(RotationQuantization_141ec9f00 quantization, uint8_t* data);

void hkaSplineCompressedAnimation_handleEndianRotationControlPoints(uint8_t flags, int count, RotationQuantization_141ec9f00 quantization, uint8_t*& data)
{
    if (flags == 0)
        return;

    switch (quantization) {
    case RQ_QUATERNION8_141ec9f00:
    case RQ_SINGLE_FLOAT_141ec9f00:
        (&data)[0] = reinterpret_cast<uint8_t*>((reinterpret_cast<uintptr_t>(data) + 1) & ~static_cast<uintptr_t>(1));
        break;
    case RQ_POLAR_BITS8_141ec9f00:
    case RQ_QUATERNION16_141ec9f00:
        (&data)[0] = reinterpret_cast<uint8_t*>((reinterpret_cast<uintptr_t>(data) + 3) & ~static_cast<uintptr_t>(3));
        break;
    case RQ_POLAR_BITS16_141ec9f00:
        KeepCase_141ec9f00(1);
        break;
    case RQ_DOUBLE_FLOAT_141ec9f00:
        KeepCase_141ec9f00(3);
        break;
    default:
        KeepCase_141ec9f00(-1);
        break;
    }

    if ((flags & 0xf0) != 0) {
        if (count >= 0) {
            for (int index = 0; index <= count; ++index) {
                hkaSplineCompressedAnimation_handleEndianQuaternion(quantization, data);
                int advance;
                switch (quantization) {
                case RQ_POLAR_BITS8_141ec9f00: advance = 4; break;
                case RQ_POLAR_BITS16_141ec9f00: advance = 5; break;
                case RQ_SINGLE_FLOAT_141ec9f00: advance = 6; break;
                case RQ_DOUBLE_FLOAT_141ec9f00: advance = 3; break;
                case RQ_QUATERNION8_141ec9f00: advance = 2; break;
                case RQ_QUATERNION16_141ec9f00: advance = 16; break;
                default: advance = 0; break;
                }
                data += advance;
            }
        }
    } else {
        hkaSplineCompressedAnimation_handleEndianQuaternion(quantization, data);
        int advance;
        switch (quantization) {
        case RQ_POLAR_BITS8_141ec9f00: advance = 4; break;
        case RQ_POLAR_BITS16_141ec9f00: advance = 5; break;
        case RQ_SINGLE_FLOAT_141ec9f00: advance = 6; break;
        case RQ_DOUBLE_FLOAT_141ec9f00: advance = 3; break;
        case RQ_QUATERNION8_141ec9f00: advance = 2; break;
        case RQ_QUATERNION16_141ec9f00: advance = 16; break;
        default: advance = 0; break;
        }
        data += advance;
    }
}
}   // namespace f4m_141ec9f00

// @f4 0x141eca250
// hkArray<float,hkContainerHeapAllocator>::hkArray<float,hkContainerHeapAllocator>   hkarray.inl:540
namespace f4m_141eca260 {
class Object_141ecc360;

// The heap every buffer's block comes from.
class Allocator;

extern Object_141ecc360 hkContainerHeapAllocator_s_alloc;

// The heap's interface as this function uses it: a virtual buffer request that
// takes the wanted byte count and writes back the byte count it handed out.
class BufferHeap_141eca260 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void* unk18(int& byteCount);
};

// A block of 32-bit items with its item count and its capacity, whose top bit
// says the block is not the array's to free.
struct ItemArray_141eca260 {
    enum { kNotOwned = 0x80000000 };

    // Requests room for count items; count comes back as the room really given.
    static uint32_t* Allocate(BufferHeap_141eca260& heap, int& count)
    {
        int byteCount = count * static_cast<int>(sizeof(uint32_t));
        uint32_t* block = static_cast<uint32_t*>(heap.unk18(byteCount));
        count = byteCount / static_cast<int>(sizeof(uint32_t));
        return block;
    }

    uint32_t* data;
    int size;
    int capacityAndFlags;
};

// Builds an array of count items in a block from the heap and returns it.
ItemArray_141eca260* hkArray_ctor(ItemArray_141eca260* array, int count)
{
    array->data = 0;
    array->size = 0;
    array->capacityAndFlags = static_cast<int>(ItemArray_141eca260::kNotOwned);
    int size = count;
    uint32_t* block = count != 0
        ? ItemArray_141eca260::Allocate(*reinterpret_cast<BufferHeap_141eca260*>(reinterpret_cast<Allocator*>(&hkContainerHeapAllocator_s_alloc)), count)
        : 0;
    array->size = size;
    array->data = block;
    array->capacityAndFlags = count != 0 ? count : static_cast<int>(ItemArray_141eca260::kNotOwned);
    return array;
}
}   // namespace f4m_141eca260

// @f4 0x141eca360
// hkArray<hkaSplineCompressedAnimation::TrackCompressionParams,hkContainerHeapAllocator>::~hkArray<hkaSplineCompressedAnimation::TrackCompressionParams,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141eca370 {
// src: PC_PDB_2019 0x141eca370
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

struct Elem_141eca370
{
	char m_pad[28];
};

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void clearAndDeallocate();
};

// src: PC_PDB_2019 0x141eca370
template <typename T, typename A>
void hkArray<T, A>::clearAndDeallocate()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template void hkArray<Elem_141eca370, hkContainerHeapAllocator>::clearAndDeallocate();
}   // namespace f4m_141eca370

// @f4 0x141eca3d0
// hkaSplineCompressedAnimation::PerTrackCompressionParams::~PerTrackCompressionParams
namespace f4m_141eca3e0 {
class Object_141ecc360;

class MemoryAllocator_141eca3e0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t size);
};

struct Block_141eca3e0 {
    void* data;             
    uint32_t size;          
    uint32_t capacity;      
};

struct TripleArray_141eca3e0 {
    Block_141eca3e0 blocks[3];  
};

extern Object_141ecc360 hkContainerHeapAllocator_s_alloc;

static inline MemoryAllocator_141eca3e0* Allocator_141eca3e0()
{
    return reinterpret_cast<MemoryAllocator_141eca3e0*>(reinterpret_cast<uint8_t*>(&hkContainerHeapAllocator_s_alloc));
}

static inline void ClearBlock_141eca3e0(Block_141eca3e0* block, uint32_t itemSize)
{
    uint32_t capacity = block->capacity;
    block->size = 0;
    if ((int)capacity >= 0)
        Allocator_141eca3e0()->unk20(block->data, (capacity & 0x3fffffff) * itemSize);
    block->data = 0;
    block->capacity = 0x80000000;
}

void hkaSplineCompressedAnimation_PerTrackCompressionParams_dtor(TripleArray_141eca3e0* array)
{
    ClearBlock_141eca3e0(&array->blocks[2], 4);
    ClearBlock_141eca3e0(&array->blocks[1], 4);
    ClearBlock_141eca3e0(&array->blocks[0], 28);
}
}   // namespace f4m_141eca3e0

// @f4 0x141eca4b0
// hkArrayBase<hkaSplineCompressedAnimation::TrackCompressionParams>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141eca4c0 {
// Havok's array base: storage, size and capacity with a "do not deallocate" flag; the allocator is passed
// to every operation that allocates or frees.

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);

    template <class T>
    void _bufFree(T* p, int numElements) { bufFree(p, numElements * int(sizeof(T))); }
};

namespace hkArrayUtil
{
// Destroys n elements, last first.
template <class T>
__forceinline void destruct(T* ptr, int numElements)
{
    for (int i = numElements - 1; i >= 0; --i)
        ptr[i].~T();
}
}

template <class T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void _clearAndDeallocate(hkMemoryAllocator& alloc);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T>
__forceinline void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        alloc._bufFree<T>(m_data, getCapacity());
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

class hkaSplineCompressedAnimation
{
public:
    struct TrackCompressionParams
    {
    public:
        int unk00;
        int unk04;
        int unk08;
        int unk0C;
        int unk10;
        int unk14;
        int unk18;
    };
};

// src: PC_PDB_2019 0x141eca4c0
template <>
void hkArrayBase<hkaSplineCompressedAnimation::TrackCompressionParams>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        alloc._bufFree<hkaSplineCompressedAnimation::TrackCompressionParams>(m_data, getCapacity());
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_141eca4c0

// @f4 0x141eca510
// hkArrayBase<hkaSplineCompressedAnimation::TrackCompressionParams>::_pushBack   hkarray.inl:274
namespace f4m_141eca520 {
struct Object_141eca520
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
};

struct EntryArray_141eca520
{
    Object_141eca520* data;
    int32_t size;
    uint32_t capacityBits;
};

void hkArrayUtil_reserveMore(void* lock, EntryArray_141eca520* array, int itemSize);

void hkArrayBase_pushBack(EntryArray_141eca520* array, void* lock, const Object_141eca520* entry)
{
    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        hkArrayUtil_reserveMore(lock, array, 0x1c);

    Object_141eca520* slot = &array->data[array->size];
    if (slot != 0)
        *slot = *entry;

    ++array->size;
}
}   // namespace f4m_141eca520

// @f4 0x141eca600
// hkArray<hkaSplineCompressedAnimation::TrackCompressionParams,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141eca610 {
// src: PC_PDB_2019 0x141eca610
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

struct Elem_141eca610
{
	char m_pad[28];
};

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void clearAndDeallocate();
};

// src: PC_PDB_2019 0x141eca610
template <typename T, typename A>
void hkArray<T, A>::clearAndDeallocate()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template void hkArray<Elem_141eca610, hkContainerHeapAllocator>::clearAndDeallocate();
}   // namespace f4m_141eca610

// @f4 0x141eca670
// hkArray<hkaSplineCompressedAnimation::TrackCompressionParams,hkContainerHeapAllocator>::pushBack   hkarray.h:345
namespace f4m_141eca680 {
struct EntryArray_141eca520;
class Object_141ecc360;

struct Object_141eca680
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
};

struct EntryArray_141eca680
{
    Object_141eca680* data;
    int32_t size;
    uint32_t capacityBits;
};

extern Object_141ecc360 hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserveMore(void*,EntryArray_141eca520*,int);

void hkArray_pushBack(EntryArray_141eca680* array, const Object_141eca680* entry)
{
    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, (EntryArray_141eca520*)array, 0x1c);

    Object_141eca680* slot = array->data + array->size;
    if (slot != 0)
        *slot = *entry;

    array->size++;
}
}   // namespace f4m_141eca680
