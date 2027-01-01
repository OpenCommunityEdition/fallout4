#include "f4_common.h"
#include <malloc.h>
#include <d3d11.h>


// 1.10.163: 0x142339580
namespace f4m_142339580 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct ID3D11Device
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual int32_t unknown018(void* desc, void* initialData, void** buffer);
};

struct BufferDesc
{
    uint32_t ByteWidth;
    uint32_t Usage;
    uint32_t BindFlags;
    uint32_t CPUAccessFlags;
    uint32_t MiscFlags;
    uint32_t StructureByteStride;
};

struct IndexBuffer
{
    uint8_t unknown000[0x20];
    uint32_t count;
    uint8_t unknown024[0x1c];
    void* buffer;
};

bool FUN_142339580(IndexBuffer* object, ID3D11Device* device)
{
    _alloca(0);
    BufferDesc desc;
    desc.ByteWidth = object->count;
    desc.Usage = 2;
    desc.BindFlags = 2;
    desc.CPUAccessFlags = 0x10000;
    desc.MiscFlags = 0;
    desc.StructureByteStride = 0;
    return device->unknown018(&desc, 0, &object->buffer) >= 0;
}
}   // namespace f4m_142339580
