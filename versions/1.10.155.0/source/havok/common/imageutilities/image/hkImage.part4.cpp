#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <cstdint>
#include <new>

// @f4 0x1420386c0
// hkImage::Descriptor::isInterleaved   hkimage.cpp:140
namespace f4m_1420386d0 {
template <typename T>
class hkArray
{
public:
    int getSize() const { return m_size; }
    T& operator[](int i) { return m_data[i]; }
    const T& operator[](int i) const { return m_data[i]; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkImage
{
    struct ChannelInfo
    {
        int m_offset;       // 0
        int m_rowStride;    // 4
        int m_extra;        // 8
    };

    struct Descriptor
    {
        bool isInterleaved() const;

        unsigned int m_imageWidth;      // 0
        unsigned int m_imageHeight;     // 4
        hkArray<ChannelInfo> m_channelInfos;    // 8
    };
};

// src: PC_PDB_2019 0x1420386d0
bool hkImage::Descriptor::isInterleaved() const
{
    const int n = m_channelInfos.getSize();
    for (int i = n - 1; i >= 0; i--)
    {
        const ChannelInfo& ci = m_channelInfos[i];
        int end = ci.m_offset + ci.m_rowStride * m_imageHeight;
        for (int j = n - 1; j >= 0; j--)
        {
            if (m_channelInfos[j].m_offset >= end)
                return false;
        }
    }
    return true;
}
}   // namespace f4m_1420386d0

// @f4 0x142038740
// hkImage::Descriptor::getNumBitsPerPixel   hkimage.cpp:167
namespace f4m_142038750 {
extern uint64_t hkImage_Descriptor_isInterleaved(void);
extern uint64_t hkImage_getSizeOf(uint64_t);

int hkImage_Descriptor_getNumBitsPerPixel(int64_t argument1)
{
  char value1;
  int value2;
  uint8_t *value3;
  int64_t value4;
  int value5;

  value1 = (char)hkImage_Descriptor_isInterleaved();
  if (value1 == '\0') {
    return -1;
  }
  value4 = (int64_t)*(int *)(argument1 + 0x10);
  value5 = 0;
  if (0 < value4) {
    value3 = (uint8_t *)(*(int64_t *)(argument1 + 8) + 10);
    do {
      value2 = (int)hkImage_getSizeOf((uint64_t)(*value3));
      value3 = value3 + 0xc;
      value5 = value5 + value2;
      value4 = value4 + -1;
    } while (value4 != 0);
  }
  return value5 * 8;
}
}   // namespace f4m_142038750

// @f4 0x1420387d0
// hkImage::createImage   hkimage.cpp:128
namespace f4m_1420387e0 {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void hkDefaultImage_ctor(uint64_t, uint64_t);

void hkImage_createImage(uint64_t argument1)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x38));
  if (value1 == 0) {
    return;
  }
  hkDefaultImage_ctor((uint64_t)(value1), (uint64_t)(argument1));
  return;
}
}   // namespace f4m_1420387e0

// @f4 0x142038820
// hkImage::getSizeOf   hkimage.cpp:40
namespace f4m_142038830 {
int hkImage_getSizeOf(int mode)
{
    switch (mode)
    {
    case 0: return 1;
    case 1: return 2;
    case 2: return 4;
    case 3: return 4;
    default: return -1;
    }
}
}   // namespace f4m_142038830

// @f4 0x142038850
// hkDefaultImage::hkDefaultImage   hkimage.cpp:92
namespace f4m_142038860 {
// src: PC_PDB_2019 0x142038860

extern "C" {
    extern char DAT_142eae200[];   // ??_7hkDefaultImage@@6B@
}

extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

namespace hkImage
{
    struct ChannelInfo
    {
        unsigned int m_field0;   // +0x00
        unsigned int m_field4;   // +0x04
        unsigned int m_field8;   // +0x08
    };

    struct Descriptor
    {
        unsigned int m_imageWidth;    // +0x00
        unsigned int m_imageHeight;   // +0x04
        ChannelInfo* m_channelData;   // +0x08
        int m_channelSize;            // +0x10
        int m_channelCapacity;        // +0x14

