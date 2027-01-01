#include "f4_common.h"
#include <new>
#include <emmintrin.h>
#include <cstring>
#include "BSSpinLock.h"
#include <stddef.h>
#include <atomic>
#include <cstdint>
#include <string.h>

// @f4 0x1422b93d0
// Scaleform::GFx::AS3::ClassTraits::fl_vec::Vector::Vector   as3_obj_vec_vector.cpp:148
namespace f4m_1422b93e0 {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void fl_Object_ctor(ConstructedObject* object);

extern const char DAT_142ee54d0;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* fl_vec_Vector_ctor(ConstructedObject* object)
{
    fl_Object_ctor(object);
    object->vtable = &DAT_142ee54d0;
    return object;
}
}   // namespace f4m_1422b93e0

// @f4 0x1422b9400
// Scaleform::GFx::AS3::Classes::fl_vec::Vector::Vector   as3_obj_vec_vector.cpp:47
namespace f4m_1422b9410 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee5530[];
void AS3_Class_ctor(void*);

void* fl_vec_Vector_ctor_2(Object* apArg1)
{
    AS3_Class_ctor(apArg1);
    apArg1->m0 = DAT_142ee5530;
    return apArg1;
}
}   // namespace f4m_1422b9410

// @f4 0x1422b9430
// Scaleform::GFx::AS3::ClassTraits::fl_vec::Vector_String::Vector_String   as3_obj_vec_vector_string.cpp:526
namespace f4m_1422b9440 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee5ef0[];
void fl_Object_ctor(void*);

void* fl_vec_Vector_String_ctor(Object* apArg1)
{
    fl_Object_ctor(apArg1);
    apArg1->m0 = DAT_142ee5ef0;
    return apArg1;
}
}   // namespace f4m_1422b9440

// @f4 0x1422b9460
// Scaleform::GFx::AS3::Classes::fl_vec::Vector_String::Vector_String   as3_obj_vec_vector_string.cpp:476
namespace f4m_1422b9470 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee5f50[];
void AS3_Class_ctor(void*);

void* fl_vec_Vector_String_ctor_2(Object* apArg1)
{
    AS3_Class_ctor(apArg1);
    apArg1->m0 = DAT_142ee5f50;
    return apArg1;
}
}   // namespace f4m_1422b9470

// @f4 0x1422b9520
// Scaleform::GFx::AS3::ClassTraits::fl_vec::Vector_double::Vector_double   as3_obj_vec_vector_double.cpp:526
namespace f4m_1422b9530 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee5ca0[];
void fl_Object_ctor(void*);

void* fl_vec_Vector_double_ctor(Object* apArg1)
{
    fl_Object_ctor(apArg1);
    apArg1->m0 = DAT_142ee5ca0;
    return apArg1;
}
}   // namespace f4m_1422b9530

// @f4 0x1422b9550
// Scaleform::GFx::AS3::Classes::fl_vec::Vector_double::Vector_double   as3_obj_vec_vector_double.cpp:476
namespace f4m_1422b9560 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee5d00[];
void AS3_Class_ctor(void*);

void* fl_vec_Vector_double_ctor_2(Object* apArg1)
{
    AS3_Class_ctor(apArg1);
    apArg1->m0 = DAT_142ee5d00;
    return apArg1;
}
}   // namespace f4m_1422b9560

// @f4 0x1422b9610
// Scaleform::GFx::AS3::ClassTraits::fl_vec::Vector_int::Vector_int   as3_obj_vec_vector_int.cpp:526
namespace f4m_1422b9620 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee57c0[];
void fl_Object_ctor(void*);

void* fl_vec_Vector_int_ctor(Object* apArg1)
{
    fl_Object_ctor(apArg1);
    apArg1->m0 = DAT_142ee57c0;
    return apArg1;
}
}   // namespace f4m_1422b9620

// @f4 0x1422b9640
// Scaleform::GFx::AS3::Classes::fl_vec::Vector_int::Vector_int   as3_obj_vec_vector_int.cpp:476
namespace f4m_1422b9650 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee5820[];
void AS3_Class_ctor(void*);

void* fl_vec_Vector_int_ctor_2(Object* apArg1)
{
    AS3_Class_ctor(apArg1);
    apArg1->m0 = DAT_142ee5820;
    return apArg1;
}
}   // namespace f4m_1422b9650

// @f4 0x1422b9850
// Scaleform::GFx::AS3::Classes::fl_vec::Vector_object::Vector_object   as3_obj_vec_vector_object.cpp:508
namespace f4m_1422b9860 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee61a0[];
void AS3_Class_ctor(void*);

void* fl_vec_Vector_object_ctor_3(Object* apArg1)
{
    AS3_Class_ctor(apArg1);
    apArg1->m0 = DAT_142ee61a0;
    return apArg1;
}
}   // namespace f4m_1422b9860

// @f4 0x1422b99c0
// Scaleform::GFx::AS3::ClassTraits::fl_vec::Vector_uint::Vector_uint   as3_obj_vec_vector_uint.cpp:526
namespace f4m_1422b99d0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee5a30[];
void fl_Object_ctor(void*);

void* fl_vec_Vector_uint_ctor(Object* apArg1)
{
    fl_Object_ctor(apArg1);
    apArg1->m0 = DAT_142ee5a30;
    return apArg1;
}
}   // namespace f4m_1422b99d0

// @f4 0x1422b99f0
// Scaleform::GFx::AS3::Classes::fl_vec::Vector_uint::Vector_uint   as3_obj_vec_vector_uint.cpp:476
namespace f4m_1422b9a00 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee5a90[];
void AS3_Class_ctor(void*);

void* fl_vec_Vector_uint_ctor_2(Object* apArg1)
{
    AS3_Class_ctor(apArg1);
    apArg1->m0 = DAT_142ee5a90;
    return apArg1;
}
}   // namespace f4m_1422b9a00

