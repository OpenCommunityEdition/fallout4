#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <cstdint>
#include <new>

// @f4 0x141fa8030
// hkaQuantizedAnimation::TrackCompressionParams::TrackCompressionParams   hkaquantizedanimationctor.cpp:567
namespace f4m_141fa8040 {
struct Object;

struct Object
{
    int m0; // +0x0
    int m4; // +0x4
    int m8; // +0x8
    int mc; // +0xc
};


Object* hkaQuantizedAnimation_TrackCompressionParams_ctor(Object* apArg1)
{
    apArg1->mc = 0x38d1b717;
    apArg1->m8 = 0x38d1b717;
    apArg1->m4 = 0x38d1b717;
    apArg1->m0 = 0x38d1b717;
    return apArg1;
}
}   // namespace f4m_141fa8040

// @f4 0x141fa8640
// hkaQuantizedAnimation::~hkaQuantizedAnimation   hkaquantizedanimationctor.cpp:73
namespace f4m_141fa8650 {
extern "C" {
extern const unsigned char DAT_142e999f8[];
extern void hkaAnimation_dtor(void* object);
}

// The container allocator's vtable: slot 4 frees a block.
struct AllocatorVtable {
    void (*slot0)(void*);
    void (*slot1)(void*);
    void (*slot2)(void*);
    void (*slot3)(void*);
    void (*freeBlock)(void* allocator, void* block, unsigned int byteCount);
};

struct AllocatorObject {
    AllocatorVtable* vtable;
};

extern "C" AllocatorObject hkContainerHeapAllocator_s_alloc;

union CapacityAndFlags {
    int volatile read;
    int write;
};

struct hkArray {
    void* data;
    unsigned int size;
    CapacityAndFlags capacityAndFlags;
};

struct QuantizedAnimation {
    const unsigned char* volatile vftable;
    unsigned char reserved[0x30];
    hkArray m_data;
    unsigned int m_endian;
    const void* m_skeleton;
};

void hkaQuantizedAnimation_dtor(QuantizedAnimation* object)
{
    object->vftable = DAT_142e999f8;
    int capacityAndFlags = object->m_data.capacityAndFlags.read;
    object->m_data.size = 0;
    if (capacityAndFlags >= 0)
    {
        unsigned int byteCount = (unsigned int)(capacityAndFlags & 0x3FFFFFFF);
        hkContainerHeapAllocator_s_alloc.vtable->freeBlock(&hkContainerHeapAllocator_s_alloc, object->m_data.data, byteCount);
    }
    object->m_data.data = nullptr;
    object->m_data.capacityAndFlags.write = (int)0x80000000u;
    hkaAnimation_dtor(object);
}
}   // namespace f4m_141fa8650

// @f4 0x141fa86b0
// hkaQuantizedAnimation::getSizeInBytes   hkaquantizedanimationctor.cpp:907
namespace f4m_141fa86c0 {
class hkaSkeleton;

template <class T>
struct hkArray
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    int getSize() const { return m_size; }
};

class hkaAnimation
{
public:
    virtual ~hkaAnimation();
    virtual int getSizeInBytes() const;

    unsigned int m_memSizeAndRefCount;
    int m_type;
    float m_duration;
    int m_numberOfTransformTracks;
    int m_numberOfFloatTracks;
    void* m_extractedMotion;
    hkArray<void*> m_annotationTracks;
};

class hkaQuantizedAnimation : public hkaAnimation
{
public:
    virtual int getSizeInBytes() const;

    hkArray<unsigned char> m_data;
    unsigned int m_endian;
    const hkaSkeleton* m_skeleton;
};

// Size of the object plus its quantized data block.
// src: PC_PDB_2019 0x141fa86c0
int hkaQuantizedAnimation::getSizeInBytes() const
{
    return (int)(sizeof(hkaQuantizedAnimation) + (unsigned int)m_data.getSize());
}
}   // namespace f4m_141fa86c0

// @f4 0x141fa86c0
// hkaQuantizedAnimation::handleEndian   hkaquantizedanimationctor.cpp:781
namespace f4m_141fa86d0 {
// src: PC_PDB_2019 0x141fa86d0

class hkaQuantizedAnimation
{
public:
    struct QuantizedAnimationHeader
    {
        unsigned short m_numTransformTracks;      // 0x00
        unsigned short m_numFloatTracks;          // 0x02
        unsigned short m_numRotationTracks;       // 0x04
        unsigned short m_numTranslationTracks;    // 0x06
        unsigned int   m_version;                 // 0x08
        unsigned short m_staticRotationCount;     // 0x0c
        unsigned short m_staticTranslationCount;  // 0x0e
        unsigned short m_staticScaleCount;        // 0x10
        unsigned short m_staticFloatCount;        // 0x12
        unsigned short m_rotationOffset;          // 0x14
        unsigned short m_translationOffset;       // 0x16
        unsigned short m_scaleOffset;             // 0x18
        unsigned short m_floatOffset;             // 0x1a
        unsigned short m_sampleTimesOffset;       // 0x1c
        unsigned short m_staticRotationOffset;    // 0x1e
        unsigned short m_staticTranslationOffset; // 0x20
        unsigned short m_staticScaleOffset;       // 0x22
        unsigned short m_staticFloatOffset;       // 0x24
        unsigned short m_dynamicOffset;           // 0x26

