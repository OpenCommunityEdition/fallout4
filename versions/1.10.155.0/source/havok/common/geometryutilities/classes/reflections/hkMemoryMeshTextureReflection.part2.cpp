#include "f4_common.h"


// @f4 0x141df0720
// hkMemoryMeshTexture::hkMemoryMeshTexture   hkmemorymeshtexture.h:53
namespace f4m_141df0730 {
// src: PC_PDB_2019 0x141df0730 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class hkFinishLoadedObjectFlag { public: int unk00; };

class hkMeshTexture
{
public:
    virtual ~hkMeshTexture();

    uint8_t pad08[0x8];
};

class hkStringPtr
{
public:
    hkStringPtr(hkFinishLoadedObjectFlag);
    ~hkStringPtr();

    uint8_t data[0x8];
};

class hkMemoryMeshTexture : public hkMeshTexture
{
public:
    hkMemoryMeshTexture(hkFinishLoadedObjectFlag);

    hkStringPtr m_filename;   // 10
    uint8_t m_data[0x10];   // 18 hkArray<unsigned char,hkContainerHeapAllocator>
    uint8_t m_format[0x1];   // 28 hkEnum<enum hkMeshTexture::Format,signed char>
    uint8_t m_hasMipMaps[0x1];   // 29 hkBool
    uint8_t m_filterMode[0x1];   // 2A hkEnum<enum hkMeshTexture::FilterMode,signed char>
    uint8_t m_usageHint[0x1];   // 2B hkEnum<enum hkMeshTexture::TextureUsageType,signed char>
    int m_textureCoordChannel;   // 2C
};

hkMemoryMeshTexture::hkMemoryMeshTexture(hkFinishLoadedObjectFlag flag)
    : m_filename(flag)
{
}
}   // namespace f4m_141df0730

// @f4 0x141df0880
// hkMemoryMeshTexture::`scalar deleting destructor'
namespace f4m_141df0890 {
// src: PC_PDB_2019 0x141df0890
// hkMemoryMeshTexture's scalar deleting destructor: runs the destructor, then (when asked) returns the object to the thread's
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

    uint8_t unk00[0x58];
    hkMemoryAllocator* m_heap;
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


struct Element141df0890_18
{
    uint8_t unk00[0x1];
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

class hkStringPtr
{
public:
    ~hkStringPtr();

    uint8_t unk00[0x8];
};

class __declspec(novtable) hkMemoryMeshTexture : public hkReferencedObject
{
public:
    virtual ~hkMemoryMeshTexture() {}

    void operator delete(void* p)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        int size = (b->m_memSizeAndFlags == 0xffff) ? (int)sizeof(hkMemoryMeshTexture) : b->m_memSizeAndFlags;
        hkMemoryRouter::getInstance().heap().blockFree(p, size);
    }

    void* hkMemoryMeshTexture_scalar_deleting_destructor(unsigned int auiFlags);

    hkStringPtr m_member10;
    hkArray<Element141df0890_18, hkContainerHeapAllocator> m_array18;
    uint8_t unk28[0x30 - 0x28];
};

// The compiler-generated scalar deleting destructor, written out under the placeholder name.
void* hkMemoryMeshTexture::hkMemoryMeshTexture_scalar_deleting_destructor(unsigned int auiFlags)
{
    this->hkMemoryMeshTexture::~hkMemoryMeshTexture();
    if (auiFlags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_141df0890