// @f4 0x1422babd0
// Scaleform::GFx::AS3::ClassTraits::fl_vec::Vector::~Vector
namespace f4m_1422babe0 {
extern "C" void __fastcall AS3_RefCountBaseGC_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_1422babe0 : public Traits {
    virtual ~TraitsSub_1422babe0();
};

TraitsSub_1422babe0::~TraitsSub_1422babe0() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                AS3_RefCountBaseGC_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_1422babe0

// @f4 0x1422bac40
// Scaleform::GFx::AS3::ClassTraits::fl_vec::Vector_String::~Vector_String
namespace f4m_1422bac50 {
extern "C" void __fastcall AS3_RefCountBaseGC_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_1422bac50 : public Traits {
    virtual ~TraitsSub_1422bac50();
};

TraitsSub_1422bac50::~TraitsSub_1422bac50() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                AS3_RefCountBaseGC_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_1422bac50

// @f4 0x1422bace0
// Scaleform::GFx::AS3::ClassTraits::fl_vec::Vector_double::~Vector_double
namespace f4m_1422bacf0 {
extern "C" void __fastcall AS3_RefCountBaseGC_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_1422bacf0 : public Traits {
    virtual ~TraitsSub_1422bacf0();
};

TraitsSub_1422bacf0::~TraitsSub_1422bacf0() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                AS3_RefCountBaseGC_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_1422bacf0

// @f4 0x1422baf40
// Scaleform::GFx::AS3::ClassTraits::fl_vec::Vector_uint::~Vector_uint
namespace f4m_1422baf50 {
extern "C" void __fastcall AS3_RefCountBaseGC_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_1422baf50 : public Traits {
    virtual ~TraitsSub_1422baf50();
};

TraitsSub_1422baf50::~TraitsSub_1422baf50() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                AS3_RefCountBaseGC_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_1422baf50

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

// @f4 0x1422bc960
// Scaleform::GFx::AS3::ClassTraits::fl_vec::Vector::`scalar deleting destructor'
namespace f4m_1422bc970 {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct ScaleformHeap {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);
};

extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(RCntPtr* p);
extern "C" void AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target_1422bc970(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            AS3_RefCountBaseGC_ReleaseInternal(p);
        }
    }
    AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace f4m_1422bc970

// @f4 0x1422bc9d0
// Scaleform::GFx::AS3::Classes::fl_vec::Vector::`scalar deleting destructor'
namespace f4m_1422bc9e0 {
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
void AS3_Class_dtor(void*, int);

void* fl_vec_Vector_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422bc9e0

// @f4 0x1422bca10
// Scaleform::GFx::AS3::ClassTraits::fl_vec::Vector_String::`scalar deleting destructor'
namespace f4m_1422bca20 {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct ScaleformHeap {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);
};

extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(RCntPtr* p);
extern "C" void AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target_1422bca20(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            AS3_RefCountBaseGC_ReleaseInternal(p);
        }
    }
    AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace f4m_1422bca20

// @f4 0x1422bca80
// Scaleform::GFx::AS3::Classes::fl_vec::Vector_String::`scalar deleting destructor'
namespace f4m_1422bca90 {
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
void AS3_Class_dtor(void*, int);

void* fl_vec_Vector_String_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422bca90

// @f4 0x1422bcb50
// Scaleform::GFx::AS3::ClassTraits::fl_vec::Vector_double::`scalar deleting destructor'
namespace f4m_1422bcb60 {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct ScaleformHeap {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);
};

extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(RCntPtr* p);
extern "C" void AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target_1422bcb60(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            AS3_RefCountBaseGC_ReleaseInternal(p);
        }
    }
    AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace f4m_1422bcb60

// @f4 0x1422bcbc0
// Scaleform::GFx::AS3::Classes::fl_vec::Vector_double::`scalar deleting destructor'
namespace f4m_1422bcbd0 {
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
void AS3_Class_dtor(void*, int);

void* fl_vec_Vector_double_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422bcbd0

// @f4 0x1422bcca0
// Scaleform::GFx::AS3::ClassTraits::fl_vec::Vector_int::`scalar deleting destructor'
namespace f4m_1422bccb0 {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct ScaleformHeap {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);
};

extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(RCntPtr* p);
extern "C" void AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target_1422bccb0(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            AS3_RefCountBaseGC_ReleaseInternal(p);
        }
    }
    AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace f4m_1422bccb0

// @f4 0x1422bcd10
// Scaleform::GFx::AS3::Classes::fl_vec::Vector_int::`scalar deleting destructor'
namespace f4m_1422bcd20 {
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
void AS3_Class_dtor(void*, int);

void* fl_vec_Vector_int_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422bcd20

// @f4 0x1422bce30
// Scaleform::GFx::AS3::Classes::fl_vec::Vector_object::`scalar deleting destructor'
namespace f4m_1422bce40 {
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
void AS3_Class_dtor(void*, int);

void* fl_vec_Vector_object_scalar_deleting_destructor_2(void* apArg1, int apArg2)
{
    AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422bce40

// @f4 0x1422bcf00
// Scaleform::GFx::AS3::ClassTraits::fl_vec::Vector_uint::`scalar deleting destructor'
namespace f4m_1422bcf10 {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct ScaleformHeap {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);
};

extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(RCntPtr* p);
extern "C" void AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target_1422bcf10(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            AS3_RefCountBaseGC_ReleaseInternal(p);
        }
    }
    AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace f4m_1422bcf10

// @f4 0x1422bcf70
// Scaleform::GFx::AS3::Classes::fl_vec::Vector_uint::`scalar deleting destructor'
namespace f4m_1422bcf80 {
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
void AS3_Class_dtor(void*, int);

void* fl_vec_Vector_uint_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422bcf80

// @f4 0x1422bd360
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_String::AS3concat   as3_obj_vec_vector_string.cpp:232
namespace f4m_1422bd370 {
// src: REASONED 0x1422bd370 — the wrapper adjusts to its typed vector base subobject
// at 0x40; the 2019 PDB record for this address sits one slot away.

namespace Scaleform
{
template <typename T>
class Ptr;

namespace GFx
{
struct ASStringNode;

namespace AS3
{
class Value;

// The vector algorithms live in the typed base; the instance class keeps its own
// subobject ahead of it. Neither type is described by the shared headers.
template <typename T>
class VectorBase
{
public:
    template <typename U>
    void Concat(Value& result, unsigned int argc, const Value* const argv, U& self);
};

namespace Instances
{
namespace fl_vec
{
class Vector_String
{
public:
    void AS3concat(Value& result, unsigned int argc, const Value* const argv);

private:
    unsigned char m_instanceState[0x40];
    VectorBase<Scaleform::Ptr<Scaleform::GFx::ASStringNode>> m_base;
};
}
}
}
}
}

void Scaleform::GFx::AS3::Instances::fl_vec::Vector_String::AS3concat(
    Value& result, unsigned int argc, const Value* const argv)
{
    m_base.Concat<Scaleform::GFx::AS3::Instances::fl_vec::Vector_String>(result, argc, argv, *this);
}
}   // namespace f4m_1422bd370

// @f4 0x1422bd380
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_double::AS3concat   as3_obj_vec_vector_double.cpp:232
namespace f4m_1422bd390 {
// src: REASONED 0x1422bd390 — the wrapper adjusts to its typed vector base subobject
// at 0x40; the 2019 PDB record for this address sits one slot away.

namespace Scaleform
{
template <typename T>
class Ptr;

namespace GFx
{
struct ASStringNode;

namespace AS3
{
class Value;

// The vector algorithms live in the typed base; the instance class keeps its own
// subobject ahead of it. Neither type is described by the shared headers.
template <typename T>
class VectorBase
{
public:
    template <typename U>
    void Concat(Value& result, unsigned int argc, const Value* const argv, U& self);
};

namespace Instances
{
namespace fl_vec
{
class Vector_double
{
public:
    void AS3concat(Value& result, unsigned int argc, const Value* const argv);

private:
    unsigned char m_instanceState[0x40];
    VectorBase<double> m_base;
};
}
}
}
}
}

void Scaleform::GFx::AS3::Instances::fl_vec::Vector_double::AS3concat(
    Value& result, unsigned int argc, const Value* const argv)
{
    m_base.Concat<Scaleform::GFx::AS3::Instances::fl_vec::Vector_double>(result, argc, argv, *this);
}
}   // namespace f4m_1422bd390

// @f4 0x1422bd3a0
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_int::AS3concat   as3_obj_vec_vector_int.cpp:232
namespace f4m_1422bd3b0 {
// src: REASONED 0x1422bd3b0 — the wrapper adjusts to its typed vector base subobject
// at 0x40; the 2019 PDB record for this address sits one slot away.

namespace Scaleform
{
template <typename T>
class Ptr;

namespace GFx
{
struct ASStringNode;

namespace AS3
{
class Value;

// The vector algorithms live in the typed base; the instance class keeps its own
// subobject ahead of it. Neither type is described by the shared headers.
template <typename T>
class VectorBase
{
public:
    template <typename U>
    void Concat(Value& result, unsigned int argc, const Value* const argv, U& self);
};

namespace Instances
{
namespace fl_vec
{
class Vector_int
{
public:
    void AS3concat(Value& result, unsigned int argc, const Value* const argv);

private:
    unsigned char m_instanceState[0x40];
    VectorBase<long> m_base;
};
}
}
}
}
}

void Scaleform::GFx::AS3::Instances::fl_vec::Vector_int::AS3concat(
    Value& result, unsigned int argc, const Value* const argv)
{
    m_base.Concat<Scaleform::GFx::AS3::Instances::fl_vec::Vector_int>(result, argc, argv, *this);
}
}   // namespace f4m_1422bd3b0

// @f4 0x1422bd3c0
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_object::AS3concat   as3_obj_vec_vector_object.cpp:233
namespace f4m_1422bd3d0 {
void AS3_VectorBase_Concat(void* pVectorBase, void* pResult, unsigned int argc, const void* argv, void* pSelf);

void fl_vec_Vector_object_AS3concat(void* pThis, void* pResult, unsigned int argc, const void* argv)
{
    AS3_VectorBase_Concat((char*)pThis + 0x40, pResult, argc, argv, pThis);
}
}   // namespace f4m_1422bd3d0

// @f4 0x1422bd3e0
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint::AS3concat   as3_obj_vec_vector_uint.cpp:232
namespace f4m_1422bd3f0 {
// src: PC_PDB_2019 0x1422bd3f0

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value;

// The vector algorithms live in the typed base; the instance class keeps its own
// subobject ahead of it. Neither type is described by the shared headers.
template <typename T>
class VectorBase
{
public:
    template <typename U>
    void Concat(Value& result, unsigned int argc, const Value* const argv, U& self);
};

namespace Instances
{
namespace fl_vec
{
class Vector_uint
{
public:
    void AS3concat(Value& result, unsigned int argc, const Value* const argv);

private:
    unsigned char m_instanceState[0x40];
    VectorBase<unsigned long> m_base;
};
}
}
}
}
}

void Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint::AS3concat(
    Value& result, unsigned int argc, const Value* const argv)
{
    m_base.Concat<Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint>(result, argc, argv, *this);
}
}   // namespace f4m_1422bd3f0

// @f4 0x1422bd400
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_String::AS3every   as3_obj_vec_vector_string.cpp:193
namespace f4m_1422bd410 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

struct Object2
{
    unsigned char m0; // +0x0
};

unsigned char AS3_ArrayBase_Every(void*, void*, void*, void*);

void fl_vec_Vector_String_AS3every(Object* apArg1, Object2* apArg2, void* apArg3, void* apArg4)
{
    apArg2->m0 = AS3_ArrayBase_Every(&apArg1->m40, apArg3, apArg4, apArg1);
}
}   // namespace f4m_1422bd410

// @f4 0x1422bd430
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_double::AS3every   as3_obj_vec_vector_double.cpp:193
namespace f4m_1422bd440 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

struct Object2
{
    unsigned char m0; // +0x0
};

unsigned char AS3_ArrayBase_Every(void*, void*, void*, void*);

void fl_vec_Vector_double_AS3every(Object* apArg1, Object2* apArg2, void* apArg3, void* apArg4)
{
    apArg2->m0 = AS3_ArrayBase_Every(&apArg1->m40, apArg3, apArg4, apArg1);
}
}   // namespace f4m_1422bd440

// @f4 0x1422bd460
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_int::AS3every   as3_obj_vec_vector_int.cpp:193
namespace f4m_1422bd470 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

struct Object2
{
    unsigned char m0; // +0x0
};

unsigned char AS3_ArrayBase_Every(void*, void*, void*, void*);

void fl_vec_Vector_int_AS3every(Object* apArg1, Object2* apArg2, void* apArg3, void* apArg4)
{
    apArg2->m0 = AS3_ArrayBase_Every(&apArg1->m40, apArg3, apArg4, apArg1);
}
}   // namespace f4m_1422bd470

