#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <string.h>

// @f4 0x1422ed7a0
// Scaleform::GFx::LoadProcess::AllocTag<Scaleform::GFx::AS3::DoAbc>   gfx_loadprocess.h:296
namespace f4m_1422ed7b0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x38];
    Object2* m38; // +0x38
};

struct Object2
{
    uint8_t pad0[0x10];
    Object3* m10; // +0x10
    void* m18; // +0x18
};

struct Object3
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

struct Object4
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern unsigned char DAT_142ee8a80[];
void* GFx_DataAllocator_OverflowAlloc(void*, int, void*);

void* GFx_LoadProcess_AllocTag(Object* apArg1)
{
    Object4* value6;
    if ((unsigned __int64)((unsigned __int64)apArg1->m38->m18) >= 0x10)
    {
        Object2* value = apArg1->m38;
        void* value2 = apArg1->m38->m18;
        void* value3 = apArg1->m38->m10;
        apArg1->m38->m10 = (Object3*)&apArg1->m38->m10->m10;
        value->m18 = ((uint8_t*)value2 - 0x10);
        value6 = (Object4*)value3;
    }
    else
    {
        void* result = GFx_DataAllocator_OverflowAlloc(&apArg1->m38->m10, 0x10, apArg1->m38);
        value6 = (Object4*)result;
    }
    if (value6 != 0)
    {
        value6->m0 = DAT_142ee8a80;
        (&value6->m8)[0] = 0;
        return value6;
    }
    return 0;
}
}   // namespace f4m_1422ed7b0

// @f4 0x1422ee1e0
// Scaleform::GFx::AS3Support::AllocPlaceObject2Tag   gfx_as3support.cpp:374
namespace f4m_1422ee1f0 {
extern const void* const DAT_142eba410[];

namespace Scaleform {
namespace GFx {

class DataAllocator
{
public:
    uint8_t* pCurrent;
    unsigned __int64 BytesLeft;
};

struct MovieDataDef_LoadTaskData
{
    uint8_t pad0[0x10];
    DataAllocator TagMemAllocator;
};

class LoadProcess
{
public:
    uint8_t pad0[0x38];
    MovieDataDef_LoadTaskData* pLoadData;
};

class GFxPlaceObjectBase
{
public:
    const void* vtable;
};

class PlaceObject2Tag : public GFxPlaceObjectBase
{
public:
    uint8_t pData[1];
};

class ASSupport
{
public:
    uint8_t pad0[24];
};

class AS3Support : public ASSupport
{
public:
    virtual PlaceObject2Tag* AllocPlaceObject2Tag(LoadProcess* p, unsigned __int64 dataSz, unsigned char flags);
};

void* GFx_DataAllocator_OverflowAlloc(DataAllocator* allocator, unsigned __int64 bytes);

// src: PC_PDB_2019 0x1422ee1f0
PlaceObject2Tag* AS3Support::AllocPlaceObject2Tag(LoadProcess* p, unsigned __int64 dataSz, unsigned char)
{
    DataAllocator* allocator = &p->pLoadData->TagMemAllocator;
    unsigned __int64 allocSize = (dataSz + 0x16) & ~(unsigned __int64)7;
    unsigned __int64 bytesLeft = allocator->BytesLeft;
    void* memory;

    if (allocSize <= bytesLeft)
    {
        uint8_t* current = allocator->pCurrent;
        unsigned __int64 remaining = bytesLeft - allocSize;
        allocator->pCurrent = current + allocSize;
        allocator->BytesLeft = remaining;
        memory = current;
    }
    else
    {
        memory = GFx_DataAllocator_OverflowAlloc(allocator, allocSize);
    }

    if (memory != 0)
    {
        PlaceObject2Tag* tag = static_cast<PlaceObject2Tag*>(memory);
        tag->vtable = DAT_142eba410;
        return tag;
    }
    return 0;
}

}
}
}   // namespace f4m_1422ee1f0

// @f4 0x1422ee240
// Scaleform::GFx::AS3Support::AllocPlaceObject3Tag   gfx_as3support.cpp:379
namespace f4m_1422ee250 {
// src: PC_PDB_2019 0x1422ee250
// Allocates a PlaceObject3Tag (with dataSz trailing bytes) from the load data's tag allocator and constructs it.
extern void* DAT_142eba4d0; // PlaceObject3Tag vtable

namespace Scaleform { namespace GFx {

class DataAllocator
{
public:
    void* Alloc(unsigned __int64 bytes)
    {
        bytes = (bytes + 7) & ~(unsigned __int64)7;
        if (bytes <= BytesLeft)
        {
            void* p = pCurrent;
            pCurrent += bytes;
            BytesLeft -= bytes;
            return p;
        }
        return OverflowAlloc(bytes);
    }
private:
    void* OverflowAlloc(unsigned __int64 bytes);
    unsigned char* pCurrent;
    unsigned __int64 BytesLeft;
};

class MovieDataDef { public: class LoadTaskData { public: char pad[0x10]; DataAllocator TagMemAllocator; }; };

class LoadProcess
{
public:
    char pad[0x38];
    MovieDataDef::LoadTaskData* pLoadData;
};

class PlaceObject3Tag
{
public:
    PlaceObject3Tag() { vtbl = &DAT_142eba4d0; }
    void** vtbl;
    unsigned char pData[1];
};

class AS3Support
{
public:
    virtual PlaceObject3Tag* AllocPlaceObject3Tag(LoadProcess* p, unsigned __int64 dataSz);
};

PlaceObject3Tag* AS3Support::AllocPlaceObject3Tag(LoadProcess* p, unsigned __int64 dataSz)
{
    void* mem = p->pLoadData->TagMemAllocator.Alloc(sizeof(PlaceObject3Tag) - 1 + dataSz);
    return new (mem) PlaceObject3Tag;
}

} }
}   // namespace f4m_1422ee250

