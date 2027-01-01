#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSFixedString.h"
#include <atomic>
#include <new>
#include "Setting.h"
#include <string.h>

// @f4 0x142114310
// BSScaleformExternalTexture::BSScaleformExternalTexture   bsscaleformexternaltexture.cpp:17
namespace f4m_142114320 {
void BSFixedString_ctor(void*);

void* BSScaleformExternalTexture_ctor(void* apArg1)
{
    *(uintptr_t*)((uint8_t*)apArg1 + 0) = 0;
    *(int*)((uint8_t*)apArg1 + 8) = 0;
    BSFixedString_ctor((uint8_t*)apArg1 + 0x10);
    return apArg1;
}
}   // namespace f4m_142114320

// @f4 0x142114340
// BSScaleformExternalTexture::~BSScaleformExternalTexture   bsscaleformexternaltexture.cpp:22
namespace f4m_142114350 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    Object3* m0; // +0x0
    uint8_t pad8[0x8];
    unsigned char m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x28];
    void* m28; // +0x28
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};


extern Object2* DAT_1458de410;
void* BSFixedString_dtor(void*);
void* BSFixedString_op_shift_left(void*, int);
int BSFixedString_QLength(void*);
void* BSScaleformImageLoader_RemoveTexture(void*, Object*);

void BSScaleformExternalTexture_dtor(Object* apArg1)
{
    int result;
    void* result2;
    Object3* value3;
    void* result3;
    void* result4;
    void* result5;
    Object3* value7;
    void* result6;
    if (apArg1->m0 == 0)
    {
        result = BSFixedString_QLength(&apArg1->m10);
        if (result == 0)
        {
            goto L_38;
        }
    }
    result2 = BSScaleformImageLoader_RemoveTexture(DAT_1458de410->m28, apArg1);
    L_38: ;
    if (apArg1->m0 != 0)
    {
        value3 = apArg1->m0;
        apArg1->m0 = 0;
        long count0 = _InterlockedDecrement((long*)&value3->m8);
        if (count0 == 0)
        {
            result3 = value3->vf1();
        }
    }
    result4 = BSFixedString_op_shift_left(&apArg1->m10, 0);
    result5 = BSFixedString_dtor(&apArg1->m10);
    if (apArg1->m0 != 0)
    {
        value7 = apArg1->m0;
        if (_InterlockedDecrement((long*)&apArg1->m0->m8) == 0)
        {
            result6 = value7->vf1();
        }
    }
}
}   // namespace f4m_142114350

// @f4 0x1421143e0
// BSScaleformExternalTexture::ReleaseTexture   bsscaleformexternaltexture.cpp:31
namespace f4m_1421143f0 {
extern "C" int BSFixedString_QLength(void* self);
extern "C" void BSScaleformImageLoader_RemoveTexture(void* globalData, void* self);
extern "C" void BSFixedString_op_shift_left(void* self, const char* str);
extern "C" void* DAT_1458de410;

struct RefObj_1421143f0 {
    void** vtable;
    volatile long refCount;
};

struct Cls_1421143f0 {
    RefObj_1421143f0* ptr;
    uint8_t unk08[8];
    uint8_t bsfixedstring[0x10];
};

extern "C" void BSScaleformExternalTexture_ReleaseTexture(Cls_1421143f0* self)
{
    if (self->ptr == nullptr) {
        if (BSFixedString_QLength(&self->bsfixedstring) == 0) {
            goto cleanup;
        }
    }
    {
        void* global = DAT_1458de410;
        BSScaleformImageLoader_RemoveTexture(*reinterpret_cast<void**>(static_cast<uint8_t*>(global) + 0x28), self);
    }
cleanup:
    {
        RefObj_1421143f0* obj = self->ptr;
        if (obj != nullptr) {
            self->ptr = nullptr;
            if (_InterlockedDecrement(&obj->refCount) == 0) {
                typedef void (*DtorFn)(RefObj_1421143f0*);
                DtorFn dtor = reinterpret_cast<DtorFn>(obj->vtable[1]);
                dtor(obj);
            }
        }
    }
    BSFixedString_op_shift_left(&self->bsfixedstring, nullptr);
}
}   // namespace f4m_1421143f0

// @f4 0x142114440
// BSScaleformExternalTexture::SetTexture   bsscaleformexternaltexture.cpp:46
namespace f4m_142114450 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    Object3* m0; // +0x0
    uint8_t pad8[0x8];
    unsigned char m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x28];
    void* m28; // +0x28
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};

struct Object4
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};


extern Object2* DAT_1458de410;
void* BSFixedString_op_shift_left(void*, int);
int BSFixedString_QLength(void*);
bool BSScaleformImageLoader_AddTexture(void*, Object*);
void* BSScaleformImageLoader_RemoveTexture(void*, Object*);

