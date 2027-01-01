#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <stdint.h>

// @f4 0x141f5c0b0
// hkMemoryMeshShape::hkMemoryMeshShape   hkmemorymeshshape.cpp:87
namespace f4m_141f5c0c0 {
struct Member40
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x38];
	Member40 k40;
};
extern void* DAT_142ea3bb8[];
void hkStringPtr_ctor(void* apThis);

Object* hkMemoryMeshShape_ctor(Object* apThis)
{
	apThis->pVtable = DAT_142ea3bb8;
	hkStringPtr_ctor(&apThis->k40);
	return apThis;
}
}   // namespace f4m_141f5c0c0

// @f4 0x141f5c200
// hkMemoryMeshShape::getNumSections   hkmemorymeshshape.cpp:93
namespace f4m_141f5c210 {
// src: PC_PDB_2019 0x141f5c210
class hkMemoryMeshShape {
public:
    virtual int getNumSections() const;
};

int hkMemoryMeshShape::getNumSections() const
{
    return *reinterpret_cast<const int*>(reinterpret_cast<const char*>(this) + 0x18);
}
}   // namespace f4m_141f5c210

// @f4 0x141f5c3d0
// hkMemoryMeshShape::unlockSection   hkmemorymeshshape.cpp:130
namespace f4m_141f5c3e0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x28];
    void* m28; // +0x28
    uint8_t pad30[0x8];
    int m38; // +0x38
};

struct Object2
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

struct Object3
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};



struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkAddReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal + 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
    }
}

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void hkMemoryMeshShape_unlockSection(Object2* apArg1, Object* apArg2)
{
    Object3* value3 = (Object3*)((uint8_t*)apArg1->m10 + ((__int64)apArg2->m38 * 0x38));
    void* value4 = apArg2->m28;
    if (apArg2->m28 != 0)
    {
        void* value = (uint8_t*)apArg1->m10 + ((__int64)apArg2->m38 * 0x38);
        void* value2 = apArg2->m28;
        HkAddReference(apArg2->m28);
        value3 = (Object3*)value;
        value4 = value2;
    }
    if (value3->m8 != 0)
    {
        HkRemoveReference(value3->m8);
    }
    value3->m8 = value4;
}
}   // namespace f4m_141f5c3e0

// @f4 0x141f5c950
// hkMemoryMeshShape::`scalar deleting destructor'
namespace f4m_141f5c960 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkMemoryMeshShape_dtor(void* self);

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

hkObj* target_141f5c960(hkObj* self, uint32_t flags) {
    hkMemoryMeshShape_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x48 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141f5c960

// @f4 0x141f5caf0
// hkArrayBase<hkMemoryMeshShape::Section>::_setSize   hkarray.inl:310
namespace f4m_141f5cb00 {
enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // (Havok declares these HK_FORCE_INLINE.)
    template<typename T>
    static __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }

    template<typename T>
    static __forceinline void construct(T* t, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T();
        }
    }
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

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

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

    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            alloc.bufFree(m_data, getCapacity() * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    // Resizes to n elements, destroying removed ones and default-constructing new ones.
    // src: PC_PDB_2019 0x141f5cb00
    void _setSize(hkMemoryAllocator& alloc, int n)
    {
        _reserve(alloc, n);
        hkArrayUtil::destruct(m_data + n, m_size - n);
        hkArrayUtil::construct(m_data + m_size, n - m_size);
        m_size = n;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerHeapAllocator::s_alloc
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

inline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return hkContainerHeapAllocator_s_alloc;
}

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    hkArray()
    {
        this->m_data = 0;
        this->m_size = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }

    ~hkArray()
    {
        this->_clearAndDeallocate(Allocator::get(this));
    }
};

class hkMemoryMeshShape
{
public:
    // A mesh section (56 bytes): two pointers, an index array and counters.
    struct Section
    {
        Section() : unk00(0), unk08(0), unk24(0), unk34(0) {}
        ~Section();

        void*                                             unk00;
        void*                                             unk08;
        hkArray<unsigned short, hkContainerHeapAllocator> m_indices;
        unsigned int                                      unk20;
        unsigned int                                      unk24;
        uint64_t                                          unk28;
        unsigned int                                      unk30;
        unsigned int                                      unk34;
    };
};

template void hkArrayBase<hkMemoryMeshShape::Section>::_setSize(hkMemoryAllocator& alloc, int n);
}   // namespace f4m_141f5cb00

// @f4 0x141f5ccb0
// hkMemoryMeshShape::getClassType   hkmemorymeshshape.h:96
namespace f4m_141f5ccc0 {
extern unsigned char hkMemoryMeshShapeClass[];

void* hkMemoryMeshShape_getClassType()
{
    return hkMemoryMeshShapeClass;
}
}   // namespace f4m_141f5ccc0

// @f4 0x141f5ccc0
// hkMemoryMeshShape::getName   hkmemorymeshshape.h:98
namespace f4m_141f5ccd0 {
// src: RTTI (vtable of hkMemoryMeshShape, virtual function slot 7)

// The memory-backed mesh shape is not part of the shared headers, so only what this accessor
// touches is declared here.

class hkMemoryMeshShape
{
public:
    void* getMesh() const;

    unsigned char m_unk000[0x40];  // 0x00
    void* m_mesh;                  // 0x40: mesh pointer tagged with a user flag in bit 0
};

void* hkMemoryMeshShape::getMesh() const
{
    return (void*)((uintptr_t)m_mesh & ~(uintptr_t)1);
}
}   // namespace f4m_141f5ccd0

// @f4 0x141f5ccd0
// hkMeshShape::getName   hkmeshshape.h:277
namespace f4m_141f5cce0 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int hkMeshShape_getName();
};

int BGSActionData::hkMeshShape_getName() {
    return 0;
}
}   // namespace f4m_141f5cce0

// @f4 0x141f5ccf0
// hkMemoryMeshShape::setName   hkmemorymeshshape.h:99
namespace f4m_141f5cd00 {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

void hkStringPtr_op_assign(void*);

void hkMemoryMeshShape_setName(Object* apArg1)
{
    hkStringPtr_op_assign(&apArg1->m40);
}
}   // namespace f4m_141f5cd00
