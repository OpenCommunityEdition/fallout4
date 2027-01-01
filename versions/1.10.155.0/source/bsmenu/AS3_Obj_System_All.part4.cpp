#include "f4_common.h"
#include <new>
#include <string.h>

// @f4 0x1422a9060
// Scaleform::GFx::AS3::Instances::fl_system::ApplicationDomain::ApplicationDomain   as3_obj_system_applicationdomain.cpp:45
namespace f4m_1422a9070 {
struct Object_1422a9070
{
    const void* vtable;          
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
    uint64_t unk30;
    uint64_t unk38;
    void* unk40;
};

struct Inner_1422a9070
{
    char unk00[0x80];
    void* unk80;
};

struct Result_1422a9070
{
    char unk00[0x20];
    uint32_t flags;
};

extern const char DAT_142ee3d50;

void fl_Object_ctor_3(Object_1422a9070* self);
void* AS3_VM_GetFrameAppDomain(void* arg);

Object_1422a9070* fl_system_ApplicationDomain_ctor_4(Object_1422a9070* self)
{
    fl_Object_ctor_3(self);

    const void* vtableValue = &DAT_142ee3d50;
    self->vtable = vtableValue;

    void* childSource = ((Inner_1422a9070*)self->unk28)->unk80;
    Result_1422a9070* result = (Result_1422a9070*)AS3_VM_GetFrameAppDomain(childSource);
    void* storedResult = result;
    self->unk40 = storedResult;

    if (result)
    {
        uint32_t* flagPtr = &result->flags;
        uint32_t newFlags = *flagPtr + 1;
        newFlags = newFlags & 0x8fbfffff;
        *flagPtr = newFlags;
    }

    return self;
}
}   // namespace f4m_1422a9070

// @f4 0x1422a9670
// Scaleform::GFx::AS3::Instances::fl_system::ApplicationDomain::~ApplicationDomain
namespace f4m_1422a9680 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x40];
    Object2* m40; // +0x40
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

void AS3_Instance_dtor(void*);
void* AS3_RefCountBaseGC_ReleaseInternal(void*);

void fl_system_ApplicationDomain_dtor(Object* apArg1)
{
    if (apArg1->m40 != 0)
    {
        if ((((unsigned __int64)apArg1->m40) & 1) != 0)
        {
            apArg1->m40 = (Object2*)((uint8_t*)apArg1->m40 - 1);
            AS3_Instance_dtor(apArg1);
            return;
        }
        if ((apArg1->m40->m20 & 0x3fffff) != 0)
        {
            void* value = apArg1->m40;
            apArg1->m40->m20 = apArg1->m40->m20 - 1;
            AS3_RefCountBaseGC_ReleaseInternal(value);
        }
    }
    AS3_Instance_dtor(apArg1);
}
}   // namespace f4m_1422a9680

// @f4 0x1422a9c50
// Scaleform::GFx::AS3::Instances::fl_system::ApplicationDomain::`scalar deleting destructor'
namespace f4m_1422a9c60 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x40];
    Object2* m40; // +0x40
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20; // +0x20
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
void AS3_Instance_dtor(void*);
void AS3_RefCountBaseGC_ReleaseInternal(void*, int);

