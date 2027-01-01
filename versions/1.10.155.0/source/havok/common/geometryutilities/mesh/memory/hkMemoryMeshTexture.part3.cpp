#include "f4_common.h"
#include <stdint.h>
#include "hkPlanarPrelude.h"

// @f4 0x141f5d3f0
// hkMemoryMeshTexture::Sampler::getImage   hkmemorymeshtexture.cpp:123
namespace f4m_141f5d400 {
// src: PC_PDB_2019 0x141f5d400
// hkMemoryMeshTexture::Sampler::getImage

class hkImage;

// A string that keeps static data as a tagged pointer; c_str() clears the tag.
class hkStringPtr
{
public:
    const char* c_str() const
    {
        return reinterpret_cast<const char*>(reinterpret_cast<uintptr_t>(m_string) & ~static_cast<uintptr_t>(1));
    }

private:
    const char* m_string;
};

class hkImageDecoderUtil
{
public:
    static hkImage* loadFromFile(const char* filename);
};

class hkMeshTexture
{
public:
    class Sampler
    {
    public:
        virtual ~Sampler();

    private:
        void* m_params;         // 0x08
    };
};

class hkMemoryMeshTexture
{
public:
    class Sampler : public hkMeshTexture::Sampler
    {
    public:
        virtual void reservedSlot();
        virtual hkImage* getImage(int mipLevel) const;

    private:
        hkStringPtr m_imgFilename;      // 0x10
    };
};

hkImage* hkMemoryMeshTexture::Sampler::getImage(int mipLevel) const
{
    return hkImageDecoderUtil::loadFromFile(m_imgFilename.c_str());
}
}   // namespace f4m_141f5d400

// @f4 0x141f5d4a0
// hkMemoryMeshTexture::getData   hkmemorymeshtexture.cpp:25
namespace f4m_141f5d4b0 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

class hkMeshTexture {
public:
    enum Format {
        INVALID = 0,
        RGBA8 = 1
    };
    uint8_t unknown000[8];
    uint8_t unknown008[8];
};

class hkMemoryMeshTexture : public hkMeshTexture {
public:
    uint8_t unknown010[8];
    unsigned char* data;
    int size;
    uint8_t unknown024[4];
    signed char format;
    uint8_t unknown029[7];
};

void hkMemoryMeshTexture_getData(hkMemoryMeshTexture* const object, unsigned char*& data, int& size, hkMeshTexture::Format& format)
{
    data = object->data;
    size = object->size;
    format = (hkMeshTexture::Format)object->format;
}
}   // namespace f4m_141f5d4b0

// @f4 0x141f5d4c0
// hkMemoryMeshTexture::setData   hkmemorymeshtexture.cpp:32
namespace f4m_141f5d4d0 {
struct hkResult { int res; hkResult() : res(0) {} };
class hkMemoryAllocator { public: virtual void v0(); };
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* arr, int numElem, int sizeElem);
};

template <typename T> struct hkArrayBase {
    void _append(hkMemoryAllocator& alloc, const T* src, int numElems);
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkMeshTexture {
public:
    enum Format { F0, F1, F2, F3, F4, F5 };
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void setData(unsigned char* data, int size, Format format) = 0;
    uint64_t pad8;
};

class hkMemoryMeshTexture : public hkMeshTexture {
public:
    virtual void setData(unsigned char* data, int size, Format format);
    void* m_filename;                        // 0x10
    hkArrayBase<unsigned char> m_data;       // 0x18
    signed char m_format;                    // 0x28
};

// src: PC_PDB_2019 0x141f5d4d0
void hkMemoryMeshTexture::setData(unsigned char* data, int size, Format format)
{
    m_format = (signed char)format;
    if (format == 5)
    {
        hkArrayBase<unsigned char>& arr = m_data;
        int capacity = arr.m_capacityAndFlags & 0x3fffffff;
        if (capacity < 0)
        {
            int newCapacity = capacity * 2 > 0 ? capacity * 2 : 0;
            hkArrayUtil::_reserve(hkContainerHeapAllocator_s_alloc, &arr, newCapacity, 1);
        }
        arr.m_size = 0;
        arr._append(hkContainerHeapAllocator_s_alloc, data, size);
    }
    else
    {
        m_data.m_data = data;
        m_data.m_size = size;
        m_data.m_capacityAndFlags = size | 0x80000000;
    }
}
}   // namespace f4m_141f5d4d0

