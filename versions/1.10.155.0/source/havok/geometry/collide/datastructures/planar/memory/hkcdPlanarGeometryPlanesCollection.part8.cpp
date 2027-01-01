#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <emmintrin.h>
#include <intrin.h>
#include <cstdint>
#include <xmmintrin.h>
#include <atomic>
#include <new>

// @f4 0x141f23cb0
// hkcdPlanarGeometryPlanesCollection::computeMaxNumUsedBits   hkcdplanargeometryplanescollection.cpp:216
namespace f4m_141f23cc0 {
class hkcdPlanarGeometryPlanesCollection : public hkReferencedObject
{
public:
    void computeMaxNumUsedBits(int& normalBitsOut, int& offsetBitsOut) const;

private:
    enum { NUM_BOUNDARY_PLANES = 6 };
    hkVector4f m_offsetAndScale;
    hkArray<hkcdPlanarGeometryPrimitives::Plane> m_planes;
};

// src: PC_PDB_2019 0x141f23cc0
void hkcdPlanarGeometryPlanesCollection::computeMaxNumUsedBits(int& normalBitsOut, int& offsetBitsOut) const
{
    hkIntVector maxUsedBits;
    maxUsedBits.setZero();
    hkIntVector highestBitIndices;
    highestBitIndices.set(63, 63, 63, 127);

    for (hkLong planeIndex = m_planes.getSize() - 1; planeIndex >= NUM_BOUNDARY_PLANES; --planeIndex)
    {
        const hkcdPlanarGeometryPrimitives::Plane& plane = m_planes.begin()[planeIndex];
        hkInt64Vector4 normal;
        plane.getExactNormal(normal);
        hkInt64Vector4 absoluteNormal;
        absoluteNormal.setAbs(normal);

        hkSimdInt<128> offset;
        plane.getExactOffset(offset);
        hkSimdInt<128> absoluteOffset;
        absoluteOffset.setAbs(offset);

        hkIntVector usedBits;
        absoluteNormal.countLeadingZeros<3>(usedBits);
        usedBits.setComponent<3>(absoluteOffset.countLeadingZeros());
        usedBits.setSubS32(highestBitIndices, usedBits);
        maxUsedBits.setMaxS32(maxUsedBits, usedBits);
    }

    normalBitsOut = maxUsedBits.horizontalMaxS32<3>();
    offsetBitsOut = maxUsedBits.getComponent<3>();
}
}   // namespace f4m_141f23cc0

// @f4 0x141f24160
// hkcdPlanarGeometryPlanesCollection::weldPlanes   hkcdplanargeometryplanescollection.cpp:418
namespace f4m_141f24170 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x20];
    unsigned char m20;
    uint8_t pad21[0xf];
    Object2* m30;
};

struct Object2
{
    void* m0;
    int m8;
    int mc;
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void* vf4(void*, int);
};

struct Object4
{
    uint8_t pad0[0x58];
    Object5* m58;
};

struct Object5
{
    virtual void vf0();
    virtual void vf1();
    virtual void* vf2(void*, int);
};

struct StackObj30
{
    void* m0;
    int m8;
    unsigned int mc;
};

struct StackObj20
{
    void* m0;
    int m8;
    unsigned int mc;
};

extern int hkMemoryRouter_s_memoryRouter;
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void* hkArray_swap(void*, void*);
void* hkcdPlanarGeometryWeldUtil_weldPlanes(void*, void*, void*);
extern "C" __declspec(dllimport) Object4* __stdcall TlsGetValue(int);

