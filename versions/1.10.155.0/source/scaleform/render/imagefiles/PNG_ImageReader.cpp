#include "f4_common.h"
#include <atomic>
#include <intrin.h>
#include <stdint.h>
#include <setjmp.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x142421010
// Scaleform::Render::FileHeaderReader<8>::FileHeaderReader<8>   render_imagefileutil.h:142
namespace f4m_142421020 {
struct Object;

struct Member8_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x8];
	Member8_Object k8;
};

void Render_FileHeaderReaderImpl_ctor(Object*, unsigned __int64, unsigned __int64, unsigned __int64, void*, unsigned char);

Object* Render_FileHeaderReader_ctor(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3)
{
	Render_FileHeaderReaderImpl_ctor(apThis, auiArg1, auiArg2, auiArg3, &apThis->k8, 8);
	return apThis;
}
}   // namespace f4m_142421020

// @f4 0x142421180
// Scaleform::Render::PNG::MemoryBufferImage::MemoryBufferImage   png_imagereader.cpp:420
namespace f4m_142421190 {
extern const unsigned char DAT_142f1aac0[]; // Scaleform::Render::PNG::MemoryBufferImage vftable // src: PDB 1.10.155

struct ImageUpdateSync;
struct File;

// Scaleform::Render::MemoryBufferImage::MemoryBufferImage // src: PDB 1.10.155
extern "C" void Render_MemoryBufferImage_ctor(void* pThis, int format, const void* size, unsigned int use,
                              ImageUpdateSync* sync, File* file, __int64 filePos,
                              unsigned __int64 length);

// Scaleform::Render::PNG::MemoryBufferImage::MemoryBufferImage // src: PDB 1.10.155
void* PNG_MemoryBufferImage_ctor(void* pThis, int format, const void* size, unsigned int use,
                   ImageUpdateSync* sync, File* file, __int64 filePos,
                   unsigned __int64 length)
{
    Render_MemoryBufferImage_ctor(pThis, format, size, use, sync, file, filePos, length);
    *(const unsigned char**)pThis = DAT_142f1aac0;
    return pThis;
}
}   // namespace f4m_142421190

// @f4 0x1424211d0
// Scaleform::MemoryFile::MemoryFile   sf_file.h:512
namespace f4m_1424211e0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* volatile m0; // +0x0
    int m8; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
    char pad11[7u];
    void* __restrict m18; // +0x18
    int m20; // +0x20
    int m24; // +0x24
    unsigned char m28; // +0x28
};

struct Object2
{
    void* m0; // +0x0
};

struct Object3
{
    unsigned __int64 m0; // +0x0
};

extern unsigned char DAT_142d274a0[];
extern bool DAT_142eb9618[];
void Scaleform_String_ctor(void*, void*, void*, int);

void* Scaleform_MemoryFile_ctor(Object* apArg1, Object2* apArg2, void* apArg3, int32_t apArg4)
{
    apArg1->m0 = DAT_142d274a0;
    (&apArg1->m0)[0] = DAT_142eb9618;
    (&apArg1->m8)[0] = 1;
    Scaleform_String_ctor(&apArg1->m10, apArg2, apArg3, apArg4);
    (&apArg1->m18)[0] = apArg3;
    (&apArg1->m20)[0] = apArg4;
    (&apArg1->m24)[0] = 0;
    apArg1->m28 = (((((Object3*)(0xfffffffffffffffc & ((unsigned __int64)(apArg2->m0))))->m0 & 0x7fffffffffffffff) != 0 && apArg3) && 0 < apArg4 ? 1 : 0);
    return apArg1;
}
}   // namespace f4m_1424211e0

// @f4 0x142421270
// Scaleform::Render::PNG::PNGFileImageSource::PNGFileImageSource   png_imagereader.cpp:442
namespace f4m_142421280 {
struct Object;

struct Object
{
	char* p0;
	char pad08[0x30];
	unsigned int u38;
	char pad3c[0x4];
	unsigned __int64 u40;
};

extern char DAT_142f1ab90[];
void Render_FileImageSource_ctor(Object*, unsigned __int64, unsigned __int64, unsigned int);

Object* PNG_PNGFileImageSource_ctor(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2)
{
	Render_FileImageSource_ctor(apThis, auiArg1, auiArg2, 0);
	apThis->p0 = DAT_142f1ab90;
	apThis->u38 = 0;
	apThis->u40 = 0;
	return apThis;
}
}   // namespace f4m_142421280