// @f4 0x1422ee2a0
// Scaleform::GFx::AS3Support::AllocRemoveObject2Tag   gfx_as3support.cpp:389
namespace f4m_1422ee2b0 {
extern void* DAT_142eba530;

struct Object_1422ee2b0
{
    uint8_t unk00[0x10];
    uint8_t* cursor;   
    uint64_t remaining; 
};

struct Source_1422ee2b0
{
    uint8_t unk00[0x38];
    Object_1422ee2b0* buffer; 
};

void* GFx_DataAllocator_OverflowAlloc(uint8_t* buffer, uint32_t size);

void* GFx_AS3Support_AllocRemoveObject2Tag(void* unused, Source_1422ee2b0* source)
{
    Object_1422ee2b0* buffer = source->buffer;
    uint8_t* result;

    if (buffer->remaining >= 0x10)
    {
        result = buffer->cursor;
        buffer->cursor = result + 0x10;
        buffer->remaining -= 0x10;
    }
    else
    {
        result = (uint8_t*)GFx_DataAllocator_OverflowAlloc((uint8_t*)buffer + 0x10, 0x10);
    }

    if (result != 0)
    {
        *(void**)result = &DAT_142eba530;
        return result;
    }
    return 0;
}
}   // namespace f4m_1422ee2b0

// @f4 0x1422ee300
// Scaleform::GFx::AS3Support::AllocRemoveObjectTag   gfx_as3support.cpp:384
namespace f4m_1422ee310 {
extern uint8_t DAT_142eba580;
void* GFx_DataAllocator_OverflowAlloc(uint8_t*,uint32_t);

struct Object_1422ee310
{
    uint8_t unk00[0x10];   
    uint8_t* cursor;       
    uint64_t remaining;    
};

struct Context_1422ee310
{
    uint8_t unk00[0x38];   
    Object_1422ee310* allocator; 
};

void* GFx_AS3Support_AllocRemoveObjectTag(void* unused, Context_1422ee310* context)
{
    Object_1422ee310* allocator = context->allocator;
    void* result;

    if (allocator->remaining >= 0x18)
    {
        result = allocator->cursor;
        allocator->cursor += 0x18;
        allocator->remaining -= 0x18;
    }
    else
    {
        result = GFx_DataAllocator_OverflowAlloc((uint8_t*)&allocator->cursor, 0x18);
    }

    if (result != 0)
    {
        *(void**)result = &DAT_142eba580;
        return result;
    }
    return 0;
}
}   // namespace f4m_1422ee310

// @f4 0x1422ee360
// Scaleform::GFx::AS3Support::CreateASIMEManager   gfx_as3support.cpp:216
namespace f4m_1422ee370 {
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
    virtual void* vf10(int, int);
};

struct Object2
{
    void* m0; // +0x0
};

extern Object* Scaleform_Memory_pGlobalHeap;
void* AS3_IMEManager_ctor(void*);

void* GFx_AS3Support_CreateASIMEManager(void* apArg1, Object2* apArg2)
{
    void* result = Scaleform_Memory_pGlobalHeap->vf10(0xe0, 0);
    if (result != 0)
    {
        void* result2 = AS3_IMEManager_ctor(result);
        apArg2->m0 = result2;
        return apArg2;
    }
    apArg2->m0 = 0;
    return apArg2;
}
}   // namespace f4m_1422ee370

// @f4 0x1422ee900
// Scaleform::GFx::AS3Support::CreateMovie   gfx_as3support.cpp:206
namespace f4m_1422ee910 {
struct Component1422ee910_1422ee910
{
    virtual void* unk00();
    virtual void* unk08();
    virtual void* unk10();
    virtual void* unk18();
    virtual void* unk20();
    virtual void* unk28();
    virtual void* unk30();
    virtual void* unk38();
    virtual void* unk40();
    virtual void* unk48();
    virtual void* unk50(uint32_t type, uint32_t flags);
};

struct Holder1422ee910_1422ee910
{
    uint64_t unk00;
    uint64_t unk08;
    Component1422ee910_1422ee910* component;
};

void* GFx_MovieImpl_ctor(void* component, Component1422ee910_1422ee910* owner);
void* AS3_MovieRoot_ctor(void* object, Holder1422ee910_1422ee910* holder, void* arg, void* self);
void* Scaleform_RefCountImpl_Release(void*);

void* GFx_AS3Support_CreateMovie(void* self, Holder1422ee910_1422ee910* holder)
{
    Component1422ee910_1422ee910* component = holder->component;

    void* first = component->unk50(0x3140, 0);
    void* intermediate;
    if (first)
        intermediate = GFx_MovieImpl_ctor(first, component);
    else
        intermediate = 0;

    Component1422ee910_1422ee910* second = (Component1422ee910_1422ee910*)component->unk50(0x4a8, 0);
    if (second)
    {
        void* result = AS3_MovieRoot_ctor(second, holder, intermediate, self);
        if (result)
            Scaleform_RefCountImpl_Release(result);
    }

    return intermediate;
}
}   // namespace f4m_1422ee910

// @f4 0x142b24410
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   sf_hash.h:1209
namespace f4m_142b24420 {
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
}   // namespace f4m_142b24420