bool BSScaleformExternalTexture_SetTexture(Object* apArg1, Object4* apArg2)
{
    int result;
    void* __restrict result2;
    Object3* value3;
    long result3;
    void* result4;
    void* result5;
    void* value7;
    Object3* value8;
    void* result6;
    if ((void*)apArg1->m0 != (void*)apArg2)
    {
        if (apArg1->m0 == 0)
        {
            result = BSFixedString_QLength(&apArg1->m10);
            if (0 == result)
            {
                goto L_46;
            }
        }
        result2 = BSScaleformImageLoader_RemoveTexture(DAT_1458de410->m28, apArg1);
        L_46: ;
        if (apArg1->m0 != 0)
        {
            value3 = apArg1->m0;
            apArg1->m0 = 0;
            result3 = _InterlockedExchangeAdd((long*)&value3->m8, -1);
            if ((result3 - 1) == 0)
            {
                result4 = value3->vf1();
            }
        }
        result5 = BSFixedString_op_shift_left(&apArg1->m10, 0);
        if ((void*)apArg1->m0 != (void*)apArg2)
        {
            value8 = apArg1->m0;
            if (0 != apArg2)
            {
                value7 = apArg1->m0;
                _InterlockedIncrement((long*)&apArg2->m8);
                value8 = (Object3*)value7;
            }
            (&apArg1->m0)[0] = (Object3*)apArg2;
            if (0 != value8)
            {
                long count0;
                count0 = _InterlockedDecrement((long*)&value8->m8);
                if (count0 == 0)
                {
                    result6 = value8->vf1();
                }
            }
        }
        if (apArg1->m0 != 0)
        {
            auto t1 = DAT_1458de410->m28;
            return BSScaleformImageLoader_AddTexture(t1, apArg1);
        }
    }
    return false;
}
}   // namespace f4m_142114450

// @f4 0x142114520
// BSScaleformExternalTexture::SetTextureRenderTarget   bsscaleformexternaltexture.cpp:65
namespace f4m_142114530 {
uint64_t BSFixedString_op_assign(uint64_t);
uint64_t BSScaleformImageLoader_AddTexture(uint64_t, uint64_t);

extern uint64_t DAT_1458de410;

uint64_t BSScaleformExternalTexture_SetTextureRenderTarget(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    *reinterpret_cast<uint32_t*>(arg1 + 0x8) = static_cast<uint32_t>(arg3);
    BSFixedString_op_assign((arg1 + 16));
    const uint64_t value3 = DAT_1458de410;
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value3 + 0x28);
    return BSScaleformImageLoader_AddTexture(value4, arg1);
}
}   // namespace f4m_142114530

// @f4 0x142114560
// BSScaleformExternalTexture::QGamebryoTexture   bsscaleformexternaltexture.cpp:77
namespace f4m_142114570 {
struct Object_142114570
{
    uint64_t value; // 0x00
};

// Returns the 64-bit field at offset 0x0.
uint64_t BSScaleformExternalTexture_QGamebryoTexture(const Object_142114570* object)
{
    return object->value;
}
}   // namespace f4m_142114570

// @f4 0x142114570
// BSScaleformExternalTexture::LoadPNG   bsscaleformexternaltexture.cpp:86
namespace f4m_142114580 {
struct NiTexture;

struct NiTextureVtbl
{
    void* unk00;
    void (*Release)(NiTexture* texture);
};

struct NiTexture
{
    NiTextureVtbl* vtbl;
    long refCount;
};

class BSScaleformExternalTexture
{
public:
    bool LoadPNG(BSFixedString const& arTexturePath);

    NiTexture* spGamebryoTexture;
    uint32_t uiRenderTarget;
    BSFixedString TexturePath;
};

class BSScaleformImageLoader
{
public:
    void RemoveTexture(BSScaleformExternalTexture& texture);
    bool AddTexture(BSScaleformExternalTexture& texture);
};

struct BSScaleformImageLoaderHolder
{
    uint8_t pad00[0x28];
    BSScaleformImageLoader* loader;
};

extern BSScaleformImageLoaderHolder* DAT_1458de410;

uint32_t BSFixedString_QLength(const BSFixedString* str);
BSFixedString& BSFixedString_op_shift_left(BSFixedString* str, const char* text);
BSFixedString& BSFixedString_op_assign(BSFixedString* str, const BSFixedString& other);

// src: PC_PDB_2019 0x142114580
bool BSScaleformExternalTexture::LoadPNG(BSFixedString const& arTexturePath)
{
    if (spGamebryoTexture != nullptr || BSFixedString_QLength(&TexturePath) != 0)
        DAT_1458de410->loader->RemoveTexture(*this);

    NiTexture* texture = spGamebryoTexture;
    if (texture != nullptr)
    {
        spGamebryoTexture = nullptr;
        long count0 = _InterlockedDecrement(&texture->refCount);
        if (count0 == 0)
            texture->vtbl->Release(texture);
    }

    BSFixedString_op_shift_left(&TexturePath, nullptr);
    BSFixedString_op_assign(&TexturePath, arTexturePath);

    BSScaleformImageLoaderHolder* holder = DAT_1458de410;
    BSScaleformImageLoader* loader = holder->loader;
    return loader->AddTexture(*this);
}
}   // namespace f4m_142114580

// @f4 0x142114610
// BSScaleformExternalTexture::GetTextureName   bsscaleformexternaltexture.cpp:95
namespace f4m_142114620 {
extern "C" {
    extern void BSFixedString_QString(void* rcx);
}

extern "C" void BSScaleformExternalTexture_GetTextureName(void* rcx)
{
    void* vtable = *(void**)rcx;

    if (vtable != nullptr)
    {
        void* adjusted_ptr = (uint8_t*)vtable + 0x10;
        BSFixedString_QString(adjusted_ptr);
    }
    else
    {
        void* fallback_ptr = (uint8_t*)rcx + 0x10;
        BSFixedString_QString(fallback_ptr);
    }
}
}   // namespace f4m_142114620

// @f4 0x142114630
// BSScaleformManager::QImageLoader   bsscaleformmanager.h:77
namespace f4m_142114640 {
// mov rax, qword ptr [rcx + 0x28]. // src: reasoned name

void* BSScaleformManager_QImageLoader(void* self, void* a2)
{
    return *(void**)((char*)self + 0x28);
}
}   // namespace f4m_142114640
