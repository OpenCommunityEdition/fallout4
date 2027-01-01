#include "f4_common.h"
#include <intrin.h>
#include <string.h>

// @f4 0x142142030
// Scaleform::Render::Renderer2D::~Renderer2D   renderer2d.cpp:34
namespace f4m_142142040 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    Object2* m10; // +0x10
};

struct Object2
{
    virtual void vf0(int);
};

extern unsigned char DAT_142ebb660[];
void Scaleform_RefCountImplCore_dtor(void*);

void Render_Renderer2D_dtor(Object* apArg1)
{
    apArg1->m0 = DAT_142ebb660;
    if (apArg1->m10 != 0)
    {
        apArg1->m10->vf0(1);
    }
    Scaleform_RefCountImplCore_dtor(apArg1);
}
}   // namespace f4m_142142040

// @f4 0x142142070
// Scaleform::NewOverrideBase<65>::operator new   sf_memory.h:238
namespace f4m_142142080 {
struct Object;

struct Object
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
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14(void*, void*, void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;

void Scaleform_NewOverrideBase_op_new(void* apArg1, void* apArg2)
{
    int tmp;
    tmp = 0x41;
    Scaleform_Memory_pGlobalHeap->vf14(apArg2, apArg1, &tmp);
}
}   // namespace f4m_142142080

// @f4 0x1421420f0
// Scaleform::RefCountBase<Scaleform::Render::Renderer2D,65>::`scalar deleting destructor'
namespace f4m_142142100 {
struct Object;

struct Object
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
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImplCore_dtor(void*, int);

void* Scaleform_RefCountBase_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142142100

// @f4 0x142142130
// Scaleform::RefCountBaseStatImpl<Scaleform::RefCountImpl,65>::`scalar deleting destructor'
namespace f4m_142142140 {
struct Object;

struct Object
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
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImplCore_dtor(void*, int);

void* Scaleform_RefCountBaseStatImpl_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142142140

// @f4 0x142142170
// Scaleform::Render::Renderer2D::`scalar deleting destructor'
namespace f4m_142142180 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    Object2* m10; // +0x10
};

struct Object2
{
    virtual void vf0(int);
};

struct Object3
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
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object3* Scaleform_Memory_pGlobalHeap;
extern unsigned char DAT_142ebb660[];
void Scaleform_RefCountImplCore_dtor(void*);

void* Render_Renderer2D_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142ebb660;
    if (apArg1->m10 != 0)
    {
        apArg1->m10->vf0(1);
    }
    Scaleform_RefCountImplCore_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142142180

// @f4 0x1421421d0
// Scaleform::Render::Renderer2D::BeginDisplay   renderer2d.cpp:88
namespace f4m_1421421e0 {
struct Object;
struct Object2;

struct Object
{
    int m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

void Render_Renderer2DImpl_BeginDisplay(void*, void*);

void Render_Renderer2D_BeginDisplay(Object2* apArg1, Object* apArg2)
{
    int tmp;
    void* value = apArg1->m10;
    tmp = apArg2->m0;
    Render_Renderer2DImpl_BeginDisplay(value, &tmp);
}
}   // namespace f4m_1421421e0

// @f4 0x142142220
// Scaleform::Render::Renderer2D::Display   renderer2d.cpp:97
namespace f4m_142142230 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

void Render_Renderer2DImpl_Draw(void*);

void Render_Renderer2D_Display(Object* apArg1)
{
    Render_Renderer2DImpl_Draw(apArg1->m10);
}
}   // namespace f4m_142142230

// @f4 0x142142230
// Scaleform::Render::Renderer2D::EndDisplay   renderer2d.cpp:92
namespace f4m_142142240 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

void Render_Renderer2DImpl_EndDisplay(void*);

void Render_Renderer2D_EndDisplay(Object* apArg1)
{
    Render_Renderer2DImpl_EndDisplay(apArg1->m10);
}
}   // namespace f4m_142142240

// @f4 0x142142240
// Scaleform::Render::Renderer2D::EndFrame   renderer2d.cpp:72
namespace f4m_142142250 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

void Render_Renderer2DImpl_EndFrame(void*);

void Render_Renderer2D_EndFrame(Object* apArg1)
{
    Render_Renderer2DImpl_EndFrame(apArg1->m10);
}
}   // namespace f4m_142142250

// @f4 0x142142250
// Scaleform::Render::Renderer2D::EndScene   renderer2d.cpp:84
namespace f4m_142142260 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x50];
    Object3* m50; // +0x50
};

struct Object3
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
};


void Render_Renderer2D_EndScene(Object* apArg1)
{
    apArg1->m10->m50->vf10();
}
}   // namespace f4m_142142260

