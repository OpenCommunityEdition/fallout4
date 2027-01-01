#include <d3d11.h>
#include "scaleform/render/d3d1x/d3d1x_hal.h"
#include "scaleform/render/d3d1x/d3d1x_shader.h"
#include "scaleform/render/d3d1x/d3d1x_shader.local.h"
#include "scaleform/render/d3d1x/d3d1x_shaderdescs.h"

namespace Scaleform { namespace Render { namespace D3D1x {

void VertexShader::Shutdown() {
    pProg = 0;
}

void FragShader::Shutdown() {
    pProg = 0;
}

D3D1xVertexDeclBuilder::D3D1xVertexDeclBuilder() : Count(0) {}

ShaderConstantRange::ShaderConstantRange(HAL *apHAL, float *apValue) : UniformData(apValue), pConstantBuffer(0), pHal(apHAL) {}

void ShaderConstantRange::Finish(bool abValue) {
    if (pConstantBuffer) {
        pHal->pDeviceContext->Unmap(pConstantBuffer, 0);
        if (abValue)
            pHal->pDeviceContext->PSSetConstantBuffers(0, 1, &pConstantBuffer);
        else
            pHal->pDeviceContext->VSSetConstantBuffers(0, 1, &pConstantBuffer);
    }
}

void ShaderInterface::BeginScene() {
    ID3D11DeviceContext *pDeviceContext = pHal->pDeviceContext;
    pDeviceContext->CSSetShader(0, 0, 0);
    pDeviceContext->DSSetShader(0, 0, 0);
    pDeviceContext->GSSetShader(0, 0, 0);
    pDeviceContext->HSSetShader(0, 0, 0);
    pLastVS = 0;
    pLastDecl = 0;
    pLastFS = 0;
}

bool ShaderManager::HasInstancingSupport() const {
    return ShaderModel >= ShaderDesc::ShaderVersion_D3D1xFL10X;
}

void ShaderManager::BeginScene() {}

void ShaderManager::EndScene() {}

}}}  // namespace Scaleform::Render::D3D1x