        Descriptor() throw() {}
        Descriptor(const Descriptor& other) throw();
    };
}

struct hkImageBase
{
    void* m_vptr;                       // +0x00
    unsigned int m_memSizeAndRefCount;  // +0x08
    unsigned int m_pad;                 // +0x0c

    hkImageBase() throw()
    {
        m_memSizeAndRefCount = 0xffff0001;
        m_vptr = DAT_142eae200;
    }
};

struct ByteData
{
    void* m_data;              // +0x00
    int m_size;                // +0x08
    int m_capacityAndFlags;    // +0x0c

    ByteData() throw() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}
};

struct hkDefaultImage : hkImageBase
{
    ByteData m_data;                    // +0x10
    hkImage::Descriptor m_descriptor;   // +0x20

    hkDefaultImage(const hkImage::Descriptor& imgInfo) throw();
};

hkDefaultImage::hkDefaultImage(const hkImage::Descriptor& imgInfo) throw()
    : m_descriptor(imgInfo)
{
    const hkImage::Descriptor& d = imgInfo;
    int maxBytes = 0;
    int n = d.m_channelSize;
    for (int i = n - 1; i >= 0; --i)
    {
        const hkImage::ChannelInfo& ch = d.m_channelData[i];
        int bytes = ch.m_field4 * d.m_imageHeight + ch.m_field0;
        if (maxBytes > bytes)
            bytes = maxBytes;
        maxBytes = bytes;
    }

    ByteData& data = m_data;
    int cap = data.m_capacityAndFlags & 0x3fffffff;
    if (cap < maxBytes)
    {
        int cap2 = cap + cap;
        int req = maxBytes;
        if (req < cap2)
            req = cap2;
        hkArrayUtil::_reserve(hkContainerHeapAllocator_s_alloc, &data, req, 1);
    }
    data.m_size = maxBytes;
}
}   // namespace f4m_142038860

// @f4 0x142038950
// hkMath::max2<int,int>   hkssemathfuncs.inl:823
namespace f4m_142038960 {
int hkMath_max2(int apArg1, int apArg2)
{
    return (apArg1 > apArg2 ? apArg1 : apArg2);
}
}   // namespace f4m_142038960

// @f4 0x142038a00
// hkDefaultImage::~hkDefaultImage
namespace f4m_142038a10 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
    int m18; // +0x18
    int m1c; // +0x1c
    uint8_t pad20[0x8];
    void* m28; // +0x28
    int m30; // +0x30
    int m34; // +0x34
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(void*, int);
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkImage_dtor(Object*);

void hkDefaultImage_dtor(Object* apArg1)
{
    int value = apArg1->m34;
    apArg1->m30 = 0;
    if (value >= 0)
    {
        ((Object2*)hkContainerHeapAllocator_s_alloc)->vf4(apArg1->m28, ((value & 0x3fffffff) + (value & 0x3fffffff) * 2) * 4);
    }
    apArg1->m28 = 0;
    apArg1->m34 = 0x80000000;
    int value3 = (&apArg1->m1c)[0];
    apArg1->m18 = 0;
    if (value3 >= 0)
    {
        ((Object2*)hkContainerHeapAllocator_s_alloc)->vf4(apArg1->m10, value3 & 0x3fffffff);
    }
    apArg1->m10 = 0;
    apArg1->m1c = 0x80000000;
    hkImage_dtor(apArg1);
}
}   // namespace f4m_142038a10

// @f4 0x142038a90
// hkDefaultImage::operator new   hkimage.cpp:62
namespace f4m_142038aa0 {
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

void hkDefaultImage_op_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_142038aa0

// @f4 0x142038ac0
// hkDefaultImage::operator delete   hkimage.cpp:62
namespace f4m_142038ad0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hkDefaultImage_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_142038ad0

// @f4 0x142038d90
// hkDefaultImage::`scalar deleting destructor'
namespace f4m_142038da0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkDefaultImage_dtor(void* self);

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

hkObj* target_142038da0(hkObj* self, uint32_t flags) {
    hkDefaultImage_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x38 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_142038da0
