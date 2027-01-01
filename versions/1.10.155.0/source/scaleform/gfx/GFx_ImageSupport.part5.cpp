#include "f4_common.h"
#include <xmmintrin.h>
#include <atomic>
#include <intrin.h>
#include <stdint.h>

// @f4 0x142301c00
// Scaleform::Render::ImageScanlineBuffer<4096>::ImageScanlineBuffer<4096>   render_imagefileutil.h:210
namespace f4m_142301c10 {
struct Object;

struct Member40_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x40];
	Member40_Object k40;
};

void Render_ImageScanlineBufferImpl_ctor(Object*, unsigned __int64, unsigned __int64, unsigned __int64, void*, unsigned __int64);

Object* Render_ImageScanlineBuffer_ctor(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3)
{
	Render_ImageScanlineBufferImpl_ctor(apThis, auiArg1, auiArg2, auiArg3, &apThis->k40, 0x1000);
	return apThis;
}
}   // namespace f4m_142301c10

// @f4 0x142301c30
// Scaleform::Render::ImageScanlineBuffer<768>::ImageScanlineBuffer<768>   render_imagefileutil.h:210
namespace f4m_142301c40 {
struct Object;

struct Member40_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x40];
	Member40_Object k40;
};

void Render_ImageScanlineBufferImpl_ctor(Object*, unsigned __int64, unsigned __int64, unsigned __int64, void*, unsigned __int64);

Object* Render_ImageScanlineBuffer_ctor_2(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3)
{
	Render_ImageScanlineBufferImpl_ctor(apThis, auiArg1, auiArg2, auiArg3, &apThis->k40, 0x300);
	return apThis;
}
}   // namespace f4m_142301c40

// @f4 0x142301c60
// Scaleform::Render::ImageScanlineBuffer<1024>::ImageScanlineBuffer<1024>   render_imagefileutil.h:210
namespace f4m_142301c70 {
struct Object;

struct Member40_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x40];
	Member40_Object k40;
};

void Render_ImageScanlineBufferImpl_ctor(Object*, unsigned __int64, unsigned __int64, unsigned __int64, void*, unsigned __int64);

Object* Render_ImageScanlineBuffer_ctor_3(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3)
{
	Render_ImageScanlineBufferImpl_ctor(apThis, auiArg1, auiArg2, auiArg3, &apThis->k40, 0x400);
	return apThis;
}
}   // namespace f4m_142301c70

// @f4 0x142301c90
// Scaleform::Render::ImageScanlineBuffer<2048>::ImageScanlineBuffer<2048>   render_imagefileutil.h:210
namespace f4m_142301ca0 {
struct Object;

struct Member40_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x40];
	Member40_Object k40;
};

void Render_ImageScanlineBufferImpl_ctor(Object*, unsigned __int64, unsigned __int64, unsigned __int64, void*, unsigned __int64);

Object* Render_ImageScanlineBuffer_ctor_4(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3)
{
	Render_ImageScanlineBufferImpl_ctor(apThis, auiArg1, auiArg2, auiArg3, &apThis->k40, 0x800);
	return apThis;
}
}   // namespace f4m_142301ca0

// @f4 0x142301da0
// Scaleform::GFx::`anonymous namespace'::Params::Params   gfx_imagesupport.cpp:108
namespace f4m_142301db0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
    uint8_t pad41[0x7ff];
    unsigned char m840; // +0x840
    uint8_t pad841[0x43f];
    unsigned char mc80; // +0xc80
    uint8_t padc81[0xf];
    void* mc90; // +0xc90
    uint8_t padc98[0x8];
    void* mca0; // +0xca0
    uint8_t padca8[0x818];
    unsigned char m14c0; // +0x14c0
    uint8_t pad14c1[0x83f];
    unsigned char m1d00; // +0x1d00
    uint8_t pad1d01[0x83f];
    void* m2540; // +0x2540
    void* m2548; // +0x2548
    void* m2550; // +0x2550
    unsigned char m2558; // +0x2558
    uint8_t pad2559[0x103f];
    void* m3598; // +0x3598
    void* m35a0; // +0x35a0
    int m35a8; // +0x35a8
    unsigned char m35ac; // +0x35ac
};

