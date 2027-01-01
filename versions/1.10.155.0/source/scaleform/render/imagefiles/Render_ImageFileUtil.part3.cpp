#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include <windows.h>

// @f4 0x142422fd0
// Scaleform::Render::FileHeaderReaderImpl::FileHeaderReaderImpl   render_imagefileutil.cpp:120
namespace f4m_142422fe0 {
struct Item_142422fe0;

class Object_142422fe0
{
public:
    virtual void v0();
    virtual void v1();
    virtual bool v2();
    virtual void v3();
    virtual void v4();
    virtual Item_142422fe0* v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual int v10(void* arg, int flag);
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15(Item_142422fe0* item, int flag);
};

struct Result_142422fe0
{
    void* value;
};

Result_142422fe0* Render_FileHeaderReaderImpl_ctor(Result_142422fe0* out, Object_142422fe0* object, void* first, uint64_t limit, void* second, uint8_t flag)
{
    out->value = 0;
    if (object && object->v2())
    {
        if (first && limit >= flag)
        {
            out->value = first;
        }
        else
        {
            Item_142422fe0* item = object->v5();
            int result = object->v10(second, flag);
            object->v15(item, 0);
            if (result >= flag)
                out->value = second;
        }
    }
    return out;
}
}   // namespace f4m_142422fe0

// @f4 0x1424230b0
// Scaleform::Render::FileImageSource::FileImageSource   render_imagefileutil.cpp:30
namespace f4m_1424230c0 {
struct Object;
struct Object2;

struct Object
{
    void* __restrict m0; // +0x0
    volatile int m8; // +0x8
    uint8_t padc[0x4];
    int m10; // +0x10
    uint8_t pad14[0x8];
    int m1c; // +0x1c
    void* m20; // +0x20
    void* volatile m28; // +0x28
    void* m30; // +0x30
    __forceinline Object(const Object& rhs_) { m8 = rhs_.m8; m10 = rhs_.m10; m1c = rhs_.m1c; m20 = rhs_.m20; m30 = rhs_.m30; memcpy(padc, (&rhs_.padc)[0], sizeof(padc)); memcpy(pad14, rhs_.pad14, sizeof(pad14)); }
    Object() {}
};

struct Object2
{
    virtual void vf0();
    virtual void vf2() throw();
    virtual void vf3();
    virtual void vf1();
    virtual void vf4();
    virtual void* vf5();
};

extern unsigned char DAT_142d274a0[];
extern unsigned char DAT_142f1ad10[];
void Scaleform_RefCountImpl_AddRef(void*, void*, int, void*);

Object* Render_FileImageSource_ctor(Object* apArg1, Object2* apArg2, int apArg3, void* apArg4)
{
    (&apArg1->m0)[0] = DAT_142d274a0;
    (&apArg1->m8)[0] = 1;
    (&apArg1->m10)[0] = apArg3;
    (&apArg1->m1c)[0] = 0;
    apArg1->m0 = DAT_142f1ad10;
    if (0 != apArg2)
    {
        Scaleform_RefCountImpl_AddRef(apArg2, apArg2, apArg3, apArg4);
    }
    (&apArg1->m20)[0] = apArg2;
    (&apArg1->m30)[0] = apArg4;
    (&apArg1->m28)[0] = apArg2->vf5();
    return apArg1;
}
}   // namespace f4m_1424230c0

// @f4 0x142423130
// Scaleform::Render::ImageScanlineBufferImpl::ImageScanlineBufferImpl   render_imagefileutil.cpp:154
namespace f4m_142423140 {
// Scaleform::Render::ImageScanlineBufferImpl's constructor: sizes the read and convert scanline buffers and
// places them in the caller's temporary buffer, or in a heap block when that is too small.
// src: symbol map (??0ImageScanlineBufferImpl@Render@Scaleform@@...)

namespace Scaleform
{
typedef unsigned char UByte;
typedef size_t UPInt;

class MemoryHeap
{
public:
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void v38();
    virtual void v40();
    virtual void v48();
    virtual void* Alloc(UPInt size, const void* info);
};

namespace Render
{
enum ImageFormat
{
    Image_None = 0
};

class Palette;

typedef void (*ImageConvertFunc)(UByte* pdest, const UByte* psource, UPInt width, Palette* pal, void* arg);

ImageConvertFunc GetImageConvertFunc(ImageFormat destFormat, ImageFormat sourceFormat);

class ImageData
{
public:
    static unsigned GetFormatBitsPerPixel(ImageFormat fmt, unsigned plane);
};

class ImageScanlineBufferImpl
{
public:
    ImageScanlineBufferImpl(ImageFormat readFormat, unsigned width, ImageFormat convertSourceFormat,
        UByte* tempBuffer, UPInt tempBufferSize);

