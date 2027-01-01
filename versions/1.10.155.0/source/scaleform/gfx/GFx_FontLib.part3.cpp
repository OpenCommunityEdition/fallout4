#include "f4_common.h"
#include <string.h>
#include <intrin.h>

// @f4 0x1422e84f0
// Scaleform::GFx::DefaultFontLibNameState::DefaultFontLibNameState   gfx_fontlib.h:99
namespace f4m_1422e8500 {
extern uint8_t DAT_142d274a0;
extern uint8_t DAT_142ee8510;

struct Child_1422e8500 {
    uint64_t unk00;
    uint64_t unk08;
};

struct Object_1422e8500 {
    void* vptr;
    volatile uint32_t refCount;
    uint32_t unk0c;
    uint32_t statId;
    uint32_t unk14;
    Child_1422e8500 child;
};

void Scaleform_StringLH_ctor(Child_1422e8500* child);

Object_1422e8500* GFx_DefaultFontLibNameState_ctor(Object_1422e8500* self)
{
    self->vptr = &DAT_142d274a0;
    self->refCount = 1;
    self->statId = 0x15;
    self->vptr = &DAT_142ee8510;
    Scaleform_StringLH_ctor(&self->child);
    return self;
}
}   // namespace f4m_1422e8500

// @f4 0x1422e85c0
// Scaleform::GFx::FontLibImpl::FontLibImpl
namespace f4m_1422e85d0 {
// src: PC_PDB_2019 0x1422e85d0
struct StringStub
{
    unsigned char pad[8];
};

extern "C" void Scaleform_String_ctor_2(StringStub* self);

struct FontLibStub
{
    uint64_t data;
    uint64_t sizeAndCapacity;
    uint64_t spare;
    StringStub file;
};

FontLibStub* GFx_FontLibImpl_ctor(FontLibStub* self)
{
    self->data = 0;
    self->sizeAndCapacity = 0;
    self->spare = 0;
    Scaleform_String_ctor_2(&self->file);
    return self;
}
}   // namespace f4m_1422e85d0

// @f4 0x1422e8720
// Scaleform::GFx::DefaultFontLibNameState::~DefaultFontLibNameState   gfx_fontlib.h:100
namespace f4m_1422e8730 {
extern void* DAT_142ee8510;
extern void* DAT_142eb8ff8;
extern void* Scaleform_Memory_pGlobalHeap;

void Scaleform_RefCountImplCore_dtor(void* self);

struct State_1422e8730
{
    void* vtable;      
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;    
};

void GFx_DefaultFontLibNameState_dtor(State_1422e8730* self)
{
    uint64_t* ref = (uint64_t*)((uintptr_t)self->unk18 & ~(uintptr_t)3);
    self->vtable = &DAT_142ee8510;

    if (_InterlockedDecrement((long*)((char*)ref + 8)) == 0)
    {
        void* mgr = Scaleform_Memory_pGlobalHeap;
        void** vtbl = *(void***)mgr;
        ((void(__fastcall*)(void*))vtbl[12])(mgr);
    }

    self->vtable = &DAT_142eb8ff8;
    Scaleform_RefCountImplCore_dtor(self);
}
}   // namespace f4m_1422e8730

// @f4 0x1422e8770
// Scaleform::GFx::FontLib::~FontLib   gfx_fontlib.cpp:60
namespace f4m_1422e8780 {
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
extern unsigned char DAT_142ee8500[];
void Scaleform_RefCountImplCore_dtor(Object*);
void GFx_FontLibImpl_dtor(void*);

void GFx_FontLib_dtor(Object* apArg1)
{
    void* value = apArg1->m18;
    apArg1->m0 = DAT_142ee8500;
    if (value != 0)
    {
        GFx_FontLibImpl_dtor(value);
        Scaleform_Memory_pGlobalHeap->vf12(value);
    }
    apArg1->m0 = DAT_142eb8ff8;
    Scaleform_RefCountImplCore_dtor(apArg1);
}
}   // namespace f4m_1422e8780

// @f4 0x1422e87d0
// Scaleform::GFx::FontLibImpl::~FontLibImpl
namespace f4m_1422e87e0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0; // +0x0
    unsigned __int64 m8; // +0x8
    uint8_t pad10[0x8];
    void* m18; // +0x18
};