// @f4 0x142421300
// Scaleform::Render::PNG::LibPNGInput::~LibPNGInput   png_imagereader.cpp:403
namespace f4m_142421310 {
extern "C" void* DAT_142f1aa90;
extern "C" void* DAT_142f1a988;
extern "C" void png_destroy_read_struct(void* self, void* ptr, bool flag);
extern "C" void Scaleform_RefCountImpl_Release(void* ptr);

struct Cls_142421310 {
    void* vtable;
    uint8_t unk08[0x190];
    void* ptr198;
    uint8_t unk1a0;
};

extern "C" void PNG_LibPNGInput_dtor(Cls_142421310* self)
{
    self->vtable = &DAT_142f1aa90;
    if (self->unk1a0 != 0) {
        png_destroy_read_struct(&self->unk08[0], &self->unk08[8], false);
    }
    if (self->ptr198 != nullptr) {
        Scaleform_RefCountImpl_Release(self->ptr198);
    }
    self->vtable = &DAT_142f1a988;
}
}   // namespace f4m_142421310

// @f4 0x142421350
// Scaleform::Render::PNG::MemoryBufferImage::~MemoryBufferImage
namespace f4m_142421360 {
class DispatchInterface142421360_32 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
uint64_t Render_Image_dtor(uint64_t);
class DispatchInterface142421360_21 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};

extern uint64_t Scaleform_Memory_pGlobalHeap;

uint64_t PNG_MemoryBufferImage_dtor(uint64_t arg1)
{
    const uint64_t value61 = *reinterpret_cast<const uint64_t*>(arg1 + 0x50);
    const uint32_t atomicValue171 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>((value61 & 0xfffffffffffffffcULL) + 0x8)->fetch_sub(1) - 1);
    if (!(atomicValue171 != 0)) {
        const uint64_t value231 = Scaleform_Memory_pGlobalHeap;
        const uint64_t value301 = *reinterpret_cast<const uint64_t*>(value231);
        reinterpret_cast<DispatchInterface142421360_21*>(value231)->Invoke((value61 & 0xfffffffffffffffcULL));
    }
    const uint64_t value361 = Scaleform_Memory_pGlobalHeap;
    const uint64_t value431 = *reinterpret_cast<const uint64_t*>(arg1 + 0x38);
    reinterpret_cast<DispatchInterface142421360_32*>(value361)->Invoke(value431);
    return Render_Image_dtor(arg1);
}
}   // namespace f4m_142421360

// @f4 0x1424213a0
// Scaleform::Render::PNG::PNGFileImageSource::~PNGFileImageSource   png_imagereader.cpp:445
namespace f4m_1424213b0 {
struct Object;
class Type1_40;

struct Object
{
	char* p0;
	char pad08[0x38];
	Type1_40* p40;
};

class Type1_40
{

public:
	virtual void V0(unsigned int);
};

extern char DAT_142f1ab90[];
void Render_FileImageSource_dtor(Object*);

void PNG_PNGFileImageSource_dtor(Object* apThis)
{
	apThis->p0 = DAT_142f1ab90;
	Type1_40* v0 = apThis->p40;
	if (v0)
	{
	v0->V0(1);
	}
	Render_FileImageSource_dtor(apThis);
}
}   // namespace f4m_1424213b0

// @f4 0x1424213f0
// Scaleform::Render::ImageFileReader_Mixin<Scaleform::Render::PNG::FileReader,Scaleform::Render::ImageFileReader>::`scalar deleting destructor'
namespace f4m_142421400 {
extern void* DAT_142f1a740[];
void FreeDefaultAlignedAllocation(void* apMemory);

void** Render_ImageFileReader_Mixin_scalar_deleting_destructor(void** apThis, unsigned int auiFlags)
{
	*apThis = DAT_142f1a740;
	if (auiFlags & 1)
		FreeDefaultAlignedAllocation(apThis);
	return apThis;
}
}   // namespace f4m_142421400

