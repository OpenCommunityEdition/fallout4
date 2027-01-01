#include "f4_common.h"
#include <windows.h>
#include <cstdint>
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x1418fe7b0
// hknpSolverTask::getSpuElf   hknpsolvertask.cpp:308
namespace f4m_1418fe7c0 {
struct Obj_1418fe7c0
{
    int hknpSolverTask_getSpuElf();
};

int Obj_1418fe7c0::hknpSolverTask_getSpuElf()
{
    return 0x65;
}
}   // namespace f4m_1418fe7c0

// @f4 0x1418fe7c0
// hkArrayUtil::construct<hknpIdxRange>   hkarrayutil.inl:15
namespace f4m_1418fe7d0 {
void hkArrayUtil_construct()
{
}
}   // namespace f4m_1418fe7d0

// @f4 0x1418fed10
// hknpGrid<hknpIdxRange>::~hknpGrid<hknpIdxRange>
namespace f4m_1418fed20 {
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
    void clear() { m_size = 0; }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n) {
        const int cap = this->getCapacity();
        if (cap < n) {
            int cc = (n < 2 * cap) ? 2 * cap : n;
            return hkArrayUtil::_reserve(Allocator::get(), this, cc, sizeof(T));
        }
        return hkResult(0);
    }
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
struct hknpIdxRange { int m_start; int m_numElements; };
template <class T>
class hknpGrid {
public:
    ~hknpGrid();
    hkArray<T, hkContainerHeapAllocator> m_entries;   // 00
};

// src: PC_PDB_2019 0x1418fed20
template <>
hknpGrid<hknpIdxRange>::~hknpGrid() {
}
}   // namespace f4m_1418fed20

// @f4 0x1418feea0
// hknpSolverTask::`scalar deleting destructor'
namespace f4m_1418feeb0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hknpSolverTask_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_1418feeb0(hkObj* self, uint32_t flags) {
    hknpSolverTask_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xc0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_1418feeb0

// @f4 0x1418ff140
// hkArrayBase<hknpIdxRange>::_setSize   hkarray.inl:310
namespace f4m_1418ff150 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_1418ff150 {
    uint8_t unk00[8];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x1418ff150
template <>
void hkArrayBase<Elem_1418ff150>::_setSize(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_1418ff150)));
    }
    m_size = n;
}
}   // namespace f4m_1418ff150

// @f4 0x1418ff4f0
// hkArray<hknpIdxRange,hkContainerHeapAllocator>::setSize   hkarray.h:348
namespace f4m_1418ff500 {
class hkMemoryAllocator;
extern char hkContainerHeapAllocator_s_alloc[];   // hkContainerHeapAllocator::s_alloc
struct hkResult {
    hkResult() {}
    int m_enum;
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& a, void* array, int reqCapacity, int sizeElem);
};
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return *reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc); }
};
struct hknpIdxRange {
    int m_start;
    int m_numElements;
};
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    void reserve(int n) {
        const int capacity = this->getCapacity();
        if (capacity < n) {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(Allocator::get(), this, newSize, sizeof(T));
        }
    }
    void setSize(int size);
};

// src: PC_PDB_2019 0x1418ff500
template <>
void hkArray<hknpIdxRange, hkContainerHeapAllocator>::setSize(int size) {
    reserve(size);
    m_size = size;
}
}   // namespace f4m_1418ff500

// @f4 0x1418ff550
// hknpGrid<hknpIdxRange>::setSize   hknpgrid.inl:29
namespace f4m_1418ff560 {
class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

struct hkResult
{
    hkResult(int result) : m_result(result) {}
    int m_result;
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& allocator, void* array, int capacity, int elementSize);
};

template <class T>
class hkArrayBase
{
protected:
    enum { CAPACITY_MASK = 0x3fffffff };
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T, class Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    void setSize(int size)
    {
        const int capacity = m_capacityAndFlags & CAPACITY_MASK;
        if (capacity < size)
        {
            const int doubledCapacity = capacity * 2;
            hkArrayUtil::_reserve(Allocator::get(), this, size < doubledCapacity ? doubledCapacity : size, sizeof(T));
        }
        m_size = size;
    }

    int getSize() const { return m_size; }
    T& operator[](int index) { return m_data[index]; }
};

struct hknpIdxRange
{
    int m_start;
    int m_count;

    void clear()
    {
        m_start = -1;
        m_count = 0;
    }
};

template <class T>
class hknpGrid
{
public:
    void setSize(int size);

private:
    hkArray<T, hkContainerHeapAllocator> m_entries;
};

// src: PC_PDB_2019 0x1418ff560
template <>
void hknpGrid<hknpIdxRange>::setSize(int size)
{
    m_entries.setSize(size);
    for (int index = 0; index < m_entries.getSize(); ++index)
        m_entries[index].clear();
}
}   // namespace f4m_1418ff560
