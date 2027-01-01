#include "scaleform/render/d3d1x/d3d1x_shaderdescs.h"
#include "scaleform/render/d3d1x/d3d1x_shaderdescs.local.h"

extern const Scaleform::Render::D3D1x::ShaderIndexEntry ShaderIndexingData[805][4];

namespace Scaleform { namespace Render { namespace D3D1x {

const VertexShaderDesc *VertexShaderDesc::GetDesc(ShaderDesc::ShaderType aeShaderType, ShaderDesc::ShaderVersion aeShaderVersion) {
    return Descs[ShaderIndexingData[ShaderDesc::GetShaderIndex(aeShaderType)][aeShaderVersion].VertexIndex];
}

VertexShaderDesc::ShaderIndex VertexShaderDesc::GetShaderIndex(ShaderDesc::ShaderType aeShaderType,
                                                               ShaderDesc::ShaderVersion aeShaderVersion) {
    return ShaderIndexingData[ShaderDesc::GetShaderIndex(aeShaderType)][aeShaderVersion].VertexIndex;
}

const FragShaderDesc *FragShaderDesc::GetDesc(ShaderDesc::ShaderType aeShaderType, ShaderDesc::ShaderVersion aeShaderVersion) {
    return Descs[ShaderIndexingData[ShaderDesc::GetShaderIndex(aeShaderType)][aeShaderVersion].FragIndex];
}

FragShaderDesc::ShaderIndex FragShaderDesc::GetShaderIndex(ShaderDesc::ShaderType aeShaderType, ShaderDesc::ShaderVersion aeShaderVersion) {
    return ShaderIndexingData[ShaderDesc::GetShaderIndex(aeShaderType)][aeShaderVersion].FragIndex;
}

const GeometryShaderDesc *GeometryShaderDesc::GetDesc(ShaderDesc::ShaderType aeShaderType, ShaderDesc::ShaderVersion aeShaderVersion) {
    return Descs[ShaderIndexingData[ShaderDesc::GetShaderIndex(aeShaderType)][aeShaderVersion].GeometryIndex];
}

GeometryShaderDesc::ShaderIndex GeometryShaderDesc::GetShaderIndex(ShaderDesc::ShaderType aeShaderType,
                                                                   ShaderDesc::ShaderVersion aeShaderVersion) {
    return ShaderIndexingData[ShaderDesc::GetShaderIndex(aeShaderType)][aeShaderVersion].GeometryIndex;
}

const HullShaderDesc *HullShaderDesc::GetDesc(ShaderDesc::ShaderType aeShaderType, ShaderDesc::ShaderVersion aeShaderVersion) {
    return Descs[ShaderIndexingData[ShaderDesc::GetShaderIndex(aeShaderType)][aeShaderVersion].HullIndex];
}

HullShaderDesc::ShaderIndex HullShaderDesc::GetShaderIndex(ShaderDesc::ShaderType aeShaderType, ShaderDesc::ShaderVersion aeShaderVersion) {
    return ShaderIndexingData[ShaderDesc::GetShaderIndex(aeShaderType)][aeShaderVersion].HullIndex;
}

const DomainShaderDesc *DomainShaderDesc::GetDesc(ShaderDesc::ShaderType aeShaderType, ShaderDesc::ShaderVersion aeShaderVersion) {
    return Descs[ShaderIndexingData[ShaderDesc::GetShaderIndex(aeShaderType)][aeShaderVersion].DomainIndex];
}

DomainShaderDesc::ShaderIndex DomainShaderDesc::GetShaderIndex(ShaderDesc::ShaderType aeShaderType,
                                                               ShaderDesc::ShaderVersion aeShaderVersion) {
    return ShaderIndexingData[ShaderDesc::GetShaderIndex(aeShaderType)][aeShaderVersion].DomainIndex;
}

const ComputeShaderDesc *ComputeShaderDesc::GetDesc(ShaderDesc::ShaderType aeShaderType, ShaderDesc::ShaderVersion aeShaderVersion) {
    return Descs[ShaderIndexingData[ShaderDesc::GetShaderIndex(aeShaderType)][aeShaderVersion].ComputeIndex];
}

ComputeShaderDesc::ShaderIndex ComputeShaderDesc::GetShaderIndex(ShaderDesc::ShaderType aeShaderType,
                                                                 ShaderDesc::ShaderVersion aeShaderVersion) {
    return ShaderIndexingData[ShaderDesc::GetShaderIndex(aeShaderType)][aeShaderVersion].ComputeIndex;
}

}}}  // namespace Scaleform::Render::D3D1x
