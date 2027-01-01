#include "f4_common.h"


// @f4 0x1421ecd70
// Scaleform::DestructArray<Scaleform::GFx::ResourceBindData>   sf_allocator.h:119
namespace f4m_1421ecd80 {
void GFx_Resource_Release(void* object);

struct Entry16_1421ecd80
{
    void* unk00;
    void* unk08;
};

void Scaleform_DestructArray(Entry16_1421ecd80* items, uint64_t count)
{
    if (count == 0)
        return;
    Entry16_1421ecd80* cursor = items;
    do {
        void* item = cursor->unk00;
        if (item != 0)
            GFx_Resource_Release(item);
        cursor += 1;
        --count;
    } while (count != 0);
}
}   // namespace f4m_1421ecd80

// @f4 0x1421ecdb0
// Scaleform::GFx::ResourceBindData::ResourceBindData   gfx_resourcehandle.h:200
namespace f4m_1421ecdc0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
};

void GFx_Resource_AddRef(void*, Object2*);
void GFx_Resource_Release(void*);

void* GFx_ResourceBindData_ctor(Object* apArg1, Object2* apArg2)
{
    apArg1->m0 = 0;
    if (apArg2->m0 != 0)
    {
        GFx_Resource_AddRef(apArg2->m0, apArg2);
    }
    if (0 != apArg1->m0)
    {
        GFx_Resource_Release(apArg1->m0);
    }
    apArg1->m0 = apArg2->m0;
    apArg1->m8 = apArg2->m8;
    return apArg1;
}
}   // namespace f4m_1421ecdc0

// @f4 0x1421ece00
// Scaleform::GFx::ResourceBinding::ResourceBinding   gfx_resourcehandle.cpp:27
namespace f4m_1421ece10 {
struct Object;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
    unsigned char m18; // +0x18
    uint8_t pad19[0x27];
    unsigned char m40; // +0x40
    uint8_t pad41[0x7];
    void* m48; // +0x48
};

void Scaleform_Lock_ctor(void*, int);

Object* GFx_ResourceBinding_ctor(Object* apArg1, void* apArg2)
{
    apArg1->m0 = apArg2;
    Scaleform_Lock_ctor(&apArg1->m18, 0);
    apArg1->m10 = 0;
    apArg1->m8 = 0;
    apArg1->m40 = 0;
    apArg1->m48 = 0;
    return apArg1;
}
}   // namespace f4m_1421ece10

// @f4 0x1421ece30
// Scaleform::GFx::ResourceBinding::~ResourceBinding   gfx_resourcehandle.cpp:34
namespace f4m_1421ece40 {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
};

void Scaleform_Lock_dtor(void*);
void GFx_ResourceBinding_Destroy(void*);

void GFx_ResourceBinding_dtor(Object* apArg1)
{
    GFx_ResourceBinding_Destroy(apArg1);
    Scaleform_Lock_dtor(&apArg1->m18);
}
}   // namespace f4m_1421ece40

// @f4 0x1421ece50
// Scaleform::GFx::ResourceBindData::`scalar deleting destructor'
namespace f4m_1421ece60 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void op_delete(void*);
void GFx_Resource_Release(void*, int);

void* GFx_ResourceBindData_scalar_deleting_destructor(Object* apArg1, int apArg2)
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
}   // namespace f4m_1421ece60

// @f4 0x1421ece90
// Scaleform::GFx::ResourceBinding::Destroy   gfx_resourcehandle.cpp:39
namespace f4m_1421ecea0 {
typedef void* volatile VolatilePtr;
typedef volatile uint32_t* VolatileCount;

extern "C" void GFx_Resource_Release(void* pResource);
extern VolatilePtr Scaleform_Memory_pGlobalHeap;

inline void releaseList(void* list)
{
    void* heap = Scaleform_Memory_pGlobalHeap;
    void** vt = reinterpret_cast<void***>(heap)[0];
    void (*freeFn)(void*, void*) = reinterpret_cast<void (*)(void*, void*)>(vt[12]);
    freeFn(heap, list);
}

// src: PC_PDB_2019 0x1421ecea0
void Destroy(void* pBinding)
{
    void* const entries = reinterpret_cast<VolatilePtr*>(pBinding)[2];
    if (!entries)
        return;

    void** it = reinterpret_cast<void***>(pBinding)[2];
    const uint32_t count = reinterpret_cast<VolatileCount>(pBinding)[2];
    size_t n = count;
    if (count)
    {
        do
        {
            void* resource = it[0];
            if (resource)
                GFx_Resource_Release(resource);
            it += 2;
        } while (--n);
    }

    releaseList(reinterpret_cast<VolatilePtr*>(pBinding)[2]);
    reinterpret_cast<void***>(pBinding)[2] = 0;
}
}   // namespace f4m_1421ecea0