// @f4 0x142421420
// Scaleform::Render::ImageFileWriter_Mixin<Scaleform::Render::PNG::FileWriter,Scaleform::Render::ImageFileWriter>::`scalar deleting destructor'
namespace f4m_142421430 {
extern void* DAT_142f1a740[];
void FreeDefaultAlignedAllocation(void* apMemory);

void** Render_ImageFileWriter_Mixin_scalar_deleting_destructor(void** apThis, unsigned int auiFlags)
{
	*apThis = DAT_142f1a740;
	if (auiFlags & 1)
		FreeDefaultAlignedAllocation(apThis);
	return apThis;
}
}   // namespace f4m_142421430

// @f4 0x142421450
// Scaleform::Render::PNG::FileReader::`scalar deleting destructor'
namespace f4m_142421460 {
extern void* DAT_142f1a740[];
void FreeDefaultAlignedAllocation(void* apMemory);

void** PNG_FileReader_scalar_deleting_destructor(void** apThis, unsigned int auiFlags)
{
	*apThis = DAT_142f1a740;
	if (auiFlags & 1)
		FreeDefaultAlignedAllocation(apThis);
	return apThis;
}
}   // namespace f4m_142421460

// @f4 0x142421480
// Scaleform::Render::PNG::FileWriter::`scalar deleting destructor'
namespace f4m_142421490 {
extern void* DAT_142f1a740[];
void FreeDefaultAlignedAllocation(void* apMemory);

void** PNG_FileWriter_scalar_deleting_destructor(void** apThis, unsigned int auiFlags)
{
	*apThis = DAT_142f1a740;
	if (auiFlags & 1)
		FreeDefaultAlignedAllocation(apThis);
	return apThis;
}
}   // namespace f4m_142421490

// @f4 0x1424214b0
// Scaleform::Render::ImageFileWriter::`scalar deleting destructor'
namespace f4m_1424214c0 {
extern void* DAT_142f1a740[];
void FreeDefaultAlignedAllocation(void* apMemory);

void** Render_ImageFileWriter_scalar_deleting_destructor(void** apThis, unsigned int auiFlags)
{
	*apThis = DAT_142f1a740;
	if (auiFlags & 1)
		FreeDefaultAlignedAllocation(apThis);
	return apThis;
}
}   // namespace f4m_1424214c0

// @f4 0x1424214e0
// Scaleform::Render::PNG::Input::`scalar deleting destructor'
namespace f4m_1424214f0 {
extern "C" void* DAT_142f1a988;
extern "C" void* Scaleform_Memory_pGlobalHeap;

extern "C" void* PNG_Input_scalar_deleting_destructor(void* self, uint32_t flags)
{
    *reinterpret_cast<void**>(self) = &DAT_142f1a988;
    if (flags & 1) {
        void* mgr = Scaleform_Memory_pGlobalHeap;
        void** vtable = *reinterpret_cast<void***>(mgr);
        reinterpret_cast<void(*)(void*, void*)>(vtable[0xC])(mgr, self);
    }
    return self;
}
}   // namespace f4m_1424214f0

// @f4 0x142421520
// Scaleform::Render::PNG::LibPNGInput::`scalar deleting destructor'
namespace f4m_142421530 {
struct Object;
class Type_146577eb0;

struct Member8_Object
{
	char data[0x8];
};

struct Member10_Object
{
	char data[0x188];
};

struct Object
{
	char* p0;
	Member8_Object k8;
	Member10_Object k10;
	unsigned __int64 u198;
	unsigned char u1a0;
};

class Type_146577eb0
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12(Object*);
};

extern char DAT_142f1aa90[];
extern char DAT_142f1a988[];
extern Type_146577eb0* Scaleform_Memory_pGlobalHeap;
void png_destroy_read_struct(void*, void*, unsigned int);
void Scaleform_RefCountImpl_Release(unsigned __int64);

Object* PNG_LibPNGInput_scalar_deleting_destructor(Object* apThis, unsigned int auiArg1)
{
	apThis->p0 = DAT_142f1aa90;
	if (apThis->u1a0)
	{
	png_destroy_read_struct(&apThis->k8, &apThis->k10, 0);
	}
	unsigned __int64 v0 = apThis->u198;
	if (v0)
	{
	Scaleform_RefCountImpl_Release(v0);
	}
	apThis->p0 = DAT_142f1a988;
	if (((unsigned char)((unsigned int)auiArg1) & 1))
	{
	Scaleform_Memory_pGlobalHeap->V12(apThis);
	}
	return apThis;
}
}   // namespace f4m_142421530

