#include "f4_common.h"
#include <d3d11.h>
#include <string.h>
#include <type_traits>

// @f4 0x142153110
// Scaleform::Render::D3D1x::HAL::createConstantBuffers   d3d1x_hal.cpp:652
namespace f4m_142153120 {
namespace Scaleform {
namespace Render {
namespace D3D1x {
class HAL {
    unsigned char renderState[0x38688];
    ID3D11Device* pDevice;
    unsigned char shaderState[0x4d8];
    ID3D11Buffer* pConstantBuffers[8];

public:
    bool createConstantBuffers();
};

// src: PC_PDB_2019 0x142153120
bool HAL::createConstantBuffers() {
    // CreateBuffer stores its owned references directly in the slots used by teardown.
    memset(pConstantBuffers, 0, sizeof(pConstantBuffers));
    D3D11_BUFFER_DESC desc = {};
    for (unsigned index = 0; index < 8; ++index) {
        desc.ByteWidth = 0x40c0;
        desc.Usage = D3D11_USAGE_DYNAMIC;
        desc.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
        desc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
        if (FAILED(pDevice->CreateBuffer(&desc, nullptr, &pConstantBuffers[index])))
            return false;
    }
    return true;
}
}
}
}
}   // namespace f4m_142153120
