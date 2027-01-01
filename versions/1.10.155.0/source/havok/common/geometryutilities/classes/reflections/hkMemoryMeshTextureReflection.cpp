#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x141df0680
// finishLoadedObjecthkMemoryMeshTexture   hkmemorymeshtexturereflection.cpp:78
namespace f4m_141df0690 {
// Same code as 0x141df8ec0 (matched). Original name unknown.

uint64_t hkStringPtr_ctor(uint64_t);

extern unsigned char DAT_142e73a88[];

void finishLoadedObjecthkMemoryMeshTexture_f(uint64_t arg1)
{
    if (!(arg1 == 0)) {
        *reinterpret_cast<uint64_t*>((arg1 + 16) - 0x10) = reinterpret_cast<uintptr_t>(DAT_142e73a88);
        hkStringPtr_ctor((arg1 + 16));
    }
}
}   // namespace f4m_141df0690

// @f4 0x141df06b0
// cleanupLoadedObjecthkMemoryMeshTexture   hkmemorymeshtexturereflection.cpp:84
namespace f4m_141df06c0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkMemoryMeshTexture_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141df06c0

// @f4 0x141df06c0
// getVtablehkMemoryMeshTexture   hkmemorymeshtexturereflection.cpp:88
namespace f4m_141df06d0 {
class hkFinishLoadedObjectFlag
{
public:
    int m_flag;
};

struct Target
{
    void* m_vtable;
    __int64 m_pad0;
    unsigned __int64 m_base[3];
};

extern "C" char DAT_142e73a88;
extern "C" void hkStringPtr_ctor(void*, hkFinishLoadedObjectFlag);

// src: PC_PDB_2019 0x141df06d0
void* getVtablehkMemoryMeshTexture()
{
    hkFinishLoadedObjectFlag flag = { 0 };
    Target u;
    u.m_vtable = &DAT_142e73a88;
    hkStringPtr_ctor(u.m_base, flag);
    return u.m_vtable;
}
}   // namespace f4m_141df06d0

// @f4 0x141df0760
// hkMemoryMeshTexture::~hkMemoryMeshTexture
namespace f4m_141df0770 {
class Allocator;

class Allocator_141df0770 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Allocator hkContainerHeapAllocator_s_alloc;
extern const void* const DAT_142c4a7c0[];
extern void hkStringPtr_dtor(void* subObject);

struct SubObject_141df0770 {
    uint64_t unk00;                     
};

struct BufferEntry_141df0770 {
    const void* const* vtable;          
    uint64_t unk08;                     
    SubObject_141df0770 subObject;      
    void* data;                         
    uint32_t unk20;                     
    int32_t count;                      
};

void hkMemoryMeshTexture_dtor(BufferEntry_141df0770* object)
{
    int32_t count = object->count;
    object->unk20 = 0;
    if (count >= 0)
    {
        uint32_t size = static_cast<uint32_t>(count) & 0x3fffffffu;
        Allocator_141df0770* allocator = reinterpret_cast<Allocator_141df0770*>(&hkContainerHeapAllocator_s_alloc);
        allocator->unk20(object->data, size);
    }
    object->data = 0;
    object->count = static_cast<int32_t>(0x80000000u);
    hkStringPtr_dtor(&object->subObject);
    object->vtable = DAT_142c4a7c0;
}
}   // namespace f4m_141df0770

// @f4 0x141df07e0
// hkMemoryMeshTexture::operator delete   hkmemorymeshtexture.h:48
namespace f4m_141df07f0 {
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

void hkMemoryMeshTexture_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141df07f0

// @f4 0x141df0830
// hkMeshTexture::operator delete   hkmeshtexture.h:24
namespace f4m_141df0840 {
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

void hkMeshTexture_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141df0840

// @f4 0x141df0930
// hkMeshTexture::`scalar deleting destructor'
namespace f4m_141df0940 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* DAT_142c4a7c0;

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

hkObj* target_141df0940(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141df0940

// @f4 0x141df0990
// hkMemoryMeshTexture::isReadOnly   hkmemorymeshtexture.h:89
namespace f4m_141df09a0 {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool hkMemoryMeshTexture_isReadOnly()
{
    return false;
}
}   // namespace f4m_141df09a0

// @f4 0x142b06110
// `dynamic initializer for 'hkMemoryMeshTexture::Members''   hkmemorymeshtexturereflection.cpp:47
namespace f4m_142b06120 {
extern void* hkMeshTextureFormatEnum;
extern void* hkMeshTextureFilterModeEnum;
extern void* hkMeshTextureTextureUsageTypeEnum;
extern void* DAT_14385ce30;
extern void* DAT_14385ce80;
extern void* DAT_14385cea8;

void* init_Members()
{
    DAT_14385ce30 = hkMeshTextureFormatEnum;
    DAT_14385ce80 = hkMeshTextureFilterModeEnum;
    DAT_14385cea8 = hkMeshTextureTextureUsageTypeEnum;
    return hkMeshTextureTextureUsageTypeEnum;
}
}   // namespace f4m_142b06120

// @f4 0x142b06140
// `dynamic initializer for 'hkMemoryMeshTextureClass''   hkmemorymeshtexturereflection.cpp:68
namespace f4m_142b06150 {
extern unsigned char hkMemoryMeshTexture_Members[];
extern unsigned char hkMeshTextureClass[];
extern unsigned char hkMemoryMeshTextureClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkMemoryMeshTextureClass()
{
    hkClass_ctor(hkMemoryMeshTextureClass_f, "hkMemoryMeshTexture", hkMeshTextureClass, 48, 0, 0, 0, 0, hkMemoryMeshTexture_Members, 7, 0, 0, 0, 2);
}
}   // namespace f4m_142b06150

// @f4 0x142b061b0
// `dynamic initializer for 'hkMemoryMeshTextureTypeInfo''   hkmemorymeshtexturereflection.cpp:110
namespace f4m_142b061c0 {
void finishLoadedObjecthkMemoryMeshTexture_f(void* object);
void cleanupLoadedObjecthkMemoryMeshTexture_f(void* object);
void* getVtablehkMemoryMeshTexture_f();

struct TypeInfo_142b061c0
{
    const char* name;                     // 0x00
    const char* scopedName;               // 0x08
    void (*finishLoaded)(void* object);   // 0x10
    void (*cleanupLoaded)(void* object);  // 0x18
    void* classInfo;                      // 0x20
    uint64_t size;                        // 0x28
};

extern TypeInfo_142b061c0 hkMemoryMeshTextureTypeInfo_f;

void init_hkMemoryMeshTextureTypeInfo()
{
    void* classInfo = getVtablehkMemoryMeshTexture_f();
    hkMemoryMeshTextureTypeInfo_f.name = "hkMemoryMeshTexture";
    hkMemoryMeshTextureTypeInfo_f.scopedName = "!hkMemoryMeshTexture";
    hkMemoryMeshTextureTypeInfo_f.finishLoaded = finishLoadedObjecthkMemoryMeshTexture_f;
    hkMemoryMeshTextureTypeInfo_f.cleanupLoaded = cleanupLoadedObjecthkMemoryMeshTexture_f;
    hkMemoryMeshTextureTypeInfo_f.classInfo = classInfo;
    hkMemoryMeshTextureTypeInfo_f.size = 0x30;
}
}   // namespace f4m_142b061c0
