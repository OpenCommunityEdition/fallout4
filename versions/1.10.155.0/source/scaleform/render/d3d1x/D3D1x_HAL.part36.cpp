#include "f4_common.h"
#include <d3d11.h>
#include <string.h>
#include <type_traits>

// @f4 0x1421534e0
// Scaleform::Render::D3D1x::HAL::createDepthStencilStates   d3d1x_hal.cpp:558
namespace f4m_1421534f0 {
typedef int BOOL;
typedef long HRESULT;
typedef unsigned char UINT8;

enum D3D11_DEPTH_WRITE_MASK
{
    D3D11_DEPTH_WRITE_MASK_ZERO = 0,
    D3D11_DEPTH_WRITE_MASK_ALL = 1
};

enum D3D11_COMPARISON_FUNC
{
    D3D11_COMPARISON_NEVER = 1
};

enum D3D11_STENCIL_OP
{
    D3D11_STENCIL_OP_KEEP = 1
};

struct D3D11_DEPTH_STENCILOP_DESC
{
    D3D11_STENCIL_OP StencilFailOp;
    D3D11_STENCIL_OP StencilDepthFailOp;
    D3D11_STENCIL_OP StencilPassOp;
    D3D11_COMPARISON_FUNC StencilFunc;
};

struct D3D11_DEPTH_STENCIL_DESC
{
    BOOL DepthEnable;
    D3D11_DEPTH_WRITE_MASK DepthWriteMask;
    D3D11_COMPARISON_FUNC DepthFunc;
    BOOL StencilEnable;
    UINT8 StencilReadMask;
    UINT8 StencilWriteMask;
    D3D11_DEPTH_STENCILOP_DESC FrontFace;
    D3D11_DEPTH_STENCILOP_DESC BackFace;
};

struct ID3D11DepthStencilState;

struct ID3D11Device
{
    virtual HRESULT __stdcall QueryInterface();
    virtual unsigned long __stdcall AddRef();
    virtual unsigned long __stdcall Release();
    virtual HRESULT __stdcall CreateBuffer();
    virtual HRESULT __stdcall CreateTexture1D();
    virtual HRESULT __stdcall CreateTexture2D();
    virtual HRESULT __stdcall CreateTexture3D();
    virtual HRESULT __stdcall CreateShaderResourceView();
    virtual HRESULT __stdcall CreateUnorderedAccessView();
    virtual HRESULT __stdcall CreateRenderTargetView();
    virtual HRESULT __stdcall CreateDepthStencilView();
    virtual HRESULT __stdcall CreateInputLayout();
    virtual HRESULT __stdcall CreateVertexShader();
    virtual HRESULT __stdcall CreateGeometryShader();
    virtual HRESULT __stdcall CreateGeometryShaderWithStreamOutput();
    virtual HRESULT __stdcall CreatePixelShader();
    virtual HRESULT __stdcall CreateHullShader();
    virtual HRESULT __stdcall CreateDomainShader();
    virtual HRESULT __stdcall CreateComputeShader();
    virtual HRESULT __stdcall CreateClassLinkage();
    virtual HRESULT __stdcall CreateBlendState();
    virtual HRESULT __stdcall CreateDepthStencilState(const D3D11_DEPTH_STENCIL_DESC* pDepthStencilDesc, ID3D11DepthStencilState** ppDepthStencilState);
};

namespace Scaleform
{
    namespace Render
    {
        enum DepthStencilFunction
        {
            DepthStencilFunction_Ignore
        };

        enum StencilOp
        {
            StencilOp_Ignore
        };

        struct HALDepthStencilDescriptor
        {
            BOOL DepthTestEnable;
            BOOL DepthWriteEnable;
            BOOL StencilEnable;
            BOOL unk0C;
            DepthStencilFunction DepthFunction;
            DepthStencilFunction StencilFunction;
            StencilOp StencilPassOp;
            StencilOp StencilFailOp;
            StencilOp StencilZFailOp;
        };
    }
}

// Scaleform::Render::HAL::DepthStencilDescriptors
extern const Scaleform::Render::HALDepthStencilDescriptor Render_HAL_DepthStencilModeTable[];
// DepthStencilFunctionToD3D1x
extern const D3D11_COMPARISON_FUNC ComparisonFunctions[];
// StencilOpToD3D1x
extern const D3D11_STENCIL_OP StencilOperations[];

namespace Scaleform
{
    namespace Render
    {
        namespace D3D1x
        {
            class HAL
            {
            public:
                enum
                {
                    DepthStencil_Count = 8
                };

                bool createDepthStencilStates();

                char pad0[0x38688];
                ID3D11Device* pDevice;
                char pad38690[0x38b10 - 0x38690];
                ID3D11DepthStencilState* DepthStencilStates[DepthStencil_Count];
            };

            // src: PC_PDB_2019 0x1421534f0
            bool HAL::createDepthStencilStates()
            {
                memset(DepthStencilStates, 0, sizeof(DepthStencilStates));
                for (unsigned state = 0; state < DepthStencil_Count; ++state)
                {
                    D3D11_DEPTH_STENCIL_DESC desc;
                    memset(&desc, 0, sizeof desc);
                    const HALDepthStencilDescriptor& halDesc = Render_HAL_DepthStencilModeTable[state];
                    desc.StencilEnable = halDesc.StencilEnable ? 1 : 0;
                    desc.DepthEnable = (halDesc.DepthTestEnable || halDesc.DepthWriteEnable) ? 1 : 0;
                    desc.DepthWriteMask = halDesc.DepthWriteEnable ? D3D11_DEPTH_WRITE_MASK_ALL : D3D11_DEPTH_WRITE_MASK_ZERO;
                    desc.DepthFunc = ComparisonFunctions[halDesc.DepthFunction];
                    desc.StencilReadMask = 0xFF;
                    desc.StencilWriteMask = 0xFF;
                    desc.FrontFace.StencilFunc = ComparisonFunctions[halDesc.StencilFunction];
                    desc.FrontFace.StencilPassOp = StencilOperations[halDesc.StencilPassOp];
                    desc.FrontFace.StencilFailOp = StencilOperations[halDesc.StencilFailOp];
                    desc.FrontFace.StencilDepthFailOp = StencilOperations[halDesc.StencilZFailOp];
                    desc.BackFace = desc.FrontFace;
                    if (pDevice->CreateDepthStencilState(&desc, &DepthStencilStates[state]) < 0)
                        return false;
                }
                return true;
            }
        }
    }
}
}   // namespace f4m_1421534f0