// @f4 0x1424215a0
// Scaleform::Render::PNG::MemoryBufferImage::`scalar deleting destructor'
namespace f4m_1424215b0 {
extern "C" void Render_Image_dtor(void* self);
extern "C" void* Scaleform_Memory_pGlobalHeap;

struct RefCounted_1424215b0 {
    uint8_t unk00[8];
    volatile long refCount;
};

struct Cls_1424215b0 {
    uint8_t unk00[0x38];
    void* unk38;
    uint8_t unk40[0x10];
    void* unk50;
};

extern "C" Cls_1424215b0* PNG_MemoryBufferImage_scalar_deleting_destructor(Cls_1424215b0* self, uint32_t flags)
{
    RefCounted_1424215b0* rdx = reinterpret_cast<RefCounted_1424215b0*>(
        reinterpret_cast<uintptr_t>(self->unk50) & 0xFFFFFFFFFFFFFFFCULL);
    if (_InterlockedDecrement(&rdx->refCount) == 0) {
        void* rcx = Scaleform_Memory_pGlobalHeap;
        void** vtbl = *reinterpret_cast<void***>(rcx);
        reinterpret_cast<void(*)(void*, void*)>(vtbl[0xc])(rcx, rdx);
    }
    {
        void* rcx = Scaleform_Memory_pGlobalHeap;
        void* rdx2 = self->unk38;
        void** vtbl = *reinterpret_cast<void***>(rcx);
        reinterpret_cast<void(*)(void*, void*)>(vtbl[0xc])(rcx, rdx2);
    }
    Render_Image_dtor(self);
    if (flags & 1) {
        void* rcx = Scaleform_Memory_pGlobalHeap;
        void** vtbl = *reinterpret_cast<void***>(rcx);
        reinterpret_cast<void(*)(void*, void*)>(vtbl[0xc])(rcx, self);
    }
    return self;
}
}   // namespace f4m_1424215b0

// @f4 0x142421610
// Scaleform::Render::PNG::PNGFileImageSource::`scalar deleting destructor'
namespace f4m_142421620 {
// src: reasoned name unknown; kept as the placeholder.
// Scalar deleting destructor shape: resets the vtable, destroys the owned
// object at +0x40, runs the base teardown and optionally returns the memory
// to the allocator singleton.

struct Owned142421620 {
    virtual void Destroy(uint32_t flags);
};

struct Allocator142421620 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void Free(void* p);
};

struct Obj142421620 {
    void* vtable;
    uint8_t unk08[0x40 - 0x08];
    Owned142421620* owned;

    Obj142421620* PNG_PNGFileImageSource_scalar_deleting_destructor(uint32_t flags);
};

extern void* DAT_142f1ab90;
extern Allocator142421620* Scaleform_Memory_pGlobalHeap;
void Render_FileImageSource_dtor(Obj142421620* self);

Obj142421620* Obj142421620::PNG_PNGFileImageSource_scalar_deleting_destructor(uint32_t flags)
{
    vtable = &DAT_142f1ab90;
    if (owned) {
        owned->Destroy(1);
    }
    Render_FileImageSource_dtor(this);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(this);
    }
    return this;
}
}   // namespace f4m_142421620

// @f4 0x142421790
// Scaleform::Render::PNG::FileReader::CreateInput   png_imagereader.cpp:517
namespace f4m_1424217a0 {
struct ArgType {
    virtual void vf00();
    virtual void vf01();
    virtual bool vf02();   // vtable[2] at offset 0x10
};

struct Allocator {
    virtual void* vf00();
    virtual void* vf01();
    virtual void* vf02();
    virtual void* vf03();
    virtual void* vf04();
    virtual void* vf05();
    virtual void* vf06();
    virtual void* vf07();
    virtual void* vf08();
    virtual void* vf09();
    virtual void* Allocate(size_t count, int flags);   // vtable[10] at offset 0x50
};
extern Allocator* Scaleform_Memory_pGlobalHeap;

struct ResultVft {
    virtual void vf00(int);   // vtable[0]
};

void* PNG_LibPNGInput_ctor(void* ptr, void* arg2);

struct SomeClass {
    void* PNG_FileReader_CreateInput(ArgType* arg2);
};

void* SomeClass::PNG_FileReader_CreateInput(ArgType* arg2) {
    if (!arg2) return nullptr;
    if (!arg2->vf02()) return nullptr;
    void* ptr = Scaleform_Memory_pGlobalHeap->Allocate(0x1a8, 0);
    if (!ptr) return nullptr;
    void* result = PNG_LibPNGInput_ctor(ptr, arg2);
    if (!result) return nullptr;
    if (*(uint8_t*)((char*)result + 0x1a0) != 0) return result;
    ((ResultVft*)result)->vf00(1);
    return nullptr;
}
}   // namespace f4m_1424217a0

