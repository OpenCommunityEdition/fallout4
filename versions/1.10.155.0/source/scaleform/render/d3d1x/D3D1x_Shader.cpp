#include "scaleform/render/d3d1x/d3d1x_shader.local.h"

namespace Scaleform { namespace Render { namespace D3D1x {

D3D1xVertexDeclBuilder::D3D1xVertexDeclBuilder() : Count(0) {}

ShaderConstantRange::ShaderConstantRange(HAL *apHAL, float *apValue) : UniformData(apValue), pConstantBuffer(0), pHal(apHAL) {}

}}}  // namespace Scaleform::Render::D3D1x
