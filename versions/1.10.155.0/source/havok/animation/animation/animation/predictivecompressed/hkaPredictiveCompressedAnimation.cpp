#include "f4_common.h"
#include <new>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <xmmintrin.h>
#include <Windows.h>
#include <windows.h>

// @f4 0x142016280
// hkaPredictiveCompressedAnimation::TrackCompressionParams::TrackCompressionParams   hkapredictivecompressedanimation.cpp:25
namespace f4m_142016290 {
struct FloatData_142016290
{
    float f00;                               
    float f04;                               
    float f08;                               
    float f0c;                               
    uint64_t f10;                            
    float f18;                               
    float f1c;                               
};

FloatData_142016290* hkaPredictiveCompressedAnimation_TrackCompressionParams_ctor(FloatData_142016290* data)
{
    data->f00 = 0.0001f;
    data->f04 = 0.0001f;
    data->f08 = 0.0001f;
    data->f0c = 0.0001f;
    *reinterpret_cast<uint64_t*>(&data->f10) = 0x38d1b717;
    data->f18 = 0.0001f;
    data->f1c = 0.0001f;
    return data;
}
}   // namespace f4m_142016290

// @f4 0x1420162c0
// hkaPredictiveCompressedAnimation::CompressionParams::CompressionParams   hkapredictivecompressedanimation.cpp:29
namespace f4m_1420162d0 {
class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; } };
struct hkArrayUtil {
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int elemSize);
};
template <typename T, typename Allocator = hkContainerHeapAllocator>
class hkArray {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    __forceinline void pushBack(const T& t) {
        if (m_size == getCapacity())
            hkArrayUtil::_reserveMore(Allocator::get(), this, sizeof(T));
        new (m_data + m_size) T(t);
        m_size++;
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
class hkaPredictiveCompressedAnimation {
public:
    struct TrackCompressionParams {
        TrackCompressionParams();
        float m_staticTranslationTolerance;
        float m_staticRotationTolerance;
        float m_staticScaleTolerance;
        float m_staticFloatTolerance;
        float m_dynamicTranslationTolerance;
        float m_dynamicRotationTolerance;
        float m_dynamicScaleTolerance;
        float m_dynamicFloatTolerance;
    };
    struct CompressionParams {
        CompressionParams();
        hkArray<TrackCompressionParams> m_parameterPalette;     // 00
        hkArray<unsigned int> m_trackIndexToPaletteIndex;       // 10
        hkArray<unsigned int> m_floatTrackIndexToPaletteIndex;  // 20
    };
};

// src: PC_PDB_2019 0x1420162d0
hkaPredictiveCompressedAnimation::CompressionParams::CompressionParams() {
    m_parameterPalette.pushBack(TrackCompressionParams());
}
}   // namespace f4m_1420162d0

// @f4 0x142016980
// hkaPredictiveCompressedAnimation::sampleIndividualTransformTracks   hkapredictivecompressedanimation.cpp:1023
namespace f4m_142016990 {
// Empty stub: returns immediately without touching any state.
void hkaPredictiveCompressedAnimation_sampleIndividualTransformTracks() {
}
}   // namespace f4m_142016990

// @f4 0x142016990
// hkaPredictiveCompressedAnimation::sampleIndividualFloatTracks   hkapredictivecompressedanimation.cpp:1019
namespace f4m_1420169a0 {
// Empty stub: returns immediately without touching any state.
void hkaPredictiveCompressedAnimation_sampleIndividualFloatTracks() {
}
}   // namespace f4m_1420169a0

// @f4 0x1420169a0
// hkaPredictiveCompressedAnimation::getNumOriginalFrames   hkapredictivecompressedanimation.cpp:1027
namespace f4m_1420169b0 {
// hkaPredictiveCompressedAnimation::getNumOriginalFrames - returns the number
// of original frames stored in m_numFrames at offset 0xa4.
// src: PC_PDB_2019 0x1420169b0
struct hkaPredictiveCompressedAnimation {
    char m_padding[0xa4];
    int m_numFrames;
};

int hkaPredictiveCompressedAnimation_getNumOriginalFrames(const hkaPredictiveCompressedAnimation* anim)
{
    return anim->m_numFrames;
}
}   // namespace f4m_1420169b0

// @f4 0x1420169b0
// hkaPredictiveCompressedAnimation::getNumDataChunks   hkapredictivecompressedanimation.cpp:849
namespace f4m_1420169c0 {
// Fixed result: always reports four.
int hkaPredictiveCompressedAnimation_getNumDataChunks()
{
    return 4;
}
}   // namespace f4m_1420169c0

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

// @f4 0x142016a50
// hkaPredictiveCompressedAnimation::getMaxSizeOfCombinedDataChunks   hkapredictivecompressedanimation.cpp:874
namespace f4m_142016a60 {
// Havok's dynamic array: a block, its element count and its capacity.
template <class T>
struct hkArray
{
    T* m_pData;                      // 0x00
    int m_iSize;                     // 0x08
    int m_iCapacity;                 // 0x0c
};

// src: PC_PDB_2019 0x142016a60 (Havok/Animation/Animation/Animation/Compressed/hkaPredictiveCompressedAnimation.cpp)
class hkaPredictiveCompressedAnimation
{
public:
    virtual int getMaxSizeOfCombinedDataChunks() const;

