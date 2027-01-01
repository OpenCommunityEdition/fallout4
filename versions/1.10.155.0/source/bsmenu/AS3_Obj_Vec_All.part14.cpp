#include "f4_common.h"
#include <new>
#include <emmintrin.h>
#include <cstring>
#include "BSSpinLock.h"
#include <stddef.h>
#include <atomic>
#include <cstdint>
#include <string.h>

// @f4 0x1422ba950
// Scaleform::GFx::AS3::VectorBase<long>::~VectorBase<long>
namespace f4m_1422ba960 {
struct Object;
struct Object2;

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

struct Object2
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
};

extern Object* Scaleform_Memory_pGlobalHeap;
extern unsigned char DAT_142ee55f8[];

void* AS3_VectorBase_dtor(Object2* apArg1)
{
    Scaleform_Memory_pGlobalHeap->vf12(apArg1->m18);
    apArg1->m0 = DAT_142ee55f8;
    return DAT_142ee55f8;
}
}   // namespace f4m_1422ba960

// @f4 0x1422ba980
// Scaleform::GFx::AS3::VectorBase<unsigned long>::~VectorBase<unsigned long>
namespace f4m_1422ba990 {
struct Object;
struct Object2;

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

struct Object2
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
};

extern Object* Scaleform_Memory_pGlobalHeap;
extern unsigned char DAT_142ee55f8[];

void* AS3_VectorBase_dtor_2(Object2* apArg1)
{
    Scaleform_Memory_pGlobalHeap->vf12(apArg1->m18);
    apArg1->m0 = DAT_142ee55f8;
    return DAT_142ee55f8;
}
}   // namespace f4m_1422ba990

// @f4 0x1422ba9b0
// Scaleform::GFx::AS3::VectorBase<double>::~VectorBase<double>
namespace f4m_1422ba9c0 {
struct Object;
struct Object2;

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

struct Object2
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
};

extern Object* Scaleform_Memory_pGlobalHeap;
extern unsigned char DAT_142ee55f8[];

void* AS3_VectorBase_dtor_3(Object2* apArg1)
{
    Scaleform_Memory_pGlobalHeap->vf12(apArg1->m18);
    apArg1->m0 = DAT_142ee55f8;
    return DAT_142ee55f8;
}
}   // namespace f4m_1422ba9c0

// @f4 0x1422ba9e0
// Scaleform::GFx::AS3::VectorBase<Scaleform::Ptr<Scaleform::GFx::ASStringNode> >::~VectorBase<Scaleform::Ptr<Scaleform::GFx::ASStringNode> >
namespace f4m_1422ba9f0 {
struct Manager_1422b9bd0;
struct RefCounted_1422b9bd0;

struct ScrapItemRefCounted_1422ba9f0
{
    uint8_t unk00[0x18];
    int32_t refCount;
};

struct ScrapItemManager_1422ba9f0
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
    virtual void unk60(void* data);
};

struct ScrapListOwner_1422ba9f0
{
    void** vtable;
    uint8_t unk08[0x10];
    ScrapItemRefCounted_1422ba9f0** data;
    uint64_t count;
};
void GFx_ASStringNode_ReleaseNode(RefCounted_1422b9bd0*);

extern Manager_1422b9bd0* Scaleform_Memory_pGlobalHeap;
extern void* DAT_142ee55f8;

void AS3_VectorBase_dtor_4(ScrapListOwner_1422ba9f0* owner)
{
    uint64_t remaining = owner->count;
    ScrapItemRefCounted_1422ba9f0** cursor = owner->data + remaining - 1;
    while (remaining != 0)
    {
        ScrapItemRefCounted_1422ba9f0* item = *cursor;
        if (item != 0 && --item->refCount == 0)
            GFx_ASStringNode_ReleaseNode(reinterpret_cast<RefCounted_1422b9bd0*>(item));
        --cursor;
        --remaining;
    }
    (*reinterpret_cast<ScrapItemManager_1422ba9f0**>(&Scaleform_Memory_pGlobalHeap))->unk60(owner->data);
    owner->vtable = &DAT_142ee55f8;
}
}   // namespace f4m_1422ba9f0

// @f4 0x1422baa50
// Scaleform::GFx::AS3::VectorBase<Scaleform::GFx::AS3::Value>::~VectorBase<Scaleform::GFx::AS3::Value>
namespace f4m_1422baa60 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    unsigned char m18; // +0x18
};