// @f4 0x142142260
// Scaleform::Render::Renderer2DImpl::EndScene   renderer2dimpl.h:104
namespace f4m_142142270 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x50];
    Object2* m50; // +0x50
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
};


void Render_Renderer2DImpl_EndScene(Object* apArg1)
{
    apArg1->m50->vf10();
}
}   // namespace f4m_142142270

// @f4 0x142142270
// Scaleform::Render::Renderer2D::FinishFrame   renderer2d.cpp:76
namespace f4m_142142280 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

void Render_Renderer2DImpl_FinishFrame(void*);

void Render_Renderer2D_FinishFrame(Object* apArg1)
{
    Render_Renderer2DImpl_FinishFrame(apArg1->m10);
}
}   // namespace f4m_142142280

// @f4 0x142142280
// Scaleform::Render::Renderer2D::GetContextNotify   renderer2d.cpp:39
namespace f4m_142142290 {
// Render_Renderer2D_GetContextNotify: returns the 64-bit value stored at offset 0x10 of its object.
struct FUN_14231e9c0_Object
{
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    uint64_t unk10;
};

uint64_t Render_Renderer2D_GetContextNotify(FUN_14231e9c0_Object *object)
{
    return object->unk10;
}
}   // namespace f4m_142142290

// @f4 0x142142290
// Scaleform::Render::Renderer2DImpl::GetGlyphCache   renderer2dimpl.h:88
namespace f4m_1421422a0 {
struct Object;

struct Object
{
    uint8_t pad0[0xdd8];
    void* mdd8; // +0xdd8
};


void* Render_Renderer2DImpl_GetGlyphCache(Object* apArg1)
{
    return apArg1->mdd8;
}
}   // namespace f4m_1421422a0

// @f4 0x1421422a0
// Scaleform::Render::Renderer2D::GetGlyphCacheConfig   renderer2d.cpp:53
namespace f4m_1421422b0 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform { namespace Render {

class GlyphCacheConfig
{
};

struct GlyphCacheHolder
{
    uint8_t unknown000[0x18];
    GlyphCacheConfig glyphCacheConfig;
};

struct Renderer2DImpl
{
    uint8_t unknown000[0xdd8];
    GlyphCacheHolder* glyphCacheHolder;
};

class Renderer2D
{
    uint8_t unknown000[0x10];

public:
    Renderer2DImpl* pImpl;

    GlyphCacheConfig* Render_Renderer2D_GetGlyphCacheConfig() const;
};

}}

Scaleform::Render::GlyphCacheConfig* Scaleform::Render::Renderer2D::Render_Renderer2D_GetGlyphCacheConfig() const
{
    GlyphCacheHolder* holder = pImpl->glyphCacheHolder;
    if (holder != nullptr)
        return &holder->glyphCacheConfig;
    return nullptr;
}
}   // namespace f4m_1421422b0

// @f4 0x1421422c0
// Scaleform::Render::Renderer2D::GetHAL   renderer2d.cpp:44
namespace f4m_1421422d0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x50];
    void* m50; // +0x50
};


void* Render_Renderer2D_GetHAL(Object* apArg1)
{
    return apArg1->m10->m50;
}
}   // namespace f4m_1421422d0

// @f4 0x1421422d0
// Scaleform::Render::Renderer2DImpl::GetHAL   renderer2dimpl.h:85
namespace f4m_1421422e0 {
// src: PC_PDB_2019 0x1421422e0
namespace Scaleform {
namespace Render {

class HAL;

class Renderer2DImpl {
    unsigned char reserved[80];
public:
    HAL* pHal;
    HAL* GetHAL() const;
};

HAL* Renderer2DImpl::GetHAL() const { return pHal; }

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_1421422e0

// @f4 0x1421422e0
// Scaleform::Render::Renderer2D::GetMeshCacheConfig   renderer2d.cpp:49
namespace f4m_1421422f0 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

void Render_Renderer2DImpl_GetMeshCacheConfig(void*);

void Render_Renderer2D_GetMeshCacheConfig(Object* apArg1)
{
    Render_Renderer2DImpl_GetMeshCacheConfig(apArg1->m10);
}
}   // namespace f4m_1421422f0

// @f4 0x1421422f0
// Scaleform::Render::Renderer2D::GetToleranceParams   renderer2d.cpp:58
namespace f4m_142142300 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0xcd8];
    unsigned char mcd8; // +0xcd8
};


void* Render_Renderer2D_GetToleranceParams(Object* apArg1)
{
    return &apArg1->m10->mcd8;
}
}   // namespace f4m_142142300