// @f4 0x142421ea0
// Scaleform::Render::PNG::PNGFileImageSource::Decode   png_imagereader.cpp:461
namespace f4m_142421eb0 {
struct Object;
class Type1_40;

struct Object
{
	char pad00[0x10];
	unsigned int u10;
	char pad14[0x2c];
	Type1_40* p40;
};

class Type1_40
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual unsigned char V3(unsigned int, unsigned __int64, unsigned __int64, unsigned __int64);
};



unsigned char PNG_PNGFileImageSource_Decode(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3)
{
	Type1_40* v0 = apThis->p40;
	if (v0)
	{
	unsigned char r0 = v0->V3(apThis->u10, auiArg1, auiArg2, auiArg3);
	return (unsigned char)r0;
	}
	return 0;
}
}   // namespace f4m_142421eb0

// @f4 0x142421ee0
// Scaleform::Render::PNG::GFxPngReadInfo   png_imagereader.cpp:80
namespace f4m_142421ef0 {
// Scaleform PNG image reader (Scaleform/Render/ImageFiles/PNG_ImageReader.cpp): reads the PNG header through libpng,
// sets up the transforms that turn every image into 8-bit RGB(A), applies the file gamma against a 2.2 screen gamma
// and records the final size, format and row pitch. Returns 0 when libpng reports an error. Real name unknown.

struct png_struct_def;
struct png_info_def;

// The CRT longjmp, through its import thunk (the address libpng is handed).
void longjmp_f(jmp_buf env, int value);

// libpng (statically linked into Scaleform): the functions this reader calls.
jmp_buf* png_set_longjmp_fn_f(png_struct_def* png_ptr, void (*longjmp_fn)(jmp_buf, int), size_t jmp_buf_size); // png_set_longjmp_fn
void png_set_sig_bytes_f(png_struct_def* png_ptr, int num_bytes);                     // png_set_sig_bytes
void png_read_info_f(png_struct_def* png_ptr, png_info_def* info_ptr);           // png_read_info
unsigned int png_get_IHDR_f(png_struct_def* png_ptr, png_info_def* info_ptr, unsigned int* width,
                           unsigned int* height, int* bit_depth, int* color_type, int* interlace_method,
                           int* compression_method, int* filter_method);       // png_get_IHDR
void png_set_strip_16_f(png_struct_def* png_ptr);                                   // png_set_strip_16
void png_set_palette_to_rgb_f(png_struct_def* png_ptr);                                   // png_set_palette_to_rgb
void png_set_expand_gray_1_2_4_to_8_f(png_struct_def* png_ptr);                                   // png_set_expand_gray_1_2_4_to_8
unsigned int png_get_valid_f(png_struct_def* png_ptr, png_info_def* info_ptr, unsigned int flag); // png_get_valid
void png_set_tRNS_to_alpha_f(png_struct_def* png_ptr);                                   // png_set_tRNS_to_alpha
void png_set_gray_to_rgb_f(png_struct_def* png_ptr);                                   // png_set_gray_to_rgb
unsigned int png_get_gAMA_f(png_struct_def* png_ptr, png_info_def* info_ptr, double* file_gamma); // png_get_gAMA
void png_set_gamma_f(png_struct_def* png_ptr, double screen_gamma, double file_gamma);   // png_set_gamma
void png_read_update_info_f(png_struct_def* png_ptr, png_info_def* info_ptr);           // png_read_update_info
size_t png_get_rowbytes_f(png_struct_def* png_ptr, png_info_def* info_ptr);         // png_get_rowbytes

// The reader's libpng state.
struct PNGReadContext142421ef0 {
    int Render_PNG_GFxPngReadInfo();