// @f4 0x1422bd490
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_object::AS3every   as3_obj_vec_vector_object.cpp:194
namespace f4m_1422bd4a0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

struct Object2
{
    unsigned char m0; // +0x0
};

unsigned char AS3_ArrayBase_Every(void*, void*, void*, void*);

void fl_vec_Vector_object_AS3every(Object* apArg1, Object2* apArg2, void* apArg3, void* apArg4)
{
    apArg2->m0 = AS3_ArrayBase_Every(&apArg1->m40, apArg3, apArg4, apArg1);
}
}   // namespace f4m_1422bd4a0

// @f4 0x1422bd4c0
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint::AS3every   as3_obj_vec_vector_uint.cpp:193
namespace f4m_1422bd4d0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

struct Object2
{
    unsigned char m0; // +0x0
};

unsigned char AS3_ArrayBase_Every(void*, void*, void*, void*);

void fl_vec_Vector_uint_AS3every(Object* apArg1, Object2* apArg2, void* apArg3, void* apArg4)
{
    apArg2->m0 = AS3_ArrayBase_Every(&apArg1->m40, apArg3, apArg4, apArg1);
}
}   // namespace f4m_1422bd4d0

// @f4 0x1422bd4f0
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_String::AS3filter   as3_obj_vec_vector_string.cpp:238
namespace f4m_1422bd500 {
void AS3_VectorBase_Filter(void* pVectorBase, void* pResult, unsigned int argc, const void* argv, void* pSelf);

void fl_vec_Vector_String_AS3filter(void* pThis, void* pResult, unsigned int argc, const void* argv)
{
    AS3_VectorBase_Filter((char*)pThis + 0x40, pResult, argc, argv, pThis);
}
}   // namespace f4m_1422bd500

// @f4 0x1422bd510
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_double::AS3filter   as3_obj_vec_vector_double.cpp:238
namespace f4m_1422bd520 {
void AS3_VectorBase_Filter_2(void* pVectorBase, void* pResult, unsigned int argc, const void* argv, void* pSelf);

void fl_vec_Vector_double_AS3filter(void* pThis, void* pResult, unsigned int argc, const void* argv)
{
    AS3_VectorBase_Filter_2((char*)pThis + 0x40, pResult, argc, argv, pThis);
}
}   // namespace f4m_1422bd520

// @f4 0x1422bd530
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_int::AS3filter   as3_obj_vec_vector_int.cpp:238
namespace f4m_1422bd540 {
// src: REASONED 0x1422bd540 — the wrapper adjusts to its typed vector base subobject
// at 0x40; the 2019 PDB record for this address sits one slot away.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value;

template <typename T>
class SPtr;

// The vector algorithms live in the typed base; the instance class keeps its own
// subobject ahead of it. Neither type is described by the shared headers.
template <typename T>
class VectorBase
{
public:
    template <typename U>
    void Filter(SPtr<U>& result, const Value& checker, const Value& thisObj, U& self);
};

namespace Instances
{
namespace fl_vec
{
class Vector_int
{
public:
    void AS3filter(SPtr<Vector_int>& result, const Value& checker, const Value& thisObj);

private:
    unsigned char m_instanceState[0x40];
    VectorBase<long> m_base;
};
}
}
}
}
}

void Scaleform::GFx::AS3::Instances::fl_vec::Vector_int::AS3filter(
    SPtr<Vector_int>& result, const Value& checker, const Value& thisObj)
{
    m_base.Filter<Scaleform::GFx::AS3::Instances::fl_vec::Vector_int>(result, checker, thisObj, *this);
}
}   // namespace f4m_1422bd540

// @f4 0x1422bd550
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_object::AS3filter   as3_obj_vec_vector_object.cpp:239
namespace f4m_1422bd560 {
// src: REASONED 0x1422bd560 — the wrapper adjusts to its typed vector base subobject
// at 0x40; the 2019 PDB record for this address sits one slot away.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value;

template <typename T>
class SPtr;

// The vector algorithms live in the typed base; the instance class keeps its own
// subobject ahead of it. Neither type is described by the shared headers.
template <typename T>
class VectorBase
{
public:
    template <typename U>
    void Filter(SPtr<U>& result, const Value& checker, const Value& thisObj, U& self);
};

namespace Instances
{
namespace fl_vec
{
class Vector_object
{
public:
    void AS3filter(SPtr<Vector_object>& result, const Value& checker, const Value& thisObj);

private:
    unsigned char m_instanceState[0x40];
    VectorBase<Value> m_base;
};
}
}
}
}
}

void Scaleform::GFx::AS3::Instances::fl_vec::Vector_object::AS3filter(
    SPtr<Vector_object>& result, const Value& checker, const Value& thisObj)
{
    m_base.Filter<Scaleform::GFx::AS3::Instances::fl_vec::Vector_object>(result, checker, thisObj, *this);
}
}   // namespace f4m_1422bd560

// @f4 0x1422bd570
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint::AS3filter   as3_obj_vec_vector_uint.cpp:238
namespace f4m_1422bd580 {
// src: PC_PDB_2019 0x1422bd580

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value;

template <typename T>
class SPtr;

// The vector algorithms live in the typed base; the instance class keeps its own
// subobject ahead of it. Neither type is described by the shared headers.
template <typename T>
class VectorBase
{
public:
    template <typename U>
    void Filter(SPtr<U>& result, const Value& checker, const Value& thisObj, U& self);
};

namespace Instances
{
namespace fl_vec
{
class Vector_uint
{
public:
    void AS3filter(SPtr<Vector_uint>& result, const Value& checker, const Value& thisObj);

private:
    unsigned char m_instanceState[0x40];
    VectorBase<unsigned long> m_base;
};
}
}
}
}
}

void Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint::AS3filter(
    SPtr<Vector_uint>& result, const Value& checker, const Value& thisObj)
{
    m_base.Filter<Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint>(result, checker, thisObj, *this);
}
}   // namespace f4m_1422bd580