        void swizzleEndian();
    };

private:
    static void swizzleEndian16(void* data, int count);
    static void swizzleEndian32(void* data, int count);

    char m_base[0x38];
    unsigned char* m_data;
    unsigned int m_size;
    unsigned int m_capacity;
    unsigned int m_endian;
    void* m_skeleton;

    void handleEndian();
};

void hkaQuantizedAnimation::handleEndian()
{
    if ( m_endian )
    {
        reinterpret_cast<QuantizedAnimationHeader*>( m_data )->swizzleEndian();
        unsigned char* data = m_data;

        swizzleEndian16( data + reinterpret_cast<QuantizedAnimationHeader*>( m_data )->m_staticRotationOffset,
            reinterpret_cast<QuantizedAnimationHeader*>( m_data )->m_staticRotationCount +
            reinterpret_cast<QuantizedAnimationHeader*>( m_data )->m_staticTranslationCount +
            reinterpret_cast<QuantizedAnimationHeader*>( m_data )->m_staticScaleCount +
            reinterpret_cast<QuantizedAnimationHeader*>( m_data )->m_staticFloatCount );

        swizzleEndian16( data + reinterpret_cast<QuantizedAnimationHeader*>( m_data )->m_staticTranslationOffset,
            reinterpret_cast<QuantizedAnimationHeader*>( m_data )->m_rotationOffset +
            reinterpret_cast<QuantizedAnimationHeader*>( m_data )->m_translationOffset +
            reinterpret_cast<QuantizedAnimationHeader*>( m_data )->m_scaleOffset +
            reinterpret_cast<QuantizedAnimationHeader*>( m_data )->m_floatOffset );

        swizzleEndian32( data + reinterpret_cast<QuantizedAnimationHeader*>( m_data )->m_staticScaleOffset,
            reinterpret_cast<QuantizedAnimationHeader*>( m_data )->m_staticRotationCount +
            reinterpret_cast<QuantizedAnimationHeader*>( m_data )->m_staticScaleCount );

        swizzleEndian16( data + reinterpret_cast<QuantizedAnimationHeader*>( m_data )->m_staticScaleOffset +
            4 * reinterpret_cast<QuantizedAnimationHeader*>( m_data )->m_staticRotationCount +
            4 * reinterpret_cast<QuantizedAnimationHeader*>( m_data )->m_staticScaleCount,
            3 * reinterpret_cast<QuantizedAnimationHeader*>( m_data )->m_staticTranslationCount );

        swizzleEndian32( data + reinterpret_cast<QuantizedAnimationHeader*>( m_data )->m_staticScaleOffset +
            ( ( (intptr_t)( 6 * reinterpret_cast<QuantizedAnimationHeader*>( m_data )->m_staticTranslationCount +
                  4 * ( reinterpret_cast<QuantizedAnimationHeader*>( m_data )->m_staticRotationCount +
                        reinterpret_cast<QuantizedAnimationHeader*>( m_data )->m_staticScaleCount ) ) + 15 ) & ~15 ),
            reinterpret_cast<QuantizedAnimationHeader*>( m_data )->m_staticFloatCount );

        swizzleEndian32( data + reinterpret_cast<QuantizedAnimationHeader*>( m_data )->m_staticFloatOffset,
            reinterpret_cast<QuantizedAnimationHeader*>( m_data )->m_rotationOffset +
            reinterpret_cast<QuantizedAnimationHeader*>( m_data )->m_scaleOffset );

        swizzleEndian32( data + reinterpret_cast<QuantizedAnimationHeader*>( m_data )->m_staticFloatOffset +
            ( ( (intptr_t)( 4 * ( reinterpret_cast<QuantizedAnimationHeader*>( m_data )->m_rotationOffset +
                      reinterpret_cast<QuantizedAnimationHeader*>( m_data )->m_scaleOffset ) ) + 15 ) & ~15 ),
            reinterpret_cast<QuantizedAnimationHeader*>( m_data )->m_floatOffset );

        swizzleEndian32( data + reinterpret_cast<QuantizedAnimationHeader*>( m_data )->m_dynamicOffset,
            reinterpret_cast<QuantizedAnimationHeader*>( m_data )->m_rotationOffset +
            reinterpret_cast<QuantizedAnimationHeader*>( m_data )->m_scaleOffset );

        swizzleEndian32( data + reinterpret_cast<QuantizedAnimationHeader*>( m_data )->m_dynamicOffset +
            ( ( (intptr_t)( 4 * ( reinterpret_cast<QuantizedAnimationHeader*>( m_data )->m_rotationOffset +
                      reinterpret_cast<QuantizedAnimationHeader*>( m_data )->m_scaleOffset ) ) + 15 ) & ~15 ),
            reinterpret_cast<QuantizedAnimationHeader*>( m_data )->m_floatOffset );

        for ( int i = 0; i < reinterpret_cast<QuantizedAnimationHeader*>( m_data )->m_numTranslationTracks; i++ )
        {
            swizzleEndian16( m_data + reinterpret_cast<QuantizedAnimationHeader*>( m_data )->m_numTransformTracks +
                reinterpret_cast<QuantizedAnimationHeader*>( m_data )->m_sampleTimesOffset * i,
                3 * reinterpret_cast<QuantizedAnimationHeader*>( m_data )->m_translationOffset +
                reinterpret_cast<QuantizedAnimationHeader*>( m_data )->m_floatOffset +
                reinterpret_cast<QuantizedAnimationHeader*>( m_data )->m_scaleOffset +
                reinterpret_cast<QuantizedAnimationHeader*>( m_data )->m_rotationOffset );
        }

        m_endian = 0;
    }
}
}   // namespace f4m_141fa86d0

