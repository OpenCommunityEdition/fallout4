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

// @f4 0x142147cc0
// Scaleform::Render::ShaderHAL<Scaleform::Render::D3D1x::ShaderManager,Scaleform::Render::D3D1x::ShaderInterface>::~ShaderHAL<Scaleform::Render::D3D1x::ShaderManager,Scaleform::Render::D3D1x::ShaderInte
namespace f4m_142147cd0 {
struct Object;

struct Object
{
    uint8_t pad0[0x358];
    unsigned char m358; // +0x358
};

void Render_HAL_dtor(void*);
void D3D1x_ShaderManager_dtor(void*);

void Render_ShaderHAL_dtor(Object* apArg1)
{
    D3D1x_ShaderManager_dtor(&apArg1->m358);
    Render_HAL_dtor(apArg1);
}
}   // namespace f4m_142147cd0
