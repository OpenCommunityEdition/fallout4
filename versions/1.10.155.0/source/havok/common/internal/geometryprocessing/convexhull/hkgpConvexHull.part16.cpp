#include "f4_common.h"
#include <new>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include <emmintrin.h>
#include <math.h>
#include <cstdint>
#include <windows.h>
#include <Windows.h>
#include "BSTArray.h"
#include <stdint.h>

// @f4 0x14181d210
// hkMemoryAllocator::_bufAlloc<hkSphere>   hkmemoryallocator.h:187
namespace f4m_14181d220 {
// src: PC_PDB_2019 0x14181d220
// The 2019 PDB name for this address is hkMemoryAllocator::_bufAlloc<hkSphere>.

// The sphere the allocation is made for.
struct hkSphere
{
    float m_values[4]; // 0x00
};

// The engine's allocator, whose vtable entry takes a size request.
class hkMemoryAllocator
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void* Alloc(int* pBytes); // slot 3
};

// Allocates room for count spheres and corrects count to the number of
// spheres the allocator actually granted.
hkSphere* hkMemoryAllocator_bufAlloc_2(hkMemoryAllocator& alloc, int& count)
{
    int bytes = count * static_cast<int>(sizeof(hkSphere));
    void* pBuffer = alloc.Alloc(&bytes);
    count = bytes / static_cast<int>(sizeof(hkSphere));
    return static_cast<hkSphere*>(pBuffer);
}
}   // namespace f4m_14181d220

// @f4 0x141823e80
// hkLocalBuffer<hkMxVector<4> >::hkLocalBuffer<hkMxVector<4> >   hklocalbuffer.h:69
namespace f4m_141823e90 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern unsigned long hkMemoryRouter_s_memoryRouter;

template <int M>
class hkMxVector {
    __m128 m_vec[M];
};

class hkLifoAllocator {
public:
    void* blockAlloc(int numBytes) {
        char* current = m_cur;
        const int alignedSize = (numBytes + 127) & ~127;
        char* next = current + alignedSize;
        if (alignedSize > m_slabSize || next > m_end) {
            return allocateFromNewSlab(alignedSize);
        }
        m_cur = next;
        return current;
    }

protected:
    void* allocateFromNewSlab(int numBytes);

private:
    char allocatorPrefix[0x10];
    int m_slabSize;
    char* m_cur;
    char* m_end;
};

template <class T>
class hkFixedArray {
protected:
    T* m_data;
    int m_size;
};

template <class T>
class hkLocalBuffer : public hkFixedArray<T> {
public:
    hkLocalBuffer(int capacity, const char* what);
};

// src: PC_PDB_2019 0x141823e90
template <>
hkLocalBuffer<hkMxVector<4> >::hkLocalBuffer(int capacity, const char*) {
    hkLifoAllocator* allocator = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    m_data = static_cast<hkMxVector<4>*>(allocator->blockAlloc(capacity * static_cast<int>(sizeof(hkMxVector<4>))));
    m_size = capacity;
}
}   // namespace f4m_141823e90

// @f4 0x1418248c0
// hkArray<hkFourTransposedPointsf,hkContainerHeapAllocator>::~hkArray<hkFourTransposedPointsf,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_1418248d0 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x1418248d0)

struct hkMemoryAllocator_1418248d0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_1418248d0 {
    uint64_t f[6];
};

template <typename T>
struct hkArray_1418248d0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_1418248d0() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1418248d0*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1418248d0<Elem_1418248d0>;
}   // namespace f4m_1418248d0

// @f4 0x141824920
// hkArray<hkSphere,hkContainerTempAllocator>::~hkArray<hkSphere,hkContainerTempAllocator>   hkarray.inl:533
namespace f4m_141824930 {
// src: PC_PDB_2019 0x140060630 (twin 0x141824930)

struct hkMemoryAllocator_141824930 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerTempAllocator_s_alloc;

struct Elem_141824930 {
    uint64_t f[2];
};

template <typename T>
struct hkArray_141824930 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141824930*>(&hkContainerTempAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141824930<Elem_141824930>;
}   // namespace f4m_141824930

// @f4 0x141824b70
// hkLocalBuffer<hkMxVector<4> >::~hkLocalBuffer<hkMxVector<4> >   hklocalbuffer.h:76
namespace f4m_141824b80 {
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
    char* m_firstNonLifoEnd;

protected:
    void slowBlockFree(void* p, int numBytes);

public:
    void blockFree(void* p, int numBytes)
    {
        int alignedSize = (numBytes + 15) & ~15;
        if (numBytes <= m_slabSize &&
            static_cast<char*>(p) + alignedSize == m_cur &&
            m_firstNonLifoEnd != p)
            m_cur = static_cast<char*>(p);
        else
            slowBlockFree(p, alignedSize);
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
    ~hkLocalBuffer();
};

template <int M>
class hkMxVector {
    __m128 m_vec[M];
};

// src: PC_PDB_2019 0x141824b80
template <>
hkLocalBuffer<hkMxVector<4>>::~hkLocalBuffer()
{
    int numBytes = (m_size * static_cast<int>(sizeof(hkMxVector<4>)) + 127) & ~127;
    hkMxVector<4>* p = m_data;
    hkLifoAllocator* allocator = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    allocator->blockFree(p, numBytes);
}
}   // namespace f4m_141824b80

// @f4 0x141825c20
// hkArrayBase<hkFourTransposedPointsf>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141825c30 {
// src: PC_PDB_2019 0x141825c30

struct hkMemoryAllocator_141825c30 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void blockFree(void* p, int32_t numBytes);
};

