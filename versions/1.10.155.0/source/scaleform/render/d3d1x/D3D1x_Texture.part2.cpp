#include "f4_common.h"
#include <new>
#include <stddef.h>

// @f4 0x1421442a0
// Scaleform::Render::D3D1x::IsD3DFormatMipGenCompatible   d3d1x_texture.cpp:122
namespace f4m_1421442b0 {
bool Render_D3D1x_IsD3DFormatMipGenCompatible(int a_code)
{
    switch (a_code)
    {
    case 2: case 10: case 11: case 13: case 16: case 24: case 26: case 28:
    case 29: case 31: case 34: case 35: case 37: case 41: case 49: case 51:
    case 54: case 56: case 58: case 61: case 63: case 65:
        return true;
    case 3: case 4: case 5: case 6: case 7: case 8: case 9: case 12:
    case 14: case 15: case 17: case 18: case 19: case 20: case 21: case 22:
    case 23: case 25: case 27: case 30: case 32: case 33: case 36: case 38:
    case 39: case 40: case 42: case 43: case 44: case 45: case 46: case 47:
    case 48: case 50: case 52: case 53: case 55: case 57: case 59: case 60:
    case 62: case 64:
        return false;
    }
    return false;
}
}   // namespace f4m_1421442b0

// @f4 0x142144320
// Scaleform::Render::D3D1x::IsD3DFormatRescaleCompatible   d3d1x_texture.cpp:99
namespace f4m_142144330 {
// addr: 0x142144330
// src: reasoned from disassembly

bool Render_D3D1x_IsD3DFormatRescaleCompatible(int key, int* first, int* second)
{
    switch (key)
    {
    case 0x1c:
    case 0x57:
        *first = 1;
        *second = 2;
        return true;
    case 0x41:
        *first = 9;
        *second = 4;
        return true;
    default:
        return false;
    }
}
}   // namespace f4m_142144330

// @f4 0x1421443c0
// Scaleform::Render::D3D1x::Texture::IsValid   d3d1x_texture.h:99
namespace f4m_1421443d0 {
struct Object;

struct Object
{
    uint8_t pad0[0x58];
    void* m58; // +0x58
};


bool D3D1x_Texture_IsValid(Object* apArg1)
{
    return (apArg1->m58 != 0);
}
}   // namespace f4m_1421443d0

// @f4 0x142144970
// Scaleform::Render::D3D1x::Texture::ReleaseHWTextures   d3d1x_texture.cpp:350
namespace f4m_142144980 {
struct IUnknown {
    virtual long QueryInterface(const void*, void**) = 0;
    virtual unsigned long AddRef() = 0;
    virtual unsigned long Release() = 0;
};
struct ID3D11Resource : IUnknown {};
struct ID3D11View : IUnknown {};
extern void Scaleform_ArrayDataBase_Reserve(void*, const void*, size_t);
extern void Scaleform_ArrayDataBase_Reserve_2(void*, const void*, size_t);
namespace Scaleform {
void* GetCurrentThreadId();
template<class T> struct KillList {
    T* Data;
    size_t Size, Capacity;
    void Reserve(size_t n);
    void PushBack(T value) {
        size_t n = Size + 1;
        if (n < Size) {
            if (n < (Capacity >> 1)) Reserve(n);
        } else if (n > Capacity) Reserve(n + (n >> 2));
        Size = n;
        new (Data + n - 1) T(value);
    }
};
template<> inline void KillList<ID3D11Resource*>::Reserve(size_t n) { Scaleform_ArrayDataBase_Reserve(this,this,n); }
template<> inline void KillList<ID3D11View*>::Reserve(size_t n) { Scaleform_ArrayDataBase_Reserve_2(this,this,n); }
namespace Render {
struct TextureManager {
    char managerState[48];
    void* RenderThreadId;
    char deviceAndTextures[352];
    KillList<ID3D11Resource*> D3DTextureKillList;
    KillList<ID3D11View*> D3DViewKillList;
};
struct TextureManagerLocks { char lockState[16]; TextureManager* pManager; };
class Texture {
public:
    virtual void ReleaseHWTextures(bool);
    char refAndList[24];
    TextureManagerLocks* pManagerLocks;
    char imageAndFormat[21];
    unsigned char TextureCount;
    char textureState[26];
};
namespace D3D1x {
class Texture : public Render::Texture {
    struct HWTextureDesc {
        unsigned Width, Height;
        ID3D11Resource* pTexture;
        ID3D11View* pView;
        ID3D11Resource* pStaging;
    };
    HWTextureDesc* pTextures;
    HWTextureDesc Texture0;
public:
    virtual void ReleaseHWTextures(bool staging);
};
// src: PC_PDB_2019 0x142144980
void Texture::ReleaseHWTextures(bool staging) {
    Render::Texture::ReleaseHWTextures(staging);
    TextureManager* manager = pManagerLocks->pManager;
    bool deferred = !manager->RenderThreadId || GetCurrentThreadId() != manager->RenderThreadId;
    for (unsigned i = 0; i < TextureCount; ++i) {
        ID3D11Resource* texture = pTextures[i].pTexture;
        ID3D11View* view = pTextures[i].pView;
        ID3D11Resource* stage = staging ? pTextures[i].pStaging : 0;
        if (texture) {
            if (deferred) {
                manager->D3DTextureKillList.PushBack(texture);
                manager->D3DViewKillList.PushBack(view);
                if (stage) manager->D3DTextureKillList.PushBack(stage);
            } else {
                texture->Release();
                view->Release();
                if (stage) stage->Release();
            }
        }
        pTextures[i].pTexture = 0;
        pTextures[i].pView = 0;
        if (staging) pTextures[i].pStaging = 0;
    }
}
}
}
}
}   // namespace f4m_142144980