    png_struct_def* pPng;       // 00
    png_info_def* pInfo;        // 08
    unsigned int Width;         // 10
    unsigned int Height;        // 14
    int BitDepth;               // 18
    int ColorType;              // 1c
    int InterlaceType;          // 20
    unsigned int RowBytes;      // 24
};

int PNGReadContext142421ef0::Render_PNG_GFxPngReadInfo()
{
    if (setjmp(*png_set_longjmp_fn_f(pPng, longjmp_f, sizeof(jmp_buf))))
        return 0;

    png_set_sig_bytes_f(pPng, 8);
    png_read_info_f(pPng, pInfo);
    png_get_IHDR_f(pPng, pInfo, &Width, &Height, &BitDepth, &ColorType, &InterlaceType, 0, 0);

    if (BitDepth == 16)
        png_set_strip_16_f(pPng);
    if (ColorType == 3)
        png_set_palette_to_rgb_f(pPng);
    if (BitDepth < 8)
        png_set_expand_gray_1_2_4_to_8_f(pPng);
    if (png_get_valid_f(pPng, pInfo, 0x10))
        png_set_tRNS_to_alpha_f(pPng);
    if (ColorType == 0 || ColorType == 4)
        png_set_gray_to_rgb_f(pPng);

    double fileGamma;
    if (png_get_gAMA_f(pPng, pInfo, &fileGamma))
        png_set_gamma_f(pPng, 2.2, fileGamma);

    png_read_update_info_f(pPng, pInfo);
    png_get_IHDR_f(pPng, pInfo, &Width, &Height, &BitDepth, &ColorType, &InterlaceType, 0, 0);
    RowBytes = (unsigned int)png_get_rowbytes_f(pPng, pInfo);
    return 1;
}
}   // namespace f4m_142421ef0

// @f4 0x142422070
// Scaleform::Render::PNG::FileReader::GetFormat   png_imagefile.h:46
namespace f4m_142422080 {
// Returns the fixed value 0x4; what the value means is not known yet.
int PNG_FileReader_GetFormat()
{
    return 0x4;
}
}   // namespace f4m_142422080

// @f4 0x142422080
// Scaleform::Render::PNG::FileWriter::GetFormat   png_imagefile.h:59
namespace f4m_142422090 {
// Returns the fixed value 0x4; what the value means is not known yet.
int PNG_FileWriter_GetFormat()
{
    return 0x4;
}
}   // namespace f4m_142422090

// @f4 0x142422090
// Scaleform::Render::PNG::PNGFileImageSource::GetMipmapCount   png_imagereader.cpp:454
namespace f4m_1424220a0 {
// Returns the fixed value 0x1; what the value means is not known yet.
int PNG_PNGFileImageSource_GetMipmapCount()
{
    return 0x1;
}
}   // namespace f4m_1424220a0

// @f4 0x1424220a0
// Scaleform::Render::FileHeaderReaderImpl::GetPtr   render_imagefileutil.h:128
namespace f4m_1424220b0 {
struct Object_1424220b0
{
    uint64_t value; // 0x00
};

// Returns the 64-bit field at offset 0x0.
uint64_t Render_FileHeaderReaderImpl_GetPtr(const Object_1424220b0* object)
{
    return object->value;
}
}   // namespace f4m_1424220b0

// @f4 0x1424220b0
// Scaleform::Render::PNG::LibPNGInput::GetSize   png_imagereader.cpp:245
namespace f4m_1424220c0 {
// src: REASONED copies the observed fields in order.
uint32_t* CopyDword18To0And1CTo4(const uint32_t* src, uint32_t* dest) {
    dest[0] = src[6];
    dest[1] = src[7];
    return dest;
}
}   // namespace f4m_1424220c0

// @f4 0x1424220c0
// Scaleform::Render::PNG::LibPNGInput::IsValid   png_imagereader.cpp:205
namespace f4m_1424220d0 {
// src: REASONED reads an unsigned field at a fixed offset.
uint8_t ReadByteAt1A0(const uint8_t* fields) {
    return fields[416];
}
}   // namespace f4m_1424220d0

// @f4 0x1424220d0
// Scaleform::Render::ImageFileWriter::IsWriter   render_imagefile.h:113
namespace f4m_1424220e0 {
// Always true (a trivial override).
bool Render_ImageFileWriter_IsWriter()
{
    return true;
}
}   // namespace f4m_1424220e0

