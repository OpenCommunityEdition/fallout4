#include "f4_common.h"
#include <stdarg.h>
#include <new>
#include <math.h>

// @f4 0x1422fcdb0
// Scaleform::GFx::ImageCreator::`scalar deleting destructor'
namespace f4m_1422fcdc0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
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
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object2* Scaleform_Memory_pGlobalHeap;
extern unsigned char DAT_142eb8ff8[];
void Scaleform_RefCountImplCore_dtor(void*);
void Scaleform_RefCountImpl_Release(void*, int);

void* GFx_ImageCreator_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    if (apArg1->m18 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m18, apArg2);
    }
    apArg1->m0 = DAT_142eb8ff8;
    Scaleform_RefCountImplCore_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422fcdc0

// @f4 0x1422fce10
// Scaleform::GFx::ImageFileHandlerRegistry::`scalar deleting destructor'
namespace f4m_1422fce20 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
    void* m20; // +0x20
    void* GFx_ImageFileHandlerRegistry_scalar_deleting_destructor(int apArg2);
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf3();
    virtual void vf2();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6() throw();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void* vf12(void*);
};

extern Object2* __restrict Scaleform_Memory_pGlobalHeap;
extern unsigned char DAT_142eb8ff8[];
extern unsigned char DAT_142ee9150[];
void* Scaleform_RefCountImplCore_dtor(void*);

void* Object::GFx_ImageFileHandlerRegistry_scalar_deleting_destructor(int apArg2)
{
    this->m18 = DAT_142ee9150;
    if ((&this->m20)[0] != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12((this->m20));
    }
    this->m0 = DAT_142eb8ff8;
    Scaleform_RefCountImplCore_dtor(this);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(this);
    }
    return this;
}
}   // namespace f4m_1422fce20

// @f4 0x1422fce90
// Scaleform::GFx::ImageCreator::CreateImage   gfx_imagecreator.cpp:154
namespace f4m_1422fcea0 {
struct SourceData_1422fcea0
{
    uint32_t unk00;
    uint32_t unk04;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
};

struct Holder_1422fcea0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
};

struct Param_1422fcea0
{
    uint32_t unk00;
    uint64_t unk08;
    void* unk10;
    uint64_t unk18;
    uint32_t unk20;
};

struct Target_1422fcea0
{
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
    virtual void unk60(Param_1422fcea0* param);
};

void GFx_ImageCreator_CreateImage(Holder_1422fcea0* holder, SourceData_1422fcea0* source, Target_1422fcea0* target)
{
    Param_1422fcea0 param;
    param.unk08 = source->unk08;
    param.unk00 = source->unk10;
    param.unk18 = 0;
    param.unk10 = holder->unk18;
    param.unk20 = (source->unk14 == 3) ? 9 : 0;
    target->unk60(&param);
}
}   // namespace f4m_1422fcea0

// @f4 0x1422fd350
// Scaleform::GFx::ImageCreator::LoadProtocolImage   gfx_imagecreator.cpp:53
namespace f4m_1422fd360 {
// Name unknown; returns zero.
int GFx_ImageCreator_LoadProtocolImage()
{
    return 0;
}
}   // namespace f4m_1422fd360