struct Object2
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

struct Object3
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

struct Object4
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

struct Object5
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

struct Object6
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

void Render_ImageScanlineBufferImpl_ctor(void*, int, int, int, void*, __int64);
void memset(void*, int, void*);

Object* GFx_Params_ctor(Object* apArg1, void* apArg2, int apArg3, int apArg4)
{
    Render_ImageScanlineBufferImpl_ctor(apArg1, 3, apArg3, 3, &apArg1->m40, 0x800);
    Object2* sub = (Object2*)&apArg1->m840;
    Render_ImageScanlineBufferImpl_ctor(sub, 9, apArg3, 9, &sub->m40, 0x400);
    Object3* sub2 = (Object3*)&apArg1->mc80;
    Render_ImageScanlineBufferImpl_ctor(sub2, 1, apArg3 + 2, 1, &sub2->m40, 0x800);
    Object4* sub3 = (Object4*)&apArg1->m14c0;
    Render_ImageScanlineBufferImpl_ctor(sub3, 1, apArg3 + 2, 1, &sub3->m40, 0x800);
    Object5* sub4 = (Object5*)&apArg1->m1d00;
    Render_ImageScanlineBufferImpl_ctor(sub4, 1, apArg3 + 2, 1, &sub4->m40, 0x800);
    Object6* sub5 = (Object6*)&apArg1->m2558;
    Render_ImageScanlineBufferImpl_ctor(sub5, 1, apArg3, apArg4, &sub5->m40, 0x1000);
    apArg1->m3598 = 0;
    apArg1->m35a0 = apArg2;
    apArg1->m35a8 = apArg3;
    apArg1->m35ac = 1;
    apArg1->m2540 = sub2;
    apArg1->m2548 = sub3;
    (&apArg1->m2550)[0] = sub4;
    memset(apArg1->mc90, 0, apArg1->mca0);
    return apArg1;
}
}   // namespace f4m_142301db0

// @f4 0x142301f50
// Scaleform::GFx::ZlibImageSource::ZlibImageSource   gfx_imagesupport.cpp:564
namespace f4m_142301f60 {
struct Object;
struct Arg3;

struct Object
{
	char* p0;
	char pad08[0xc];
	unsigned int u14;
	unsigned int u18;
	char pad1c[0x1c];
	unsigned __int64 u38;
	unsigned short u40;
	char pad42[0x2];
	unsigned int u44;
};

struct Arg3
{
	unsigned int u0;
	unsigned int u4;
};

extern char DAT_142ee9800[];
void Render_FileImageSource_ctor(Object*, unsigned __int64, unsigned int, unsigned __int64);
void Scaleform_RefCountImpl_AddRef(unsigned __int64);

Object* GFx_ZlibImageSource_ctor(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, Arg3* apArg3, unsigned int auiArg4, unsigned int auiArg5, unsigned short auiArg6, unsigned __int64 auiArg7)
{
	Render_FileImageSource_ctor(apThis, auiArg2, (unsigned int)auiArg5, auiArg7);
	apThis->p0 = DAT_142ee9800;
	if (auiArg1)
	{
	Scaleform_RefCountImpl_AddRef(auiArg1);
	}
	apThis->u38 = auiArg1;
	apThis->u40 = (unsigned short)((unsigned short)auiArg6);
	apThis->u44 = (unsigned int)auiArg4;
	unsigned int v0 = apArg3->u4;
	apThis->u14 = apArg3->u0;
	apThis->u18 = v0;
	return apThis;
}
}   // namespace f4m_142301f60