// @f4 0x1422bd590
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_String::AS3forEach   as3_obj_vec_vector_string.cpp:199
#pragma push_macro("F4_FOREACH_DECL")
namespace f4m_1422bd5a0 {
#ifndef F4_FOREACH_DECL
#define F4_FOREACH_DECL
namespace Scaleform { namespace GFx { namespace AS3 {
class Value;
class Object { unsigned char unknown[0x40]; };
class ArrayBase
{
public:
    void ForEach(const Value&, const Value&, Object&);
};
class ArrayBinding : public Object { public: ArrayBase elements; };
}}}
#endif

void fl_vec_Vector_String_AS3forEach(Scaleform::GFx::AS3::ArrayBinding* self, void*, const Scaleform::GFx::AS3::Value& callback, const Scaleform::GFx::AS3::Value& receiver)
{
    self->elements.ForEach(callback, receiver, *self);
}
}   // namespace f4m_1422bd5a0
#pragma pop_macro("F4_FOREACH_DECL")

// @f4 0x1422bd5b0
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_double::AS3forEach   as3_obj_vec_vector_double.cpp:199
#pragma push_macro("F4_FOREACH_DECL")
namespace f4m_1422bd5c0 {
#ifndef F4_FOREACH_DECL
#define F4_FOREACH_DECL
namespace Scaleform { namespace GFx { namespace AS3 {
class Value;
class Object { unsigned char unknown[0x40]; };
class ArrayBase
{
public:
    void ForEach(const Value&, const Value&, Object&);
};
class ArrayBinding : public Object { public: ArrayBase elements; };
}}}
#endif

void fl_vec_Vector_double_AS3forEach(Scaleform::GFx::AS3::ArrayBinding* self, void*, const Scaleform::GFx::AS3::Value& callback, const Scaleform::GFx::AS3::Value& receiver)
{
    self->elements.ForEach(callback, receiver, *self);
}
}   // namespace f4m_1422bd5c0
#pragma pop_macro("F4_FOREACH_DECL")

// @f4 0x1422bd5d0
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_int::AS3forEach   as3_obj_vec_vector_int.cpp:199
#pragma push_macro("F4_FOREACH_DECL")
namespace f4m_1422bd5e0 {
#ifndef F4_FOREACH_DECL
#define F4_FOREACH_DECL
namespace Scaleform { namespace GFx { namespace AS3 {
class Value;
class Object { unsigned char unknown[0x40]; };
class ArrayBase
{
public:
    void ForEach(const Value&, const Value&, Object&);
};
class ArrayBinding : public Object { public: ArrayBase elements; };
}}}
#endif

void fl_vec_Vector_int_AS3forEach(Scaleform::GFx::AS3::ArrayBinding* self, void*, const Scaleform::GFx::AS3::Value& callback, const Scaleform::GFx::AS3::Value& receiver)
{
    self->elements.ForEach(callback, receiver, *self);
}
}   // namespace f4m_1422bd5e0
#pragma pop_macro("F4_FOREACH_DECL")

// @f4 0x1422bd5f0
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_object::AS3forEach   as3_obj_vec_vector_object.cpp:200
#pragma push_macro("F4_FOREACH_DECL")
namespace f4m_1422bd600 {
#ifndef F4_FOREACH_DECL
#define F4_FOREACH_DECL
namespace Scaleform { namespace GFx { namespace AS3 {
class Value;
class Object { unsigned char unknown[0x40]; };
class ArrayBase
{
public:
    void ForEach(const Value&, const Value&, Object&);
};
class ArrayBinding : public Object { public: ArrayBase elements; };
}}}
#endif

void fl_vec_Vector_object_AS3forEach(Scaleform::GFx::AS3::ArrayBinding* self, void*, const Scaleform::GFx::AS3::Value& callback, const Scaleform::GFx::AS3::Value& receiver)
{
    self->elements.ForEach(callback, receiver, *self);
}
}   // namespace f4m_1422bd600
#pragma pop_macro("F4_FOREACH_DECL")

// @f4 0x1422bd610
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint::AS3forEach   as3_obj_vec_vector_uint.cpp:199
#pragma push_macro("F4_FOREACH_DECL")
namespace f4m_1422bd620 {
#ifndef F4_FOREACH_DECL
#define F4_FOREACH_DECL
namespace Scaleform { namespace GFx { namespace AS3 {
class Value;
class Object { unsigned char unknown[0x40]; };
class ArrayBase
{
public:
    void ForEach(const Value&, const Value&, Object&);
};
class ArrayBinding : public Object { public: ArrayBase elements; };
}}}
#endif

void fl_vec_Vector_uint_AS3forEach(Scaleform::GFx::AS3::ArrayBinding* self, void*, const Scaleform::GFx::AS3::Value& callback, const Scaleform::GFx::AS3::Value& receiver)
{
    self->elements.ForEach(callback, receiver, *self);
}
}   // namespace f4m_1422bd620
#pragma pop_macro("F4_FOREACH_DECL")

// @f4 0x1422bd730
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_object::AS3indexOf   as3_obj_vec_vector_object.cpp:282
namespace f4m_1422bd740 {
// Same code as 0x14018b780 (matched). Original name unknown.

struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40;
};

void AS3_VectorBase_IndexOf(void*);

void fl_vec_Vector_object_AS3indexOf(Object* apArg1)
{
    AS3_VectorBase_IndexOf(&apArg1->m40);
}
}   // namespace f4m_1422bd740

// @f4 0x1422bda30
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_object::AS3lastIndexOf   as3_obj_vec_vector_object.cpp:288
namespace f4m_1422bda40 {
// Same code as 0x14018b780 (matched). Original name unknown.

struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40;
};

void AS3_VectorBase_LastIndexOf(void*);

void fl_vec_Vector_object_AS3lastIndexOf(Object* apArg1)
{
    AS3_VectorBase_LastIndexOf(&apArg1->m40);
}
}   // namespace f4m_1422bda40

// @f4 0x1422bda90
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_String::AS3map   as3_obj_vec_vector_string.cpp:206
namespace f4m_1422bdaa0 {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value
{
public:
    unsigned long Flags;   // 0x00
};
}
}
}

// The vector method the thunk forwards to (no name in the shared symbol map).
void AS3_VectorBase_Map(void* pVectorBase, Scaleform::GFx::AS3::Value& result, unsigned int argc,
                   const Scaleform::GFx::AS3::Value* argv, void* pVector);

// src: PC_PDB_2019 0x1422bdaa0
void fl_vec_Vector_String_AS3map(void* pVector, Scaleform::GFx::AS3::Value& result, unsigned int argc,
                   const Scaleform::GFx::AS3::Value* argv)
{
    AS3_VectorBase_Map((char*)pVector + 0x40, result, argc, argv, pVector);
}
}   // namespace f4m_1422bdaa0

// @f4 0x1422bdab0
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_double::AS3map   as3_obj_vec_vector_double.cpp:206
namespace f4m_1422bdac0 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class Value;

template <class T>
class SPtr {
public:
    T* pObject;   // +0x00
};

template <class T>
class VectorBase {
public:
    template <class U>
    void Map(SPtr<U>& result, const Value& mapper, const Value& thisObj, U* pThis);
};

namespace Instances {

namespace fl {

class Object {
public:
    unsigned char m_objectState[0x40];
};

} // namespace fl

namespace fl_vec {

class Vector_double : public Instances::fl::Object {
public:
    void AS3map(SPtr<Vector_double>& result, const Value& mapper, const Value& thisObj);

    VectorBase<double> V;   // +0x40
};

} // namespace fl_vec
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x1422bdac0
void Scaleform::GFx::AS3::Instances::fl_vec::Vector_double::AS3map(
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_vec::Vector_double>& result,
    const Scaleform::GFx::AS3::Value& mapper, const Scaleform::GFx::AS3::Value& thisObj)
{
    V.Map<Scaleform::GFx::AS3::Instances::fl_vec::Vector_double>(result, mapper, thisObj, this);
}
}   // namespace f4m_1422bdac0

// @f4 0x1422bdad0
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_int::AS3map   as3_obj_vec_vector_int.cpp:206
namespace f4m_1422bdae0 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class Value;

template <class T>
class SPtr {
public:
    T* pObject;   // +0x00
};

template <class T>
class VectorBase {
public:
    template <class U>
    void Map(SPtr<U>& result, const Value& mapper, const Value& thisObj, U* pThis);
};

namespace Instances {

namespace fl {

class Object {
public:
    unsigned char m_objectState[0x40];
};

} // namespace fl

namespace fl_vec {

class Vector_int : public Instances::fl::Object {
public:
    void AS3map(SPtr<Vector_int>& result, const Value& mapper, const Value& thisObj);

