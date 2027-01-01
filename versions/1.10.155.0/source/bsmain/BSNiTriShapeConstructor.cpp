#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSSpinLock.h"
#include <intrin.h>
#include <stdint.h>
#include "MemoryManager.h"
#include <string.h>
#include <type_traits>
#include "NiPoint3.h"

// @f4 0x141d02e10
// BSNiTriShapeConstructor::BSNiTriShapeConstructor   bsnitrishapeconstructor.cpp:27
namespace f4m_141d02e20 {
struct MemoryManager {
    void *Allocate(uint64_t size, unsigned int alignment, bool inPlace);
};

struct RefCounted {
    uint64_t unk00;
    long refCount;              
};

struct Container {
    RefCounted *owner;          
    void *unk08;                
    void *unk10;                
    void *unk18;                
    void *unk20;                
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(void *lock, void *state);

Container *BSNiTriShapeConstructor_ctor(Container *self, RefCounted *owner)
{
    self->owner = owner;
    if (owner != 0)
        _InterlockedIncrement(&owner->refCount);

    self->unk08 = 0;
    self->unk10 = 0;
    self->unk18 = 0;
    self->unk20 = 0;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    self->unk08 = DAT_1438cc980.Allocate(0xbfff4, 0, false);

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    void *block = DAT_1438cc980.Allocate(0xffff0, 0, false);
    if (block != 0)
    {
        int count = 0xfffe;
        uint64_t *cursor = (uint64_t *)((uint8_t *)block + 8);
        do
        {
            --count;
            cursor[-1] = 0;
            cursor[0] = 0;
            cursor += 2;
        } while (count >= 0);
    }
    else
    {
        block = 0;
    }
    self->unk10 = block;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    self->unk18 = DAT_1438cc980.Allocate(0x5fffa, 0, false);

    return self;
}
}   // namespace f4m_141d02e20

// @f4 0x141d03000
// BSNiTriShapeConstructor::AddTriangles   bsnitrishapeconstructor.cpp:47
namespace f4m_141d03010 {
struct Entry_141d03010
{
    uint32_t unk00;                
    uint32_t unk04;                
    uint32_t unk08;                
};

struct Source_141d03010
{
    uint64_t unk00;                
    uint64_t unk08;                
    uint64_t unk10;                
    uint64_t unk18;                
    uint32_t unk20;                
};

struct Vertex_141d03010
{
    uint32_t unk00;                
    uint32_t unk04;                
    uint32_t unk08;                
    uint32_t unk0c;                
};

struct Builder_141d03010
{
    uint64_t unk00;                
    Entry_141d03010* entries;      
    Vertex_141d03010* vertices;    
    uint16_t* indices;             
    uint32_t vertexCount;          
    uint32_t indexCount;           
};

void BSNiTriShapeConstructor_Flush(Builder_141d03010* builder);

void BSNiTriShapeConstructor_AddTriangles(Builder_141d03010* builder, uint32_t count, const Source_141d03010* source, const Vertex_141d03010* vertex)
{
    if (builder->vertexCount + count > 0xffff || builder->indexCount + count > 0x2fffd)
        BSNiTriShapeConstructor_Flush(builder);

    Source_141d03010* destination = (Source_141d03010*)&builder->entries[builder->vertexCount];
    destination->unk00 = source->unk00;
    destination->unk08 = source->unk08;
    destination->unk10 = source->unk10;
    destination->unk18 = source->unk18;
    destination->unk20 = source->unk20;

    for (uint32_t i = 0; i < count; ++i)
    {
        builder->vertices[builder->vertexCount + i] = *vertex;
        builder->indices[builder->indexCount + i] = (uint16_t)i + (uint16_t)builder->vertexCount;
    }

    builder->vertexCount += count;
    builder->indexCount += count;
}
}   // namespace f4m_141d03010

// @f4 0x141d030f0
// BSNiTriShapeConstructor::AddTriangles   bsnitrishapeconstructor.cpp:73
namespace f4m_141d03100 {
struct MeshData_141d03100 {
    uint64_t unk00;
    void* vertices;          
    void* unk10;             
    uint16_t* indices;       
    uint32_t vertexCount;    
    uint32_t indexCount;     
};

void BSNiTriShapeConstructor_Flush(MeshData_141d03100* self);

void BSNiTriShapeConstructor_AddTriangles_2(MeshData_141d03100* self, uint32_t vertexCount, uint32_t indexCount,
                   const void* vertexData, const void* unkData, const uint16_t* indexData)
{
    if (self->vertexCount + vertexCount > 0xffff || self->indexCount + indexCount > 0x2fffd)
        BSNiTriShapeConstructor_Flush(self);

    memcpy((uint8_t*)self->vertices + (uint64_t)self->vertexCount * 12, vertexData, (uint64_t)vertexCount * 12);
    memcpy((uint8_t*)self->unk10 + (uint64_t)self->vertexCount * 16, unkData, (uint64_t)vertexCount * 16);
    memcpy(self->indices + self->indexCount, indexData, (uint64_t)indexCount * 2);

    for (uint32_t i = 0; i < indexCount; i++)
        self->indices[self->indexCount + i] += (uint16_t)self->vertexCount;

    self->vertexCount += vertexCount;
    self->indexCount += indexCount;
}
}   // namespace f4m_141d03100

// @f4 0x141d031f0
// BSNiTriShapeConstructor::AddTriangles   bsnitrishapeconstructor.cpp:97
namespace f4m_141d03200 {
// src: PC_PDB_2019 0x141d03200
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3& operator=(NiPoint3 const& o) { x=o.x; y=o.y; z=o.z; return *this; }
};
class NiColorA {
public:
    float r, g, b, a;
};

template <class T>
class BSScrapArray {
    char m_pad0[8];
    T* m_pData;
    char m_pad1[8];
    unsigned int m_uiSize;
public:
    unsigned int size() const { return m_uiSize; }
    T const& operator[](unsigned int i) const { return m_pData[i]; }
};

class BSNiTriShapeConstructor {
    void* spParentNode;
    NiPoint3* pVertexArray;
    NiColorA* pColorArray;
    unsigned short* pIndicesArray;
    unsigned int uiVertexCount;
    unsigned int uiIndicesCount;
public:
    void Flush();
    void AddTriangles(BSScrapArray<NiPoint3> const& arVertexArray,
                      BSScrapArray<NiColorA> const& arColorArray,
                      BSScrapArray<unsigned short> const& arIndicesArray);
};

void BSNiTriShapeConstructor::AddTriangles(BSScrapArray<NiPoint3> const& arVertexArray,
                                           BSScrapArray<NiColorA> const& arColorArray,
                                           BSScrapArray<unsigned short> const& arIndicesArray)
{
    if (uiVertexCount + arVertexArray.size() > 0xffff ||
        arIndicesArray.size() + uiIndicesCount > 0x2fffd)
        Flush();

    unsigned int j = 0;
    while (j < arIndicesArray.size()) {
        unsigned short idx = arIndicesArray[j] + uiVertexCount;
        pIndicesArray[uiIndicesCount++] = idx;
        ++j;
    }

    unsigned int i = 0;
    while (i < arVertexArray.size()) {
        pVertexArray[uiVertexCount] = arVertexArray[i];
        pColorArray[uiVertexCount] = arColorArray[i];
        ++uiVertexCount;
        ++i;
    }
}
}   // namespace f4m_141d03200

