#include "f4_common.h"
#include <new>
#include <string.h>
#include <intrin.h>

// @f4 0x1422de5c0
// Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Ptr<Scaleform::GFx::MovieDataDef>,Scaleform::AllocatorGH<Scaleform::Ptr<Scaleform::GFx::MovieDataDef>,2>,Scaleform::ArrayDefaultPolicy> >::~ArrayBa
namespace f4m_1422de5d0 {
void GFx_Resource_Release(void* element);

struct PointerArray
{
    void** elements;
    uint64_t count;
};

struct VirtualObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(void* memory);
};

extern VirtualObject* Scaleform_Memory_pGlobalHeap;

void Scaleform_ArrayBase_dtor(PointerArray* array)
{
    uint64_t remaining = array->count;
    void** current = array->elements + (remaining - 1);
    while (remaining != 0)
    {
        void* element = *current;
        if (element)
            GFx_Resource_Release(element);
        --current;
        --remaining;
    }
    if (array->elements)
        Scaleform_Memory_pGlobalHeap->unknown060(array->elements);
}
}   // namespace f4m_1422de5d0

// @f4 0x1422de630
// Scaleform::ArrayData<Scaleform::Ptr<Scaleform::GFx::MovieDataDef>,Scaleform::AllocatorGH<Scaleform::Ptr<Scaleform::GFx::MovieDataDef>,2>,Scaleform::ArrayDefaultPolicy>::~ArrayData<Scaleform::Ptr<Scale
namespace f4m_1422de640 {
void GFx_Resource_Release(void* element);

struct PointerArray
{
    void** elements;
    uint64_t count;
};

struct VirtualObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(void* memory);
};

extern VirtualObject* Scaleform_Memory_pGlobalHeap;

void Scaleform_ArrayData_dtor(PointerArray* array)
{
    uint64_t remaining = array->count;
    void** current = array->elements + (remaining - 1);
    while (remaining != 0)
    {
        void* element = *current;
        if (element)
            GFx_Resource_Release(element);
        --current;
        --remaining;
    }
    if (array->elements)
        Scaleform_Memory_pGlobalHeap->unknown060(array->elements);
}
}   // namespace f4m_1422de640

// @f4 0x1422de6a0
// Scaleform::ArrayDataBase<Scaleform::Ptr<Scaleform::GFx::MovieDataDef>,Scaleform::AllocatorGH<Scaleform::Ptr<Scaleform::GFx::MovieDataDef>,2>,Scaleform::ArrayDefaultPolicy>::~ArrayDataBase<Scaleform::P   sf_array.h:94
namespace f4m_1422de6b0 {
void GFx_Resource_Release(void* element);

struct PointerArray
{
    void** elements;
    uint64_t count;
};

struct VirtualObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(void* memory);
};

extern VirtualObject* Scaleform_Memory_pGlobalHeap;

void Scaleform_ArrayDataBase_dtor(PointerArray* array)
{
    uint64_t remaining = array->count;
    void** current = array->elements + (remaining - 1);
    while (remaining != 0)
    {
        void* element = *current;
        if (element)
            GFx_Resource_Release(element);
        --current;
        --remaining;
    }
    if (array->elements)
        Scaleform_Memory_pGlobalHeap->unknown060(array->elements);
}
}   // namespace f4m_1422de6b0

// @f4 0x1422df0a0
// Scaleform::Ptr<Scaleform::GFx::MovieDataDef>::`scalar deleting destructor'
namespace f4m_1422df0b0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void op_delete(void*);
void GFx_Resource_Release(void*, int);

void* Scaleform_Ptr_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    if (apArg1->m0 != 0)
    {
        GFx_Resource_Release(apArg1->m0, apArg2);
    }
    if ((apArg2 & 1) != 0)
    {
        op_delete(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422df0b0

// @f4 0x1422e06f0
// Scaleform::ConstructorMov<Scaleform::Ptr<Scaleform::GFx::MovieDataDef> >::DestructArray   sf_allocator.h:365
namespace f4m_1422e0700 {
namespace Scaleform {

namespace GFx {
struct MovieDataDef;
}

template <typename T>
struct Ptr {
    T* pObject; // src: PC_PDB_2019 0x1422e0700
};

template <typename T>
struct ConstructorMov {
    static void DestructArray(T* p, unsigned __int64 count); // src: PC_PDB_2019 0x1422e0700
};

} // namespace Scaleform

void GFx_Resource_Release(void* resource);

void Scaleform::ConstructorMov<Scaleform::Ptr<Scaleform::GFx::MovieDataDef>>::DestructArray(
    Scaleform::Ptr<Scaleform::GFx::MovieDataDef>* p,
    unsigned __int64 count)
{
    Scaleform::Ptr<Scaleform::GFx::MovieDataDef>* current = p + count - 1;

    if (count == 0)
        return;

    do
    {
        Scaleform::GFx::MovieDataDef* object = current->pObject;
        if (object != nullptr)
            GFx_Resource_Release(object);
        --current;
        --count;
    } while (count != 0);
}
}   // namespace f4m_1422e0700