// @f4 0x142302130
// Scaleform::GFx::`anonymous namespace'::Params::~Params
namespace f4m_142302140 {
uint64_t Render_ImageScanlineBufferImpl_dtor(uint64_t);
uint64_t Scaleform_RefCountImpl_Release(uint64_t);

uint64_t GFx_Params_dtor(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x3598);
    if (value1 == 0) {
        const uint64_t callResult1 = Render_ImageScanlineBufferImpl_dtor(arg1 + 0x2558);
        const uint64_t callResult2 = Render_ImageScanlineBufferImpl_dtor(arg1 + 0x1d00);
        const uint64_t callResult3 = Render_ImageScanlineBufferImpl_dtor(arg1 + 0x14c0);
        const uint64_t callResult4 = Render_ImageScanlineBufferImpl_dtor(arg1 + 0xc80);
        const uint64_t callResult5 = Render_ImageScanlineBufferImpl_dtor(arg1 + 0x840);
        return Render_ImageScanlineBufferImpl_dtor(arg1);
    }
    const uint64_t callResult1 = Scaleform_RefCountImpl_Release(value1);
    const uint64_t callResult2 = Render_ImageScanlineBufferImpl_dtor(arg1 + 0x2558);
    const uint64_t callResult3 = Render_ImageScanlineBufferImpl_dtor(arg1 + 0x1d00);
    const uint64_t callResult4 = Render_ImageScanlineBufferImpl_dtor(arg1 + 0x14c0);
    const uint64_t callResult5 = Render_ImageScanlineBufferImpl_dtor(arg1 + 0xc80);
    Render_ImageScanlineBufferImpl_dtor(arg1 + 0x840);
    return Render_ImageScanlineBufferImpl_dtor(arg1);
}
}   // namespace f4m_142302140

// @f4 0x142302590
// Scaleform::GFx::ZlibImageSource::Decode   gfx_imagesupport.cpp:569
namespace f4m_1423025a0 {
namespace Scaleform {
typedef struct {
    void Release();
} RefCountVImpl;

namespace Render {
class Palette;
class ImageData {};
}

namespace GFx {
typedef struct {
    unsigned int first;
    unsigned int format;
    unsigned int height;
    unsigned int pitch;
    RefCountVImpl* decoded;
    unsigned int colorTableSize;
} ZlibDecodeParams;

typedef void (*CopyScanline)(unsigned char*, unsigned char const*, unsigned __int64,
                             Render::Palette*, void*);

typedef struct {
    virtual void UnusedVirtual();
    virtual RefCountVImpl* GetImageData(void* data);
} ZlibSupportBase;

class FileImageSource {
public:
    virtual void UnusedVirtual();
    unsigned __int64 baseField08;
    unsigned int width;
    unsigned int height;
    unsigned int pitch;
    unsigned int baseField1c;
    void* sourceData;
    unsigned __int64 baseField28;
    unsigned __int64 baseField30;
};

extern "C" bool Scaleform_GFx_ZlibDecodeColorMapped(ZlibDecodeParams const*, Render::ImageData*,
                                CopyScanline, void*);
extern "C" bool Scaleform_GFx_ZlibDecodeColorMappedAlpha(ZlibDecodeParams const*, Render::ImageData*,
                                CopyScanline, void*);
extern "C" bool Scaleform_GFx_ZlibDecodeRGB16(ZlibDecodeParams const*, Render::ImageData*,
                               CopyScanline, void*);
extern "C" bool Scaleform_GFx_ZlibDecodeRGBA(ZlibDecodeParams const*, Render::ImageData*,
                               CopyScanline, void*);

extern "C" bool Scaleform_GFx_ZlibDecodeRGB24(ZlibDecodeParams const*, Render::ImageData*,
                               CopyScanline, void*);

class ZlibImageSource : public FileImageSource {
public:
    ZlibSupportBase* Zlib;
    unsigned short ColorTableSize;
    unsigned short formatPadding;
    unsigned int BitmapFormatId;

