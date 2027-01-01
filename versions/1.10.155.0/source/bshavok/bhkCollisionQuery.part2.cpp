#include "f4_common.h"


// @f4 0x141dc0fc0
// hknpFixedClosestHitCollector::`scalar deleting destructor'
namespace f4m_141dc0fd0 {
// src: PC_PDB_2019 0x141dc0fd0
// hknpFixedClosestHitCollector's vector deleting destructor: runs the destructor, then (when asked) returns the object to the thread's
// Havok heap using its recorded allocation size (or the class size when none was recorded).

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance();
    hkMemoryAllocator& heap() { return *m_heap; }

    hkMemoryAllocator& debug() { return *m_debug; }

    uint8_t unk00[0x58];
    hkMemoryAllocator* m_heap;
    hkMemoryAllocator* m_debug;
};

extern unsigned long hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS index)

inline hkMemoryRouter& hkMemoryRouter::getInstance()
{
    return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
}

class hkContainerHeapAllocator
{
public:
    class Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get();
};

extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc

inline hkMemoryAllocator& hkContainerHeapAllocator::get()
{
    return hkContainerHeapAllocator_s_alloc;
}

template <typename T, typename Allocator>
class hkArray
{
public:
    ~hkArray()
    {
        m_size = 0;
        if (m_capacityAndFlags >= 0)
            Allocator::get().bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * (int)sizeof(T));
        m_data = 0;
        m_capacityAndFlags = (int)0x80000000;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};


struct Element141dc0fd0_20
{
    uint8_t unk00[0x60];
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    uint16_t m_referenceCount;
    uint16_t m_memSizeAndFlags;
};

class __declspec(novtable) hknpFixedClosestHitCollector : public hkReferencedObject
{
public:
    virtual ~hknpFixedClosestHitCollector() {}

    void operator delete(void* p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(hknpFixedClosestHitCollector));
    }

    void* hknpFixedClosestHitCollector_scalar_deleting_destructor(unsigned int auiFlags);

    uint8_t unk10[0x20 - 0x10];
    hkArray<Element141dc0fd0_20, hkContainerHeapAllocator> m_array20;
    uint8_t unk30[0x40 - 0x30];
};

// The compiler-generated vector deleting destructor, written out under the placeholder name.
void* hknpFixedClosestHitCollector::hknpFixedClosestHitCollector_scalar_deleting_destructor(unsigned int auiFlags)
{
    this->hknpFixedClosestHitCollector::~hknpFixedClosestHitCollector();
    if (auiFlags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_141dc0fd0