// @f4 0x141fa88e0
// hkaQuantizedAnimation::swizzleEndian16   hkaquantizedanimationctor.cpp:866
namespace f4m_141fa88f0 {
struct hkaQuantizedAnimation
{
    static void swizzleEndian16(void* valInOut, int n);
};

// src: PC_PDB_2019 0x141fa88f0
template <class T> inline void swapValues(T& a, T& b) { T t = b; b = a; a = t; }
void hkaQuantizedAnimation::swizzleEndian16(void* valInOut, int n)
{
    uint8_t* p = (uint8_t*)valInOut;
    for (int i = 0; i < n; ++i)
        swapValues(p[i * 2 + 1], p[i * 2]);
}
}   // namespace f4m_141fa88f0

// @f4 0x141fa8920
// hkaQuantizedAnimation::swizzleEndian32   hkaquantizedanimationctor.cpp:877
namespace f4m_141fa8930 {
class hkaQuantizedAnimation
{
    static void swizzleEndian32(void* data, int numWords);
};

// src: PC_PDB_2019 0x141fa8930
void hkaQuantizedAnimation::swizzleEndian32(void* data, int numWords)
{
    unsigned char* bytes = static_cast<unsigned char*>(data);
    ptrdiff_t remaining = numWords;
    if (remaining > 0)
    {
        do
        {
            hkMath::swap(bytes[0], bytes[3]);
            hkMath::swap(bytes[1], bytes[2]);
            bytes += sizeof(unsigned int);
        } while (--remaining != 0);
    }
}
}   // namespace f4m_141fa8930

// @f4 0x141fa8960
// hkaQuantizedAnimation::QuantizedAnimationHeader::swizzleEndian   hkaquantizedanimationctor.cpp:764
#pragma push_macro("class_hk")
namespace f4m_141fa8970 {
// addr: 0x141fa8970
// src: public Havok Physics names (callee symbol hkaQuantizedAnimation::swizzleEndian16)

#define class_hk class

class_hk hkaQuantizedAnimation
{
private:
    static void __cdecl swizzleEndian16(void* valInOut, int n);
    friend void hkaQuantizedAnimation_QuantizedAnimationHeader_swizzleEndian(void* self);
};

void hkaQuantizedAnimation_QuantizedAnimationHeader_swizzleEndian(void* self)
{
    hkaQuantizedAnimation::swizzleEndian16(self, 0x14);

    uint8_t* rbx = static_cast<uint8_t*>(self);
    uint8_t& x10 = rbx[0xa];
    uint8_t& x8 = rbx[8];
    uint8_t a = x10;
    uint8_t d = x8;
    x8 = a;
    x10 = d;

    uint8_t& x11 = rbx[0xb];
    uint8_t& x9 = rbx[9];
    a = x11;
    d = x9;
    x9 = a;
    x11 = d;
}
}   // namespace f4m_141fa8970
#pragma pop_macro("class_hk")

// @f4 0x141fa89a0
// hkaQuantizedAnimationBuilder::hkaQuantizedAnimationBuilder   hkaquantizedanimationctor.cpp:78
namespace f4m_141fa89b0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
    uint8_t pad11[0x27];
    unsigned char m38; // +0x38
    uint8_t pad39[0xf];
    unsigned char m48; // +0x48
    uint8_t pad49[0x7];
    unsigned char m50; // +0x50
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
    void* m18; // +0x18
};


Object2* hkaQuantizedAnimationBuilder_ctor(Object2* apArg1, Object* apArg2)
{
    apArg1->m0 = &apArg2->m38;
    apArg1->m8 = &apArg2->m48;
    apArg1->m10 = &apArg2->m50;
    apArg1->m18 = &apArg2->m10;
    return apArg1;
}
}   // namespace f4m_141fa89b0

// @f4 0x141fa9a50
// hkaQuantizedAnimationBuilder::getRange   hkaquantizedanimationctor.cpp:420
namespace f4m_141fa9a60 {
class hkSimdFloat32 {
public:
    float m_x;
    float m_y;
    float m_z;
    float m_w;
};

class hkaQuantizedAnimationBuilder {
public:
    struct Range {
        hkSimdFloat32 m_minimum; // +0x00
        hkSimdFloat32 m_span;    // +0x10
    };

    static void getRange(hkSimdFloat32& minimumOut, hkSimdFloat32& spanOut,
                         const float* base, int stride, int n);