void hkcdPlanarGeometryPlanesCollection_weldPlanes(Object* apArg1, void* apArg2)
{
    StackObj20 tmp;
    StackObj30 tmp2;
    tmp2.m0 = 0;
    tmp2.m8 = 0;
    tmp2.mc = 0x80000000;
    tmp.m0 = 0;
    tmp.m8 = 0;
    tmp.mc = 0x80000000;
    hkcdPlanarGeometryWeldUtil_weldPlanes(&apArg1->m20, &tmp2, (apArg2 != 0 ? (void*)(apArg2) : (void*)(&tmp)));
    hkArray_swap(&apArg1->m20, &tmp2);
    Object2* value8 = apArg1->m30;
    if (value8 != 0)
    {
        int value4 = value8->mc;
        (&value8->m8)[0] = 0;
        if (value4 >= 0)
        {
            Object3* allocator = (Object3*)hkContainerHeapAllocator_s_alloc;
            void* data = value8->m0;
            int bytes = (value4 & 0x3fffffff) * 0x10;
            allocator->vf4(data, bytes);
        }
        (&value8->m0)[0] = 0;
        (&value8->mc)[0] = 0x80000000;
        Object4* result4 = (Object4*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        result4->m58->vf2(value8, 0x30);
        (&apArg1->m30)[0] = 0;
    }
    int remapCount = tmp.mc;
    (&tmp.m8)[0] = 0;
    if (remapCount >= 0)
    {
        Object3* allocator = (Object3*)hkContainerHeapAllocator_s_alloc;
        void* data = tmp.m0;
        int bytes = (remapCount & 0x3fffffff) * 4;
        allocator->vf4(data, bytes);
    }
    (&tmp.m0)[0] = 0;
    (&tmp.mc)[0] = 0x80000000;
    int weldedCount = tmp2.mc;
    (&tmp2.m8)[0] = 0;
    if (weldedCount >= 0)
    {
        Object3* allocator = (Object3*)hkContainerHeapAllocator_s_alloc;
        void* data = tmp2.m0;
        int bytes = (weldedCount & 0x3fffffff) * 0x40;
        allocator->vf4(data, bytes);
    }
}
}   // namespace f4m_141f24170

// @f4 0x141f271e0
// hkcdPlanarGeometryImpl::computeRotationMatrix   hkcdplanargeometryplanescollection.cpp:271
namespace f4m_141f271f0 {
namespace hkcdPlanarGeometryImpl
{
	int __cdecl computeRotationMatrix(hkIntVectorParameter qIn, hkIntVector& row0Out, hkIntVector& row1Out, hkIntVector& row2Out);
}

// Builds the (unnormalized) rotation matrix of an integer quaternion; returns its squared length.
// src: PC_PDB_2019 0x141f271f0
int __cdecl hkcdPlanarGeometryImpl::computeRotationMatrix(hkIntVectorParameter qIn, hkIntVector& row0Out, hkIntVector& row1Out, hkIntVector& row2Out)
{
	const int x = qIn.getComponent<0>();
	const int y = qIn.getComponent<1>();
	const int z = qIn.getComponent<2>();
	const int w = qIn.getComponent<3>();

	const int xx = x * x;
	const int yy = y * y;
	const int zz = z * z;
	const int ww = w * w;
	const int xy = x * y;
	const int xz = x * z;
	const int wx = w * x;
	const int yz = y * z;
	const int wy = w * y;
	const int wz = w * z;

	row0Out.set(ww + xx - yy - zz, 2 * (xy - wz), 2 * (xz + wy), 0);
	row1Out.set(2 * (xy + wz), ww - xx + yy - zz, 2 * (yz - wx), 0);
	row2Out.set(2 * (xz - wy), 2 * (yz + wx), ww - xx - yy + zz, 0);

	return ww + xx + yy + zz;
}
}   // namespace f4m_141f271f0

// @f4 0x141f278d0
// hkInt64Vector4::dot<3>   hksseint64vector4.inl:375
namespace f4m_141f278e0 {
#define HK_MASKTOCMP_F DAT_142ea1b60
const hkSimdInt<128> (hkInt64Vector4::*force_emit)(hkIntVectorParameter) const = &hkInt64Vector4::dot<3>;
}   // namespace f4m_141f278e0

// @f4 0x141f27b90
// hkInt64Vector4::dot_64<3>   hksseint64vector4.inl:465
namespace f4m_141f27ba0 {
#define HK_MASKTOCMP_F DAT_142ea1b60
hkInt64 (hkInt64Vector4::*force_emit)(hkIntVectorParameter) const = &hkInt64Vector4::dot_64<3>;
}   // namespace f4m_141f27ba0