void* fl_system_ApplicationDomain_scalar_deleting_destructor_3(Object* apArg1, int apArg2)
{
    if (apArg1->m40 != 0)
    {
        if ((((unsigned __int64)apArg1->m40) & 1) != 0)
        {
            apArg1->m40 = (Object2*)((uint8_t*)apArg1->m40 - 1);
        }
        else
        {
            if ((apArg1->m40->m20 & 0x3fffff) != 0)
            {
                void* value2 = apArg1->m40;
                apArg1->m40->m20 = apArg1->m40->m20 - 1;
                AS3_RefCountBaseGC_ReleaseInternal(value2, apArg2);
            }
        }
    }
    AS3_Instance_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422a9c60

// @f4 0x1422aa6c0
// Scaleform::GFx::AS3::InstanceTraits::fl_system::ApplicationDomain::MakeInstanceS   as3_obj_system_applicationdomain.h:164
namespace f4m_1422aa6d0 {
// src: PC_PDB_2019 0x1422aa6d0 (declaration types; members are read and written at byte offsets)

struct VM1422aa6d0;
struct Domain1422aa6d0 { uint8_t pad00[0x20]; uint32_t RefCount; void AddRef() { RefCount = (RefCount + 1) & 0x8fbfffffu; } };
struct Traits1422aa6d0 {
    uint8_t pad00[0x80];
    VM1422aa6d0* pVM;
    VM1422aa6d0& GetVM() const { return *pVM; }
};
extern const void* const DAT_142ee3d50[];
Domain1422aa6d0* AS3_VM_GetFrameAppDomain(VM1422aa6d0&) throw();
uint8_t* AS3_Traits_Alloc(uint8_t*);
void fl_Object_ctor_3(void*, uint8_t*) throw();

struct Base1422aa6d0 {
    const void* vt;
    uint8_t pad08[0x20];
    Traits1422aa6d0* pTraits;
    uint8_t pad30[0x10];
    Base1422aa6d0(uint8_t* t) { fl_Object_ctor_3(this, t); }
    Traits1422aa6d0& GetTraits() const { return *pTraits; }
    VM1422aa6d0& GetVM() const { return GetTraits().GetVM(); }
};
struct Obj1422aa6d0 : Base1422aa6d0 {
    Domain1422aa6d0* VMDomain;
    Obj1422aa6d0(uint8_t* t) : Base1422aa6d0(t) {
        vt = DAT_142ee3d50;
        VMDomain = AS3_VM_GetFrameAppDomain(GetVM());
        if (VMDomain) VMDomain->AddRef();
    }
};

uint8_t* fl_system_ApplicationDomain_MakeInstanceS(uint8_t* self, uint8_t* a1, uint8_t* a2)
{
    Obj1422aa6d0* r0 = new (AS3_Traits_Alloc(a2)) Obj1422aa6d0(a2);
    *(Obj1422aa6d0**)(a1) = r0;
    return a1;
}
}   // namespace f4m_1422aa6d0

// @f4 0x1422aa760
// Scaleform::GFx::AS3::InstanceTraits::fl_system::ApplicationDomain::MakeObject   as3_obj_system_applicationdomain.cpp:132
namespace f4m_1422aa770 {
// src: PC_PDB_2019 0x1422aa770 (declaration types; members are read and written at byte offsets)

extern uint8_t DAT_142ee3d50[];
uint8_t* AS3_Traits_Alloc(uint8_t*);
uint8_t* AS3_VM_GetFrameAppDomain(uint8_t*);
void AS3_Value_Pick(uint8_t*, uint8_t*);
void fl_Object_ctor_3(uint8_t*, uint8_t*);

void fl_system_ApplicationDomain_MakeObject(uint8_t* self, uint8_t* a1, uint8_t* a2)
{
    uint8_t* v0;
    uint8_t* v1;
    uint8_t* v2;
    uint8_t* r0;
    uint64_t t1;
    uint64_t t2;
    uint8_t* r3;
    r0 = AS3_Traits_Alloc(a2);
    if (((uint64_t)r0 != (uint64_t)0)) {
        fl_Object_ctor_3(r0, a2);
        *(uint64_t*)(r0) = (uint64_t)DAT_142ee3d50;
        t1 = *(uint64_t*)(r0 + 0x28);
        t2 = *(uint64_t*)((uint8_t*)(uint8_t*)t1 + 0x80);
        r3 = AS3_VM_GetFrameAppDomain((uint8_t*)t2);
        *(uint64_t*)(r0 + 0x40) = (uint64_t)r3;
        if (((uint64_t)r3 != (uint64_t)0)) {
            *(uint32_t*)(r3 + 0x20) = ((*(uint32_t*)(r3 + 0x20) + 1) & 0x8fbfffffu);
            v0 = r3;
        } else {
            v0 = 0;
        }
        v1 = r0;
        v2 = v0;
    } else {
        v1 = 0;
        v2 = 0;
    }
    AS3_Value_Pick(a1, v1);
}
}   // namespace f4m_1422aa770

// @f4 0x1422aab90
// Scaleform::GFx::AS3::Classes::fl_system::ApplicationDomain::currentDomainGet   as3_obj_system_applicationdomain.cpp:150
namespace f4m_1422aaba0 {
// src: PC_PDB_2019 0x1422aaba0 (declaration types; members are read and written at byte offsets)

extern uint8_t DAT_142ee3d50[];
uint8_t* AS3_Traits_Alloc(uint8_t*);
uint8_t* AS3_VM_GetFrameAppDomain(uint8_t*);
uint8_t* AS3_SPtr_SetPtr(uint8_t*, uint8_t*);
void AS3_RefCountBaseGC_ReleaseInternal(uint8_t*);
void fl_Object_ctor_3(uint8_t*, uint8_t*);

void fl_system_ApplicationDomain_currentDomainGet(uint8_t* self, uint8_t* a1)
{
    uint8_t* v0;
    uint8_t* v1;
    uint8_t* v2;
    uint64_t t0;
    uint64_t t1;
    uint8_t* r2;
    uint64_t t3;
    uint64_t t4;
    uint8_t* r5;
    uint64_t t6;
    uint64_t t7;
    uint64_t t8;
    uint64_t t9;
    uint64_t t10;
    t0 = *(uint64_t*)(self + 0x28);
    t1 = *(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0xc8);
    r2 = AS3_Traits_Alloc((uint8_t*)t1);
    if (((uint64_t)r2 != (uint64_t)0)) {
        fl_Object_ctor_3(r2, (uint8_t*)t1);
        *(uint64_t*)(r2) = (uint64_t)DAT_142ee3d50;
        t3 = *(uint64_t*)(r2 + 0x28);
        t4 = *(uint64_t*)((uint8_t*)(uint8_t*)t3 + 0x80);
        r5 = AS3_VM_GetFrameAppDomain((uint8_t*)t4);
        *(uint64_t*)(r2 + 0x40) = (uint64_t)r5;
        if (((uint64_t)r5 != (uint64_t)0)) {
            *(uint32_t*)(r5 + 0x20) = ((*(uint32_t*)(r5 + 0x20) + 1) & 0x8fbfffffu);
            v0 = r5;
        } else {
            v0 = 0;
        }
        v1 = v0;
        v2 = r2;
    } else {
        v1 = 0;
        v2 = 0;
    }
    t6 = *(uint64_t*)(a1);
    if (((uint64_t)v2 != t6)) {
        if ((t6 != (uint64_t)0)) {
            if (((uint8_t)((uint8_t)t6 & (uint8_t)0x1) != (uint8_t)0x0)) {
                *(uint64_t*)(a1) = (t6 + 0xffffffffffffffffull);
            } else {
                if (((*(uint32_t*)((uint8_t*)(uint8_t*)t6 + 0x20) & 0x3fffff) != 0)) {
                    *(uint32_t*)((uint8_t*)(uint8_t*)t6 + 0x20) = (*(uint32_t*)((uint8_t*)(uint8_t*)t6 + 0x20) - 1);
                    AS3_RefCountBaseGC_ReleaseInternal((uint8_t*)t6);
                }
            }
        }
        *(uint64_t*)(a1) = (uint64_t)v2;
    }
    t7 = *(uint64_t*)(self + 0x28);
    t8 = *(uint64_t*)(a1);
    t9 = *(uint64_t*)((uint8_t*)(uint8_t*)t7 + 0x80);
    t10 = *(uint64_t*)((uint8_t*)(uint8_t*)t9 + 0x1a0);
    AS3_SPtr_SetPtr((uint8_t*)(t8 + (uint64_t)0x40), (uint8_t*)t10);
}
}   // namespace f4m_1422aaba0

// @f4 0x1422aaf00
// Scaleform::GFx::AS3::Classes::fl_system::System::exit   as3_obj_system_system.cpp:116
namespace f4m_1422aaf10 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct Object_1422aaf10;
struct Object2_1422aaf10;
struct Object3_1422aaf10;
struct Object4_1422aaf10;
struct Object5_1422aaf10;

struct Object_1422aaf10
{
    uint8_t pad0[0x28];
    Object2_1422aaf10* m28; // +0x28
};

struct Object2_1422aaf10
{
    uint8_t pad0[0x80];
    Object3_1422aaf10* m80; // +0x80
};

struct Object3_1422aaf10
{
    uint8_t pad0[0x2d0];
    Object4_1422aaf10* m2d0; // +0x2d0
};

struct Object4_1422aaf10
{
    uint8_t pad0[0x10];
    Object5_1422aaf10* m10; // +0x10
};

struct Object5_1422aaf10
{
    uint8_t pad0[0x2f80];
    int m2f80; // +0x2f80
};


void* fl_system_System_exit(Object_1422aaf10* apArg1)
{
    void* value = apArg1->m28->m80->m2d0;
    apArg1->m28->m80->m2d0->m10->m2f80 |= 0x200000;
    return value;
}
}   // namespace f4m_1422aaf10