    static void getRange(Range& rangeOut, const float* base, int stride, int n);
};

// src: PC_PDB_2019 0x141fa9a60
void hkaQuantizedAnimationBuilder::getRange(Range& rangeOut, const float* base, int stride, int n) {
    getRange(rangeOut.m_minimum, rangeOut.m_span, base, stride, n);
}
}   // namespace f4m_141fa9a60

// @f4 0x141fa9a80
// hkaQuantizedAnimationBuilder::getRange   hkaquantizedanimationctor.cpp:425
namespace f4m_141fa9a90 {
// src: PC_PDB_2019 0x141fa9a90
extern __m128 DAT_143828660; // ( FLT_MAX x4)
extern __m128 DAT_1438286b0; // (-FLT_MAX x4)

class hkSimdFloat32
{
public:
    __m128 m_real;
};

class hkaQuantizedAnimationBuilder
{
public:
    static void getRange(hkSimdFloat32& minimumOut, hkSimdFloat32& spanOut, const float* base, int stride, int n);
};

void hkaQuantizedAnimationBuilder::getRange(hkSimdFloat32& minimumOut, hkSimdFloat32& spanOut, const float* base, int stride, int n)
{
    __m128 minimum = DAT_143828660;
    __m128 maximum = DAT_1438286b0;
    for (int i = 0; i < n; i++)
    {
        __m128 v = _mm_load_ss(base);
        v = _mm_shuffle_ps(v, v, 0);
        minimum = _mm_min_ps(v, minimum);
        maximum = _mm_max_ps(v, maximum);
        base += stride;
    }
    minimumOut.m_real = minimum;
    spanOut.m_real = _mm_sub_ps(maximum, minimum);
}
}   // namespace f4m_141fa9a90

// @f4 0x141fa9ae0
// hkaQuantizedAnimationBuilder::identifyScalarElements   hkaquantizedanimationctor.cpp:451
namespace f4m_141fa9af0 {
class hkaQuantizedAnimationBuilder
{
public:
	struct Range
	{
		hkSimdFloat32 m_minimum;
		hkSimdFloat32 m_span;
	};
	struct StaticScalar
	{
		hkSimdFloat32 m_value;
		hkUint16 m_element;
	};
	struct DynamicScalar
	{
		hkSimdFloat32 m_minimum;
		hkSimdFloat32 m_span;
		hkUint16 m_track;
		hkUint16 m_element;
	};

	static void identifyScalarElements(hkUint16 trackElement, hkUint16 boneElement, const Range* rangeBase,
		const float* referenceBase, float tol, hkArray<StaticScalar, hkContainerHeapAllocator>& staticElementsOut,
		hkArray<DynamicScalar, hkContainerHeapAllocator>& dynamicElementsOut);
};

// src: PC_PDB_2019 0x141fa9af0
void hkaQuantizedAnimationBuilder::identifyScalarElements(hkUint16 trackElement, hkUint16 boneElement,
	const Range* rangeBase, const float* referenceBase, float tol,
	hkArray<StaticScalar, hkContainerHeapAllocator>& staticElementsOut,
	hkArray<DynamicScalar, hkContainerHeapAllocator>& dynamicElementsOut)
{
	const Range& range = rangeBase[trackElement];
	hkSimdFloat32 reference;
	if (referenceBase)
		reference.load<1>(&referenceBase[boneElement]);
	else
		reference.setZero();
	hkSimdFloat32 tolerance;
	tolerance.setFromFloat(tol);

	if (range.m_span <= tolerance + tolerance)
	{
		if (!referenceBase || range.m_minimum < reference - tolerance ||
			range.m_minimum + range.m_span > reference + tolerance)
		{
			StaticScalar s;
			s.m_value.setAddMul(range.m_minimum, range.m_span, hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());
			s.m_element = boneElement;
			staticElementsOut.pushBack(s);
		}
	}
	else
	{
		DynamicScalar d;
		d.m_minimum = range.m_minimum;
		d.m_span = range.m_span;
		d.m_element = boneElement;
		d.m_track = trackElement;
		dynamicElementsOut.pushBack(d);
	}
}
}   // namespace f4m_141fa9af0

// @f4 0x141fa9ee0
// hkaQuantizedAnimationBuilder::align   hkaquantizedanimationctor.cpp:736
namespace f4m_141fa9ef0 {
void hkaQuantizedAnimationBuilder_align(uint32_t *argument1,int argument2)
{
  *argument1 = argument2 + -1 + *argument1 & ~(argument2 - 1U);
  return;
}
}   // namespace f4m_141fa9ef0

// @f4 0x141fa9f00
// hkaQuantizedAnimationBuilder::align   hkaquantizedanimationctor.cpp:742
namespace f4m_141fa9f10 {
// Havok 2014.1 hkaQuantizedAnimation.h
class hkaQuantizedAnimationBuilder
{
	public:
		void align( const int size );

		hkArray< hkUint8 >& m_data;
};

// src: PC_PDB_2019 0x141fa9f10
void hkaQuantizedAnimationBuilder::align( const int size )
{
	const int newSize = ( m_data.getSize() + size - 1 ) & ~( size - 1 );
	for ( int i = m_data.getSize(); i < newSize; i++ )
	{
		m_data.pushBack( 0 );
	}
}
}   // namespace f4m_141fa9f10