// @f4 0x141f27db0
// hkMath::greatestCommonDivisor<unsigned __int64>   hkmathfuncs.h:1165
namespace f4m_141f27dc0 {
// hkMath_greatestCommonDivisor: 706 bytes.
// Real name (PC_PDB_2019): hkMath::greatestCommonDivisor<unsigned __int64>
// Declaration: unsigned __int64 hkMath::greatestCommonDivisor<unsigned __int64>(unsigned __int64 a, unsigned __int64 b)
// Decorated: ??$greatestCommonDivisor@_K@hkMath@@YA_K_K0@Z
// Original source file: Havok/Geometry/Collide/DataStructures/Planar/Memory/hkcdPlanarGeometryPlanesCollection.cpp
// Tag it: // src: PC_PDB_2019 0x141f27dc0
// Read it with `python3 f4check.py --disasm 0x141f27dc0` (from your own executable),
// write it below, then check with `python3 f4check.py starter.cpp --pack .`

template hkUint64 hkMath::greatestCommonDivisor<hkUint64>(hkUint64, hkUint64);
}   // namespace f4m_141f27dc0

// @f4 0x141f28080
// hkIntVector::horizontalMaxS32<3>   hksseintvector.inl:1827
namespace f4m_141f28090 {
// int hkIntVector::horizontalMaxS32<3>() const
// src: PC_PDB_2019 0x141f28090
struct hkIntVector_141f28090
{
    __m128i m_quad;
    int hkIntVector_horizontalMaxS32() const;
};

int hkIntVector_141f28090::hkIntVector_horizontalMaxS32() const
{
    const __m128i x = _mm_shuffle_epi32(m_quad, _MM_SHUFFLE(0, 0, 0, 0));
    const __m128i y = _mm_shuffle_epi32(m_quad, _MM_SHUFFLE(1, 1, 1, 1));
    const __m128i z = _mm_shuffle_epi32(m_quad, _MM_SHUFFLE(2, 2, 2, 2));
    const __m128i gt0 = _mm_cmpgt_epi32(x, y);
    const __m128i xy = _mm_or_si128(_mm_andnot_si128(gt0, y), _mm_and_si128(gt0, x));
    const __m128i gt1 = _mm_cmpgt_epi32(xy, z);
    const __m128i xyz = _mm_or_si128(_mm_and_si128(gt1, xy), _mm_andnot_si128(gt1, z));
    return _mm_cvtsi128_si32(xyz);
}
}   // namespace f4m_141f28090

// @f4 0x141f280d0
// hkIntVector::horizontalMinS32<3>   hksseintvector.inl:1712
namespace f4m_141f280e0 {
class hkIntVector {
public:
    template <int N> int horizontalMinS32() const;
    template <int I> void setBroadcast(const hkIntVector& v) { m_quad = _mm_shuffle_epi32(v.m_quad, _MM_SHUFFLE(I, I, I, I)); }
    void setMinS32(const hkIntVector& a, const hkIntVector& b) {
        const __m128i aLtB = _mm_cmpgt_epi32(b.m_quad, a.m_quad);
        m_quad = _mm_or_si128(_mm_and_si128(aLtB, a.m_quad), _mm_andnot_si128(aLtB, b.m_quad));
    }
    int getComponent0() const { return _mm_cvtsi128_si32(m_quad); }
    __m128i m_quad;
};

// src: PC_PDB_2019 0x141f280e0
template <>
int hkIntVector::horizontalMinS32<3>() const {
    hkIntVector x, y, z;
    y.setBroadcast<1>(*this);
    x.setBroadcast<0>(*this);
    z.setBroadcast<2>(*this);
    x.setMinS32(x, y);
    x.setMinS32(x, z);
    return x.getComponent0();
}
}   // namespace f4m_141f280e0

// @f4 0x141f28370
// hkcdPlanarGeometryPredicates::OrientationCacheBase<12>::~OrientationCacheBase<12>
namespace f4m_141f28380 {
// src: PC_PDB_2019 0x140060630 (twin 0x141f28380)

struct hkMemoryAllocator_141f28380 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141f28380 {
    uint64_t f[2];
};

template <typename T>
struct hkArray_141f28380 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141f28380*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141f28380<Elem_141f28380>;
}   // namespace f4m_141f28380

