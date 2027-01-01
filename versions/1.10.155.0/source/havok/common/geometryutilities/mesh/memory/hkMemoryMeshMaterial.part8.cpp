#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include <cstdint>
#include <new>
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>

// @f4 0x141f59960
// hkMemoryMeshMaterial::hkMemoryMeshMaterial   hkmemorymeshmaterial.cpp:21
namespace f4m_141f59970 {
extern __m128 DAT_143828480;
extern __m128 DAT_143828650;
extern "C" {
    extern void* DAT_142ea39a8[];
}

void hkStringPtr_ctor(void* base);

struct BaseSubobject_141f59970
{
    uint64_t unk00;               
};

struct MeshMaterial_141f59970
{
    void* vtable;                 
    uint32_t unk08;               
    uint32_t unk0c;               
    BaseSubobject_141f59970 base; 
    uint64_t unk18;               
    uint32_t unk20;               
    uint32_t unk24;               
    uint64_t unk28;               
    __m128 unk30;                 
    __m128 unk40;                 
    __m128 unk50;                 
    __m128 unk60;                 
    uint64_t unk70;               
    uint64_t unk78;               
};

MeshMaterial_141f59970* hkMemoryMeshMaterial_ctor(MeshMaterial_141f59970* material)
{
    material->vtable = DAT_142ea39a8;
    material->unk08 = 0xffff0001;
    hkStringPtr_ctor(&material->base);
    material->unk24 = 0x80000000;
    memset(&material->unk18, 0, 8);
    material->unk20 = 0;
    memset(&material->unk70, 0, 8);
    memset(&material->unk78, 0, 8);
    material->unk30 = DAT_143828480;
    material->unk40 = DAT_143828650;
    material->unk50 = DAT_143828650;
    material->unk60 = _mm_setzero_ps();
    return material;
}
}   // namespace f4m_141f59970

// @f4 0x141f59b00
// hkMemoryMeshMaterial::operator=   hkmemorymeshmaterial.cpp:200
namespace f4m_141f59b10 {
// Assigning a memory mesh material: name, colors, displacement and tessellation settings, then the texture list
// is emptied and refilled with the source's textures.

// The container heap allocator's static instance (hkContainerHeapAllocator::s_alloc) is not in the symbol map, so the
// arrays reach it through its placeholder. The allocator only decides where memory comes from; the arrays are the
// SDK's hkArray.
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

struct ContainerHeap
{
    hkMemoryAllocator& get(const void*) { return hkContainerHeapAllocator_s_alloc; }
};

class hkMeshTexture : public hkReferencedObject
{
};

class hkMeshMaterial : public hkReferencedObject
{
};

class hkMemoryMeshMaterial : public hkMeshMaterial
{
public:
    hkMemoryMeshMaterial& operator=(const hkMemoryMeshMaterial& other);

    hkStringPtr m_materialName;
    hkArray<hkRefPtr<hkMeshTexture>, ContainerHeap> m_textures;
    hkVector4f m_diffuseColor;
    hkVector4f m_ambientColor;
    hkVector4f m_specularColor;
    hkVector4f m_emissiveColor;
    hkUlong m_userData;
    hkReal m_tesselationFactor;
    hkReal m_displacementAmount;
};

// src: PC_PDB_2019 0x141f59b10
hkMemoryMeshMaterial& hkMemoryMeshMaterial::operator=(const hkMemoryMeshMaterial& other)
{
    m_materialName = other.m_materialName;
    m_diffuseColor = other.m_diffuseColor;
    m_ambientColor = other.m_ambientColor;
    m_specularColor = other.m_specularColor;
    m_emissiveColor = other.m_emissiveColor;
    m_displacementAmount = other.m_displacementAmount;
    m_tesselationFactor = other.m_tesselationFactor;

    m_textures.setSize(0);
    m_textures.append(other.m_textures);
    return *this;
}
}   // namespace f4m_141f59b10

