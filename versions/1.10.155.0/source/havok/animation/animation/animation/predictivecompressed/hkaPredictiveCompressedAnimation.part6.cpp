#include "f4_common.h"
#include <new>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <xmmintrin.h>
#include <Windows.h>
#include <windows.h>

// @f4 0x1420169c0
// hkaPredictiveCompressedAnimation::getDataChunks   hkapredictivecompressedanimation.cpp:863
namespace f4m_1420169d0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
    int m18; // +0x18
    uint8_t pad1c[0x4];
    void* m20; // +0x20
    int m28; // +0x28
    uint8_t pad2c[0x4];
    void* m30; // +0x30
    int m38; // +0x38
};

struct Object2
{
    uint8_t pad0[0x38];
    void* m38; // +0x38
    uint8_t pad40[0x8];
    void* m48; // +0x48
    int m50; // +0x50
    uint8_t pad54[0x2c];
    void* m80; // +0x80
    int m88; // +0x88
};

void hkaPredictiveCompressedAnimation_getCompressedDataOffset(void*, void*, void*, void*);

int hkaPredictiveCompressedAnimation_getDataChunks(Object2* apArg1, void* apArg2, void* apArg3, Object* apArg4)
{
    int tmp;
    int tmp2;
    apArg4->m0 = apArg1;
    apArg4->m8 = 0xc0;
    hkaPredictiveCompressedAnimation_getCompressedDataOffset(apArg1, apArg2, &tmp2, &tmp);
    apArg4->m10 = ((uint8_t*)apArg1->m38 + ((unsigned __int64)(unsigned int)tmp2));
    apArg4->m18 = tmp - tmp2;
    void* value = 0;
    if (apArg1->m50 != 0)
    {
        value = apArg1->m48;
    }
    int value2 = apArg1->m50;
    apArg4->m20 = value;
    apArg4->m28 = value2 + value2;
    void* value3 = 0;
    if (apArg1->m88 != 0)
    {
        value3 = apArg1->m80;
    }
    int value4 = apArg1->m88 * 4;
    apArg4->m30 = value3;
    apArg4->m38 = value4;
    return value4;
}
}   // namespace f4m_1420169d0

// @f4 0x142016b30
// hkaPredictiveCompressedAnimation::recoverChunkData   hkapredictivecompressedanimation.cpp:854
namespace f4m_142016b40 {
class hkaAnimatedReferenceFrame;
class hkaAnnotationTrack;

// Havok 2014.1 hkaAnimation.h
class hkaAnimation : public hkReferencedObject
{
	public:
		enum AnimationType
		{
			HK_UNKNOWN_ANIMATION = 0,
			HK_INTERLEAVED_ANIMATION,
			HK_MIRRORED_ANIMATION,
			HK_SPLINE_COMPRESSED_ANIMATION,
			HK_QUANTIZED_COMPRESSED_ANIMATION,
			HK_PREDICTIVE_COMPRESSED_ANIMATION,
			HK_REFERENCE_POSE_ANIMATION,
		};

		struct DataChunk
		{
			template <class T>
			inline void getArray(hkArray<T>& a) const
			{
				a.setDataUserFree((T*)(m_data), m_size / sizeof(T), m_size / sizeof(T));
			}

			const hkUint8* m_data;
			hkUint32 m_size;
		};

		hkEnum<hkaAnimation::AnimationType, hkInt32> m_type;
		hkReal m_duration;
		int m_numberOfTransformTracks;
		int m_numberOfFloatTracks;
		hkRefPtr< const class hkaAnimatedReferenceFrame > m_extractedMotion;
		hkArray< class hkaAnnotationTrack > m_annotationTracks;
};

// Havok 2014.1 hkaPredictiveCompressedAnimation.h
class hkaPredictiveCompressedAnimation : public hkaAnimation
{
	public:
		void recoverChunkData(const DataChunk* chunks, int numChunks);

	private:
		enum IntArrayID
		{
			BLOCK_OFFSETS,
			FIRST_FLOAT_BLOCK_OFFSETS,
			IS_ANIMATED_BITMAP,
			IS_FIXED_RANGE_BITMAP,
			DYNAMIC_BONE_TRACK_INDEX,
			DYNAMIC_FLOAT_TRACK_INDEX,
			STATIC_BONE_TRACK_INDEX,
			STATIC_FLOAT_TRACK_INDEX,
			RENORM_QUATERNION_INDEX,

			NUM_INT_ARRAYS
		};

		enum FloatArrayID
		{
			STATIC_VALUES,
			DYNAMIC_SCALES,
			DYNAMIC_OFFSETS,

			NUM_FLOAT_ARRAYS
		};

