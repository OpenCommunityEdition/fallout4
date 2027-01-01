#include "f4_common.h"
#include <intrin.h>

// @f4 0x1421472d0
// Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::HAL::RenderTargetEntry,Scaleform::AllocatorLH<Scaleform::Render::HAL::RenderTargetEntry,2>,Scaleform::ArrayConstPolicy<0,8,1> > >::~ArrayBa
namespace f4m_1421472e0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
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
void Scaleform_ConstructorMov_DestructArray(void*, void*);

void Scaleform_ArrayBase_dtor(Object* apArg1)
{
    Scaleform_ConstructorMov_DestructArray(apArg1->m0, apArg1->m8);
    Scaleform_Memory_pGlobalHeap->vf12(apArg1->m0);
}
}   // namespace f4m_1421472e0

// @f4 0x142147390
// Scaleform::ArrayData<Scaleform::Render::HAL::RenderTargetEntry,Scaleform::AllocatorLH<Scaleform::Render::HAL::RenderTargetEntry,2>,Scaleform::ArrayConstPolicy<0,8,1> >::~ArrayData<Scaleform::Render::H
namespace f4m_1421473a0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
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
void Scaleform_ConstructorMov_DestructArray(void*, void*);

void Scaleform_ArrayData_dtor(Object* apArg1)
{
    Scaleform_ConstructorMov_DestructArray(apArg1->m0, apArg1->m8);
    Scaleform_Memory_pGlobalHeap->vf12(apArg1->m0);
}
}   // namespace f4m_1421473a0

// @f4 0x142147660
// Scaleform::ArrayLH<Scaleform::Render::HAL::RenderTargetEntry,2,Scaleform::ArrayConstPolicy<0,8,1> >::~ArrayLH<Scaleform::Render::HAL::RenderTargetEntry,2,Scaleform::ArrayConstPolicy<0,8,1> >
namespace f4m_142147670 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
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
void Scaleform_ConstructorMov_DestructArray(void*, void*);

void Scaleform_ArrayLH_dtor(Object* apArg1)
{
    Scaleform_ConstructorMov_DestructArray(apArg1->m0, apArg1->m8);
    Scaleform_Memory_pGlobalHeap->vf12(apArg1->m0);
}
}   // namespace f4m_142147670

// @f4 0x1421479d0
// Scaleform::ListAllocLH_POD<Scaleform::Render::BeginDisplayData,127,2>::~ListAllocLH_POD<Scaleform::Render::BeginDisplayData,127,2>
namespace f4m_1421479e0 {
class SysAlloc {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* ptr);
};

extern SysAlloc* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

namespace Render { class FenceImpl; }

template <class T, int N> class AllocatorLH_POD {};

// src: PDB
template <class T, int Count, int Align>
class ListAllocLH_POD {
public:
    struct Page {
        char items[Count * 0x40];
        Page* next;
    };

    ~ListAllocLH_POD();

    Page* pages;   // src: reasoned
};

template <class T, int Count, int Align>
ListAllocLH_POD<T, Count, Align>::~ListAllocLH_POD()
{
    Page* page = pages;
    while (page) {
        Page* next = page->next;
        Scaleform_Memory_pGlobalHeap->Free(page);
        page = next;
    }
}

template class ListAllocLH_POD<Render::FenceImpl, 127, 2>;

}
}   // namespace f4m_1421479e0

// @f4 0x142147cf0
// Scaleform::Render::StaticShaderManager<Scaleform::Render::D3D1x::ShaderDesc,Scaleform::Render::D3D1x::VertexShaderDesc,Scaleform::Render::D3D1x::Uniform,Scaleform::Render::D3D1x::ShaderInterface,Scale   render_shader.h:363
namespace f4m_142147d00 {
struct FormatHashNode
{
    int64_t state;
    int64_t nextHash;
    int64_t prevHash;
    int64_t value[4];
};

struct FormatHashTable
{
    void* buckets;
    size_t count;
    FormatHashNode entries[1];
};

struct HashPoolVtable
{
    void* reserved[12];
    void (*release)(void* pool, void* table);
};

struct HashPool
{
    HashPoolVtable* vtable;
};

struct VertexPageBuffer
{
    unsigned char data[16];
};

struct ValuePageBuffer
{
    unsigned char data[16];
};

struct VertexFormatCollection
{
    VertexPageBuffer vertices;
    ValuePageBuffer values;
};

struct StaticShaderManager
{
    void** vftable;
    VertexFormatCollection VFormats;
    void* Profiler;
    FormatHashTable* VertexFormatComputedHash;
};

extern "C" {
extern void* DAT_142ebbc58[];
extern HashPool* Scaleform_Memory_pGlobalHeap;
void Render_PagedItemBuffer_freePages(void* buffer, bool releaseAll);
void Render_PagedItemBuffer_dtor(void* buffer);
}

// src: PC_PDB_2019 0x142147d00
extern "C" void Render_StaticShaderManager_dtor(StaticShaderManager* self)
{
    self->vftable = DAT_142ebbc58;
    FormatHashTable* table = self->VertexFormatComputedHash;
    if (table != nullptr)
    {
        size_t count = table->count;
        for (size_t i = 0; i <= count; ++i)
        {
            if (self->VertexFormatComputedHash->entries[i].state != -2)
                self->VertexFormatComputedHash->entries[i].state = -2;
        }

        HashPool* pool = Scaleform_Memory_pGlobalHeap;
        pool->vtable->release(pool, self->VertexFormatComputedHash);
        self->VertexFormatComputedHash = nullptr;
    }
    Render_PagedItemBuffer_freePages(&self->VFormats.values, false);
    Render_PagedItemBuffer_dtor(&self->VFormats);
}
}   // namespace f4m_142147d00

// @f4 0x142149790
// Scaleform::Render::StaticShaderManager<Scaleform::Render::D3D1x::ShaderDesc,Scaleform::Render::D3D1x::VertexShaderDesc,Scaleform::Render::D3D1x::Uniform,Scaleform::Render::D3D1x::ShaderInterface,Scale
namespace f4m_1421497a0 {
void op_delete(void*);
void Render_StaticShaderManager_dtor(void*, int);

void* Render_StaticShaderManager_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    Render_StaticShaderManager_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        op_delete(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421497a0
