#pragma once
#ifndef D3D11_IGNORE_SDK_LAYERS
#define D3D11_IGNORE_SDK_LAYERS // only the debug layer; the compiler stops in it under wibo
#endif
#include <d3d11.h>
#include <dxgiformat.h>

namespace Scaleform { namespace Render { namespace D3D1x { class HAL; }}}

namespace Scaleform {

namespace Render {

namespace D3D1x {

struct D3D1xVertexDeclBuilder {
    D3D1xVertexDeclBuilder();
    void Add(const char *, unsigned int, DXGI_FORMAT);
    D3D11_INPUT_ELEMENT_DESC Elements[8];  // 0x0
    unsigned short Count;  // 0x100
};

struct ShaderConstantRange {
    ShaderConstantRange(Scaleform::Render::D3D1x::HAL *, float *);
    void Update(int, int, int);
    void Finish(bool);
    float * UniformData;  // 0x0
    D3D11_MAPPED_SUBRESOURCE MappedBuffer;  // 0x8
    ID3D11Buffer * pConstantBuffer;  // 0x18
    Scaleform::Render::D3D1x::HAL * pHal;  // 0x20
};

}  // namespace D3D1x

}  // namespace Render

}  // namespace Scaleform
