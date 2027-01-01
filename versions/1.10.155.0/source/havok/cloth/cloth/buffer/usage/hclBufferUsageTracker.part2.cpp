#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <new>

// @f4 0x141fb0730
// hclBufferUsageTracker::hclBufferUsageTracker   hclbufferusagetracker.cpp:60
namespace f4m_141fb0740 {
// src: PC_PDB_2019 0x141fb0740

class hclClothData
{
public:
    struct BufferDefinition
    {
        unsigned char m_padding[0x20];
        int m_numVertices;
    };

    unsigned char m_padding00[0x28];
    hkArray<const BufferDefinition*, hkContainerHeapAllocator> m_bufferDefinitions;
    unsigned char m_padding38[0x48];
};

class hclBufferUsageTracker
{
public:
    struct BufferTracker
    {
        unsigned char m_padding[0x128];

        BufferTracker();
        ~BufferTracker();
        void setNumberOfVertices(unsigned int numVertices);
    };

protected:
    hclBufferUsageTracker(const hclClothData* clothData);

    const hclClothData* m_clothData;
    hkArray<BufferTracker, hkContainerHeapAllocator> m_bufferUsage;
};

hclBufferUsageTracker::hclBufferUsageTracker(const hclClothData* clothData)
    : m_clothData(clothData)
{
    m_bufferUsage.setSize(clothData->m_bufferDefinitions.getSize());

    for (int i = 0; i < clothData->m_bufferDefinitions.getSize(); ++i)
    {
        m_bufferUsage[i].setNumberOfVertices(
            clothData->m_bufferDefinitions[i]->m_numVertices);
    }
}
}   // namespace f4m_141fb0740

// @f4 0x141fb0b40
// hkArrayUtil::construct<hclBufferUsageTracker::BufferTracker>   hkarrayutil.inl:15
namespace f4m_141fb0b50 {
// src: Havok 2014 hkBitField.h:52 / hkBitField.inl:13,68
template<class Storage> class hkBitFieldBase
{
public:
    __forceinline hkBitFieldBase() : m_storage() {}
    inline ~hkBitFieldBase() {}
    Storage m_storage;
};
struct hkBitFieldStorageA
{
    __forceinline hkBitFieldStorageA() : m_words(0), m_numBits(0) {}
    hkArray<unsigned int,hkContainerHeapAllocator> m_words;
    int m_numBits;
};
class hkBitField : public hkBitFieldBase<hkBitFieldStorageA>
{
public:
    __forceinline hkBitField() : hkBitFieldBase<hkBitFieldStorageA>() {}
};
struct BufferTracker
{
    hkBitField m_componentRead[4];
    hkBitField m_componentReadBeforeWrite[4];
    hkBitField m_componentWritten[4];
    hkBool m_trianglesRead;
};
void hkArrayUtil_construct(BufferTracker* t, int n)
{
    for (int i = 0; i < n; ++i)
    {
        ::new (reinterpret_cast<hkPlacementNewArg*>(t + i)) BufferTracker;
    }
}
}   // namespace f4m_141fb0b50

// @f4 0x141fb0d90
// hclBufferUsageTracker::BufferTracker::~BufferTracker
namespace f4m_141fb0da0 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);    // 0x20
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;    // hkContainerHeapAllocator::s_alloc

template <class T>
struct hkArray_141fb0da0
{
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };

    ~hkArray_141fb0da0() throw()
    {
        m_size = 0;
        const uint32_t capacity = m_capacityAndFlags;
        if ((capacity & DONT_DEALLOCATE_FLAG) == 0)
        {
            hkMemoryAllocator& alloc = hkContainerHeapAllocator_s_alloc;
            alloc.bufFree(m_data, (capacity & CAPACITY_MASK) * sizeof(T));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct Entry_141fb0da0
{
    hkArray_141fb0da0<float> values;    // 0x00
    uint64_t unk10;                     // 0x10
};

class Owner_FUN_141fb0da0
{
public:
    ~Owner_FUN_141fb0da0();

    Entry_141fb0da0 first[4];           // 0x00
    Entry_141fb0da0 second[4];          // 0x60
    Entry_141fb0da0 third[4];           // 0xC0
};

Owner_FUN_141fb0da0::~Owner_FUN_141fb0da0()
{
}
}   // namespace f4m_141fb0da0

// @f4 0x141fb10f0
// hkArrayBase<hclBufferUsageTracker::BufferTracker>::_setSize   hkarray.inl:310
namespace f4m_141fb1100 {
struct Allocator;extern Allocator hkContainerHeapAllocator_s_alloc;
struct Element_FUN_141fb0c70 {char data[0x128];Element_FUN_141fb0c70();void hclBufferUsageTracker_BufferTracker_dtor();~Element_FUN_141fb0c70(){hclBufferUsageTracker_BufferTracker_dtor();}};
struct Array_FUN_141fb1100;void hkArrayUtil_reserve(int*,Allocator*,Array_FUN_141fb1100*,int,int);
struct Array_FUN_141fb1100 {Element_FUN_141fb0c70* data;int count,capacity;void hkArrayBase_setSize(Allocator*,int);};
void Array_FUN_141fb1100::hkArrayBase_setSize(Allocator* allocator,int n){int cap=capacity&0x3fffffff;if(cap<n){int twice=cap*2;int next=n<twice?twice:n;int status;hkArrayUtil_reserve(&status,allocator,this,next,296);}int removed=count-n;Element_FUN_141fb0c70* end=data+n;while(--removed>=0)end[removed].~Element_FUN_141fb0c70();int added=n-count;Element_FUN_141fb0c70* first=data+count;for(int i=0;i<added;++i)new(first+i)Element_FUN_141fb0c70;count=n;}
}   // namespace f4m_141fb1100

// @f4 0x141fb12d0
// hkArray<hclBufferUsageTracker::BufferTracker,hkContainerHeapAllocator>::setSize   hkarray.h:348
namespace f4m_141fb12e0 {
struct hkResult
{
    hkResult() throw() {}
    int m_enum;
};

class hkMemoryAllocator;

struct hkArrayUtil
{
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);

    template <typename T>
    static void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
            t[i].~T();
    }

    template <typename T>
    static void construct(T* t, int n)
    {
        for (int i = 0; i < n; ++i)
            ::new (static_cast<void*>(t + i)) T;
    }
};

struct hclBufferUsageTracker
{
    struct BufferTracker
    {
        BufferTracker();
        ~BufferTracker();
        char data[0x128];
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
    void setSize(int size);
};

// src: PC_PDB_2019 0x141fb12e0
template <>
void hkArray<hclBufferUsageTracker::BufferTracker, hkContainerHeapAllocator>::setSize(int size)
{
    this->_reserve(hkContainerHeapAllocator_s_alloc, size);
    hkArrayUtil::destruct(this->m_data + size, this->m_size - size);
    hkArrayUtil::construct(this->m_data + this->m_size, size - this->m_size);
    this->m_size = size;
}
}   // namespace f4m_141fb12e0