// @f4 0x142422150
// Scaleform::Render::PNG::LibPNGInput::ReadData   png_imagereader.cpp:170
namespace f4m_142422160 {
// PNG_LibPNGInput_ReadData: 23 bytes.

// The callee operates on a stored object at offset +8 of the receiver.
extern "C" void png_read_image(void* object);

struct OwnerHolder {
    void* reserved; // +0x00
    void* object;   // +0x08
};

// src: reasoned name — passes the held object to png_read_image and reports success.
int PNG_LibPNGInput_ReadData(OwnerHolder* self)
{
    png_read_image(self->object);
    return true;
}
}   // namespace f4m_142422160

// @f4 0x142422220
// Scaleform::Render::PNG::FileReader::ReadImageSource   png_imagereader.cpp:502
namespace f4m_142422230 {
struct VObject {
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual __int64 Unk_0A(int, int);
};
typedef unsigned char (*Callback)(__int64);
typedef void (*Callback2)(__int64);

extern unsigned char DAT_142f1ab90[];
extern __int64 Scaleform_Memory_pGlobalHeap;
unsigned char PNG_PNGFileImageSource_ReadHeader(__int64);
void Render_FileImageSource_ctor(__int64, __int64, int, int);

__int64 PNG_FileReader_ReadImageSource(__int64 unused, __int64 obj, __int64 obj2)
{
    __int64 ptr;
    __int64 result;
    __int64 value;
    if (obj != 0) {
        if (((Callback)*(__int64*)((char*)*(__int64*)obj + 0x10))(obj) != 0) {
            ptr = ((VObject*)Scaleform_Memory_pGlobalHeap)->Unk_0A((int)(unsigned int)(0 + 72), 0);
            result = ptr;
            if (ptr != 0) {
                Render_FileImageSource_ctor(ptr, obj, (unsigned int)*(int*)((char*)obj2 + 0x20), 0);
                value = result;
                *(int*)((char*)result + 0x38) = 0;
                *(__int64*)((char*)result + 0x40) = 0;
                *(__int64*)result = (__int64)DAT_142f1ab90;
                if (PNG_PNGFileImageSource_ReadHeader(value) != 0) goto done;
                ((Callback2)*(__int64*)((char*)*(__int64*)result + 0x10))(result);
            }
            result = 0;
            done:
            return result;
        }
    }
    return 0;
}
}   // namespace f4m_142422230

// @f4 0x1424222d0
// Scaleform::Render::PNG::LibPNGInput::ReadScanline   png_imagereader.cpp:176
namespace f4m_1424222e0 {
struct Object;

struct Object
{
	char pad00[0x8];
	unsigned __int64 u8;
};

void png_read_row(unsigned __int64, unsigned __int64, unsigned int);

unsigned int PNG_LibPNGInput_ReadScanline(Object* apThis, unsigned __int64 auiArg1)
{
	png_read_row(apThis->u8, auiArg1, 0);
	return 1;
}
}   // namespace f4m_1424222e0

// @f4 0x1424222f0
// Scaleform::Render::PNG::LibPNGInput::StartImage   png_imagereader.cpp:208
namespace f4m_142422300 {
struct LibPNGInput;
struct Object2;

struct LibPNGInput
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    void* m10; // +0x10
    uint8_t pad18[0x180];
    Object2* m198; // +0x198
    unsigned char m1a0; // +0x1a0
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void* vf11(int);
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void* vf16();
};

int Render_PNG_GFxPngReadInfo(void*);
void Render_PNG_png_error_handler();
void Render_PNG_png_read_data();
void* png_create_info_struct(void*);
void* png_create_read_struct(const char*, void*, void (*)(), int);
void* png_destroy_read_struct(void*, void*, int);
void* png_set_read_fn(void*, void*, void (*)());

bool PNG_LibPNGInput_StartImage(LibPNGInput* apThis)
{
    if (apThis->m1a0 != 0)
    {
        return true;
    }
    apThis->m198->vf16();
    apThis->m198->vf11(8);
    void* result3 = png_create_read_struct("1.5.13", &apThis->m8, Render_PNG_png_error_handler, 0);
    apThis->m8 = result3;
    if (result3 == 0)
    {
        return 0;
    }
    void* result4 = png_create_info_struct(result3);
    apThis->m10 = result4;
    if (result4 == 0)
    {
        png_destroy_read_struct(&apThis->m8, 0, 0);
        return false;
    }
    png_set_read_fn(apThis->m8, apThis->m198, Render_PNG_png_read_data);
    int result7 = Render_PNG_GFxPngReadInfo(&apThis->m8);
    if (result7 == 0)
    {
        png_destroy_read_struct(&apThis->m8, &apThis->m10, 0);
        return false;
    }
    apThis->m1a0 = 1;
    return true;
}
}   // namespace f4m_142422300

