#include "f4_common.h"
#include <new>
#include <xmmintrin.h>
#include "BSTArray.h"
#include <algorithm>
#include <intrin.h>
#include <windows.h>
#include <cstdint>
#include "hkPlanarPrelude.h"

// @f4 0x1414e2d30
// hknpCompositeShape::hknpCompositeShape   hknpcompositeshape.cpp:19
namespace f4m_1414e2d40 {
struct Object;

struct Object
{
    void* m0;
    unsigned int m8;
    uint8_t padc[0x4];
    __int64 m10;
    void* m18;
    void* m20;
    uint8_t pad28[0x8];
    unsigned char m30;
    uint8_t pad31[0x27];
    unsigned int m58;
};

extern unsigned char DAT_142dbc128[];
void hknpSparseCompactMap_ctor(void*);

void* hknpCompositeShape_ctor(Object* apArg1)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m20 = 0;
    apArg1->m18 = 0;
    apArg1->m10 = 0x2000000;
    apArg1->m0 = DAT_142dbc128;
    hknpSparseCompactMap_ctor(&apArg1->m30);
    (&apArg1->m58)[0] = 0xffffffff;
    (*(unsigned short*)&apArg1->m10) |= 4;
    return apArg1;
}
}   // namespace f4m_1414e2d40

// @f4 0x1414e2d80
// hknpCompositeShape::getClassType   hknpcompositeshape.cpp:24
namespace f4m_1414e2d90 {
extern unsigned char hknpCompositeShapeClass[];

void* hknpCompositeShape_getClassType()
{
    return hknpCompositeShapeClass;
}
}   // namespace f4m_1414e2d90

// @f4 0x1414e3010
// hknpSparseCompactMap<unsigned short>::hknpSparseCompactMap<unsigned short>   hknpsparsecompactmap.inl:18
namespace f4m_1414e3020 {
// hknpSparseCompactMap<unsigned short>: maps a 16-bit primary key to an index and
// carries a secondary key alongside every value.
// src: PC_PDB_2019 0x1414e3020

template <typename T>
class hkArray
{
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}
};

template <typename T>
class hknpSparseCompactMap
{
public:
    unsigned int m_secondaryKeyMask;      // 0x00
    unsigned int m_sencondaryKeyBits;     // 0x04
    hkArray<T> m_primaryKeyToIndex;       // 0x08
    hkArray<T> m_valueAndSecondaryKeys;   // 0x18

    hknpSparseCompactMap();
};

hknpSparseCompactMap<unsigned short>::hknpSparseCompactMap()
{
    m_secondaryKeyMask = 0xffffffff;
    m_sencondaryKeyBits = 0;
}
}   // namespace f4m_1414e3020

// @f4 0x1414e3040
// hkStringBuf::hkStringBuf   hkstringbuf.inl:17
namespace f4m_1414e3050 {
// src: PC_PDB_2019 0x1414e3050

// The Havok in-place array and the string built on it are not part of the shared headers, so
// the part of them this constructor needs is declared here.

// The allocator the array would use once it grows past the in-place storage.
class hkContainerTempAllocator
{
};

// An array whose first N elements live inside the object itself. The top bit of the capacity
// word says the storage is still the in-place one.
template <class T, int N, class Alloc>
class hkInplaceArray
{
public:
    hkInplaceArray(int aSize, const T& aFill)
    {
        m_capacityAndFlags = (int)(N | 0x80000000u);
        m_size = aSize;
        m_data = m_localStore;
        for (int i = 0; i < aSize; ++i)
            m_localStore[i] = aFill;
    }

    T* m_data;                  // 0x00
    int m_size;                 // 0x08
    int m_capacityAndFlags;     // 0x0c
    T m_localStore[N];          // 0x10
};

// A string that keeps short contents in the object and moves to the heap once it outgrows it.
class hkStringBuf
{
public:
    hkStringBuf();

    hkInplaceArray<char, 128, hkContainerTempAllocator> m_string;   // 0x00
};

// An empty string: a single terminator in the in-place buffer.
hkStringBuf::hkStringBuf()
    : m_string(1, 0)
{
}
}   // namespace f4m_1414e3050

// @f4 0x1414e3190
// hkStringBuf::~hkStringBuf
namespace f4m_1414e31a0 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;   // hkContainerTempAllocator::s_alloc
struct hkContainerTempAllocator { static hkMemoryAllocator& get() { return hkContainerTempAllocator_s_alloc; } };
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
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
template <typename T, int N, typename Allocator>
class hkInplaceArray : public hkArray<T, Allocator> {
public:
    ~hkInplaceArray() {}
    T m_storage[N];
};
class hkStringBuf {
public:
    ~hkStringBuf();
    hkInplaceArray<char, 128, hkContainerTempAllocator> m_string;
};

// src: PC_PDB_2019 0x1414e31a0
hkStringBuf::~hkStringBuf() {
}
}   // namespace f4m_1414e31a0

// @f4 0x1414e3260
// hknpCompositeShape::`scalar deleting destructor'
namespace f4m_1414e3270 {
struct Object_1414e3270
{
    uint64_t unk00;
    uint16_t unk08;
    uint16_t allocSize;   
    uint8_t unk0c[0x24];
    uint64_t unk30;
};

struct Allocator_1414e3270
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* ptr, uint32_t size);
};

struct TlsBlock_1414e3270
{
    uint8_t unk00[0x58];
    Allocator_1414e3270* allocator;   
};

extern uint32_t hkMemoryRouter_s_memoryRouter;

void hknpSparseCompactMap_dtor(void* member);
void hknpShape_dtor(Object_1414e3270* object);

Object_1414e3270* hknpCompositeShape_scalar_deleting_destructor(Object_1414e3270* object, unsigned int deleteFlags)
{
    hknpSparseCompactMap_dtor(&object->unk30);
    hknpShape_dtor(object);

    if (deleteFlags & 1)
    {
        uint32_t size = 0x60;
        if (object->allocSize != 0xffff)
            size = object->allocSize;

        TlsBlock_1414e3270* tls = (TlsBlock_1414e3270*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        tls->allocator->unk10(object, size);
    }

    return object;
}
}   // namespace f4m_1414e3270

// @f4 0x1414e38f0
// hkStringBuf::setLength   hkstringbuf.inl:10
namespace f4m_1414e3900 {
struct Object;

struct Object
{
    void* m0;
    int m8;
    int mc;
};

extern unsigned char hkContainerTempAllocator_s_alloc[];
void hkArrayUtil_reserve(void*, void*, Object*, int, int);

void hkStringBuf_setLength(Object* apArg1, int apArg2)
{
    int tmp;
    int newSize = apArg2 + 1;
    int capacity = apArg1->mc & 0x3fffffff;
    if (capacity < newSize)
    {
        int doubled = capacity + capacity;
        hkArrayUtil_reserve(&tmp, hkContainerTempAllocator_s_alloc, apArg1, (newSize < doubled ? doubled : newSize), 1);
    }
    (&apArg1->m8)[0] = newSize;
    void* data = apArg1->m0;
    ((unsigned char*)data)[(__int64)apArg2] = 0;
}
}   // namespace f4m_1414e3900