// @f4 0x141d03300
// BSNiTriShapeConstructor::Flush   bsnitrishapeconstructor.cpp:125
namespace f4m_141d03310 {
struct Obj1;
struct Obj2;
struct Obj3;

struct Ctor
{
    void* spParentNode;
    void* pVertexArray;
    void* pColorArray;
    void* pIndicesArray;
    uint32_t uiVertexCount;
    uint32_t uiIndicesCount;
};

struct Obj1
{
    virtual void vf0();
    virtual void* vf1(int, void*, uint32_t, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, bool);
};

struct Obj2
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
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void* vf42(int, void*);
};

struct Obj3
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
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58(void*, bool);
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern void* IRendererResourceManager_pInstance;
void MemoryManager_UpdateInitState(void*, void*);
void* MemoryManager_GetThreadScrapHeap(void*);
void ScrapHeap_Deallocate(void*, void*);
void* ScrapHeap_Allocate(void*, unsigned __int64, unsigned __int64);
void* memcpy_f(void*, const void*, unsigned __int64);
void BSGeometry_AttachProperty(void*, void*);

void BSNiTriShapeConstructor_Flush(Ctor* a1)
{
    if (a1->uiVertexCount > 0 && a1->uiIndicesCount > 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        void* scrap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
        void* positions = ScrapHeap_Allocate(scrap, (unsigned __int64)a1->uiVertexCount * 12, 8);
        void* colors = ScrapHeap_Allocate(scrap, (unsigned __int64)a1->uiVertexCount * 16, 8);
        void* indices = ScrapHeap_Allocate(scrap, (unsigned __int64)a1->uiIndicesCount * 2, 8);
        memcpy_f(positions, a1->pVertexArray, (unsigned __int64)a1->uiVertexCount * 12);
        memcpy_f(colors, a1->pColorArray, (unsigned __int64)a1->uiVertexCount * 16);
        memcpy_f(indices, a1->pIndicesArray, (unsigned __int64)a1->uiIndicesCount * 2);
        void* mgr = IRendererResourceManager_pInstance;
        void* shape = ((Obj1*)mgr)->vf1((int)(a1->uiIndicesCount / 3u), indices, a1->uiVertexCount, positions, 0, 0, 0, 0, 0, colors, 0, 0, 0, 0, 0, false);
        void* prop = ((Obj2*)IRendererResourceManager_pInstance)->vf42(0, 0);
        BSGeometry_AttachProperty(shape, prop);
        ((Obj3*)a1->spParentNode)->vf58(shape, true);
        a1->uiVertexCount = 0;
        a1->uiIndicesCount = 0;
        ScrapHeap_Deallocate(scrap, indices);
        ScrapHeap_Deallocate(scrap, colors);
        ScrapHeap_Deallocate(scrap, positions);
    }
}
}   // namespace f4m_141d03310