    VectorBase<long> V;   // +0x40
};

} // namespace fl_vec
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x1422bdae0
void Scaleform::GFx::AS3::Instances::fl_vec::Vector_int::AS3map(
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_vec::Vector_int>& result,
    const Scaleform::GFx::AS3::Value& mapper, const Scaleform::GFx::AS3::Value& thisObj)
{
    V.Map<Scaleform::GFx::AS3::Instances::fl_vec::Vector_int>(result, mapper, thisObj, this);
}
}   // namespace f4m_1422bdae0

// @f4 0x1422bdaf0
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_object::AS3map   as3_obj_vec_vector_object.cpp:207
namespace f4m_1422bdb00 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class Value;

template <class T>
class SPtr {
public:
    T* pObject;   // +0x00
};

template <class T>
class VectorBase {
public:
    template <class U>
    void Map(SPtr<U>& result, const Value& mapper, const Value& thisObj, U* pThis);
};

namespace Instances {

namespace fl {

class Object {
public:
    unsigned char m_objectState[0x40];
};

} // namespace fl

namespace fl_vec {

class Vector_object : public Instances::fl::Object {
public:
    void AS3map(SPtr<Vector_object>& result, const Value& mapper, const Value& thisObj);

    VectorBase<Value> V;   // +0x40
};

} // namespace fl_vec
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x1422bdb00
void Scaleform::GFx::AS3::Instances::fl_vec::Vector_object::AS3map(
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_vec::Vector_object>& result,
    const Scaleform::GFx::AS3::Value& mapper, const Scaleform::GFx::AS3::Value& thisObj)
{
    V.Map<Scaleform::GFx::AS3::Instances::fl_vec::Vector_object>(result, mapper, thisObj, this);
}
}   // namespace f4m_1422bdb00

// @f4 0x1422bdb10
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint::AS3map   as3_obj_vec_vector_uint.cpp:206
namespace f4m_1422bdb20 {
namespace Scaleform { namespace GFx { namespace AS3 {
class Value;
template <class T> class SPtr { public: T* pObject; };
template <class T>
class VectorBase {
public:
    template <class V>
    void Map(SPtr<V>& result, const Value& func, const Value& thisObj, V* currObj);
    uint64_t data[7];
};
namespace Instances { namespace fl_vec {
class Vector_uint {
public:
    void AS3map(SPtr<Vector_uint>& result, const Value& callback, const Value& thisObject);
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    VectorBase<unsigned long> V;   // 40
};
}}
}}}

using namespace Scaleform::GFx::AS3;

// src: PC_PDB_2019 0x1422bdb20
void Instances::fl_vec::Vector_uint::AS3map(SPtr<Vector_uint>& result, const Value& callback, const Value& thisObject) {
    V.Map(result, callback, thisObject, this);
}
}   // namespace f4m_1422bdb20

// @f4 0x1422bdb30
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_String::AS3pop   as3_obj_vec_vector_string.cpp:244
namespace f4m_1422bdb40 {
// Same code as 0x14018b780 (matched). Original name unknown.

struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40;
};

void AS3_VectorBase_Pop_3(void*);

void fl_vec_Vector_String_AS3pop(Object* apArg1)
{
    AS3_VectorBase_Pop_3(&apArg1->m40);
}
}   // namespace f4m_1422bdb40

// @f4 0x1422bdb60
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_object::AS3pop   as3_obj_vec_vector_object.cpp:245
namespace f4m_1422bdb70 {
// Same code as 0x14018b780 (matched). Original name unknown.

struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40;
};

void AS3_VectorBase_Pop_2(void*);

void fl_vec_Vector_object_AS3pop(Object* apArg1)
{
    AS3_VectorBase_Pop_2(&apArg1->m40);
}
}   // namespace f4m_1422bdb70

// @f4 0x1422be010
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_String::AS3slice   as3_obj_vec_vector_string.cpp:263
namespace f4m_1422be020 {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value
{
public:
    unsigned long Flags;   // 0x00
};
}
}
}

// The vector method the thunk forwards to (no name in the shared symbol map).
void AS3_VectorBase_Slice(void* pVectorBase, Scaleform::GFx::AS3::Value& result, unsigned int argc,
                   const Scaleform::GFx::AS3::Value* argv, void* pVector);

// src: PC_PDB_2019 0x1422be020
void fl_vec_Vector_String_AS3map(void* pVector, Scaleform::GFx::AS3::Value& result, unsigned int argc,
                   const Scaleform::GFx::AS3::Value* argv)
{
    AS3_VectorBase_Slice((char*)pVector + 0x40, result, argc, argv, pVector);
}
}   // namespace f4m_1422be020

// @f4 0x1422be030
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_double::AS3slice   as3_obj_vec_vector_double.cpp:263
namespace f4m_1422be040 {
// src: REASONED 0x1422be040 — the wrapper adjusts to its typed vector base subobject
// at 0x40; the 2019 PDB record for this address sits one slot away.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value;

// The vector algorithms live in the typed base; the instance class keeps its own
// subobject ahead of it. Neither type is described by the shared headers.
template <typename T>
class VectorBase
{
public:
    template <typename U>
    void Slice(Value& result, unsigned int argc, const Value* const argv, U& self);
};

namespace Instances
{
namespace fl_vec
{
class Vector_double
{
public:
    void AS3slice(Value& result, unsigned int argc, const Value* const argv);

private:
    unsigned char m_instanceState[0x40];
    VectorBase<double> m_base;
};
}
}
}
}
}

void Scaleform::GFx::AS3::Instances::fl_vec::Vector_double::AS3slice(
    Value& result, unsigned int argc, const Value* const argv)
{
    m_base.Slice<Scaleform::GFx::AS3::Instances::fl_vec::Vector_double>(result, argc, argv, *this);
}
}   // namespace f4m_1422be040

// @f4 0x1422be050
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_int::AS3slice   as3_obj_vec_vector_int.cpp:263
namespace f4m_1422be060 {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value
{
public:
    unsigned long Flags;   // 0x00
};
}
}
}

// The vector method the thunk forwards to (no name in the shared symbol map).
void AS3_VectorBase_Slice_2(void* pVectorBase, Scaleform::GFx::AS3::Value& result, unsigned int argc,
                   const Scaleform::GFx::AS3::Value* argv, void* pVector);

// src: PC_PDB_2019 0x1422be060
void fl_vec_Vector_int_AS3slice(void* pVector, Scaleform::GFx::AS3::Value& result, unsigned int argc,
                   const Scaleform::GFx::AS3::Value* argv)
{
    AS3_VectorBase_Slice_2((char*)pVector + 0x40, result, argc, argv, pVector);
}
}   // namespace f4m_1422be060

// @f4 0x1422be070
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_object::AS3slice   as3_obj_vec_vector_object.cpp:264
namespace f4m_1422be080 {
void AS3_VectorBase_Slice_3(void* pVectorBase, void* pResult, unsigned int argc, const void* argv, void* pSelf);

void fl_vec_Vector_object_AS3slice(void* pThis, void* pResult, unsigned int argc, const void* argv)
{
    AS3_VectorBase_Slice_3((char*)pThis + 0x40, pResult, argc, argv, pThis);
}
}   // namespace f4m_1422be080

// @f4 0x1422be090
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint::AS3slice   as3_obj_vec_vector_uint.cpp:263
namespace f4m_1422be0a0 {
// src: PC_PDB_2019 0x1422be0a0

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value;

// The vector algorithms live in the typed base; the instance class keeps its own
// subobject ahead of it. Neither type is described by the shared headers.
template <typename T>
class VectorBase
{
public:
    template <typename U>
    void Slice(Value& result, unsigned int argc, const Value* const argv, U& self);
};

namespace Instances
{
namespace fl_vec
{
class Vector_uint
{
public:
    void AS3slice(Value& result, unsigned int argc, const Value* const argv);

private:
    unsigned char m_instanceState[0x40];
    VectorBase<unsigned long> m_base;
};
}
}
}
}
}

void Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint::AS3slice(
    Value& result, unsigned int argc, const Value* const argv)
{
    m_base.Slice<Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint>(result, argc, argv, *this);
}
}   // namespace f4m_1422be0a0

// @f4 0x1422be0b0
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_String::AS3some   as3_obj_vec_vector_string.cpp:219
namespace f4m_1422be0c0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

struct Object2
{
    unsigned char m0; // +0x0
};