// @f4 0x1422aaf30
// Scaleform::GFx::AS3::Classes::fl_system::System::gc   as3_obj_system_system.cpp:123
namespace f4m_1422aaf40 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct Object_1422aaf40;
struct Object2_1422aaf40;
struct Object3_1422aaf40;
struct Object4_1422aaf40;

struct Object_1422aaf40
{
    uint8_t pad0[0x28];
    Object2_1422aaf40* m28; // +0x28
};

struct Object2_1422aaf40
{
    uint8_t pad0[0x80];
    Object3_1422aaf40* m80; // +0x80
};

struct Object3_1422aaf40
{
    uint8_t pad0[0x18];
    Object4_1422aaf40* m18; // +0x18
};

struct Object4_1422aaf40
{
    uint8_t pad0[0xe0];
    int me0; // +0xe0
};


void* fl_system_System_gc(Object_1422aaf40* apArg1)
{
    void* value = apArg1->m28->m80->m18;
    apArg1->m28->m80->m18->me0 = 0x28;
    return value;
}
}   // namespace f4m_1422aaf40

// @f4 0x1422ab0f0
// Scaleform::GFx::AS3::Instances::fl_system::ApplicationDomain::hasDefinition   as3_obj_system_applicationdomain.cpp:78
namespace f4m_1422ab100 {
struct TextEntry_1422ab100 {
    const char* text;                          
};

struct StringHolder_1422ab100 {
    TextEntry_1422ab100* entry;                
};

struct StringView_1422ab100 {
    const char* text;                          
    uint64_t length;                           
};

struct Helper_1422ab100 {
    uint64_t unk00;                            
    uint64_t unk08;                            
    uint64_t unk10;                            
    uint64_t unk18;                            
    uint64_t unk20;                            
    uint64_t unk28;                            
    uint64_t unk30;                            
    uint64_t unk38;                            
    uint64_t unk40;                            
    uint64_t unk48;                            
    uint64_t unk50;                            
    uint64_t unk58;                            
    uint64_t unk60;                            
    uint64_t unk68;                            
    uint64_t unk70;                            
    uint64_t unk78;                            
    void* arg;                                 
};

struct Context_1422ab100 {
    uint64_t unk00;                            
    uint64_t unk08;                            
    uint64_t unk10;                            
    uint64_t unk18;                            
    uint64_t unk20;                            
    Helper_1422ab100* helper;                  
    uint64_t unk30;                            
    uint64_t unk38;                            
    void* lookup;                              
};

struct RefObject_1422ab100 {
    uint64_t unk00;                            
    uint64_t unk08;                            
    uint64_t unk10;                            
    uint64_t unk18;                            
    uint32_t refCount;                         
    uint32_t unk24;                            
};

struct Variant_1422ab100 {
    int32_t bits;                              
    uint64_t value;                            
    uint64_t extra;                            
};

struct Result_1422ab100 {
    uint64_t unk00;                            
    uintptr_t handle;                          
    Variant_1422ab100 variant;                 
};

void* AS3_Multiname_ctor(Result_1422ab100* out, void* arg, const StringView_1422ab100* view);
void* AS3_VMAppDomain_GetClassTrait(void* lookup, void* intermediate);
void AS3_Value_ReleaseWeakRef(Variant_1422ab100* variant);
void AS3_Value_ReleaseInternal(Variant_1422ab100* variant);
void AS3_RefCountBaseGC_ReleaseInternal(RefObject_1422ab100* object);

void fl_system_ApplicationDomain_hasDefinition(Context_1422ab100* context, bool* result, StringHolder_1422ab100* stringHolder)
{
    const char* text = stringHolder->entry->text;
    StringView_1422ab100 view;
    view.text = text;
    if (text)
        view.length = strlen(text);
    else
        view.length = 0;

    Result_1422ab100 value;
    Helper_1422ab100* helper = context->helper;
    void* lookup = context->lookup;
    void* helperArgument = helper->arg;
    void* intermediate = AS3_Multiname_ctor(&value, helperArgument, &view);
    void* found = AS3_VMAppDomain_GetClassTrait(lookup, intermediate);
    int bits = value.variant.bits;
    *result = found != 0;

    if ((bits & 0x1f) > 9) {
        if ((uint8_t)((uint32_t)bits >> 9) & 1)
            AS3_Value_ReleaseWeakRef(&value.variant);
        else
            AS3_Value_ReleaseInternal(&value.variant);
    }

    uintptr_t handle = value.handle;
    if (handle != 0 && !(handle & 1)) {
        RefObject_1422ab100* object = reinterpret_cast<RefObject_1422ab100*>(handle);
        uint32_t count = object->refCount;
        if ((count & 0x3fffff) != 0) {
            object->refCount = count - 1;
            AS3_RefCountBaseGC_ReleaseInternal(object);
        }
    }
}
}   // namespace f4m_1422ab100