    uint64_t unk08;                  // 0x08
    uint64_t unk10;                  // 0x10
    uint64_t unk18;                  // 0x18
    uint64_t unk20;                  // 0x20
    uint64_t unk28;                  // 0x28
    uint64_t unk30;                  // 0x30
    hkArray<uint8_t> m_compressedData;   // 0x38
    hkArray<uint16_t> m_intData;         // 0x48
    int m_intArrayOffsets[9];            // 0x58
    int unk7C;                           // 0x7c
    hkArray<float> m_floatData;          // 0x80
    int m_floatArrayOffsets[3];          // 0x90
    int m_numBones;                      // 0x9c
    int m_numFloatSlots;                 // 0xa0
    int m_numFrames;                     // 0xa4
    int m_firstFloatBlockScaleAndOffsetIndex;   // 0xa8
    int unkAC;                           // 0xac
    const void* m_pSkeleton;             // 0xb0
    int m_maxCompressedBytesPerFrame;    // 0xb8
};

// Every block of the combined chunk data is padded to sixteen bytes; the fixed
// header comes on top.
int hkaPredictiveCompressedAnimation::getMaxSizeOfCombinedDataChunks() const
{
    size_t uiSize = (m_maxCompressedBytesPerFrame + 0x1F) & ~(size_t)0xF;
    uiSize += (m_floatData.m_iSize * sizeof(float) + 0xF) & ~(size_t)0xF;
    uiSize += (m_intData.m_iSize * sizeof(uint16_t) + 0xF) & ~(size_t)0xF;
    return (int)(uiSize + 0xC0);
}
}   // namespace f4m_142016a60

// @f4 0x142016aa0
// hkaPredictiveCompressedAnimation::getMaxDecompressionTempBytes   hkapredictivecompressedanimation.cpp:884
namespace f4m_142016ab0 {
struct hkaSkeleton {
    char m_padding0[0x30];
    int m_boneCount;
    char m_padding1[0x2c];
    int m_floatSlotCount;
};

struct hkQsTransform {
    float m_translation[4];
    float m_rotation[4];
    float m_scale[4];
};

class hkaPredictiveCompressedAnimation {
public:
    virtual int getMaxDecompressionTempBytes() const;