// @f4 0x142422690
// Scaleform::Render::PNG::png_error_handler   png_imagereader.cpp:54
namespace f4m_1424226a0 {
struct ErrorReport_1424226a0
{
    uint8_t unk00[0x28];              
    char message[0x64];               
};

void strcpy_s(char* dest, size_t size, const char* src);
void strncpy_s(char* dest, size_t size, const char* src, size_t count);
ErrorReport_1424226a0* png_get_error_ptr();
void png_longjmp(void* context, int code);

void Render_PNG_png_error_handler(void* context, const char* msg)
{
    size_t length = strlen(msg);

    ErrorReport_1424226a0* report = png_get_error_ptr();

    if (length < 100)
        strcpy_s(report->message, 100, msg);
    else {
        strncpy_s(report->message, 100, msg, 99);
        report->message[99] = 0;
    }

    png_longjmp(context, 1);
    __debugbreak();
    __assume(0);
}
}   // namespace f4m_1424226a0

// @f4 0x142422700
// Scaleform::Render::PNG::png_read_data   png_imagereader.cpp:69
namespace f4m_142422710 {
class DataStream {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual int32_t Read(void* buffer, uint32_t size);
};

struct StreamReader;
DataStream* png_get_io_ptr(StreamReader* reader);
__declspec(noreturn) void png_error(StreamReader* reader, const char* message);

// Reads exactly size bytes or fails.
void Render_PNG_png_read_data(StreamReader* reader, void* buffer, size_t size) {
    int32_t read = png_get_io_ptr(reader)->Read(buffer, static_cast<uint32_t>(size));
    if (read < 0 || static_cast<size_t>(read) != size) {
        png_error(reader, "Read Error.");
    }
}
}   // namespace f4m_142422710

// @f4 0x142422760
// Scaleform::Render::PNG::png_write_data   png_imagereader.cpp:533
namespace f4m_142422770 {
// src: PC_PDB_2019 0x142422770

extern const char DAT_142f1ac00[];
void* png_get_io_ptr(void* self);
__declspec(noreturn) void png_error(void* self, const char* message);

// Scaleform::Render::PNG::png_write_data
void Render_PNG_png_write_data(void* self, const void* data, size_t length)
{
    void* stream = png_get_io_ptr(self);
    void** vtbl = *(void***)stream;
    int written = ((int (*)(void*, const void*, int))vtbl[9])(stream, data, (int)length);
    if (written < 0 || (size_t)(long long)written != length) {
        png_error(self, DAT_142f1ac00);
    }
}
}   // namespace f4m_142422770

// @f4 0x142b37e10
// `dynamic initializer for 'Scaleform::Render::PNG::FileReader::Instance''   png_imagereader.cpp:527
namespace f4m_142b37e20 {
void destroy_Instance();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_Instance()
{
    atexit_f(destroy_Instance);
}
}   // namespace f4m_142b37e20

// @f4 0x142b37e20
// `dynamic initializer for 'Scaleform::Render::PNG::FileWriter::Instance''   png_imagereader.cpp:635
namespace f4m_142b37e30 {
void destroy_Instance_2();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_Instance_2()
{
    atexit_f(destroy_Instance_2);
}
}   // namespace f4m_142b37e30

// @f4 0x142c01ba0
// `dynamic atexit destructor for 'Scaleform::Render::PNG::FileReader::Instance''
namespace f4m_142c01bb0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142f1a740;
extern void* PNG_FileReader_Instance;

void destroy_Instance()
{
    PNG_FileReader_Instance = &DAT_142f1a740;
}
}   // namespace f4m_142c01bb0

// @f4 0x142c01bb0
// `dynamic atexit destructor for 'Scaleform::Render::PNG::FileWriter::Instance''
namespace f4m_142c01bc0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142f1a740;
extern void* PNG_FileWriter_Instance;

void destroy_Instance_2()
{
    PNG_FileWriter_Instance = &DAT_142f1a740;
}
}   // namespace f4m_142c01bc0