// @f4 0x1422ab1e0
// Scaleform::GFx::AS3::Classes::fl_system::Capabilities::hasIMEGet   as3_obj_system_capabilities.cpp:76
namespace f4m_1422ab1f0 {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern void Scaleform_RefCountImpl_Release(uint64_t);

void fl_system_Capabilities_hasIMEGet(int64_t argument1,uint64_t argument2)
{
  int64_t value1;

  value1 = *(int64_t *)
           (*(int64_t *)(*(int64_t *)(*(int64_t *)(argument1 + 0x28) + 0x80) + 0x2d0) + 0x10);
  value1 = ((Callback2R)(*(uint64_t *)(*(int64_t *)(value1 + 0x10) + 0x18)))((uint64_t)(value1 + 0x10), (uint64_t)(0x1b));
  if (value1 != 0) {
    Scaleform_RefCountImpl_Release((uint64_t)(value1));
  }
  *(bool *)argument2 = value1 != 0;
  return;
}
}   // namespace f4m_1422ab1f0

// @f4 0x1422ab470
// Scaleform::GFx::AS3::Instances::fl_system::ApplicationDomain::parentDomainGet   as3_obj_system_applicationdomain.cpp:51
namespace f4m_1422ab480 {
// rewrite: vol (insights L0646)

// src: PC_PDB_2019 0x1422ab480 (declaration types; members are read and written at byte offsets)

extern uint8_t DAT_142ee3d50[];
uint64_t AS3_VMAppDomain_GetParent(uint64_t);
uint8_t* AS3_Traits_Alloc(uint8_t*);
uint8_t* AS3_VM_GetFrameAppDomain(uint8_t*);
uint8_t* fl_Object_ctor_3(uint8_t*, uint8_t*);
uint8_t* AS3_SPtr_SetPtr(uint8_t*, uint8_t*);
void AS3_RefCountBaseGC_ReleaseInternal(uint8_t*);

struct Vol1422ab480_0_uint64_t
{
    uint64_t volatile f;
};

void fl_system_ApplicationDomain_parentDomainGet(uint8_t* self, uint8_t* a1)
{
    uint8_t* v0;
    uint8_t* v1;
    uint8_t* v2;
    uint64_t t0;
    uint64_t r1;
    uint64_t t2;
    uint64_t t3;
    uint8_t* r4;
    uint64_t t5;
    uint64_t t6;
    uint8_t* r7;
    uint64_t t8;
    t0 = *(uint64_t*)(self + 0x40);
    r1 = AS3_VMAppDomain_GetParent(t0);
    if ((r1 == (uint64_t)0)) {
        t2 = *(uint64_t*)(a1);
        if ((t2 != (uint64_t)0)) {
            if (((uint8_t)((uint8_t)t2 & (uint8_t)0x1) != (uint8_t)0x0)) {
                ((Vol1422ab480_0_uint64_t*)(a1))->f = (t2 + 0xffffffffffffffffull);
                *(uint64_t*)(a1) = (uint64_t)0;
                return;
            } else {
                if (((*(uint32_t*)((uint8_t*)(uint8_t*)t2 + 0x20) & 0x3fffff) != 0)) {
                    *(uint32_t*)((uint8_t*)(uint8_t*)t2 + 0x20) = (*(uint32_t*)((uint8_t*)(uint8_t*)t2 + 0x20) - 1);
                    AS3_RefCountBaseGC_ReleaseInternal((uint8_t*)t2);
                }
                *(uint64_t*)(a1) = (uint64_t)0;
                return;
            }
        } else {
            return;
        }
    } else {
        t3 = *(uint64_t*)(self + 0x28);
        r4 = AS3_Traits_Alloc((uint8_t*)t3);
        if (((uint64_t)r4 != (uint64_t)0)) {
            fl_Object_ctor_3(r4, (uint8_t*)t3);
            t5 = *(uint64_t*)(r4 + 0x28);
            *(uint64_t*)(r4) = (uint64_t)DAT_142ee3d50;
            t6 = *(uint64_t*)((uint8_t*)(uint8_t*)t5 + 0x80);
            r7 = AS3_VM_GetFrameAppDomain((uint8_t*)t6);
            *(uint64_t*)(r4 + 0x40) = (uint64_t)r7;
            if (((uint64_t)r7 != (uint64_t)0)) {
                *(uint32_t*)(r7 + 0x20) = ((*(uint32_t*)(r7 + 0x20) + 1) & 0x8fbfffffu);
                v0 = r7;
            } else {
                v0 = 0;
            }
            v1 = r4;
            v2 = v0;
        } else {
            v1 = 0;
            v2 = 0;
        }
        t8 = *(uint64_t*)(a1);
        if (((uint64_t)v1 != t8)) {
            if ((t8 != (uint64_t)0)) {
                if (((uint8_t)((uint8_t)t8 & (uint8_t)0x1) != (uint8_t)0x0)) {
                    *(uint64_t*)(a1) = (t8 + 0xffffffffffffffffull);
                } else {
                    if (((*(uint32_t*)((uint8_t*)(uint8_t*)t8 + 0x20) & 0x3fffff) != 0)) {
                        *(uint32_t*)((uint8_t*)(uint8_t*)t8 + 0x20) = (*(uint32_t*)((uint8_t*)(uint8_t*)t8 + 0x20) - 1);
                        AS3_RefCountBaseGC_ReleaseInternal((uint8_t*)t8);
                    }
                }
            }
            *(uint64_t*)(a1) = (uint64_t)v1;
        }
        AS3_SPtr_SetPtr((uint8_t*)(*(uint64_t*)(a1) + (uint64_t)0x40), (uint8_t*)r1);
        return;
    }
}
}   // namespace f4m_1422ab480

