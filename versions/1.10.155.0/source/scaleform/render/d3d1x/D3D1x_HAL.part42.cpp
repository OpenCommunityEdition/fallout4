#include "f4_common.h"
#include <d3d11.h>
#include <string.h>
#include <type_traits>

// @f4 0x142153660
// Scaleform::Render::D3D1x::HAL::createRasterStates   d3d1x_hal.cpp:622
namespace f4m_142153670 {
// src: PC_PDB_2019 0x142153670
namespace Scaleform {
namespace Render {
namespace D3D1x {

class HAL {
public:
    char pad0[0x38688];
    ID3D11Device* pDevice;
    char pad1[0x38b50 - 0x38690];
    ID3D11RasterizerState* RasterStates[3];

    bool createRasterStates();
};

bool HAL::createRasterStates() {
    memset(RasterStates, 0, sizeof(RasterStates));

    for (unsigned int i = 0; i < 3; ++i) {
        D3D11_RASTERIZER_DESC rsdesc;
        memset(&rsdesc, 0, sizeof(rsdesc));
        rsdesc.CullMode = D3D11_CULL_NONE;
        rsdesc.DepthClipEnable = TRUE;
        rsdesc.FillMode = D3D11_FILL_SOLID;

        switch (i) {
        case 1:
            rsdesc.FillMode = D3D11_FILL_WIREFRAME;
            break;
        }

        if (FAILED(pDevice->CreateRasterizerState(&rsdesc, &RasterStates[i])))
            return false;
    }
    return true;
}

} // namespace D3D1x
} // namespace Render
} // namespace Scaleform
}   // namespace f4m_142153670