struct Object2
{
    uint8_t pad0[0x8];
    int m8; // +0x8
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

struct Object4
{
    void* m0; // +0x0
};


extern Object3* Scaleform_Memory_pGlobalHeap;
void GFx_Resource_Release(void*);

void GFx_FontLibImpl_dtor(Object* apArg1)
{
    Object2* sub = (Object2*)(((unsigned __int64)apArg1->m18) & 0xfffffffffffffffc);
    if (_InterlockedDecrement((long*)&sub->m8) == 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(sub);
    }
    unsigned __int64 value2 = apArg1->m8;
    void* value4 = (uint8_t*)apArg1->m0 + (apArg1->m8 - 1) * 8;
    Object4* cur = (Object4*)value4;
    unsigned __int64 cur2 = value2;
    while ((cur2) != 0)
    {
        if (cur->m0 != 0)
        {
            GFx_Resource_Release(cur->m0);
        }
        cur = (Object4*)((uint8_t*)cur - 0x8);
        cur2 = cur2 - 1;
    }
    if (apArg1->m0 != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1->m0);
    }
}
}   // namespace f4m_1422e87e0

// @f4 0x1422e8850
// Scaleform::GFx::FontLib::FontResult::~FontResult   gfx_fontlib.cpp:108
namespace f4m_1422e8860 {
void GFx_Resource_Release(void* ptr);

struct Object_1422e8860
{
    void* first;   
    void* second;  
};

void FontLib_FontResult_dtor(Object_1422e8860* self)
{
    if (self->first)
        GFx_Resource_Release(self->first);
    if (self->second)
        GFx_Resource_Release(self->second);
}
}   // namespace f4m_1422e8860

// @f4 0x1422e89a0
// Scaleform::GFx::DefaultFontLibNameState::`scalar deleting destructor'
namespace f4m_1422e89b0 {
struct RefCountedBlock_1422e89b0
{
    uint64_t unk00;
    long refCount;             
};

struct State_1422e89b0
{
    void* vtable;              
    uint64_t unk08;
    uint64_t unk10;
    RefCountedBlock_1422e89b0* block;  
};

struct Allocator_1422e89b0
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
    virtual void unk60(void* p);
};

extern void* DAT_142ee8510;
extern void* Scaleform_Memory_pGlobalHeap;
extern void* DAT_142eb8ff8;
void Scaleform_RefCountImplCore_dtor(void*);

State_1422e89b0* GFx_DefaultFontLibNameState_scalar_deleting_destructor(State_1422e89b0* state, int flags)
{
    RefCountedBlock_1422e89b0* block = state->block;
    block = reinterpret_cast<RefCountedBlock_1422e89b0*>(reinterpret_cast<uintptr_t>(block) & ~(uintptr_t)3);
    state->vtable = &DAT_142ee8510;

    if (_InterlockedDecrement(&block->refCount) == 0)
    {
        Allocator_1422e89b0* allocator = *reinterpret_cast<Allocator_1422e89b0**>(&Scaleform_Memory_pGlobalHeap);
        allocator->unk60(block);
    }

    state->vtable = &DAT_142eb8ff8;
    Scaleform_RefCountImplCore_dtor((void*)state);

    if (flags & 1)
    {
        Allocator_1422e89b0* allocator = *reinterpret_cast<Allocator_1422e89b0**>(&Scaleform_Memory_pGlobalHeap);
        allocator->unk60(state);
    }

    return state;
}
}   // namespace f4m_1422e89b0

// @f4 0x1422e8a10
// Scaleform::GFx::FontLib::`scalar deleting destructor'
namespace f4m_1422e8a20 {
extern void* DAT_142ee8500;
extern void* DAT_142eb8ff8;
extern void* Scaleform_Memory_pGlobalHeap;

void GFx_FontLibImpl_dtor(void* state);
void Scaleform_RefCountImplCore_dtor(void* state);

struct State_1422e8a20
{
    void* vtable;              
    uint64_t unk08;
    uint64_t unk10;
    void* child;               
};

State_1422e8a20* GFx_FontLib_scalar_deleting_destructor(State_1422e8a20* state, int flags)
{
    void* child = state->child;
    state->vtable = &DAT_142ee8500;
    if (child != 0)
    {
        GFx_FontLibImpl_dtor(child);
        void* manager = Scaleform_Memory_pGlobalHeap;
        void** vtbl = *reinterpret_cast<void***>(manager);
        reinterpret_cast<void (*)(void*, void*)>(vtbl[0x60 / 8])(manager, child);
    }
    state->vtable = &DAT_142eb8ff8;
    Scaleform_RefCountImplCore_dtor(state);
    if (flags & 1)
    {
        void* manager = Scaleform_Memory_pGlobalHeap;
        void** vtbl = *reinterpret_cast<void***>(manager);
        reinterpret_cast<void (*)(void*, void*)>(vtbl[0x60 / 8])(manager, state);
    }
    return state;
}
}   // namespace f4m_1422e8a20

