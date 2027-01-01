#pragma once
#include "scaleform/render/d3d1x/d3d1x_shaderdescs.h"

namespace Scaleform {

namespace Render {

namespace D3D1x {

struct ShaderIndexEntry {
    Scaleform::Render::D3D1x::VertexShaderDesc::ShaderIndex VertexIndex;  // 0x0
    Scaleform::Render::D3D1x::FragShaderDesc::ShaderIndex FragIndex;  // 0x4
    Scaleform::Render::D3D1x::GeometryShaderDesc::ShaderIndex GeometryIndex;  // 0x8
    Scaleform::Render::D3D1x::HullShaderDesc::ShaderIndex HullIndex;  // 0xc
    Scaleform::Render::D3D1x::DomainShaderDesc::ShaderIndex DomainIndex;  // 0x10
    Scaleform::Render::D3D1x::ComputeShaderDesc::ShaderIndex ComputeIndex;  // 0x14
};

}  // namespace D3D1x

}  // namespace Render

}  // namespace Scaleform