// @f4 0x141f5d560
// hkMemoryMeshTexture::getFormat   hkmemorymeshtexture.cpp:48
namespace f4m_141f5d570 {
struct Obj_141f5d570 { char pad[40]; signed char f; int hkMemoryMeshTexture_getFormat(); };
int Obj_141f5d570::hkMemoryMeshTexture_getFormat() { return f; }
}   // namespace f4m_141f5d570

// @f4 0x141f5d570
// hkMemoryMeshTexture::getFilename   hkmemorymeshtexture.cpp:53
namespace f4m_141f5d580 {
struct UnkObject_141f5d580 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

uint64_t hkMemoryMeshTexture_getFilename(UnkObject_141f5d580* obj)
{
    return obj->unk10 & ~(uint64_t)1;
}
}   // namespace f4m_141f5d580

// @f4 0x141f5d5b0
// hkMemoryMeshTexture::getFilterMode   hkmemorymeshtexture.cpp:73
namespace f4m_141f5d5c0 {
struct Obj_141f5d5c0 { char pad[42]; signed char f; int hkMemoryMeshTexture_getFilterMode(); };
int Obj_141f5d5c0::hkMemoryMeshTexture_getFilterMode() { return f; }
}   // namespace f4m_141f5d5c0

// @f4 0x141f5d5c0
// hkMemoryMeshTexture::setFilterMode   hkmemorymeshtexture.cpp:78
namespace f4m_141f5d5d0 {
struct Obj_141f5d5d0
{
    char pad[42];
    char f;
};

void hkMemoryMeshTexture_setFilterMode(Obj_141f5d5d0* p, char v)
{
    p->f = v;
}
}   // namespace f4m_141f5d5d0

// @f4 0x141f5d5d0
// hkMemoryMeshTexture::getUsageHint   hkmemorymeshtexture.cpp:83
namespace f4m_141f5d5e0 {
struct Record_141f5d5e0
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned short unk28;
    unsigned char unk2a;
    signed char value;
};
int hkMemoryMeshTexture_getUsageHint(const Record_141f5d5e0* record)
{
    return record->value;
}
}   // namespace f4m_141f5d5e0

// @f4 0x141f5d5e0
// hkMemoryMeshTexture::setUsageHint   hkmemorymeshtexture.cpp:88
namespace f4m_141f5d5f0 {
struct Obj_141f5d5f0
{
    char pad[43];
    char f;
};

void hkMemoryMeshTexture_setUsageHint(Obj_141f5d5f0* p, char v)
{
    p->f = v;
}
}   // namespace f4m_141f5d5f0

// @f4 0x141f5d610
// hkMemoryMeshTexture::createSampler   hkmemorymeshtexture.cpp:132
namespace f4m_141f5d620 {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void hkMemoryMeshTexture_Sampler_ctor(uint64_t, uint64_t);

void hkMemoryMeshTexture_createSampler(int64_t argument1)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x18));
  if (value1 == 0) {
    return;
  }
  hkMemoryMeshTexture_Sampler_ctor((uint64_t)(value1), (uint64_t)(argument1 + 0x10));
  return;
}
}   // namespace f4m_141f5d620