extern unsigned char DAT_142ee55f8[];
void Scaleform_ArrayDataBase_dtor_3(void*);

void* AS3_VectorBase_dtor_5(Object* apArg1)
{
    Scaleform_ArrayDataBase_dtor_3(&apArg1->m18);
    apArg1->m0 = DAT_142ee55f8;
    return DAT_142ee55f8;
}
}   // namespace f4m_1422baa60

// @f4 0x1422bc410
// Scaleform::GFx::AS3::VectorBase<long>::`scalar deleting destructor'
namespace f4m_1422bc420 {
struct Object;
struct Object2;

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

struct Object2
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
};

extern Object* Scaleform_Memory_pGlobalHeap;
extern unsigned char DAT_142ee55f8[];
void op_delete(void*);

void* AS3_VectorBase_scalar_deleting_destructor(Object2* apArg1, int apArg2)
{
    Scaleform_Memory_pGlobalHeap->vf12(apArg1->m18);
    apArg1->m0 = DAT_142ee55f8;
    if ((apArg2 & 1) != 0)
    {
        op_delete(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422bc420

// @f4 0x1422bc460
// Scaleform::GFx::AS3::VectorBase<unsigned long>::`scalar deleting destructor'
namespace f4m_1422bc470 {
struct Object;
struct Object2;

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

struct Object2
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
};

extern Object* Scaleform_Memory_pGlobalHeap;
extern unsigned char DAT_142ee55f8[];
void op_delete(void*);

void* AS3_VectorBase_scalar_deleting_destructor_2(Object2* apArg1, int apArg2)
{
    Scaleform_Memory_pGlobalHeap->vf12(apArg1->m18);
    apArg1->m0 = DAT_142ee55f8;
    if ((apArg2 & 1) != 0)
    {
        op_delete(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422bc470

// @f4 0x1422bc4b0
// Scaleform::GFx::AS3::VectorBase<double>::`scalar deleting destructor'
namespace f4m_1422bc4c0 {
struct Object;
struct Object2;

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

struct Object2
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
};

extern Object* Scaleform_Memory_pGlobalHeap;
extern unsigned char DAT_142ee55f8[];
void op_delete(void*);

void* AS3_VectorBase_scalar_deleting_destructor_3(Object2* apArg1, int apArg2)
{
    Scaleform_Memory_pGlobalHeap->vf12(apArg1->m18);
    apArg1->m0 = DAT_142ee55f8;
    if ((apArg2 & 1) != 0)
    {
        op_delete(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422bc4c0

// @f4 0x1422bc500
// Scaleform::GFx::AS3::VectorBase<Scaleform::Ptr<Scaleform::GFx::ASStringNode> >::`scalar deleting destructor'
namespace f4m_1422bc510 {
void op_delete(void*);
void AS3_VectorBase_dtor_4(void*, int);

void* AS3_VectorBase_scalar_deleting_destructor_4(void* apArg1, int apArg2)
{
    AS3_VectorBase_dtor_4(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        op_delete(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422bc510

// @f4 0x1422bc530
// Scaleform::GFx::AS3::VectorBase<Scaleform::GFx::AS3::Value>::`scalar deleting destructor'
namespace f4m_1422bc540 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    unsigned char m18; // +0x18
};

extern unsigned char DAT_142ee55f8[];
void op_delete(void*);
void Scaleform_ArrayDataBase_dtor_3(void*, int);

void* AS3_VectorBase_scalar_deleting_destructor_5(Object* apArg1, int apArg2)
{
    Scaleform_ArrayDataBase_dtor_3(&apArg1->m18, apArg2);
    apArg1->m0 = DAT_142ee55f8;
    if ((apArg2 & 1) != 0)
    {
        op_delete(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422bc540

// @f4 0x1422bc570
// Scaleform::GFx::AS3::ArrayBase::`scalar deleting destructor'
namespace f4m_1422bc580 {
void op_delete(void *object);

extern void *DAT_142ee55f8;

struct UnkObject {
    void *vftable;   // 00
};

// Releases the object when the delete flag is set.
UnkObject *AS3_ArrayBase_scalar_deleting_destructor(UnkObject *object, unsigned char flags)
{
    object->vftable = &DAT_142ee55f8;
    if (flags & 1)
        op_delete(object);
    return object;
}
}   // namespace f4m_1422bc580