// @f4 0x141f284e0
// hkcdPlanarGeometryPredicates::OrientationCacheBase<12>::`scalar deleting destructor'
namespace f4m_141f284f0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

struct HeapAlloc {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void* p, uint32_t size);
};

extern "C" void* hkContainerHeapAllocator_s_alloc[];

struct TlsAlloc {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    TlsAlloc* alloc58;
};

struct hkArr {
    void* data;
    uint32_t size;
    uint32_t capAndFlags;
};

hkArr* target_141f284f0(hkArr* self, uint32_t flags) {
    uint32_t cap = self->capAndFlags;
    self->size = 0;
    if ((cap & 0x80000000u) == 0) {
        reinterpret_cast<HeapAlloc*>(hkContainerHeapAllocator_s_alloc)->Free(self->data, static_cast<uint32_t>((cap & 0x3fffffffu) * static_cast<size_t>(16)));
    }
    self->data = nullptr;
    self->capAndFlags = 0x80000000u;
    if (flags & 1) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x30);
    }
    return self;
}
}   // namespace f4m_141f284f0

// @f4 0x141f28780
// hkArrayBase<hkcdPlanarGeometryPrimitives::Plane>::_expandBy   hkarray.inl:351
namespace f4m_141f28790 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct hkResult {
    hkResult() {}
    int m_enum;
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& a, void* array, int reqCapacity, int sizeElem);
};
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    void _reserve(hkMemoryAllocator& alloc, int n) {
        const int capacity = getCapacity();
        if (capacity < n) {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }
    T* _expandBy(hkMemoryAllocator& alloc, int n);
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    ~hkArray();
    void releaseMemory() {
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, this->getCapacity() * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};

namespace hkcdPlanarGeometryPrimitives { struct Plane { int64_t m_iEqn[4]; double m_dEqn[4]; }; }
typedef hkcdPlanarGeometryPrimitives::Plane GPlane;

// src: PC_PDB_2019 0x141f28790
template <>
GPlane* hkArrayBase<GPlane>::_expandBy(hkMemoryAllocator& alloc, int n) {
    const int oldSize = m_size;
    _reserve(alloc, oldSize + n);
    m_size += n;
    return m_data + oldSize;
}
}   // namespace f4m_141f28790

// @f4 0x141f288b0
// hkArrayBase<hkcdPlanarGeometryPrimitives::Plane>::_setSize   hkarray.inl:310
namespace f4m_141f288c0 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_141f288c0 {
    uint8_t unk00[64];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141f288c0
template <>
void hkArrayBase<Elem_141f288c0>::_setSize(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_141f288c0)));
    }
    m_size = n;
}
}   // namespace f4m_141f288c0

// @f4 0x141f289b0
// hkcdPlanarGeometryPlanesCollection::clearCaches   hkcdplanargeometryplanescollection.inl:138
namespace f4m_141f289c0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x30];
    Object2* m30; // +0x30
};

struct Object2
{
    void* m0; // +0x0
    int m8; // +0x8
    int mc; // +0xc
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(void*, int);
};

struct Object4
{
    uint8_t pad0[0x58];
    Object5* m58; // +0x58
};

struct Object5
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(void*, int);
};

extern int hkMemoryRouter_s_memoryRouter;
extern unsigned char hkContainerHeapAllocator_s_alloc[];
extern "C" __declspec(dllimport) Object4* __stdcall TlsGetValue(int);

void hkcdPlanarGeometryPlanesCollection_clearCaches(Object* apArg1)
{
    void* value3 = apArg1->m30;
    if (apArg1->m30 != 0)
    {
        Object2* value = apArg1->m30;
        int value2 = apArg1->m30->mc;
        apArg1->m30->m8 = 0;
        if (value2 >= 0)
        {
            ((Object3*)hkContainerHeapAllocator_s_alloc)->vf4(value->m0, (value2 & 0x3fffffff) * 0x10);
        }
        value->m0 = 0;
        value->mc = 0x80000000;
        TlsGetValue(hkMemoryRouter_s_memoryRouter)->m58->vf2(value, 0x30);
        apArg1->m30 = 0;
        value3 = value;
    }
}
}   // namespace f4m_141f289c0