// @f4 0x141f59c90
// hkMemoryMeshMaterial::createCompatibleVertexBuffer   hkmemorymeshmaterial.cpp:46
namespace f4m_141f59ca0 {
struct Obj
{
    unsigned __int64 m_data;
    unsigned short m_low;
    unsigned short m_state;
};

// src: PC_PDB_2019 0x141f59ca0
Obj* hkMemoryMeshMaterial_createCompatibleVertexBuffer(void* self, Obj* value)
{
    if (value->m_state != 0)
    {
        long* counter = (long*)&value->m_low;
        unsigned long expected;
        unsigned long desired;
        do
        {
            expected = *(unsigned long*)counter;
            unsigned long mixed = (expected + 1) ^ expected;
            desired = (mixed & 0xffff) ^ expected;
        } while (_InterlockedCompareExchange(counter, (long)desired, (long)expected) != (long)expected);
    }
    return value;
}
}   // namespace f4m_141f59ca0

// @f4 0x141f59e50
// hkMemoryMeshMaterial::getName   hkmemorymeshmaterial.cpp:63
namespace f4m_141f59e60 {
struct UnkObject_141f59e60 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

uint64_t hkMemoryMeshMaterial_getName(UnkObject_141f59e60* obj)
{
    return obj->unk10 & ~(uint64_t)1;
}
}   // namespace f4m_141f59e60

// @f4 0x141f59e70
// hkMemoryMeshMaterial::getTexture   hkmemorymeshmaterial.cpp:73
namespace f4m_141f59e80 {
struct TableHolder_141f59e80
{
    uint64_t unk00;      
    uint64_t unk08;      
    uint64_t unk10;      
    void** items;        
};

void* hkMemoryMeshMaterial_getTexture(TableHolder_141f59e80* holder, int index)
{
    return holder->items[index];
}
}   // namespace f4m_141f59e80

// @f4 0x141f59ed0
// hkMemoryMeshMaterial::setTexture   hkmemorymeshmaterial.cpp:121
namespace f4m_141f59ee0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};

struct Object2
{
    void* m0; // +0x0
};



struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkAddReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal + 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
    }
}

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void hkMemoryMeshMaterial_setTexture(Object* apArg1, int apArg2, void* apArg3)
{
    Object2* value3 = (Object2*)((uint8_t*)apArg1->m18 + (__int64)apArg2 * 8);
    if (apArg3 != 0)
    {
        void* value2 = (uint8_t*)apArg1->m18 + (__int64)apArg2 * 8;
        HkAddReference(apArg3);
        value3 = (Object2*)value2;
    }
    if (value3->m0 != 0)
    {
        HkRemoveReference(value3->m0);
    }
    value3->m0 = apArg3;
}
}   // namespace f4m_141f59ee0

// @f4 0x141f5a7b0
// hkMemoryMeshMaterial::`scalar deleting destructor'
namespace f4m_141f5a7c0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkMemoryMeshMaterial_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_141f5a7c0(hkObj* self, uint32_t flags) {
    hkMemoryMeshMaterial_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x80 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141f5a7c0

// @f4 0x141f5b010
// hkMemoryMeshMaterial::getClassType   hkmemorymeshmaterial.h:40
namespace f4m_141f5b020 {
extern unsigned char hkMemoryMeshMaterialClass[];

void* hkMemoryMeshMaterial_getClassType()
{
    return hkMemoryMeshMaterialClass;
}
}   // namespace f4m_141f5b020

// @f4 0x141f5b090
// hkArray<hkRefPtr<hkMeshTexture>,hkContainerHeapAllocator>::insertAt   hkarray.h:354
namespace f4m_141f5b0a0 {
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkArrayBase_insertAt(void*, void*, int, void*);

void hkArray_insertAt(void* apArg1, int apArg2, void* apArg3)
{
    hkArrayBase_insertAt(apArg1, hkContainerHeapAllocator_s_alloc, apArg2, apArg3);
}
}   // namespace f4m_141f5b0a0
