#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <cstdint>
#include <new>

// @f4 0x142038250
// hkTgaDecoderImpl::flipY   hktgaimagedecoder.cpp:19
namespace f4m_142038260 {
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

namespace hkImage
{
    struct Descriptor
    {
        unsigned int m_imageWidth;
        unsigned int m_imageHeight;
        unsigned char m_channelInfos[16];
        int __cdecl getNumBitsPerPixel() const;
    };
}

namespace hkString
{
    void __cdecl memCpy(void* dst, const void* c, int nBytes);
}

typedef void (__cdecl *CopyRowFn)(void* dst, unsigned __int64 src, int nBytes);

template <typename T>
__forceinline T* bufAllocFor(hkMemoryAllocator& a, int& reqNumInOut)
{
    int nbytes = reqNumInOut;
    void* p = a.bufAlloc(nbytes);
    reqNumInOut = nbytes;
    return static_cast<T*>(p);
}

struct hkTgaDecoderImpl
{
    static void __cdecl flipY(unsigned char*& data, hkImage::Descriptor& textureInfo);
};

// src: PC_PDB_2019 0x142038260
void hkTgaDecoderImpl::flipY(unsigned char*& data, hkImage::Descriptor& textureInfo)
{
    if (data)
    {
        const int bytesPerLine = (textureInfo.getNumBitsPerPixel() / 8) * static_cast<int>(textureInfo.m_imageWidth);
        hkMemoryAllocator& alloc = hkContainerHeapAllocator_s_alloc;

        int n = bytesPerLine;
        unsigned char* temp = n ? bufAllocFor<unsigned char>(alloc, n) : 0;
        const int allocSize = n ? n : 0x80000000;

        unsigned char* src = data;
        const unsigned int height = textureInfo.m_imageHeight;
        const int iterations = static_cast<int>(height >> 1);
        unsigned char* dst = src + (height - 2) * static_cast<unsigned int>(bytesPerLine);

        CopyRowFn copyRow = (CopyRowFn)&hkString::memCpy;
        for (int i = 0; i < iterations; ++i)
        {
            copyRow(temp, (unsigned __int64)dst, bytesPerLine);
            copyRow(dst, (unsigned __int64)src, bytesPerLine);
            copyRow(src, (unsigned __int64)temp, bytesPerLine);
            dst -= bytesPerLine;
            src += bytesPerLine;
        }

        if (allocSize >= 0)
        {
            alloc.bufFree(temp, allocSize & 0x3fffffff);
        }
    }
}
}   // namespace f4m_142038260

// @f4 0x142038430
// hkImage::Descriptor::~Descriptor
namespace f4m_142038440 {
class Object_142038440 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Object_142038440 hkContainerHeapAllocator_s_alloc;

struct RecordBuffer_142038440 {
    uint32_t field00;
    uint32_t unk04;
    void* data;
    uint32_t field10;
    int32_t count;
};

void hkImage_Descriptor_dtor(RecordBuffer_142038440* buffer)
{
    int32_t count = buffer->count;
    buffer->field10 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 12;
        Object_142038440* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_142038440