// @f4 0x1422e8a90
// Scaleform::GFx::FontLibImpl::`scalar deleting destructor'
namespace f4m_1422e8aa0 {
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
void GFx_FontLibImpl_dtor(void*, int);

void* GFx_FontLibImpl_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    GFx_FontLibImpl_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422e8aa0

// @f4 0x1422e8ad0
// Scaleform::GFx::FontLib::AddFontsFrom   gfx_fontlib.cpp:65
namespace f4m_1422e8ae0 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern void GFx_Resource_AddRef(uint64_t);
extern void GFx_Resource_Release(uint64_t);
extern void Scaleform_ArrayDataBase_ResizeNoConstruct(uint64_t, uint64_t, uint64_t);

void GFx_FontLib_AddFontsFrom(int64_t argument1,int64_t argument2,char argument3)
{
  int64_t value1;
  int64_t *value2;

  if ((*(int64_t *)(argument1 + 0x18) != 0) && (argument2 != 0)) {
    value1 = *(int64_t *)(*(int64_t *)(argument2 + 0x38) + 0x18);
    if (value1 != 0) {
      GFx_Resource_AddRef((uint64_t)(value1));
    }
    value2 = *(int64_t **)(argument1 + 0x18);
    Scaleform_ArrayDataBase_ResizeNoConstruct((uint64_t)(value2), (uint64_t)(value2), (uint64_t)(value2[1] + 1));
    value2 = (int64_t *)(*value2 + (value2[1] + -1) * 8);
    if (value2 != (int64_t *)0x0) {
      if (value1 != 0) {
        GFx_Resource_AddRef((uint64_t)(value1));
      }
      *value2 = value1;
    }
    if (value1 != 0) {
      GFx_Resource_Release((uint64_t)(value1));
    }
    if ((argument3 != '\0') && (value2 = *(int64_t **)(argument2 + 0x10), value2 != (int64_t *)0x0)) {
      ((Callback2V)(*(uint64_t *)(*value2 + 0x10)))((uint64_t)(value2), (uint64_t)(argument2));
    }
  }
  return;
}
}   // namespace f4m_1422e8ae0

// @f4 0x1422e91b0
// Scaleform::GFx::StateBag::GetDefaultFontLibName   gfx_fontlib.cpp:288
namespace f4m_1422e91c0 {
struct Interface1422e91c0_1422e91c0 {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void* unk18(int index) = 0;
};

void* Scaleform_RefCountImpl_Release(void* obj);

void* GFx_StateBag_GetDefaultFontLibName(Interface1422e91c0_1422e91c0* iface)
{
    void* result = iface->unk18(0x15);
    if (result != 0) {
        uint64_t flags = *(uint64_t*)((char*)result + 0x18) & 0xfffffffffffffffc;
        Scaleform_RefCountImpl_Release(result);
        return (void*)(flags + 0xc);
    }
    return 0;
}
}   // namespace f4m_1422e91c0

// @f4 0x1422e94d0
// Scaleform::GFx::FontLib::LoadFonts   gfx_fontlib.cpp:242
namespace f4m_1422e94e0 {
struct ChainNode_1422e94e0 {
    uint64_t unk00;                     
    uint64_t unk08;                     
    uint64_t unk10;                     
    ChainNode_1422e94e0* next;          
};

struct Middle_1422e94e0 {
    uint8_t pad[0x120];                 
    ChainNode_1422e94e0* head;          
};

struct Element_1422e94e0 {
    uint8_t pad[0x40];                  
    Middle_1422e94e0* middle;           
};

struct Object_1422e94e0 {
    Element_1422e94e0** data;           
    uint64_t count;                     
};

struct Self_1422e94e0 {
    uint8_t pad[0x18];                  
    Object_1422e94e0* array;             
};

void MovieDataDef_LoadTaskData_WaitForLoadFinish(void* object);
void Scaleform_HashSetBase_Set(void* context, void* contextAgain, void* data);

void GFx_FontLib_LoadFonts(Self_1422e94e0* self, void* context)
{
    if (self->array == 0)
        return;

    for (uint32_t i = 0; i < self->array->count; ++i)
    {
        Element_1422e94e0* element = self->array->data[i];
        MovieDataDef_LoadTaskData_WaitForLoadFinish(element->middle);
        ChainNode_1422e94e0* node = element->middle->head;
        while (node != 0)
        {
            Scaleform_HashSetBase_Set(context, context, &node->unk08);
            node = node->next;
        }
    }
}
}   // namespace f4m_1422e94e0