    // src: PC_PDB_2019 0x1423025a0
    virtual bool Decode(Render::ImageData* pdest, CopyScanline copyScanline,
                        void* arg) const;
};

bool ZlibImageSource::Decode(Render::ImageData* pdest, CopyScanline copyScanline,
                             void* arg) const {
    ZlibDecodeParams params;
    params.first = width;
    unsigned int format = BitmapFormatId;
    params.height = height;
    params.pitch = pitch;
    void** vt = *(void***)Zlib;
    params.format = format;
    params.decoded = ((RefCountVImpl* (*)(ZlibSupportBase*, void*))vt[1])(Zlib, sourceData);
    params.colorTableSize = ColorTableSize;

    bool result = false;
    switch (format) {
    case 0:
        result = Scaleform_GFx_ZlibDecodeColorMapped(&params, pdest, copyScanline, arg);
        break;
    case 1:
        result = Scaleform_GFx_ZlibDecodeRGB16(&params, pdest, copyScanline, arg);
        break;
    case 2:
        result = Scaleform_GFx_ZlibDecodeRGB24(&params, pdest, copyScanline, arg);
        break;
    case 3:
        result = Scaleform_GFx_ZlibDecodeColorMappedAlpha(&params, pdest, copyScanline, arg);
        break;
    case 4:
        result = Scaleform_GFx_ZlibDecodeRGBA(&params, pdest, copyScanline, arg);
        break;
    default:
        result = false;
        break;
    }

    if (params.decoded)
        params.decoded->Release();
    return result;
}
}
}
}   // namespace f4m_1423025a0

// @f4 0x1423026a0
// Scaleform::Render::FileImageSource::GetAsImage   render_imagefileutil.h:48
namespace f4m_1423026b0 {
// Returns zero.
int Render_FileImageSource_GetAsImage() { return 0; }
}   // namespace f4m_1423026b0

// @f4 0x1423026d0
// Scaleform::Render::FileImageSource::GetFormat   render_imagefileutil.h:44
namespace f4m_1423026e0 {
struct Object_1423026e0
{
    uint8_t unk00[0x10];
    uint32_t value; // 0x10
};

// Returns the 32-bit field at offset 0x10.
uint32_t Render_FileImageSource_GetFormat(const Object_1423026e0* object)
{
    return object->value;
}
}   // namespace f4m_1423026e0

// @f4 0x142302760
// Scaleform::Render::FileImageSource::GetSize   render_imagefileutil.h:46
namespace f4m_142302770 {
struct Value
{
    float element1;
    float element2;
};

struct Source
{
    char prefix[20];
    Value value;
};

Value* Render_FileImageSource_GetSize(const Source* source, Value* destination)
{
    destination->element1 = source->value.element1;
    destination->element2 = source->value.element2;
    return destination;
}
}   // namespace f4m_142302770

// @f4 0x142302780
// Scaleform::Render::FileImageSource::GetUse   render_imagefileutil.h:45
namespace f4m_142302790 {
struct Object_142302790
{
    uint8_t unk00[0x1C];
    uint32_t value; // 0x1C
};

// Returns the 32-bit field at offset 0x1C.
uint32_t Render_FileImageSource_GetUse(const Object_142302790* object)
{
    return object->value;
}
}   // namespace f4m_142302790

// @f4 0x1423027a0
// Scaleform::GFx::UndoPremultiplyAlpha   gfx_imagesupport.cpp:69
namespace f4m_1423027b0 {
extern const uint16_t GFx_UndoPremultiplyTable[256];



void Scaleform_GFx_UndoPremultiplyAlpha(uint8_t* rgb, uint8_t alpha)
{
    uint32_t scale = GFx_UndoPremultiplyTable[alpha];
    rgb[0] = static_cast<uint8_t>(((rgb[0] <= alpha ? rgb[0] : alpha) * scale) >> 8);
    rgb[1] = static_cast<uint8_t>(((rgb[1] <= alpha ? rgb[1] : alpha) * scale) >> 8);
    rgb[2] = static_cast<uint8_t>(((rgb[2] <= alpha ? rgb[2] : alpha) * scale) >> 8);
}
}   // namespace f4m_1423027b0