// @f4 0x1422ab600
// Scaleform::GFx::AS3::Classes::fl_system::Capabilities::playerTypeGet   as3_obj_system_capabilities.cpp:184
namespace f4m_1422ab610 {
struct RefObject_1422a5590;

struct RefCounted_1422ab610 {
    uint8_t unk00[0x18];
    int refCount;
};

struct Inner_1422ab610 {
    uint8_t unk00[0x10];
    uint8_t* unk10;
};

struct Middle_1422ab610 {
    uint8_t unk00[0x80];
    Inner_1422ab610* unk80;
};

struct Outer_1422ab610 {
    uint8_t unk00[0x28];
    Middle_1422ab610* unk28;
};

RefCounted_1422ab610* GFx_ASStringManager_CreateConstStringNode(void* manager, const char* name, int a3, int a4);
void GFx_ASStringNode_ReleaseNode(RefObject_1422a5590*);

void fl_system_Capabilities_playerTypeGet(Outer_1422ab610* outer, RefCounted_1422ab610** slot)
{
    Middle_1422ab610* middle = outer->unk28;
    Inner_1422ab610* inner = middle->unk80;
    void* manager = *(void**)(inner->unk10 + 0x208);

    RefCounted_1422ab610* result = GFx_ASStringManager_CreateConstStringNode(manager, "StandAlone", 10, 0);
    result->refCount += 2;

    RefCounted_1422ab610* previous = *slot;
    if (--previous->refCount == 0)
        GFx_ASStringNode_ReleaseNode((RefObject_1422a5590*)previous);

    *slot = result;

    if (--result->refCount == 0)
        GFx_ASStringNode_ReleaseNode((RefObject_1422a5590*)result);
}
}   // namespace f4m_1422ab610

// @f4 0x142b22010
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   sf_hash.h:1209
namespace f4m_142b22020 {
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
}   // namespace f4m_142b22020