unsigned char AS3_ArrayBase_Some(void*, void*, void*, void*);

void fl_vec_Vector_String_AS3some(Object* apArg1, Object2* apArg2, void* apArg3, void* apArg4)
{
    apArg2->m0 = AS3_ArrayBase_Some(&apArg1->m40, apArg3, apArg4, apArg1);
}
}   // namespace f4m_1422be0c0

// @f4 0x1422be0e0
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_double::AS3some   as3_obj_vec_vector_double.cpp:219
namespace f4m_1422be0f0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

struct Object2
{
    unsigned char m0; // +0x0
};

unsigned char AS3_ArrayBase_Some(void*, void*, void*, void*);

void fl_vec_Vector_double_AS3some(Object* apArg1, Object2* apArg2, void* apArg3, void* apArg4)
{
    apArg2->m0 = AS3_ArrayBase_Some(&apArg1->m40, apArg3, apArg4, apArg1);
}
}   // namespace f4m_1422be0f0

// @f4 0x1422be110
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_int::AS3some   as3_obj_vec_vector_int.cpp:219
namespace f4m_1422be120 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

struct Object2
{
    unsigned char m0; // +0x0
};

unsigned char AS3_ArrayBase_Some(void*, void*, void*, void*);

void fl_vec_Vector_int_AS3some(Object* apArg1, Object2* apArg2, void* apArg3, void* apArg4)
{
    apArg2->m0 = AS3_ArrayBase_Some(&apArg1->m40, apArg3, apArg4, apArg1);
}
}   // namespace f4m_1422be120

// @f4 0x1422be140
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_object::AS3some   as3_obj_vec_vector_object.cpp:220
namespace f4m_1422be150 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

struct Object2
{
    unsigned char m0; // +0x0
};

unsigned char AS3_ArrayBase_Some(void*, void*, void*, void*);

void fl_vec_Vector_object_AS3some(Object* apArg1, Object2* apArg2, void* apArg3, void* apArg4)
{
    apArg2->m0 = AS3_ArrayBase_Some(&apArg1->m40, apArg3, apArg4, apArg1);
}
}   // namespace f4m_1422be150

// @f4 0x1422be170
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint::AS3some   as3_obj_vec_vector_uint.cpp:219
namespace f4m_1422be180 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

struct Object2
{
    unsigned char m0; // +0x0
};

unsigned char AS3_ArrayBase_Some(void*, void*, void*, void*);

void fl_vec_Vector_uint_AS3some(Object* apArg1, Object2* apArg2, void* apArg3, void* apArg4)
{
    apArg2->m0 = AS3_ArrayBase_Some(&apArg1->m40, apArg3, apArg4, apArg1);
}
}   // namespace f4m_1422be180

// @f4 0x1422be1a0
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_String::AS3sort   as3_obj_vec_vector_string.cpp:269
namespace f4m_1422be1b0 {
namespace Scaleform {
typedef unsigned long UInt32;
typedef long SInt32;
template <class T> class Ptr;
namespace GFx {

struct ASStringNode;

namespace AS3 {

class Value;
template <class T> class SPtr;

// The elements of a typed vector.
template <class T>
class VectorBase
{
public:
    template <class V>
    void Sort(SPtr<V>& result, const Value& compare, V& vector);
};

namespace Instances {
namespace fl_vec {

class Vector_String
{
public:
    void sort(SPtr<fl_vec::Vector_String>& result, const Value& compare);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    VectorBase<Ptr<ASStringNode>> elements;
};

// src: STRING "sort" (method of the ActionScript class __AS3__.vec.Vector_String)
void Vector_String::sort(SPtr<fl_vec::Vector_String>& result, const Value& compare)
{
    elements.Sort(result, compare, *this);
}

}
}
}
}
}
}   // namespace f4m_1422be1b0

// @f4 0x1422be1b0
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_double::AS3sort   as3_obj_vec_vector_double.cpp:269
#pragma push_macro("F4_VECTOR_BASE_DECL")
namespace f4m_1422be1c0 {
#ifndef F4_VECTOR_BASE_DECL
#define F4_VECTOR_BASE_DECL
namespace Scaleform { namespace GFx { namespace AS3 {
class Value;
template<class T> class SPtr;
template<class T> class VectorBase
{
public:
    template<class V> void Sort(SPtr<V>&, const Value&, V&);
};
}}}
#endif
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_vec {
class Vector_double { public: unsigned char unknown[0x40]; VectorBase<double> elements; };
}}}}}

void fl_vec_Vector_double_AS3sort(Scaleform::GFx::AS3::Instances::fl_vec::Vector_double* self, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_vec::Vector_double>& result, const Scaleform::GFx::AS3::Value& compare)
{
    self->elements.Sort(result, compare, *self);
}
}   // namespace f4m_1422be1c0
#pragma pop_macro("F4_VECTOR_BASE_DECL")

// @f4 0x1422be1c0
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_int::AS3sort   as3_obj_vec_vector_int.cpp:269
#pragma push_macro("F4_VECTOR_BASE_DECL")
namespace f4m_1422be1d0 {
#ifndef F4_VECTOR_BASE_DECL
#define F4_VECTOR_BASE_DECL
namespace Scaleform { namespace GFx { namespace AS3 {
class Value;
template<class T> class SPtr;
template<class T> class VectorBase
{
public:
    template<class V> void Sort(SPtr<V>&, const Value&, V&);
};
}}}
#endif
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_vec {
class Vector_int { public: unsigned char unknown[0x40]; VectorBase<long> elements; };
}}}}}

void fl_vec_Vector_int_AS3sort(Scaleform::GFx::AS3::Instances::fl_vec::Vector_int* self, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_vec::Vector_int>& result, const Scaleform::GFx::AS3::Value& compare)
{
    self->elements.Sort(result, compare, *self);
}
}   // namespace f4m_1422be1d0
#pragma pop_macro("F4_VECTOR_BASE_DECL")

// @f4 0x1422be1d0
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_object::AS3sort   as3_obj_vec_vector_object.cpp:270
#pragma push_macro("F4_VECTOR_BASE_DECL")
namespace f4m_1422be1e0 {
#ifndef F4_VECTOR_BASE_DECL
#define F4_VECTOR_BASE_DECL
namespace Scaleform { namespace GFx { namespace AS3 {
class Value;
template<class T> class SPtr;
template<class T> class VectorBase
{
public:
    template<class V> void Sort(SPtr<V>&, const Value&, V&);
};
}}}
#endif
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_vec {
class Vector_object { public: unsigned char unknown[0x40]; VectorBase<Value> elements; };
}}}}}

void fl_vec_Vector_object_AS3sort(Scaleform::GFx::AS3::Instances::fl_vec::Vector_object* self, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_vec::Vector_object>& result, const Scaleform::GFx::AS3::Value& compare)
{
    self->elements.Sort(result, compare, *self);
}
}   // namespace f4m_1422be1e0
#pragma pop_macro("F4_VECTOR_BASE_DECL")

// @f4 0x1422be1e0
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint::AS3sort   as3_obj_vec_vector_uint.cpp:269
#pragma push_macro("F4_VECTOR_BASE_DECL")
namespace f4m_1422be1f0 {
#ifndef F4_VECTOR_BASE_DECL
#define F4_VECTOR_BASE_DECL
namespace Scaleform { namespace GFx { namespace AS3 {
class Value;
template<class T> class SPtr;
template<class T> class VectorBase
{
public:
    template<class V> void Sort(SPtr<V>&, const Value&, V&);
};
}}}
#endif
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_vec {
class Vector_uint { public: unsigned char unknown[0x40]; VectorBase<unsigned long> elements; };
}}}}}

void fl_vec_Vector_uint_AS3sort(Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint* self, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint>& result, const Scaleform::GFx::AS3::Value& compare)
{
    self->elements.Sort(result, compare, *self);
}
}   // namespace f4m_1422be1f0
#pragma pop_macro("F4_VECTOR_BASE_DECL")

// @f4 0x1422be1f0
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_String::AS3splice   as3_obj_vec_vector_string.cpp:275
namespace f4m_1422be200 {
void AS3_VectorBase_Splice(void* pVectorBase, void* pResult, unsigned int argc, const void* argv, void* pSelf);

void fl_vec_Vector_String_AS3splice(void* pThis, void* pResult, unsigned int argc, const void* argv)
{
    AS3_VectorBase_Splice((char*)pThis + 0x40, pResult, argc, argv, pThis);
}
}   // namespace f4m_1422be200

