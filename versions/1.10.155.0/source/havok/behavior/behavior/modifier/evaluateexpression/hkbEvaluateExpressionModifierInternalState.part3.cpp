#include "f4_common.h"
#include <windows.h>
#include <emmintrin.h>
#include <xmmintrin.h>
#include <intrin.h>
#include <cstddef>
#include <new>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141fcb790
// hkbEvaluateExpressionModifierInternalState::operator new   hkbevaluateexpressionmodifierinternalstate.h:24
namespace f4m_141fcb7a0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};
class hkMemoryRouter {
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)); }
    hkMemoryAllocator& heap() { return *m_heap; }
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    hkMemoryAllocator* m_heap;   // 58
};

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    uint16_t m_referenceCount;    // 08
    uint16_t m_memSizeAndFlags;   // 0a
    uint32_t m_pad;
};
class hkbEvaluateExpressionModifierInternalState : public hkReferencedObject {
public:
    static void* operator new(size_t nbytes);
public:
    static void operator delete(void* p, size_t nbytes);
};

// src: PC_PDB_2019 0x141fcb7a0 (HK_DECLARE_CLASS_ALLOCATOR new)
void* hkbEvaluateExpressionModifierInternalState::operator new(size_t nbytes) {
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace f4m_141fcb7a0

// @f4 0x141fcb7c0
// hkArray<hkbEvaluateExpressionModifier::InternalExpressionData,hkContainerHeapAllocator>::operator=   hkarray.inl:583
namespace f4m_141fcb7d0 {
struct hkResult
{
    hkResult() throw() {}
    int m_enum;
};

class hkMemoryAllocator;

struct hkArrayUtil
{
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
};

struct hkbEvaluateExpressionModifier
{
    struct InternalExpressionData
    {
        uint8_t m_raisedEvent;
        uint8_t m_wasTrueInPreviousFrame;
    };
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

template <typename T>
class hkArrayBase
{
public:
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    T* m_data;              // 0x00
    int m_size;             // 0x08
    int m_capacityAndFlags; // 0x0c
};

struct hkContainerHeapAllocator {};

template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    hkArray& operator=(const hkArray& a);
};

// src: PC_PDB_2019 0x141fcb7d0
template <>
hkArray<hkbEvaluateExpressionModifier::InternalExpressionData, hkContainerHeapAllocator>&
hkArray<hkbEvaluateExpressionModifier::InternalExpressionData, hkContainerHeapAllocator>::operator=(const hkArray& a)
{
    typedef hkbEvaluateExpressionModifier::InternalExpressionData T;
    const int n = a.m_size;
    const int common = n > this->m_size ? this->m_size : n;
    this->_reserve(hkContainerHeapAllocator_s_alloc, n);
    const T* src = a.m_data;
    T* dst = this->m_data;
    for (int i = 0; i < common; ++i)
        dst[i] = src[i];
    const T* srcTail = a.m_data + common;
    T* tail = this->m_data + common;
    const int rest = n - common;
    for (int i = 0; i < rest; ++i) {
        T* p = &tail[i];
        if (p)
            *p = srcTail[i];
    }
    this->m_size = n;
    return *this;
}
}   // namespace f4m_141fcb7d0

// @f4 0x141fcb8d0
// hkArrayBase<hkbEvaluateExpressionModifier::InternalExpressionData>::copyFromArray   hkarray.inl:137
namespace f4m_141fcb8e0 {
// src: PDB 1.10.155

struct hkResult {
    int m_enum;
    hkResult(int e) : m_enum(e) {}
};

struct hkTrait {
    template <bool B> struct TraitBool {};
};

class hkMemoryAllocator;

struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};

struct hkbEvaluateExpressionModifier {
    struct InternalExpressionData {
        uint16_t v;
    };
};

template <class T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    __forceinline int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    __forceinline void _reserve(hkMemoryAllocator& alloc, int n) {
        int cap = getCapacity();
        if (cap < n) {
            int cap2 = 2 * cap;
            int req = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, req, sizeof(T));
        }
    }
    hkArrayBase<T>& copyFromArray_141fcb8e0(hkMemoryAllocator& alloc, const hkArrayBase<T>& a, hkTrait::TraitBool<false>);
};

template <>
hkArrayBase<hkbEvaluateExpressionModifier::InternalExpressionData>& hkArrayBase<hkbEvaluateExpressionModifier::InternalExpressionData>::copyFromArray_141fcb8e0(
    hkMemoryAllocator& alloc,
    const hkArrayBase<hkbEvaluateExpressionModifier::InternalExpressionData>& a,
    hkTrait::TraitBool<false>)
{
    int newSize = a.m_size;
    int minSize = (newSize > m_size) ? m_size : newSize;
    _reserve(alloc, newSize);
    const hkbEvaluateExpressionModifier::InternalExpressionData* src = a.m_data;
    hkbEvaluateExpressionModifier::InternalExpressionData* dst = m_data;
    for (int i = 0; i < minSize; ++i) {
        dst[i] = src[i];
    }
    const hkbEvaluateExpressionModifier::InternalExpressionData* src2 = a.m_data + minSize;
    hkbEvaluateExpressionModifier::InternalExpressionData* dst2 = m_data + minSize;
    int rem = newSize - minSize;
    for (int i = 0; i < rem; ++i) {
        ::new (dst2 + i) hkbEvaluateExpressionModifier::InternalExpressionData(src2[i]);
    }
    m_size = newSize;
    return *this;
}
}   // namespace f4m_141fcb8e0