		hkArray<hkUint8> m_compressedData;
		hkArray<hkUint16> m_intData;
		hkInt32 m_intArrayOffsets[NUM_INT_ARRAYS];
		hkArray<hkReal> m_floatData;
		hkInt32 m_floatArrayOffsets[NUM_FLOAT_ARRAYS];
		hkInt32 m_numBones;
		hkInt32 m_numFloatSlots;
		hkInt32 m_numFrames;
		hkInt32 m_firstFloatBlockScaleAndOffsetIndex;
		const class hkaSkeleton* m_skeleton;
		hkInt32 m_maxCompressedBytesPerFrame;
};

// src: PC_PDB_2019 0x142016b40
void hkaPredictiveCompressedAnimation::recoverChunkData(const DataChunk* chunks, int numChunks)
{
	chunks[1].getArray(m_compressedData);
	chunks[2].getArray(m_intData);
	chunks[3].getArray(m_floatData);
}
}   // namespace f4m_142016b40

// @f4 0x142019970
// hkaPredictiveCompressedAnimation::getCompressedDataOffset   hkapredictivecompressedanimation.cpp:291
namespace f4m_142019980 {
class hkaAnimation:public hkReferencedObject { public: unsigned __int64 field10,field18,field20,field28,field30; };
struct OffsetPair { unsigned short low,high; };
class hkaPredictiveCompressedAnimation:public hkaAnimation {
public:
 hkArray<unsigned char,hkContainerHeapAllocator> m_compressedData;
 hkArray<unsigned short,hkContainerHeapAllocator> m_intData;
 int m_intArrayOffsets[9];
 void getCompressedDataOffset(unsigned int frame,unsigned int& start,unsigned int& end) const;
 template<class Index> unsigned int readOffset(Index index) const {
  const OffsetPair* pairs=reinterpret_cast<const OffsetPair*>(m_intData.begin()+m_intArrayOffsets[0]);
  return (static_cast<unsigned int>(pairs[index].high)<<16) | pairs[index].low;
 }
};
// src: PC_PDB_2019 0x142019980
void hkaPredictiveCompressedAnimation::getCompressedDataOffset(unsigned int frame,unsigned int& start,unsigned int& end) const {
 start=0;
 unsigned int block=frame/15;
 if(block) start=readOffset(static_cast<int>(block-1));
 end=readOffset(block);
}
}   // namespace f4m_142019980

// @f4 0x142019a70
// applyWeights   hkapredictivecompressedanimation.cpp:70
namespace f4m_142019a80 {
// src: PC_PDB_2019 0x142019a80
void applyWeights(uint16_t** bitmap, uint8_t* weights, int n)
{
    if (!weights)
        return;

    int remaining = n;
    uint8_t* w = weights;
    uint16_t** bp = bitmap;
    int64_t offset = 0;
    int64_t total = n;

    if (n <= 0)
        return;

    while (true) {
        uint16_t* bitsPtr = *bp;
        int bits = *bitsPtr;
        *bp = bitsPtr + 1;

        int count = (remaining < 16) ? remaining : 16;

        uint8_t* p = w + offset;
        for (int i = 0; i < count; i++) {
            uint8_t bit = static_cast<uint8_t>(bits & 1);
            bits >>= 1;
            p[i] &= static_cast<uint8_t>(-(int8_t)bit);
        }

        offset += 16;
        remaining -= 16;
        if (offset >= total)
            break;
    }
}
}   // namespace f4m_142019a80

// @f4 0x142019bb0
// expandParams   hkapredictivecompressedanimation.cpp:168
namespace f4m_142019bc0 {
// src: Havok (hkSimdFloat32)
class hkSimdFloat32
{
public:
    void store1(float* p) const { _mm_store_ss(p, m_real); }

    __m128 m_real;
};

// src: Havok (hkVector4f)
class hkVector4f
{
public:
    void load4(const float* p) { m_quad = _mm_load_ps(p); }

    __m128 m_quad;
};

// src: PC_PDB_2019 0x142019bc0 (hkaPredictiveCompressedAnimation.cpp)
void expandParams(unsigned short& fixed, hkVector4f& scale, hkVector4f& offset, const float*& scalePtr, const float*& offsetPtr,
                  const hkSimdFloat32& fixedScale, const hkSimdFloat32& fixedOffset)
{
    __declspec(align(16)) float fscale[4];
    __declspec(align(16)) float foffset[4];
    for (int i = 0; i < 4; i++)
    {
        if (fixed & 1)
        {
            fixedScale.store1(&fscale[i]);
            fixedOffset.store1(&foffset[i]);
        }
        else
        {
            fscale[i] = *scalePtr++;
            foffset[i] = *offsetPtr++;
        }
        fixed >>= 1;
    }
    scale.load4(fscale);
    offset.load4(foffset);
}
}   // namespace f4m_142019bc0