// @f4 0x1422be210
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_double::AS3splice   as3_obj_vec_vector_double.cpp:275
namespace f4m_1422be220 {
void AS3_VectorBase_Splice_2(void* pVectorBase, void* pResult, unsigned int argc, const void* argv, void* pSelf);

void fl_vec_Vector_double_AS3splice(void* pThis, void* pResult, unsigned int argc, const void* argv)
{
    AS3_VectorBase_Splice_2((char*)pThis + 0x40, pResult, argc, argv, pThis);
}
}   // namespace f4m_1422be220

// @f4 0x1422be230
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_int::AS3splice   as3_obj_vec_vector_int.cpp:275
namespace f4m_1422be240 {
// src: REASONED 0x1422be240 — the wrapper adjusts to its typed vector base subobject
// at 0x40; the 2019 PDB record for this address sits one slot away.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value;

// The vector algorithms live in the typed base; the instance class keeps its own
// subobject ahead of it. Neither type is described by the shared headers.
template <typename T>
class VectorBase
{
public:
    template <typename U>
    void Splice(Value& result, unsigned int argc, const Value* const argv, U& self);
};

namespace Instances
{
namespace fl_vec
{
class Vector_int
{
public:
    void AS3splice(Value& result, unsigned int argc, const Value* const argv);

private:
    unsigned char m_instanceState[0x40];
    VectorBase<long> m_base;
};
}
}
}
}
}

void Scaleform::GFx::AS3::Instances::fl_vec::Vector_int::AS3splice(
    Value& result, unsigned int argc, const Value* const argv)
{
    m_base.Splice<Scaleform::GFx::AS3::Instances::fl_vec::Vector_int>(result, argc, argv, *this);
}
}   // namespace f4m_1422be240

// @f4 0x1422be250
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_object::AS3splice   as3_obj_vec_vector_object.cpp:276
namespace f4m_1422be260 {
// src: PC_PDB_2019 0x1422be260
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_object::AS3splice
// Forwards the AS3 splice request to the vector base member of the instance.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
    class Value
    {
    public:
        unsigned long Flags;            // 0x00
        unsigned __int64 m_bonus[3];    // 0x08
    };

    template <typename T>
    class VectorBase
    {
    public:
        template <typename T_OBJECT>
        void Splice(Value& result, unsigned int argc, Value const* const argv, T_OBJECT& object);
    };

    namespace Instances
    {
    namespace fl_vec
    {
        class Vector_object
        {
        public:
            void AS3splice(Value& result, unsigned int argc, Value const* const argv);

        private:
            unsigned char m_inheritedState[0x40];
            VectorBase<Value> V;   // 0x40
        };
    }
    }
}
}
}

void Scaleform::GFx::AS3::Instances::fl_vec::Vector_object::AS3splice(Scaleform::GFx::AS3::Value& result, unsigned int argc, Scaleform::GFx::AS3::Value const* const argv)
{
    V.Splice<Scaleform::GFx::AS3::Instances::fl_vec::Vector_object>(result, argc, argv, *this);
}
}   // namespace f4m_1422be260

// @f4 0x1422be270
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint::AS3splice   as3_obj_vec_vector_uint.cpp:275
namespace f4m_1422be280 {
// src: PC_PDB_2019 0x1422be280

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value;

// The vector algorithms live in the typed base; the instance class keeps its own
// subobject ahead of it. Neither type is described by the shared headers.
template <typename T>
class VectorBase
{
public:
    template <typename U>
    void Splice(Value& result, unsigned int argc, const Value* const argv, U& self);
};

namespace Instances
{
namespace fl_vec
{
class Vector_uint
{
public:
    void AS3splice(Value& result, unsigned int argc, const Value* const argv);

private:
    unsigned char m_instanceState[0x40];
    VectorBase<unsigned long> m_base;
};
}
}
}
}
}

void Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint::AS3splice(
    Value& result, unsigned int argc, const Value* const argv)
{
    m_base.Splice<Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint>(result, argc, argv, *this);
}
}   // namespace f4m_1422be280

// @f4 0x1422c1fc0
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_object::ForEachChild_GC   as3_obj_vec_vector_object.cpp:314
namespace f4m_1422c1fd0 {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

void AS3_Object_ForEachChild_GC(void*, void*, void*);
void AS3_VectorBase_ForEachChild_GC(void*, void*, void*);

void fl_vec_Vector_object_ForEachChild_GC(Object* apArg1, void* apArg2, void* apArg3)
{
    AS3_Object_ForEachChild_GC(apArg1, apArg2, apArg3);
    AS3_VectorBase_ForEachChild_GC(&apArg1->m40, apArg2, apArg3);
}
}   // namespace f4m_1422c1fd0

// @f4 0x1422c8980
// Scaleform::GFx::AS3::ClassTraits::fl_vec::Vector_object::GetFilePtr   as3_obj_vec_vector_object.cpp:611
namespace f4m_1422c8990 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform { namespace GFx { namespace AS3 {

struct VMAbcFile;

namespace ClassTraits { namespace fl_vec {

struct Traits
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual VMAbcFile* unknown038();
};

struct Vector_object
{
    uint8_t unknown000[0xd0];
    Traits* enclosedClassTraits;
};

VMAbcFile* fl_vec_Vector_object_GetFilePtr(const Vector_object* object)
{
    Traits* enclosedClassTraits = object->enclosedClassTraits;
    if (enclosedClassTraits != nullptr)
        return enclosedClassTraits->unknown038();
    return nullptr;
}

} } } } }
}   // namespace f4m_1422c8990

// @f4 0x1422cfa90
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_String::fixedGet   as3_obj_vec_vector_string.cpp:169
namespace f4m_1422cfaa0 {
struct Record_1422cfaa0
{
    unsigned char unknown[0x48];
    unsigned char value;
};

void fl_vec_Vector_String_fixedGet(const Record_1422cfaa0* self, unsigned char* result)
{
    *result = self->value;
}
}   // namespace f4m_1422cfaa0

// @f4 0x1422cfaa0
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_double::fixedGet   as3_obj_vec_vector_double.cpp:169
namespace f4m_1422cfab0 {
struct Record_1422cfab0
{
    unsigned char unknown[0x48];
    unsigned char value;
};

void fl_vec_Vector_double_fixedGet(const Record_1422cfab0* self, unsigned char* result)
{
    *result = self->value;
}
}   // namespace f4m_1422cfab0

// @f4 0x1422cfab0
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_int::fixedGet   as3_obj_vec_vector_int.cpp:169
namespace f4m_1422cfac0 {
struct Record_1422cfac0
{
    unsigned char unknown[0x48];
    unsigned char value;
};

void fl_vec_Vector_int_fixedGet(const Record_1422cfac0* self, unsigned char* result)
{
    *result = self->value;
}
}   // namespace f4m_1422cfac0

// @f4 0x1422cfac0
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_object::fixedGet   as3_obj_vec_vector_object.cpp:170
namespace f4m_1422cfad0 {
struct Record_1422cfad0
{
    unsigned char unknown[0x48];
    unsigned char value;
};

void fl_vec_Vector_object_fixedGet(const Record_1422cfad0* self, unsigned char* result)
{
    *result = self->value;
}
}   // namespace f4m_1422cfad0

// @f4 0x1422cfad0
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint::fixedGet   as3_obj_vec_vector_uint.cpp:169
namespace f4m_1422cfae0 {
struct Record_1422cfae0
{
    unsigned char unknown[0x48];
    unsigned char value;
};

void fl_vec_Vector_uint_fixedGet(const Record_1422cfae0* self, unsigned char* result)
{
    *result = self->value;
}
}   // namespace f4m_1422cfae0

// @f4 0x1422cfae0
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_String::fixedSet   as3_obj_vec_vector_string.cpp:162
namespace f4m_1422cfaf0 {
struct Record_1422cfaf0
{
    unsigned char unknown[0x48];
    unsigned char value;
};

void fl_vec_Vector_String_fixedSet(Record_1422cfaf0* self, void*, unsigned char value)
{
    self->value = value;
}
}   // namespace f4m_1422cfaf0

// @f4 0x1422cfaf0
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_double::fixedSet   as3_obj_vec_vector_double.cpp:162
namespace f4m_1422cfb00 {
struct Record_1422cfb00
{
    unsigned char unknown[0x48];
    unsigned char value;
};

void fl_vec_Vector_double_fixedSet(Record_1422cfb00* self, void*, unsigned char value)
{
    self->value = value;
}
}   // namespace f4m_1422cfb00