// @f4 0x141fa9f90
// hkaQuantizedAnimationBuilder::appendData   hkaquantizedanimationctor.cpp:572
namespace f4m_141fa9fa0 {
class hkaSkeleton;

// src: PC_PDB_2019 0x141fa9fa0
class hkaAnimation
{
public:
    enum AnimationType : int;
};

// src: PC_PDB_2019 0x141fa9fa0
class hkaQuantizedAnimationBuilder
{
public:
    void align(int size);
    void appendData(const void* data, int size);

private:
    hkArray<unsigned char, hkContainerHeapAllocator>& m_data;
    unsigned int& m_endian;
    const hkaSkeleton*& m_skeleton;
    hkEnum<hkaAnimation::AnimationType, int>& m_type;
};

void hkString_memCpy(void* destination, const void* source, int size);

// src: PC_PDB_2019 0x141fa9fa0
void hkaQuantizedAnimationBuilder::appendData(const void* data, int size)
{
    align(size);
    m_data.setSize(m_data.getSize() + size);
    hkString_memCpy(m_data.end() - size, data, size);
}
}   // namespace f4m_141fa9fa0

// @f4 0x141faa020
// hkaQuantizedAnimationBuilder::appendData   hkaquantizedanimationctor.cpp:753
namespace f4m_141faa030 {
void hkaQuantizedAnimationBuilder_appendData(void*, void*, int);

void hkaQuantizedAnimationBuilder_appendData_2(void* apArg1, void* apArg2)
{
    hkaQuantizedAnimationBuilder_appendData(apArg1, apArg2, 2);
}
}   // namespace f4m_141faa030

// @f4 0x141faa040
// hkaQuantizedAnimationBuilder::appendData   hkaquantizedanimationctor.cpp:584
namespace f4m_141faa050 {
void hkaQuantizedAnimationBuilder_align_2(void*, int);
void hkaQuantizedAnimationBuilder_appendData(void*, void*, int);

void hkaQuantizedAnimationBuilder_appendData_3(void* apArg1, void* apArg2)
{
    hkaQuantizedAnimationBuilder_align_2(apArg1, 4);
    hkaQuantizedAnimationBuilder_appendData(apArg1, apArg2, 4);
}
}   // namespace f4m_141faa050

// @f4 0x141faa080
// hkaQuantizedAnimationBuilder::appendData   hkaquantizedanimationctor.cpp:758
namespace f4m_141faa090 {
void hkaQuantizedAnimationBuilder_appendData(void* target, float* value, int count);

void hkaQuantizedAnimationBuilder_appendData_4(void* target, const float* source)
{
    float value = *source;
    hkaQuantizedAnimationBuilder_appendData(target, &value, 4);
}
}   // namespace f4m_141faa090

// @f4 0x141faa0b0
// hkaQuantizedAnimationBuilder::appendData   hkaquantizedanimationctor.cpp:591
namespace f4m_141faa0c0 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
};

// The heap allocator behind hkContainerHeapAllocator (unnamed in the symbol map).
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

class hkArrayUtil {
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

template <typename T, typename Allocator>
class hkArray {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getSize() const { return m_size; }
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    const T& operator[](int i) const { return m_data[i]; }

    static void construct(T* p, int n, const T& e)
    {
        for (int i = 0; i < n; ++i)
            p[i] = e;
    }

