#include "f4_common.h"
#include <stdlib.h>
#include "MemoryManager.h"
#include <windows.h>
#include <d3d11.h>


// 1.10.163: 0x141d18040
namespace f4m_141d18040 {
// Creates the renderer's pools of dynamic constant buffers: for each pool, one buffer for every multiple of 16 bytes
// up to the pool's limit (slot 0 stays unused), then three single buffers of fixed sizes.

typedef unsigned int UINT;

enum D3D11_USAGE
{
    D3D11_USAGE_DEFAULT = 0,
    D3D11_USAGE_IMMUTABLE = 1,
    D3D11_USAGE_DYNAMIC = 2,
    D3D11_USAGE_STAGING = 3,
};

enum D3D11_BIND_FLAG
{
    D3D11_BIND_CONSTANT_BUFFER = 0x4,
};

enum D3D11_CPU_ACCESS_FLAG
{
    D3D11_CPU_ACCESS_WRITE = 0x10000,
};

// The Direct3D 11 buffer description.  src: Windows SDK (d3d11.h)
struct D3D11_BUFFER_DESC
{
    UINT ByteWidth;           // 00
    D3D11_USAGE Usage;        // 04
    UINT BindFlags;           // 08
    UINT CPUAccessFlags;      // 0C
    UINT MiscFlags;           // 10
    UINT StructureByteStride; // 14
};

struct D3D11_SUBRESOURCE_DATA;
struct ID3D11Buffer;

// The start of the Direct3D 11 device interface.  src: Windows SDK (d3d11.h)
class ID3D11Device
{
public:
    virtual long __stdcall QueryInterface(const void* riid, void** object) = 0;
    virtual unsigned long __stdcall AddRef() = 0;
    virtual unsigned long __stdcall Release() = 0;
    virtual long __stdcall CreateBuffer(const D3D11_BUFFER_DESC* desc, const D3D11_SUBRESOURCE_DATA* initialData,
                                        ID3D11Buffer** buffer) = 0;
};

extern ID3D11Device* DAT_14609bf88;

struct ConstantBufferCache
{
    uint64_t unk00; // 00
    ID3D11Buffer* buffers8[541]; // 8: one buffer per 16-byte size below 0x21D0
    ID3D11Buffer* buffers10F0[20]; // 10F0: one buffer per 16-byte size below 0x140
    ID3D11Buffer* buffers1190[10]; // 1190: one buffer per 16-byte size below 0xA0
    ID3D11Buffer* buffers11E0[28]; // 11E0: one buffer per 16-byte size below 0x1C0
    ID3D11Buffer* buffers12C0[20]; // 12C0: one buffer per 16-byte size below 0x140
    ID3D11Buffer* buffers1360[10]; // 1360: one buffer per 16-byte size below 0xA0
    ID3D11Buffer* buffers13B0[20]; // 13B0: one buffer per 16-byte size below 0x140
    ID3D11Buffer* buffers1450[20]; // 1450: one buffer per 16-byte size below 0x140
    ID3D11Buffer* buffers14F0[10]; // 14F0: one buffer per 16-byte size below 0xA0
    ID3D11Buffer* buffers1540[20]; // 1540: one buffer per 16-byte size below 0x140
    ID3D11Buffer* buffers15E0[36]; // 15E0: one buffer per 16-byte size below 0x240
    ID3D11Buffer* buffers1700[20]; // 1700: one buffer per 16-byte size below 0x140
    ID3D11Buffer* buffers17A0[40]; // 17A0: one buffer per 16-byte size below 0x280
    ID3D11Buffer* buffers18E0[20]; // 18E0: one buffer per 16-byte size below 0x140
    ID3D11Buffer* buffers1980[20]; // 1980: one buffer per 16-byte size below 0x140
    ID3D11Buffer* buffers1A20[34]; // 1A20: one buffer per 16-byte size below 0x220
    ID3D11Buffer* unk1B30;   // 1B30
    ID3D11Buffer* unk1B38;   // 1B38
    ID3D11Buffer* unk1B40;   // 1B40
    ID3D11Buffer* unk1B48;   // 1B48
};

void FUN_141d18040(ConstantBufferCache* cache)
{
    D3D11_BUFFER_DESC desc;
    desc.Usage = D3D11_USAGE_DYNAMIC;
    desc.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
    desc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
    desc.MiscFlags = 0;
    desc.StructureByteStride = 0;

    for (uint32_t index = 1; index < 541; ++index) {
        desc.ByteWidth = index * 16;
        DAT_14609bf88->CreateBuffer(&desc, 0, &cache->buffers8[index]);
    }
    for (uint32_t index = 1; index < 20; ++index) {
        desc.ByteWidth = index * 16;
        DAT_14609bf88->CreateBuffer(&desc, 0, &cache->buffers10F0[index]);
    }
    for (uint32_t index = 1; index < 10; ++index) {
        desc.ByteWidth = index * 16;
        DAT_14609bf88->CreateBuffer(&desc, 0, &cache->buffers1190[index]);
    }
    for (uint32_t index = 1; index < 28; ++index) {
        desc.ByteWidth = index * 16;
        DAT_14609bf88->CreateBuffer(&desc, 0, &cache->buffers11E0[index]);
    }
    for (uint32_t index = 1; index < 20; ++index) {
        desc.ByteWidth = index * 16;
        DAT_14609bf88->CreateBuffer(&desc, 0, &cache->buffers12C0[index]);
    }
    for (uint32_t index = 1; index < 10; ++index) {
        desc.ByteWidth = index * 16;
        DAT_14609bf88->CreateBuffer(&desc, 0, &cache->buffers1360[index]);
    }
    for (uint32_t index = 1; index < 20; ++index) {
        desc.ByteWidth = index * 16;
        DAT_14609bf88->CreateBuffer(&desc, 0, &cache->buffers13B0[index]);
    }
    for (uint32_t index = 1; index < 20; ++index) {
        desc.ByteWidth = index * 16;
        DAT_14609bf88->CreateBuffer(&desc, 0, &cache->buffers1450[index]);
    }
    for (uint32_t index = 1; index < 10; ++index) {
        desc.ByteWidth = index * 16;
        DAT_14609bf88->CreateBuffer(&desc, 0, &cache->buffers14F0[index]);
    }
    for (uint32_t index = 1; index < 20; ++index) {
        desc.ByteWidth = index * 16;
        DAT_14609bf88->CreateBuffer(&desc, 0, &cache->buffers1540[index]);
    }
    for (uint32_t index = 1; index < 36; ++index) {
        desc.ByteWidth = index * 16;
        DAT_14609bf88->CreateBuffer(&desc, 0, &cache->buffers15E0[index]);
    }
    for (uint32_t index = 1; index < 20; ++index) {
        desc.ByteWidth = index * 16;
        DAT_14609bf88->CreateBuffer(&desc, 0, &cache->buffers1700[index]);
    }
    for (uint32_t index = 1; index < 40; ++index) {
        desc.ByteWidth = index * 16;
        DAT_14609bf88->CreateBuffer(&desc, 0, &cache->buffers17A0[index]);
    }
    for (uint32_t index = 1; index < 20; ++index) {
        desc.ByteWidth = index * 16;
        DAT_14609bf88->CreateBuffer(&desc, 0, &cache->buffers18E0[index]);
    }
    for (uint32_t index = 1; index < 20; ++index) {
        desc.ByteWidth = index * 16;
        DAT_14609bf88->CreateBuffer(&desc, 0, &cache->buffers1980[index]);
    }
    for (uint32_t index = 1; index < 34; ++index) {
        desc.ByteWidth = index * 16;
        DAT_14609bf88->CreateBuffer(&desc, 0, &cache->buffers1A20[index]);
    }

    desc.ByteWidth = 0x2F0;
    DAT_14609bf88->CreateBuffer(&desc, 0, &cache->unk1B38);
    desc.ByteWidth = 0x240;
    DAT_14609bf88->CreateBuffer(&desc, 0, &cache->unk1B40);
    desc.ByteWidth = 0xFFF0;
    DAT_14609bf88->CreateBuffer(&desc, 0, &cache->unk1B48);
}
}   // namespace f4m_141d18040