// @f4 0x1422cfb00
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_int::fixedSet   as3_obj_vec_vector_int.cpp:162
namespace f4m_1422cfb10 {
struct Record_1422cfb10
{
    unsigned char unknown[0x48];
    unsigned char value;
};

void fl_vec_Vector_int_fixedSet(Record_1422cfb10* self, void*, unsigned char value)
{
    self->value = value;
}
}   // namespace f4m_1422cfb10

// @f4 0x1422cfb10
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_object::fixedSet   as3_obj_vec_vector_object.cpp:163
namespace f4m_1422cfb20 {
struct Record_1422cfb20
{
    unsigned char unknown[0x48];
    unsigned char value;
};

void fl_vec_Vector_object_fixedSet(Record_1422cfb20* self, void*, unsigned char value)
{
    self->value = value;
}
}   // namespace f4m_1422cfb20

// @f4 0x1422cfb20
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint::fixedSet   as3_obj_vec_vector_uint.cpp:162
namespace f4m_1422cfb30 {
struct Record_1422cfb30
{
    unsigned char unknown[0x48];
    unsigned char value;
};

void fl_vec_Vector_uint_fixedSet(Record_1422cfb30* self, void*, unsigned char value)
{
    self->value = value;
}
}   // namespace f4m_1422cfb30

// @f4 0x1422cfb30
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_String::lengthGet   as3_obj_vec_vector_string.cpp:149
namespace f4m_1422cfb40 {
// Same code as 0x1422cfb80 (matched). Original name unknown.

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {

class Object {
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
};

namespace fl_vec {

template <typename T>
class VectorBase {
public:
    T* Data;
    unsigned Count;
    unsigned Capacity;
    void* unk50;
    void* unk58;
    unsigned long Length;
    unsigned long unk64;
    unsigned long unk68;
    unsigned long unk6c;
    void* unk70;
};

class Vector_uint : public Object {
public:
    VectorBase<unsigned long> V;
    void fl_vec_Vector_String_lengthGet(unsigned long& result);
};

void Vector_uint::fl_vec_Vector_String_lengthGet(unsigned long& result)
{
    result = V.Length;
}

}
}
}
}
}
}   // namespace f4m_1422cfb40

// @f4 0x1422cfb40
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_double::lengthGet   as3_obj_vec_vector_double.cpp:149
namespace f4m_1422cfb50 {
// src: PC_PDB_2019 0x1422cfb50

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl_vec {

class Vector_object
{
public:
    struct VectorBase
    {
        unsigned char unk00[0x20];
        unsigned long Size;
    };

    unsigned char unk00[0x40];
    VectorBase V;

    void lengthGet(unsigned long& result);
};

} // namespace fl_vec
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

void Scaleform::GFx::AS3::Instances::fl_vec::Vector_object::lengthGet(unsigned long& result)
{
    result = V.Size;
}
}   // namespace f4m_1422cfb50

// @f4 0x1422cfb50
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_int::lengthGet   as3_obj_vec_vector_int.cpp:149
namespace f4m_1422cfb60 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl_vec {

// Vector_int: 120 bytes; the vector data (VectorBase<long> V) starts at 64 and
// the element count lives at 96.
class Vector_int {
public:
    void lengthGet(unsigned long& result);

private:
    unsigned long unk00, unk04, unk08, unk0C;
    unsigned long unk10, unk14, unk18, unk1C;
    unsigned long unk20, unk24, unk28, unk2C;
    unsigned long unk30, unk34, unk38, unk3C;
    unsigned long unk40, unk44, unk48, unk4C;
    unsigned long unk50, unk54, unk58, unk5C;
    unsigned long length; // 0x60
};

} // namespace fl_vec
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x1422cfb60
void Scaleform::GFx::AS3::Instances::fl_vec::Vector_int::lengthGet(unsigned long& result)
{
    result = length;
}
}   // namespace f4m_1422cfb60

// @f4 0x1422cfb60
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_object::lengthGet   as3_obj_vec_vector_object.cpp:150
namespace f4m_1422cfb70 {
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_vec {
class Vector_uint { public: unsigned __int64 prefix[12]; unsigned long length; void lengthGet(unsigned long& result); };
// src: PC_PDB_2019 0x1422cfb70
void Vector_uint::lengthGet(unsigned long& result) { result = length; }
} } } } }
}   // namespace f4m_1422cfb70

// @f4 0x1422cfb70
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint::lengthGet   as3_obj_vec_vector_uint.cpp:149
namespace f4m_1422cfb80 {
// src: PC_PDB_2019 0x1422cfb80
namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {

class Object {
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
};

namespace fl_vec {

template <typename T>
class VectorBase {
public:
    T* Data;
    unsigned Count;
    unsigned Capacity;
    void* unk50;
    void* unk58;
    unsigned long Length;
    unsigned long unk64;
    unsigned long unk68;
    unsigned long unk6c;
    void* unk70;
};

class Vector_uint : public Object {
public:
    VectorBase<unsigned long> V;
    void fl_vec_Vector_uint_lengthGet(unsigned long& result);
};

void Vector_uint::fl_vec_Vector_uint_lengthGet(unsigned long& result)
{
    result = V.Length;
}

} // namespace fl_vec
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1422cfb80

// @f4 0x1422cfb80
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_String::lengthSet   as3_obj_vec_vector_string.cpp:155
namespace f4m_1422cfb90 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform
{
template <class T>
class Ptr
{
public:
    T* pointer;
};

namespace GFx
{
struct ASStringNode;

namespace AS3
{
class CheckResult
{
public:
    uint8_t unknown000[0x4];
};

template <class T>
class VectorBase
{
public:
    CheckResult Resize(uint64_t count);
};

struct Value
{
    uint8_t unknown000[0x10];
};

namespace Instances
{
namespace fl_vec
{
class Vector_String
{
public:
    uint8_t unknown000[0x40];
    VectorBase<Ptr<ASStringNode> > V;

    void fl_vec_Vector_String_lengthSet(const Value& result, unsigned long value);
};

}
}
}
}
}

void Scaleform::GFx::AS3::Instances::fl_vec::Vector_String::fl_vec_Vector_String_lengthSet(const Value& result, unsigned long value)
{
    V.Resize(value);
}
}   // namespace f4m_1422cfb90

// @f4 0x1422cfba0
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_double::lengthSet   as3_obj_vec_vector_double.cpp:155
namespace f4m_1422cfbb0 {
// src: PC_PDB_2019 0x1422cfbb0
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_double::lengthSet
// Sets the length of the vector, ignoring the resize check result.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
    class Value
    {
    public:
        unsigned long Flags;            // 0x00
        unsigned __int64 m_bonus[3];    // 0x08
    };

    class CheckResult
    {
    public:
        int m_result;
    };

    template <typename T>
    class VectorBase
    {
    public:
        CheckResult Resize(unsigned __int64 size);
    };

    namespace Instances
    {
    namespace fl_vec
    {
        class Vector_double
        {
        public:
            void lengthSet(Value const& result, unsigned long value);

        private:
            unsigned char m_inheritedState[0x40];
            VectorBase<double> V;   // 0x40
        };
    }
    }
}
}
}

void Scaleform::GFx::AS3::Instances::fl_vec::Vector_double::lengthSet(Scaleform::GFx::AS3::Value const& result, unsigned long value)
{
    V.Resize(value);
}
}   // namespace f4m_1422cfbb0

// @f4 0x1422cfbe0
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_object::lengthSet   as3_obj_vec_vector_object.cpp:156
namespace f4m_1422cfbf0 {
namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            class Value
            {
            public:
                unsigned long m_flags;  // 0x00
            };

            class CheckResult
            {
            public:
                unsigned int m_code;  // 0x00
            };

            template <class T>
            class VectorBase
            {
            public:
                CheckResult Resize(unsigned __int64 size);
            };
        }
    }
}

void fl_vec_Vector_object_lengthSet(void* pThis, const Scaleform::GFx::AS3::Value& result, unsigned int value)
{
    ((Scaleform::GFx::AS3::VectorBase<Scaleform::GFx::AS3::Value>*)((char*)pThis + 0x40))->Resize(value);
}
}   // namespace f4m_1422cfbf0