    void pushBack(const T& t)
    {
        if (m_size == getCapacity())
            hkArrayUtil::_reserveMore(Allocator::get(), this, sizeof(T));
        construct(m_data + m_size, 1, t);
        m_size++;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkaSkeleton;
namespace hkaAnimation { enum AnimationType {}; }
template <typename E, typename S>
class hkEnum { S m_storage; };

// Writes quantized animation data into caller-owned storage.  src: PC_PDB_2019
class hkaQuantizedAnimationBuilder {
public:
    void appendData(const hkArray<unsigned char, hkContainerHeapAllocator>& data);

    hkArray<unsigned char, hkContainerHeapAllocator>& m_data;
    unsigned int& m_endian;
    const hkaSkeleton*& m_skeleton;
    hkEnum<hkaAnimation::AnimationType, int>& m_type;
};

// src: PC_PDB_2019 0x141faa0c0
void hkaQuantizedAnimationBuilder::appendData(const hkArray<unsigned char, hkContainerHeapAllocator>& data)
{
    for (int i = 0; i < data.getSize(); i++)
        m_data.pushBack(data[i]);
}
}   // namespace f4m_141faa0c0

// @f4 0x141faa150
// hkaQuantizedAnimationBuilder::appendElements   hkaquantizedanimationctor.cpp:601
namespace f4m_141faa160 {
extern void hkaQuantizedAnimationBuilder_align_2(uint64_t, uint64_t);
extern void hkaQuantizedAnimationBuilder_appendData_2(uint64_t, uint64_t);

void hkaQuantizedAnimationBuilder_appendElements(uint64_t argument1,int64_t *argument2)
{
  int value1;

  hkaQuantizedAnimationBuilder_align_2((uint64_t)(argument1), (uint64_t)(2));
  value1 = 0;
  if (0 < (int)argument2[1]) {
    do {
      hkaQuantizedAnimationBuilder_appendData_2((uint64_t)(argument1), (uint64_t)(*argument2 + 0x10 + (int64_t)value1 * 0x20));
      value1 = value1 + 1;
    } while (value1 < (int)argument2[1]);
  }
  return;
}
}   // namespace f4m_141faa160

// @f4 0x141faa1c0
// hkaQuantizedAnimationBuilder::appendElements   hkaquantizedanimationctor.cpp:613
namespace f4m_141faa1d0 {
extern void hkaQuantizedAnimationBuilder_align_2(uint64_t, uint64_t);
extern void hkaQuantizedAnimationBuilder_appendData_2(uint64_t, uint64_t);

void hkaQuantizedAnimationBuilder_appendElements_2(uint64_t argument1,int64_t *argument2)
{
  int value1;

  hkaQuantizedAnimationBuilder_align_2((uint64_t)(argument1), (uint64_t)(2));
  value1 = 0;
  if (0 < (int)argument2[1]) {
    do {
      hkaQuantizedAnimationBuilder_appendData_2((uint64_t)(argument1), (uint64_t)(*argument2 + 0x10 + (int64_t)value1 * 0x20));
      value1 = value1 + 1;
    } while (value1 < (int)argument2[1]);
  }
  return;
}
}   // namespace f4m_141faa1d0

// @f4 0x141faa230
// hkaQuantizedAnimationBuilder::appendElements   hkaquantizedanimationctor.cpp:625
namespace f4m_141faa240 {
extern void hkaQuantizedAnimationBuilder_align_2(uint64_t, uint64_t);
extern void hkaQuantizedAnimationBuilder_appendData_2(uint64_t, uint64_t);

void hkaQuantizedAnimationBuilder_appendElements_3(uint64_t argument1,int64_t *argument2)
{
  int value1;

  hkaQuantizedAnimationBuilder_align_2((uint64_t)(argument1), (uint64_t)(2));
  value1 = 0;
  if (0 < (int)argument2[1]) {
    do {
      hkaQuantizedAnimationBuilder_appendData_2((uint64_t)(argument1), (uint64_t)(*argument2 + 0x22 + (int64_t)value1 * 0x30));
      value1 = value1 + 1;
    } while (value1 < (int)argument2[1]);
  }
  return;
}
}   // namespace f4m_141faa240

// @f4 0x141faa2a0
// hkaQuantizedAnimationBuilder::appendElements   hkaquantizedanimationctor.cpp:637
namespace f4m_141faa2b0 {
extern void hkaQuantizedAnimationBuilder_align_2(uint64_t, uint64_t);
extern void hkaQuantizedAnimationBuilder_appendData_2(uint64_t, uint64_t);

void hkaQuantizedAnimationBuilder_appendElements_4(uint64_t argument1,int64_t *argument2)
{
  int value1;

  hkaQuantizedAnimationBuilder_align_2((uint64_t)(argument1), (uint64_t)(2));
  value1 = 0;
  if (0 < (int)argument2[1]) {
    do {
      hkaQuantizedAnimationBuilder_appendData_2((uint64_t)(argument1), (uint64_t)(*argument2 + 2 + (int64_t)value1 * 4));
      value1 = value1 + 1;
    } while (value1 < (int)argument2[1]);
  }
  return;
}
}   // namespace f4m_141faa2b0

// @f4 0x141faa310
// hkaQuantizedAnimationBuilder::appendValues   hkaquantizedanimationctor.cpp:649
namespace f4m_141faa320 {
struct hkContainerHeapAllocator;

class hkaQuantizedAnimationBuilder
{
public:
    struct StaticScalar
    {
        __m128 value;
        unsigned char pad10[0x10];
    };