struct hkArrayBase_141825c30 {
    void* m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

void target_141825c30(hkArrayBase_141825c30* self, hkMemoryAllocator_141825c30* alloc) {
    self->m_size = 0;
    if ((self->m_capacityAndFlags & 0x80000000u) == 0) {
        alloc->blockFree(self->m_data, static_cast<int32_t>((self->m_capacityAndFlags & 0x3FFFFFFFu) * 48u));
    }
    self->m_data = nullptr;
    self->m_capacityAndFlags = 0x80000000u;
}
}   // namespace f4m_141825c30

// @f4 0x141825c70
// hkArrayBase<hkSphere>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141825c80 {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x141825c80)

struct hkMemoryAllocator_141825c80 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem_141825c80 {
    uint64_t f[2];
};

template <typename T>
struct hkArrayBase_141825c80 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator_141825c80& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase_141825c80<Elem_141825c80>;
}   // namespace f4m_141825c80

// @f4 0x141826130
// hkArrayBase<hkSphere>::_reserve   hkarray.inl:76
namespace f4m_141826140 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
struct hkResult { hkResult() {} hkResult(int e) : m_enum(e) {} int m_enum; };
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; } };   // hkContainerTempAllocator::s_alloc
struct hkContainerTempAllocator { static hkMemoryAllocator& get() { return hkContainerTempAllocator_s_alloc; } };
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    hkResult _reserve(hkMemoryAllocator& alloc, int n);
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    ~hkArray() {
        this->m_size = 0;
        releaseMemory();
    }
    void releaseMemory() {
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, this->getCapacity() * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};
class hkSphere { public: __m128 m_pos; };

// src: PC_PDB_2019 0x141826140
template <>
hkResult hkArrayBase<hkSphere>::_reserve(hkMemoryAllocator& alloc, int n) {
    const int cap = getCapacity();
    if (cap < n) {
        int cc = (n < 2 * cap) ? 2 * cap : n;
        return hkArrayUtil::_reserve(alloc, this, cc, sizeof(hkSphere));
    }
    return hkResult(0);
}
}   // namespace f4m_141826140

// @f4 0x141827a30
// hkArray<hkFourTransposedPointsf,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141827a40 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x141827a40)

struct hkMemoryAllocator_141827a40 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141827a40 {
    uint64_t f[6];
};

template <typename T>
struct hkArray_141827a40 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_141827a40() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141827a40*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141827a40<Elem_141827a40>;
}   // namespace f4m_141827a40

// @f4 0x141827a90
// hkArray<hkSphere,hkContainerTempAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141827aa0 {
// src: PC_PDB_2019 0x140060630 (twin 0x141827aa0)

struct hkMemoryAllocator_141827aa0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerTempAllocator_s_alloc;

struct Elem_141827aa0 {
    uint64_t f[2];
};

template <typename T>
struct hkArray_141827aa0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141827aa0*>(&hkContainerTempAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141827aa0<Elem_141827aa0>;
}   // namespace f4m_141827aa0

// @f4 0x14182d310
// hkArray<hkSphere,hkContainerTempAllocator>::reserve   hkarray.h:346
namespace f4m_14182d320 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerTempAllocator_s_alloc;
struct Alloc_14182d320 {
    static hkMemoryAllocator& get() { return hkContainerTempAllocator_s_alloc; }
};
struct Elem_14182d320 {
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
    hkResult reserve(int n);
};

// src: PC_PDB_2019 0x14182d320
template <>
hkResult hkArray<Elem_14182d320, Alloc_14182d320>::reserve(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(Alloc_14182d320::get(), this, newCap, static_cast<int>(sizeof(Elem_14182d320)));
    }
    return hkResult(0);
}
}   // namespace f4m_14182d320