// @f4 0x1422e97c0
// Scaleform::GFx::StateBag::SetDefaultFontLibName   gfx_fontlib.cpp:278
namespace f4m_1422e97d0 {
// rewrite: vol (insights L0646)

// src: PC_PDB_2019 0x1422e97d0 (declaration types; members are read and written at byte offsets)

extern uint64_t Scaleform_Memory_pGlobalHeap;
extern uint8_t DAT_142d274a0[];
extern uint8_t DAT_142ee8510[];
uint8_t* Scaleform_StringLH_ctor(uint8_t*);
void Scaleform_RefCountImpl_Release(uint8_t*);
void Scaleform_String_op_assign_2(uint8_t*, uint8_t*);

struct Vol1422e97d0_0_uint64_t
{
    uint64_t volatile f;
};

void GFx_StateBag_SetDefaultFontLibName(uint8_t* self, uint8_t* a1)
{
    uint64_t v0;
    uint64_t t0;
    uint64_t t1;
    uint64_t r2;
    uint8_t* t3;
    t0 = Scaleform_Memory_pGlobalHeap;
    t1 = *(uint64_t*)((uint8_t*)(uint8_t*)t0);
    r2 = ((uint64_t (*)(uint64_t, uint32_t, uint32_t))*(uint8_t**)((uint8_t*)(uint8_t*)t1 + 0x50))(t0, 0x20, 0);
    t3 = *(uint8_t**)((uint8_t*)(uint8_t*)t1 + 0x50);
    if ((r2 != (uint64_t)0)) {
        ((Vol1422e97d0_0_uint64_t*)((uint8_t*)(uint8_t*)r2))->f = (uint64_t)DAT_142d274a0;
        *(uint32_t*)((uint8_t*)(uint8_t*)r2 + 0x8) = 1;
        *(uint64_t*)((uint8_t*)(uint8_t*)r2) = (uint64_t)DAT_142ee8510;
        *(uint32_t*)((uint8_t*)(uint8_t*)r2 + 0x10) = 0x15;
        Scaleform_StringLH_ctor((uint8_t*)(r2 + (uint64_t)0x18));
        Scaleform_String_op_assign_2((uint8_t*)(r2 + (uint64_t)0x18), a1);
        v0 = r2;
    } else {
        v0 = 0;
    }
    ((void (*)(uint8_t*, uint32_t, uint64_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)(self) + 0x10))(self, 0x15, v0);
    if ((v0 != (uint64_t)0)) {
        Scaleform_RefCountImpl_Release((uint8_t*)v0);
        return;
    } else {
        return;
    }
}
}   // namespace f4m_1422e97d0

// @f4 0x1422e9880
// Scaleform::GFx::FontLib::FontResult::SetResult   gfx_fontlib.cpp:92
namespace f4m_1422e9890 {
namespace Scaleform { namespace GFx {

class Resource
{
public:
    void AddRef() throw();
    void Release() throw();
};

class MovieDef : public Resource {};
class FontResource : public Resource {};

class FontLib
{
public:
    class FontResult
    {
    public:
        void SetResult(MovieDef* pmovieDef, FontResource* pfont);

        MovieDef* pMovieDef;            // 0x00
        FontResource* pFontResource;    // 0x08
    };
};

// src: PC_PDB_2019 0x1422e9890
void FontLib::FontResult::SetResult(MovieDef* pmovieDef, FontResource* pfont)
{
    if (pmovieDef)
        pmovieDef->AddRef();
    if (pfont)
        pfont->AddRef();
    if (pMovieDef)
        pMovieDef->Release();
    if (pFontResource)
        pFontResource->Release();
    pMovieDef = pmovieDef;
    pFontResource = pfont;
}

} }
}   // namespace f4m_1422e9890

// @f4 0x142b24390
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   sf_hash.h:518
namespace f4m_142b243a0 {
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
}   // namespace f4m_142b243a0