    void appendValues(const hkArray<StaticScalar, hkContainerHeapAllocator>& data);
    void align(int alignment);
    void appendData(const float& value);
};

// src: PC_PDB_2019 0x141faa320
void hkaQuantizedAnimationBuilder::appendValues(const hkArray<StaticScalar, hkContainerHeapAllocator>& data)
{
    align(4);
    int index = 0;
    if (*(const int*)((const uint8_t*)&data + 8) > 0)
    {
        size_t offset = 0;
        do
        {
            float value;
            const StaticScalar* scalars = *(StaticScalar* const*)((const uint8_t*)&data + 0);
            __m128 scalar = scalars[index].value;
            _mm_store_ss(&value, scalar);
            appendData(value);
            ++index;
            offset += 0x20;
        } while (index < *(const int*)((const uint8_t*)&data + 8));
    }
}
}   // namespace f4m_141faa320

// @f4 0x141faa380
// hkaQuantizedAnimationBuilder::appendValues   hkaquantizedanimationctor.cpp:662
namespace f4m_141faa390 {
struct SourceEntry_141faa390 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

struct SourceList_141faa390 {
    SourceEntry_141faa390* entries;
    int count;
};

void hkaQuantizedAnimationBuilder_quantizeQuaternion(void* out, SourceEntry_141faa390* entry);
void hkaQuantizedAnimationBuilder_appendData_2(void* writer, void* field);

void hkaQuantizedAnimationBuilder_appendValues(void* writer, SourceList_141faa390* list)
{
    for (int i = 0; i < list->count; ++i) {
        uint8_t buffer[8];
        hkaQuantizedAnimationBuilder_quantizeQuaternion(buffer, &list->entries[i]);
        hkaQuantizedAnimationBuilder_appendData_2(writer, buffer);
        hkaQuantizedAnimationBuilder_appendData_2(writer, buffer + 2);
        hkaQuantizedAnimationBuilder_appendData_2(writer, buffer + 4);
    }
}
}   // namespace f4m_141faa390

// @f4 0x141faa400
// hkaQuantizedAnimationBuilder::appendRangeMinimums   hkaquantizedanimationctor.cpp:677
namespace f4m_141faa410 {
// src: PC_PDB_2019 0x141faa410
class hkSimdFloat32
{
public:
    float getReal() const { return _mm_cvtss_f32(m_real); }
    __m128 m_real;
};

struct hkContainerHeapAllocator;

template <class T, class A> class hkArray
{
public:
    int getSize() const { return m_size; }
    const T& operator[](int i) const { return m_data[i]; }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkaQuantizedAnimationBuilder
{
public:
    struct DynamicScalar
    {
        hkSimdFloat32 m_minimum;
        hkSimdFloat32 m_span;
        hkSimdFloat32 m_extra;
    };
    void appendRangeMinimums(const hkArray<DynamicScalar, hkContainerHeapAllocator>& data);
    void align(int alignment);
    void appendData(const float& value);
};

void hkaQuantizedAnimationBuilder::appendRangeMinimums(const hkArray<DynamicScalar, hkContainerHeapAllocator>& data)
{
    align(4);
    for (int i = 0; i < data.getSize(); i++)
    {
        float minimum = data[i].m_minimum.getReal();
        appendData(minimum);
    }
}
}   // namespace f4m_141faa410

// @f4 0x141faa470
// hkaQuantizedAnimationBuilder::appendRangeSpans   hkaquantizedanimationctor.cpp:689
namespace f4m_141faa480 {
struct DynamicScalar
{
    char head[0x10];
    __m128 value;
    char tail[0x10];
};

struct hkArrayDynamicScalar
{
    DynamicScalar* data;
    int count;
};

struct hkaQuantizedAnimationBuilder
{
    void appendRangeSpans(const hkArrayDynamicScalar& data);
};

extern "C" float DAT_142c92198;
extern "C" void hkaQuantizedAnimationBuilder_align_2(void* self, int align);
extern "C" void hkaQuantizedAnimationBuilder_appendData_4(void* self, const float* value);

// src: PC_PDB_2019 0x141faa480
void hkaQuantizedAnimationBuilder::appendRangeSpans(const hkArrayDynamicScalar& data)
{
    hkaQuantizedAnimationBuilder_align_2(this, 4);
    float value = DAT_142c92198;
    __m128 first = _mm_load_ss(&value);
    __m128 scale = _mm_shuffle_ps(first, first, 0);
    for (int i = 0; i < data.count; ++i)
    {
        const DynamicScalar& item = data.data[i];
        value = _mm_cvtss_f32(_mm_mul_ps(item.value, scale));
        hkaQuantizedAnimationBuilder_appendData_4(this, &value);
    }
}
}   // namespace f4m_141faa480

// @f4 0x141faa510
// hkaQuantizedAnimationBuilder::appendValues   hkaquantizedanimationctor.cpp:703
namespace f4m_141faa520 {
// Havok 2014.1: hkaQuantizedAnimation.h
class hkaQuantizedAnimationBuilder
{
	public:
		struct Range
		{
			hkSimdReal m_minimum;
			hkSimdReal m_span;
		};

		struct DynamicScalar
		{
			Range m_range;
			hkUint16 m_trackElement;
			hkUint16 m_boneElement;
		};

		void appendData( const hkUint16& val );
		void appendValues( const hkArray< DynamicScalar >& data, const hkReal* base );

		static hkUint16 __cdecl quantize16( hkReal value, const Range& range );

