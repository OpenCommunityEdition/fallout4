#pragma once
#ifndef D3D11_IGNORE_SDK_LAYERS
#define D3D11_IGNORE_SDK_LAYERS // only the debug layer; the compiler stops in it under wibo
#endif
#include <d3d11.h>
#include "scaleform/render/d3d1x/d3d1x_texture.h"

namespace Scaleform { namespace Render { class MappedTextureBase; class Texture; class ThreadCommandQueue; }}

namespace {

class BSScaleformTextureManager : public Scaleform::Render::D3D1x::TextureManager {
public:
    BSScaleformTextureManager(ID3D11Device *, ID3D11DeviceContext *, void *, Scaleform::Render::ThreadCommandQueue *);
protected:
    virtual Scaleform::Render::MappedTextureBase * mapTexture(Scaleform::Render::Texture *, unsigned int, unsigned int);
    virtual void unmapTexture(Scaleform::Render::Texture *, bool);
};

}  // namespace
