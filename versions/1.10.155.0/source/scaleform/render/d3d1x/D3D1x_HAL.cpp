#include <d3d11.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "scaleform/render/d3d1x/d3d1x_hal.h"
#include "scaleform/render/d3d1x/d3d1x_texture.h"
#include "scaleform/render/render_hal.h"

namespace Scaleform { namespace Render { namespace D3D1x {

HAL::~HAL() {
    HAL::ShutdownHAL();
}

bool HAL::IsRasterModeSupported(HAL::RasterModeType aeRasterModeType) const {
    return aeRasterModeType != HAL::RasterMode_Point;
}

void HAL::applyRasterModeImpl(HAL::RasterModeType aeRasterModeType) {
    pDeviceContext->RSSetState(RasterStates[aeRasterModeType]);
}

void HAL::destroyBlendStates() {
    for (unsigned int i = 0; i < 41; ++i) {
        if (BlendStates[i])
            BlendStates[i]->Release();
    }
    memset(BlendStates, 0, 328);
}

ID3D11Buffer *HAL::getNextConstantBuffer() {
    CurrentConstantBuffer = CurrentConstantBuffer + 1 & 7;
    return ConstantBuffers[CurrentConstantBuffer];
}

void HAL::drawPrimitive(unsigned int auiValue, unsigned int auiValue2) {
    pDeviceContext->Draw(auiValue, 0);
}

void HAL::drawIndexedPrimitive(unsigned int auiValue, unsigned int auiValue2, unsigned int auiValue3, unsigned __int64 aiValue,
                               unsigned __int64 aiValue2) {
    pDeviceContext->DrawIndexed(auiValue, static_cast<unsigned int>(aiValue), aiValue2);
}

void HAL::drawIndexedInstanced(unsigned int auiValue, unsigned int auiValue2, unsigned int auiValue3, unsigned __int64 aiValue,
                               unsigned __int64 aiValue2) {
    pDeviceContext->DrawIndexedInstanced(auiValue, auiValue3, static_cast<unsigned int>(aiValue), aiValue2, 0);
}

}}}  // namespace Scaleform::Render::D3D1x