		hkArray< hkUint8 >& m_data;
};

// src: PC_PDB_2019 0x141faa520
void hkaQuantizedAnimationBuilder::appendValues( const hkArray< DynamicScalar >& data, const hkReal* base )
{
	for ( int i = 0; i < data.getSize(); i++ )
	{
		const DynamicScalar& element = data[i];
		const hkUint16 value = quantize16( base[ element.m_trackElement ], element.m_range );
		appendData( value );
	}
}
}   // namespace f4m_141faa520

// @f4 0x141faa590
// hkaQuantizedAnimationBuilder::appendValues   hkaquantizedanimationctor.cpp:718
namespace f4m_141faa5a0 {
struct SourceEntry_141faa390;

struct IndexEntry_141faa5a0 {
    uint16_t index;
    uint16_t unk02;
};

struct IndexList_141faa5a0 {
    IndexEntry_141faa5a0* indices;
    int count;
};

struct Vertex_141faa5a0 {
    uint64_t unk00;
    uint64_t unk08;
};

struct Writer_141faa5a0;
void hkaQuantizedAnimationBuilder_quantizeQuaternion(void*,SourceEntry_141faa390*);
void hkaQuantizedAnimationBuilder_appendData_2(void*,void*);

void hkaQuantizedAnimationBuilder_appendValues_2(Writer_141faa5a0* writer, IndexList_141faa5a0* list, Vertex_141faa5a0* vertices)
{
    for (int i = 0; i < list->count; ++i) {
        uint16_t index = list->indices[i].index;
        uint8_t buffer[8];
        hkaQuantizedAnimationBuilder_quantizeQuaternion(buffer, (SourceEntry_141faa390*)(&vertices[index]));
        hkaQuantizedAnimationBuilder_appendData_2((void*)writer, buffer);
        hkaQuantizedAnimationBuilder_appendData_2((void*)writer, buffer + 2);
        hkaQuantizedAnimationBuilder_appendData_2((void*)writer, buffer + 4);
    }
}
}   // namespace f4m_141faa5a0

// @f4 0x141faa630
// hkaQuantizedAnimationBuilder::quantize16   hkaquantizedanimationctor.cpp:893
namespace f4m_141faa640 {

class hkaSkeleton;
class hkaAnimation { public: enum AnimationType : int; };
class hkaQuantizedAnimationBuilder
{
    hkArray<hkUint8>& m_data;
    hkUint32& m_endian;
    const hkaSkeleton*& m_skeleton;
    hkEnum<hkaAnimation::AnimationType, int>& m_type;
public:
    struct Range
    {
        hkSimdFloat32 m_minimum;
        hkSimdFloat32 m_span;
    };
    static hkUint16 quantize16(float value, const Range& range);
};

// src: PC_PDB_2019 0x141faa640
hkUint16 hkaQuantizedAnimationBuilder::quantize16(float value, const Range& range)
{
    hkSimdFloat32 scaled = (hkSimdFloat32::fromFloat(value) - range.m_minimum) / range.m_span;
    scaled.mul(hkSimdFloat32::fromInt32(65535));
    hkUint16 result;
    scaled.storeSaturateUint16(&result);
    return result;
}
}   // namespace f4m_141faa640

// @f4 0x141faa690
// hkaQuantizedAnimationBuilder::quantizeQuaternion   hkaquantizedanimationctor.cpp:902
namespace f4m_141faa6a0 {
void hkaSignedQuaternion_packSignedQuaternion48(void*, void*);

void hkaQuantizedAnimationBuilder_quantizeQuaternion(void* apArg1, void* apArg2)
{
    hkaSignedQuaternion_packSignedQuaternion48(apArg2, apArg1);
}
}   // namespace f4m_141faa6a0

// @f4 0x141faaac0
// hkArray<hkaQuantizedAnimation::TrackCompressionParams,hkContainerHeapAllocator>::hkArray<hkaQuantizedAnimation::TrackCompressionParams,hkContainerHeapAllocator>   hkarray.inl:552
namespace f4m_141faaad0 {
class hkPlacementNewArg;
inline void* operator new(size_t, hkPlacementNewArg* p) throw() { return p; }
inline void operator delete(void*, hkPlacementNewArg*) throw() {}

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);

    template<typename T>
    T* _bufAlloc(int& reqNumInOut)
    {
        const int SIZE_ELEM = sizeof(T);
        int n = reqNumInOut * SIZE_ELEM;
        void* p = bufAlloc(n);
        reqNumInOut = n / SIZE_ELEM;
        return static_cast<T*>(p);
    }
};

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*) { return hkContainerHeapAllocator_s_alloc; }

    // hkContainerHeapAllocator::s_alloc
    static Allocator hkContainerHeapAllocator_s_alloc;
};

class hkaQuantizedAnimation
{
public:
    struct TrackCompressionParams
    {
        TrackCompressionParams();

        float m_rotationTolerance;
        float m_translationTolerance;
        float m_scaleTolerance;
        float m_floatingTolerance;
    };
};

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    hkArrayBase() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}

    // (Havok declares these HK_FORCE_INLINE.)
    static __forceinline void construct(T* t, int n)
    {
        for (int i = 0; i < n; ++i)
            new (reinterpret_cast<hkPlacementNewArg*>(t + i)) T;
    }

    static __forceinline void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            new (reinterpret_cast<hkPlacementNewArg*>(t + i)) T(tcopy);
    }

    static __forceinline void constructWithCopyPod(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline hkArray() {}

    // Array of n copies of t.
    // src: PC_PDB_2019 0x141faaad0
    hkArray(int n, const T& t)
    {
        const int size = n;
        T* p = n ? Allocator::get(this).template _bufAlloc<T>(n) : 0;
        this->m_data = p;
        this->m_size = size;
        this->m_capacityAndFlags = n ? n : int(hkArrayBase<T>::DONT_DEALLOCATE_FLAG);
        hkArrayBase<T>::constructWithCopy(p, size, t);
    }
};

template hkArray<hkaQuantizedAnimation::TrackCompressionParams, hkContainerHeapAllocator>::hkArray(int n, const hkaQuantizedAnimation::TrackCompressionParams& t);
}   // namespace f4m_141faaad0