// @f4 0x141f5d660
// hkMemoryMeshTexture::equals   hkmemorymeshtexture.cpp:140
namespace f4m_141f5d670 {
// src: PC_PDB_2019 0x141f5d670 (hkMemoryMeshTexture::equals)

// src: Havok (hkClass)
class hkClass
{
public:
    bool equals(const hkClass* other) const;
};

extern const hkClass hkMemoryMeshTextureClass_f;   // hkMemoryMeshTextureClass

// src: Havok (hkString)
class hkString
{
public:
    static int __cdecl memCmp(const void* buf1, const void* buf2, int n);
};

// src: Havok (hkString::strCmp; bound as a namespace-level function, so it cannot sit beside the class above)
int hkString_strCmp(const char* a, const char* b);

// src: Havok (hkBool)
class hkBool
{
public:
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    operator bool() const { return m_bool != 0; }
    hkBool operator==(bool e) const { return (m_bool != 0) == e; }
    hkBool operator!=(bool e) const { return (m_bool != 0) != e; }

    char m_bool;
};

// src: Havok (hkEnum<ENUM, STORAGE>)
template <class ENUM, class STORAGE>
class hkEnum
{
public:
    bool operator!=(const hkEnum& e) const { return m_storage != e.m_storage; }

    STORAGE m_storage;
};

// src: Havok (hkStringPtr: string pointer with an ownership flag in bit 0)
class hkStringPtr
{
public:
    const char* cString() const { return reinterpret_cast<const char*>(m_stringAndFlag & ~(unsigned __int64)1); }

    unsigned __int64 m_stringAndFlag;
};

// src: Havok (hkString::strCmp on strings that may be null)
inline int compareStrings(const char* a, const char* b)
{
    if (a) {
        if (b)
            return hkString_strCmp(a, b);
        return 1;
    }
    return b ? -1 : 0;
}

// src: Havok (hkArray<T>)
template <class T>
class hkArray
{
public:
    int getSize() const { return m_size; }
    const T* begin() const { return m_data; }

    T* m_data;                 // 00
    int m_size;                // 08
    int m_capacityAndFlags;    // 0c
};

// src: Havok (hkReferencedObject)
class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void __first_virtual_table_function__();
    virtual const hkClass* getClassType() const;

    unsigned int m_memSizeAndRefCount;   // 08
};

// src: PC_PDB_2019 (hkMeshTexture)
class hkMeshTexture : public hkReferencedObject
{
public:
    enum Format {};
    enum FilterMode {};
    enum TextureUsageType {};
};

// src: PC_PDB_2019 (hkMemoryMeshTexture)
class hkMemoryMeshTexture : public hkMeshTexture
{
public:
    virtual bool equals(const hkMeshTexture* other) const;

    hkStringPtr m_filename;                                   // 10
    hkArray<unsigned char> m_data;                            // 18
    hkEnum<hkMeshTexture::Format, signed char> m_format;      // 28
    hkBool m_hasMipMaps;                                      // 29
    hkEnum<hkMeshTexture::FilterMode, signed char> m_filterMode;        // 2a
    hkEnum<hkMeshTexture::TextureUsageType, signed char> m_usageHint;   // 2b
    int m_textureCoordChannel;                                // 2c
};

bool hkMemoryMeshTexture::equals(const hkMeshTexture* other) const
{
    if (!other || !hkMemoryMeshTextureClass_f.equals(other->getClassType())) {
        return false;
    }
    const hkMemoryMeshTexture* otherTexture = static_cast<const hkMemoryMeshTexture*>(other);
    if (m_format != otherTexture->m_format || m_hasMipMaps != otherTexture->m_hasMipMaps
        || m_filterMode != otherTexture->m_filterMode || m_usageHint != otherTexture->m_usageHint
        || m_data.getSize() != otherTexture->m_data.getSize()
        || compareStrings(m_filename.cString(), otherTexture->m_filename.cString()) != 0
        || m_textureCoordChannel != otherTexture->m_textureCoordChannel) {
        return false;
    }
    return hkString::memCmp(m_data.begin(), otherTexture->m_data.begin(), m_data.getSize()) == 0;
}
}   // namespace f4m_141f5d670

// @f4 0x141f5d830
// hkMemoryMeshTexture::Sampler::operator new   hkmemorymeshtexture.h:27
namespace f4m_141f5d840 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hkMemoryMeshTexture_Sampler_op_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141f5d840
