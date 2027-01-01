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