// @f4 0x142142300
// Scaleform::Render::Renderer2DImpl::GetToleranceParams   renderer2dimpl.h:91
namespace f4m_142142310 {
struct Object;

struct Object
{
    uint8_t pad0[0xcd8];
    unsigned char mcd8; // +0xcd8
};


void* Render_Renderer2DImpl_GetToleranceParams(Object* apArg1)
{
    return &apArg1->mcd8;
}
}   // namespace f4m_142142310

// @f4 0x142142310
// Scaleform::Render::Renderer2D::SetToleranceParams   renderer2d.cpp:62
namespace f4m_142142320 {
void Render_Renderer2D_SetToleranceParams(int64_t argument1,uint32_t *argument2)
{
  int64_t value1;

  value1 = *(int64_t *)(argument1 + 0x10);
  *(uint32_t *)(value1 + 0xcd8) = *argument2;
  *(uint32_t *)(value1 + 0xcdc) = argument2[1];
  *(uint32_t *)(value1 + 0xce0) = argument2[2];
  *(uint32_t *)(value1 + 0xce4) = argument2[3];
  *(uint32_t *)(value1 + 0xce8) = argument2[4];
  *(uint32_t *)(value1 + 0xcec) = argument2[5];
  *(uint32_t *)(value1 + 0xcf0) = argument2[6];
  *(uint32_t *)(value1 + 0xcf4) = argument2[7];
  *(uint32_t *)(value1 + 0xcf8) = argument2[8];
  *(uint32_t *)(value1 + 0xcfc) = argument2[9];
  *(uint32_t *)(value1 + 0xd00) = argument2[10];
  *(uint32_t *)(value1 + 0xd04) = argument2[0xb];
  *(uint32_t *)(value1 + 0xd08) = argument2[0xc];
  *(uint32_t *)(value1 + 0xd0c) = argument2[0xd];
  *(uint32_t *)(value1 + 0xd10) = argument2[0xe];
  *(uint32_t *)(value1 + 0xd14) = argument2[0xf];
  *(uint32_t *)(value1 + 0xd18) = argument2[0x10];
  *(uint32_t *)(value1 + 0xd1c) = argument2[0x11];
  return;
}
}   // namespace f4m_142142320

// @f4 0x1421423d0
// Scaleform::Render::Renderer2DImpl::SetToleranceParams   renderer2dimpl.h:92
namespace f4m_1421423e0 {
void Render_Renderer2DImpl_SetToleranceParams(int64_t argument1,uint32_t *argument2)
{
  *(uint32_t *)(argument1 + 0xcd8) = *argument2;
  *(uint32_t *)(argument1 + 0xcdc) = argument2[1];
  *(uint32_t *)(argument1 + 0xce0) = argument2[2];
  *(uint32_t *)(argument1 + 0xce4) = argument2[3];
  *(uint32_t *)(argument1 + 0xce8) = argument2[4];
  *(uint32_t *)(argument1 + 0xcec) = argument2[5];
  *(uint32_t *)(argument1 + 0xcf0) = argument2[6];
  *(uint32_t *)(argument1 + 0xcf4) = argument2[7];
  *(uint32_t *)(argument1 + 0xcf8) = argument2[8];
  *(uint32_t *)(argument1 + 0xcfc) = argument2[9];
  *(uint32_t *)(argument1 + 0xd00) = argument2[10];
  *(uint32_t *)(argument1 + 0xd04) = argument2[0xb];
  *(uint32_t *)(argument1 + 0xd08) = argument2[0xc];
  *(uint32_t *)(argument1 + 0xd0c) = argument2[0xd];
  *(uint32_t *)(argument1 + 0xd10) = argument2[0xe];
  *(uint32_t *)(argument1 + 0xd14) = argument2[0xf];
  *(uint32_t *)(argument1 + 0xd18) = argument2[0x10];
  *(uint32_t *)(argument1 + 0xd1c) = argument2[0x11];
  return;
}
}   // namespace f4m_1421423e0

// @f4 0x142b16060
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   sf_array.h:61
namespace f4m_142b16070 {
// A 3x3 rotation matrix stored as three padded rows.  src: modding community (NiMatrix3)
struct NiMatrix3 {
    float entry[3][4];
};

extern NiMatrix3 Render_Matrix3x4_Identity;

// Sets the global matrix to identity.
void init_Identity()
{
    memset(&Render_Matrix3x4_Identity, 0, sizeof(Render_Matrix3x4_Identity));
    Render_Matrix3x4_Identity.entry[0][0] = 1.0f;
    Render_Matrix3x4_Identity.entry[1][1] = 1.0f;
    Render_Matrix3x4_Identity.entry[2][2] = 1.0f;
}
}   // namespace f4m_142b16070
