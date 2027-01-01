#include "f4_common.h"
#include <malloc.h>
#include <d3d11.h>

// @f4 0x142339840
// Scaleform::Render::D3D1x::VertexBuffer::allocBuffer   d3d1x_meshcache.h:332
namespace f4m_142339850 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct ID3D11Device
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual int32_t unknown018(void* desc, void* initialData, void* buffer);
};

struct VertexBuffer
{
    uint8_t unknown000[0x20];
    uint32_t size;
    uint8_t unknown024[0x1c];
    uint8_t unknown040;
};

bool D3D1x_VertexBuffer_allocBuffer(VertexBuffer* object, ID3D11Device* device)
{
    struct Data
    {
        uint32_t byteWidth;
        uint32_t usage;
        uint32_t bindFlags;
        uint32_t accessFlags[2];
        uint32_t stride;
    };

    Data data;
    data.byteWidth = object->size;
    data.usage = 2;
    data.bindFlags = 1;
    data.accessFlags[0] = 0x10000;
    data.accessFlags[1] = 0;
    data.stride = 0;
    return device->unknown018(&data, 0, &object->unknown040) >= 0;
}
}   // namespace f4m_142339850