    char m_padding[0xa8];
    const hkaSkeleton* m_skeleton;
    int m_maxCompressedBytesPerFrame;
};

// src: PC_PDB_2019 0x142016ab0
int hkaPredictiveCompressedAnimation::getMaxDecompressionTempBytes() const
{
    const int boneCount = (m_skeleton->m_boneCount + 3) & ~3;
    const int floatSlotCount = (m_skeleton->m_floatSlotCount + 3) & ~3;

    const int scales = boneCount + (boneCount + 8) * 2;
    const int transforms = floatSlotCount + scales * 4;
    const int tempBytes = ((floatSlotCount + 15) & ~15) + transforms * 4 + ((boneCount + 15) & ~15);
    return static_cast<int>(tempBytes + 2 * boneCount * sizeof(hkQsTransform));
}
}   // namespace f4m_142016ab0

// @f4 0x142016b00
// hkaPredictiveCompressedAnimation::requiresSkeleton   hkapredictivecompressedanimation.cpp:1051
namespace f4m_142016b10 {
// Constant affirmative answer for the interior-cell world location query.
bool hkaPredictiveCompressedAnimation_requiresSkeleton()
{
    return true;
}
}   // namespace f4m_142016b10

// @f4 0x142016b10
// hkaPredictiveCompressedAnimation::getSkeleton   hkapredictivecompressedanimation.cpp:1056
namespace f4m_142016b20 {
struct Object;

struct Object
{
    uint8_t pad0[0xb0];
    void* mb0; // +0xb0
};


void* hkaPredictiveCompressedAnimation_getSkeleton(Object* apArg1)
{
    return apArg1->mb0;
}
}   // namespace f4m_142016b20

// @f4 0x142016b20
// hkaPredictiveCompressedAnimation::setSkeleton   hkapredictivecompressedanimation.cpp:1061
namespace f4m_142016b30 {
struct Object;

struct Object
{
    uint8_t pad0[0xb0];
    void* mb0; // +0xb0
};


void hkaPredictiveCompressedAnimation_setSkeleton(Object* apArg1, void* apArg2)
{
    apArg1->mb0 = apArg2;
}
}   // namespace f4m_142016b30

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

// @f4 0x142019510
// hkaPredictiveCompressedAnimation::getSizeInBytes   hkapredictivecompressedanimation.cpp:1046
namespace f4m_142019520 {
struct Layout_142019520 {
    uint8_t unk00[0x40];
    uint32_t field40;   
    uint8_t unk44[0x0c];
    uint32_t field50;   
    uint8_t unk54[0x34];
    uint32_t field88;   
};

uint32_t hkaPredictiveCompressedAnimation_getSizeInBytes(const Layout_142019520* self)
{
    uint32_t a = self->field50;
    uint32_t b = self->field88;
    uint64_t r8 = (uint64_t)b + 0x30;
    r8 = a + r8 * 2;
    uint32_t d = self->field40;
    return (uint32_t)(d + r8 * 2);
}
}   // namespace f4m_142019520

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

// @f4 0x14201a2b0
// hkLocalBuffer<unsigned char>::hkLocalBuffer<unsigned char>   hklocalbuffer.h:69
namespace f4m_14201a2c0 {
extern DWORD hkMemoryRouter_s_memoryRouter;

class hkLifoAllocator
{
public:
    class Implementation;
    Implementation* m_impl;
    void* m_slabAllocator;
    int m_slabSize;
    char* m_cur;
    char* m_end;

protected:
    void* allocateFromNewSlab(int numBytes);

public:
    char* blockAlloc(int numBytes)
    {
        char* p = m_cur;
        char* end = p + numBytes;
        if (numBytes > m_slabSize || end > m_end)
            return static_cast<char*>(allocateFromNewSlab(numBytes));
        m_cur = end;
        return p;
    }
};

template <typename T>
class hkFixedArray
{
protected:
    T* m_data;
    int m_size;
};

template <typename T>
class hkLocalBuffer : public hkFixedArray<T>
{
public:
    hkLocalBuffer(int capacity, const char* what);
};
// src: PC_PDB_2019 0x14201a2c0
template <>
hkLocalBuffer<unsigned char>::hkLocalBuffer(int capacity, const char*)
{
    hkLifoAllocator* allocator = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int numBytes = (capacity * static_cast<int>(sizeof(unsigned char)) + 127) & ~127;
    m_data = reinterpret_cast<unsigned char*>(allocator->blockAlloc(numBytes));
    m_size = capacity;
}
}   // namespace f4m_14201a2c0

// @f4 0x14201a310
// hkLocalBuffer<unsigned char>::~hkLocalBuffer<unsigned char>   hklocalbuffer.h:76
namespace f4m_14201a320 {
// Release the buffer held by a hkLocalBuffer back to the per-thread LIFO allocator. The
// allocator's fast path is inlined here: a block that exactly completes the region already
// marked as freed, and that is not the block still handed out, simply becomes the new tail of
// the freed region; every other block goes to the out-of-line slow path.
// src: PC_PDB_2019 0x14201a320

template<class T>
class hkFixedArray {
public:
    T* m_data;
    int m_size;
};

class hkLifoAllocator {
public:
    void* vtbl;
    void* unk08;
    int m_maxSize;
    void* m_lastFreedBlock;
    void* unk20;
    void* m_lastAllocedBlock;
};

// hkLifoAllocator::slowBlockFree is protected, so this toolchain mangles it under a name the
// symbol map does not bind; it is called through its placeholder name.
extern void hkLifoAllocator_slowBlockFree(hkLifoAllocator* pAllocator, void* pBlock, unsigned int iSize);

extern unsigned int hkMemoryRouter_s_memoryRouter;

template<class T>
class hkLocalBuffer : public hkFixedArray<T> {
};

extern "C" void hkLocalBuffer_dtor(hkLocalBuffer<unsigned char>* pBuffer) {
    unsigned char* pData = pBuffer->m_data;
    const int iSize = (pBuffer->m_size + 0x7F) & ~0x7F;
    hkLifoAllocator* pAllocator = reinterpret_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    const int iAligned = (iSize + 0x0F) & ~0x0F;

    if (iSize <= pAllocator->m_maxSize &&
        reinterpret_cast<char*>(pData) + iAligned == pAllocator->m_lastFreedBlock &&
        pAllocator->m_lastAllocedBlock != pData) {
        pAllocator->m_lastFreedBlock = pData;
    } else {
        hkLifoAllocator_slowBlockFree(pAllocator, pData, iAligned);
    }
}
}   // namespace f4m_14201a320

// @f4 0x14201a390
// hkArrayBase<hkaPredictiveCompressedAnimation::TrackCompressionParams>::_pushBack   hkarray.inl:274
namespace f4m_14201a3a0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0;
    int m8;
    int mc;
};

