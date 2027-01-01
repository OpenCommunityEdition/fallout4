#include "f4_common.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include "havok_base.h"
#include <new>
#include <cstdint>

// @f4 0x141768cd0
// hkArrayUtil::constructWithCopy<hkMassElement>   hkarrayutil.inl:33
namespace f4m_141768ce0 {
class hkVector4f
{
    __m128 m_quad;
};

class hkMatrix3f
{
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
};

class hkRotationf : public hkMatrix3f
{
};

class hkTransformf
{
    hkRotationf m_rotation;
    hkVector4f m_translation;
};

struct hkMassProperties
{
    float m_volume;
    float m_mass;
    hkVector4f m_centerOfMass;
    hkMatrix3f m_inertiaTensor;
};

struct hkMassElement
{
    hkMassProperties m_properties;
    hkTransformf m_transform;
};

namespace hkTrait
{
template <int Value>
struct TraitBool {};
}

class hkArrayUtil
{
public:
    template <class Element>
    static void constructWithCopy(Element* elements, int count, const Element& value, hkTrait::TraitBool<0>);
};

// src: PC_PDB_2019 0x141768ce0
template <>
void hkArrayUtil::constructWithCopy<hkMassElement>(
    hkMassElement* elements, int count, const hkMassElement& value, hkTrait::TraitBool<0>)
{
    for (int index = 0; index < count; ++index)
        new (elements + index) hkMassElement(value);
}
}   // namespace f4m_141768ce0

// @f4 0x141768d80
// hkAddByteOffsetConst<hkMassElement>   hkbasetypes.h:57
namespace f4m_141768d90 {
// hkAddByteOffsetConst_f: adds a byte offset to a buffer pointer.
char* hkAddByteOffsetConst_f(char* a, size_t b) {
    return a + b;
}
}   // namespace f4m_141768d90

// @f4 0x141769010
// hkInplaceArray<hkMassElement,1,hkContainerHeapAllocator>::~hkInplaceArray<hkMassElement,1,hkContainerHeapAllocator>   hkarray.h:389
namespace f4m_141769020 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x141769020)

struct hkMemoryAllocator_141769020 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141769020 {
    uint64_t f[18];
};

template <typename T>
struct hkArray_141769020 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_141769020() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141769020*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141769020<Elem_141769020>;
}   // namespace f4m_141769020

// @f4 0x141769070
// hkInplaceArray<hkMassElement,3,hkContainerHeapAllocator>::~hkInplaceArray<hkMassElement,3,hkContainerHeapAllocator>   hkarray.h:389
namespace f4m_141769080 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x141769080)

struct hkMemoryAllocator_141769080 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141769080 {
    uint64_t f[18];
};

template <typename T>
struct hkArray_141769080 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_141769080() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141769080*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141769080<Elem_141769080>;
}   // namespace f4m_141769080

// @f4 0x141769170
// hkArrayBase<hkMassElement>::_pushBack   hkarray.inl:274
namespace f4m_141769180 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    // Copy-constructs n elements (the non-POD path).
    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T(tcopy);
        }
    }
};

class hkVector4f
{
public:
    __m128 m_quad;
};

class hkMatrix3f
{
public:
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
};

class hkRotationf : public hkMatrix3f
{
};

class hkTransformf
{
public:
    hkRotationf m_rotation;
    hkVector4f  m_translation;
};

struct hkMassProperties
{
    float      m_volume;
    float      m_mass;
    hkVector4f m_centerOfMass;
    hkMatrix3f m_inertiaTensor;
};

struct hkMassElement
{
    hkMassProperties m_properties;
    hkTransformf     m_transform;
};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // src: PC_PDB_2019 0x141769180
    void _pushBack(hkMemoryAllocator& alloc, const T& t)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
        m_size++;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template void hkArrayBase<hkMassElement>::_pushBack(hkMemoryAllocator& alloc, const hkMassElement& t);
}   // namespace f4m_141769180

// @f4 0x1417692d0
// hkArrayBase<hkGeometry::Triangle>::_setSize   hkarray.inl:310
namespace f4m_1417692e0 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_1417692e0 {
    uint8_t unk00[16];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x1417692e0
template <>
void hkArrayBase<Elem_1417692e0>::_setSize(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_1417692e0)));
    }
    m_size = n;
}
}   // namespace f4m_1417692e0

// @f4 0x141769550
// hkArray<hkMassElement,hkContainerHeapAllocator>::pushBack   hkarray.h:345
namespace f4m_141769560 {
struct Object;

struct Object
{
    void* m0;
    int m8;
    int mc;
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkArrayUtil_reserveMore(void*, Object*, int);

void hkArray_pushBack(Object* apArg1, void* apArg2)
{
    if (apArg1->m8 == (apArg1->mc & 0x3fffffff))
    {
        hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, apArg1, 0x90);
    }

    __int64 index = (__int64)apArg1->m8 * 144;
    void* target = (uint8_t*)apArg1->m0 + index;

    if (target != 0)
    {
        const __m128* src = (const __m128*)apArg2;
        _mm_store_ps((float*)target, src[0]);
        _mm_store_ps((float*)((uint8_t*)target + 0x10), src[1]);
        _mm_store_ps((float*)((uint8_t*)target + 0x20), src[2]);
        _mm_store_ps((float*)((uint8_t*)target + 0x30), src[3]);
        _mm_store_ps((float*)((uint8_t*)target + 0x40), src[4]);
        _mm_store_ps((float*)((uint8_t*)target + 0x50), src[5]);
        _mm_store_ps((float*)((uint8_t*)target + 0x60), src[6]);
        _mm_store_ps((float*)((uint8_t*)target + 0x70), src[7]);
        _mm_store_ps((float*)((uint8_t*)target + 0x80), src[8]);
    }

    ++apArg1->m8;
}
}   // namespace f4m_141769560

// @f4 0x141769600
// hkArray<hkGeometry::Triangle,hkContainerHeapAllocator>::setSize   hkarray.h:348
namespace f4m_141769610 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct Alloc_141769610 {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct Elem_141769610 {
    uint8_t unk00[16];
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

// src: PC_PDB_2019 0x141769610
template <>
void hkArray<Elem_141769610, Alloc_141769610>::setSize(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(Alloc_141769610::get(), this, newCap, static_cast<int>(sizeof(Elem_141769610)));
    }
    m_size = n;
}
}   // namespace f4m_141769610