// @f4 0x141f28a40
// hkcdPlanarGeometryPrimitives::Plane::computeApproxEquation   hkcdplanargeometryprimitives.inl:216
namespace f4m_141f28a50 {
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison
void (hkcdPlanarGeometryPrimitives::Plane::*force_emit)() = &hkcdPlanarGeometryPrimitives::Plane::computeApproxEquation;
}   // namespace f4m_141f28a50

// @f4 0x141f29110
// hkArray<hkcdPlanarGeometryPrimitives::Plane,hkContainerHeapAllocator>::expandBy   hkarray.h:352
namespace f4m_141f29120 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct hkResult {
    hkResult() {}
    int m_enum;
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& a, void* array, int reqCapacity, int sizeElem);
};
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    void _reserve(hkMemoryAllocator& alloc, int n) {
        const int capacity = getCapacity();
        if (capacity < n) {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }
    T* _expandBy(hkMemoryAllocator& alloc, int n);
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    ~hkArray();
    T* expandBy(int n);
    void releaseMemory() {
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, this->getCapacity() * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};

namespace hkcdPlanarGeometryPrimitives { struct Plane { int64_t m_iEqn[4]; double m_dEqn[4]; }; }
typedef hkcdPlanarGeometryPrimitives::Plane GPlane;

// src: PC_PDB_2019 0x141f29120
template <>
GPlane* hkArray<GPlane, hkContainerHeapAllocator>::expandBy(int n) {
    const int oldSize = this->m_size;
    this->_reserve(hkContainerHeapAllocator::get(), oldSize + n);
    this->m_size += n;
    return this->m_data + oldSize;
}
}   // namespace f4m_141f29120

// @f4 0x141f292c0
// hkcdPlanarGeometryPrimitives::Plane::setExactEquation   hkcdplanargeometryprimitives.inl:53
namespace f4m_141f292d0 {
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison
void (hkcdPlanarGeometryPrimitives::Plane::*force_emit)(const hkInt64Vector4&, const hkSimdInt<128>&, bool) = &hkcdPlanarGeometryPrimitives::Plane::setExactEquation;
}   // namespace f4m_141f292d0

// @f4 0x141f29ac0
// hkSimdInt<128>::setGreatestCommonDivisor   hksimdint128.inl:131
namespace f4m_141f29ad0 {
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison
void (hkSimdInt<128>::*force_emit)(const hkSimdInt<128>&, const hkSimdInt<128>&) = &hkSimdInt<128>::setGreatestCommonDivisor;
}   // namespace f4m_141f29ad0

// @f4 0x141f29e60
// hkArray<hkcdPlanarGeometryPrimitives::Plane,hkContainerHeapAllocator>::setSize   hkarray.h:348
namespace f4m_141f29e70 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct Alloc_141f29e70 {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct Elem_141f29e70 {
    uint8_t unk00[64];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    void setSize(int n);
};

// src: PC_PDB_2019 0x141f29e70
template <>
void hkArray<Elem_141f29e70, Alloc_141f29e70>::setSize(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(Alloc_141f29e70::get(), this, newCap, static_cast<int>(sizeof(Elem_141f29e70)));
    }
    m_size = n;
}
}   // namespace f4m_141f29e70

// @f4 0x141f29ec0
// hkSimdInt<128>::setUnsignedDiv   hksimdint.inl:352
namespace f4m_141f29ed0 {
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison
void (hkSimdInt<128>::*force_emit)(const hkSimdInt<128>&, const hkSimdInt<128>&) = &hkSimdInt<128>::setUnsignedDiv;
}   // namespace f4m_141f29ed0

// @f4 0x141f2a370
// hkcdPlanarGeometryPrimitives::Plane::simplify   hkcdplanargeometryprimitives.inl:186
namespace f4m_141f2a380 {
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison
struct _Emit : hkcdPlanarGeometryPrimitives::Plane {
    typedef void (hkcdPlanarGeometryPrimitives::Plane::*Fn)();
    static Fn get() { return &hkcdPlanarGeometryPrimitives::Plane::simplify; }
};
_Emit::Fn force_emit = _Emit::get();
}   // namespace f4m_141f2a380