struct Object2
{
    int m0;
    int m4;
    int m8;
    int mc;
    int m10;
    int m14;
    int m18;
    int m1c;
};

struct Object3
{
    int m0;
    int m4;
    int m8;
    int mc;
    int m10;
    int m14;
    int m18;
    int m1c;
};

void hkArrayUtil_reserveMore(void*, Object*, int);

void hkArrayBase_pushBack(Object* apArg1, void* apArg2, Object2* apArg3)
{
    if (apArg1->m8 == (apArg1->mc & 0x3fffffff))
    {
        hkArrayUtil_reserveMore(apArg2, apArg1, 0x20);
    }
    if (((uint8_t*)apArg1->m0 + ((__int64)apArg1->m8 * 0x20)) != 0)
    {
        Object3* sub = (Object3*)((uint8_t*)apArg1->m0 + ((__int64)apArg1->m8 * 0x20));
        sub->m0 = apArg3->m0;
        sub->m4 = apArg3->m4;
        sub->m8 = apArg3->m8;
        sub->mc = apArg3->mc;
        sub->m10 = apArg3->m10;
        sub->m14 = apArg3->m14;
        sub->m18 = apArg3->m18;
        sub->m1c = apArg3->m1c;
    }
    ++apArg1->m8;
}
}   // namespace f4m_14201a3a0

// @f4 0x14201a480
// hkArray<hkaPredictiveCompressedAnimation::TrackCompressionParams,hkContainerHeapAllocator>::pushBack   hkarray.h:345
namespace f4m_14201a490 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0;
    int m8;
    int mc;
};

struct Object2
{
    int m0;
    int m4;
    int m8;
    int mc;
    int m10;
    int m14;
    int m18;
    int m1c;
};

struct Object3
{
    int m0;
    int m4;
    int m8;
    int mc;
    int m10;
    int m14;
    int m18;
    int m1c;
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkArrayUtil_reserveMore(void*, Object*, int);

void hkArray_pushBack(Object* apArg1, Object2* apArg2)
{
    if (apArg1->m8 == (apArg1->mc & 0x3fffffff))
    {
        hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, apArg1, 0x20);
    }
    if (((uint8_t*)apArg1->m0 + (__int64)apArg1->m8 * 32) != 0)
    {
        Object3* sub = (Object3*)((uint8_t*)apArg1->m0 + (__int64)apArg1->m8 * 32);
        sub->m0 = apArg2->m0;
        sub->m4 = apArg2->m4;
        sub->m8 = apArg2->m8;
        sub->mc = apArg2->mc;
        sub->m10 = apArg2->m10;
        sub->m14 = apArg2->m14;
        sub->m18 = apArg2->m18;
        sub->m1c = apArg2->m1c;
    }
    ++apArg1->m8;
}
}   // namespace f4m_14201a490