    ImageFormat ReadFormat;
    ImageFormat SourceFormat;
    unsigned Width;
    UByte* pReadBuffer;
    UByte* pConvertBuffer;
    UPInt ReadBufferSize;
    UPInt ConvertBufferSize;
    ImageConvertFunc pConvertFunc;
    bool BufferAllocated;
};
}
}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Scaleform::Memory::pGlobalHeap

namespace Scaleform
{
namespace Render
{

ImageScanlineBufferImpl::ImageScanlineBufferImpl(ImageFormat readFormat, unsigned width,
    ImageFormat convertSourceFormat, UByte* tempBuffer, UPInt tempBufferSize)
    : ReadFormat(readFormat),
      SourceFormat(convertSourceFormat ? convertSourceFormat : readFormat),
      Width(width),
      pReadBuffer(0),
      pConvertBuffer(0),
      ReadBufferSize((ImageData::GetFormatBitsPerPixel(readFormat, 0) * width) / 8),
      ConvertBufferSize(0),
      pConvertFunc(0),
      BufferAllocated(false)
{
    if (ReadFormat != SourceFormat)
    {
        ConvertBufferSize = (ImageData::GetFormatBitsPerPixel(SourceFormat, 0) * width) / 8;
        pConvertFunc = GetImageConvertFunc(SourceFormat, ReadFormat);
        if (!pConvertFunc)
            return;
    }

    UPInt readSize = (ReadBufferSize + 16) & ~(UPInt)15;
    UPInt totalSize = readSize + ConvertBufferSize;
    if (totalSize <= tempBufferSize)
    {
        pReadBuffer = tempBuffer;
    }
    else
    {
        pReadBuffer = (UByte*)Scaleform_Memory_pGlobalHeap->Alloc(totalSize, 0);
        BufferAllocated = true;
    }
    if (pConvertFunc)
        pConvertBuffer = pReadBuffer + readSize;
}

}
}
}   // namespace f4m_142423140

// @f4 0x1424234b0
// Scaleform::Render::MemoryBufferImage::`scalar deleting destructor'
namespace f4m_1424234c0 {
class Heap_1424234c0
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Free(void* block);
};

extern Heap_1424234c0* Scaleform_Memory_pGlobalHeap;

struct Block_1424234c0
{
    uint64_t pad;
    volatile long refCount;     // 0x08
};

struct Object_1424234c0
{
    char pad[0x38];
    void* buffer;               // 0x38
    char pad2[0x10];
    uint64_t tagged;            // 0x50
};

void Render_Image_dtor(Object_1424234c0* self) throw();

Object_1424234c0* Render_MemoryBufferImage_scalar_deleting_destructor(Object_1424234c0* self, uint32_t flags)
{
    Block_1424234c0* block = (Block_1424234c0*)(self->tagged & ~(uint64_t)3);
    if (_InterlockedDecrement(&block->refCount) == 0) {
        Scaleform_Memory_pGlobalHeap->Free(block);
    }
    Scaleform_Memory_pGlobalHeap->Free(self->buffer);
    Render_Image_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace f4m_1424234c0

// @f4 0x142423520
// Scaleform::Render::ImageScanlineBufferImpl::ConvertReadBuffer   render_imagefileutil.cpp:191
namespace f4m_142423530 {
namespace Scaleform { namespace Render {

class Palette;
typedef void (*CopyScanlineFunc)(uint8_t* pd, const uint8_t* ps, size_t size, Palette* pal);
typedef void (*ReadConvertFunc)(uint8_t* pd, const uint8_t* ps, size_t size, Palette* pal, void* arg);

class ImageScanlineBufferImpl
{
public:
    void ConvertReadBuffer(uint8_t* dest, Palette* pal, CopyScanlineFunc copyScanline, void* scanlineArg);

    char pad0[0x10];
    uint8_t* pReadBuffer;
    uint8_t* pConvertBuffer;
    size_t ReadSize;
    size_t ConvertSize;
    ReadConvertFunc pReadConvert;
};

// src: PC_PDB_2019 0x142423530
void ImageScanlineBufferImpl::ConvertReadBuffer(uint8_t* dest, Palette* pal, CopyScanlineFunc copyScanline, void* scanlineArg)
{
    if (pReadConvert)
    {
        pReadConvert(pConvertBuffer, pReadBuffer, ReadSize, pal, 0);
        copyScanline(dest, pConvertBuffer, ConvertSize, 0);
    }
    else
        copyScanline(dest, pReadBuffer, ReadSize, pal);
}

}}
}   // namespace f4m_142423530

