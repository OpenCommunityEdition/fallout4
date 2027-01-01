#include "f4_common.h"
#include <d3d11.h>
#include <xmmintrin.h>
#include <stdint.h>
#include <windows.h>
#include <new>
#include <intrin.h>

// @f4 0x141d0b010
// BSGraphics::Renderer::UpdateViewPort   bsgraphicsrenderer.cpp:2730
namespace f4m_141d0b020 {
struct __declspec(align(16)) NiPoint3A { float x, y, z; };

namespace BSGraphics
{
    struct ViewData
    {
        struct { float left, right, top, bottom; } viewPort;
        struct { float minDepth, maxDepth; } viewDepthRange;
        __m128 viewUp, viewRight, viewDir;
        __m128 viewMat[4], projMat[4], viewProjMat[4], viewProjUnjittered[4];
        __m128 currentViewProjUnjittered[4], previousViewProjUnjittered[4], inv1stPersonProjMat[4];
    };
    class DomainShader;
    class HullShader;
    class PixelShader;
    class VertexShader;
    enum AlphaBlendAlphaToCoverage : int;
    enum AlphaBlendMode : int;
    enum AlphaBlendWriteMode : int;
    enum DepthStencilDepthMode : int;
    enum DepthStencilExtraMode : int;
    enum DepthStencilStencilMode : int;
    enum RasterStateCullMode : int;
    enum RasterStateDepthBiasMode : int;
    enum RasterStateFillMode : int;
    enum RasterStateScissorMode : int;
    enum SetRenderTargetMode : int;
    enum TextureAddressMode : int;
    enum TextureFilterMode : int;
    struct __declspec(align(16)) RendererShadowState
    {
        int uiDirty;
        int uiVSTextureDirty;
        int uiVSTextureStateDirty;
        int uiDSTextureDirty;
        int uiDSTextureStateDirty;
        int uiPSTextureDirty;
        int uiPSTextureStateDirty;
        int uiCSTextureDirty;
        int uiCSTextureStateDirty;
        int uiCSUAVDirty;
        bool bReadOnlyDepth;
        bool bReadOnlyStencil;
        bool UsesVertexIndexBuffer;
        int iRenderTargets[8];
        int iDepthStencil;
        int iDepthStencilSlice;
        int iCubeMapRenderTarget;
        int iCubeMapRenderTargetView;
        SetRenderTargetMode eSetRenderTargetMode[8];
        SetRenderTargetMode eSetDepthStencilMode;
        SetRenderTargetMode eSetCubeMapRenderTargetMode;
        int CurrentRenderTargetIndex;
        int CurrentDepthStencilTargetIndex;
        int CurrentCubeMapRenderTargetIndex;
        D3D11_VIEWPORT ViewPort;
        DepthStencilDepthMode eDepthStencilDepthMode;
        DepthStencilStencilMode eDepthStencilStencilMode;
        DepthStencilExtraMode eDepthStencilExMode;
        unsigned int uiStencilRef;
        RasterStateFillMode eRasterStateFillMode;
        RasterStateCullMode eRasterStateCullMode;
        RasterStateDepthBiasMode eRasterStateDepthBiasMode;
        RasterStateScissorMode eRasterStateScissorMode;
        AlphaBlendMode eAlphaBlendMode;
        AlphaBlendAlphaToCoverage eAlphaBlendAlphaToCoverage;
        AlphaBlendWriteMode eAlphaBlendWriteMode;
        bool bAlphaTestEnabled;
        float fAlphaTestRef;
        TextureAddressMode eVSTextureAddressMode[16];
        TextureFilterMode eVSTextureFilterMode[16];
        ID3D11ShaderResourceView* pVSTexture[16];
        unsigned int uiVSTextureMinLodMode[16];
        TextureAddressMode eDSTextureAddressMode[16];
        TextureFilterMode eDSTextureFilterMode[16];
        ID3D11ShaderResourceView* pDSTexture[16];
        unsigned int uiDSTextureMinLodMode[16];
        TextureAddressMode ePSTextureAddressMode[16];
        TextureFilterMode ePSTextureFilterMode[16];
        ID3D11ShaderResourceView* pPSTexture[16];
        unsigned int uiPSTextureMinLodMode[16];
        TextureAddressMode eCSTextureAddressMode[16];
        TextureFilterMode eCSTextureFilterMode[16];
        ID3D11ShaderResourceView* pCSTexture[16];
        unsigned int uiCSTextureMinLodMode[16];
        ID3D11UnorderedAccessView* pCSUAV[8];
        ID3D11Buffer* pVertexConstantBuffer[3];
        ID3D11Buffer* pPixelConstantBuffer[3];
        ID3D11Buffer* pDomainConstantBuffer[3];
        ID3D11Buffer* pHullConstantBuffer[3];
        unsigned __int64 uiVertexDesc;
        VertexShader* pCurrentVertexShader;
        DomainShader* pCurrentDomainShader;
        HullShader* pCurrentHullShader;
        PixelShader* pCurrentPixelShader;
        D3D_PRIMITIVE_TOPOLOGY eTopology;
        NiPoint3A PosAdjust;
        NiPoint3A PreviousPosAdjust;
        ViewData CameraData;
        float ClearColor[4];
        float PreviousClearColor[4];
        unsigned char ClearStencil;
    };

    struct ConstantGroup
    {
        ID3D11Buffer* buffer;
        float* data;
        bool dataIsCPUWorkBuffer;
    };

    template<unsigned int Techniques, unsigned int Materials, unsigned int Geometries>
    struct StageBuffers
    {
        ID3D11Buffer* technique[Techniques];
        ID3D11Buffer* material[Materials];
        ID3D11Buffer* geometry[Geometries];
    };

    class Context
    {
    public:
        ID3D11DeviceContext* deferredContext;
        ID3D11Buffer* shaderConstantBuffer[541];
        StageBuffers<20, 10, 28> vertexBuffers;
        StageBuffers<20, 10, 20> hullBuffers, domainBuffers;
        StageBuffers<36, 20, 40> pixelBuffers;
        StageBuffers<20, 20, 34> computeBuffers;
        ID3D11Buffer* alphaTestConstantBuffer;
        ID3D11Buffer* perFrameConstantBuffer;
        ID3D11Buffer* computeConstantBuffer;
        ID3D11Buffer* instanceTransformConstantBuffer;
        ConstantGroup miscConstantGroup;
        RendererShadowState shadowState;
    };


    class RenderTargetManager
    {
    public:
        unsigned int QCurrentRenderTargetWidth() const;
        unsigned int QCurrentRenderTargetHeight() const;
        unsigned int QCurrentCubeMapRenderTargetWidth() const;
        unsigned int QCurrentCubeMapRenderTargetHeight() const;
    };

    class Renderer
    {
    public:
        void UpdateViewPort(RendererShadowState&, unsigned int, unsigned int, bool);
    };
}

extern BSGraphics::RenderTargetManager BSGraphics_gRenderTargetManager;
extern float DAT_143850cb8, DAT_143850cbc;
extern __declspec(thread) BSGraphics::Context* BSGraphics_pCurContext;
extern BSGraphics::Context* BSGraphics_pDefaultContext;

// src: PC_PDB_2019 0x141d0b020
void BSGraphics::Renderer::UpdateViewPort(RendererShadowState& arShadowState, unsigned int aiWidth,
                                          unsigned int aiHeight, bool abForceMatchRenderTarget)
{
    float width, height;
    float widthScale = 1.0f;
    float heightScale = 1.0f;
    if (aiWidth) {
        width = static_cast<float>(aiWidth);
        height = static_cast<float>(aiHeight);
    } else {
        if (!abForceMatchRenderTarget) {
            widthScale = DAT_143850cb8;
            heightScale = DAT_143850cbc;
        }
        if (arShadowState.iCubeMapRenderTarget != -1) {
            width = static_cast<float>(BSGraphics_gRenderTargetManager.QCurrentCubeMapRenderTargetWidth());
            height = static_cast<float>(BSGraphics_gRenderTargetManager.QCurrentCubeMapRenderTargetHeight());
        } else {
            width = static_cast<float>(BSGraphics_gRenderTargetManager.QCurrentRenderTargetWidth());
            height = static_cast<float>(BSGraphics_gRenderTargetManager.QCurrentRenderTargetHeight());
        }
    }
    const RendererShadowState& current = BSGraphics_pCurContext ? BSGraphics_pCurContext->shadowState : BSGraphics_pDefaultContext->shadowState;
    const ViewData& camera = current.CameraData;
    arShadowState.ViewPort.TopLeftX = width * camera.viewPort.left;
    arShadowState.ViewPort.TopLeftY = (1.0f - camera.viewPort.top) * height;
    arShadowState.ViewPort.Width = (camera.viewPort.right - camera.viewPort.left) * width * widthScale;
    arShadowState.ViewPort.Height = (camera.viewPort.top - camera.viewPort.bottom) * height * heightScale;
    arShadowState.ViewPort.MinDepth = camera.viewDepthRange.minDepth;
    arShadowState.ViewPort.MaxDepth = camera.viewDepthRange.maxDepth;
    arShadowState.uiDirty |= 2;
}
}   // namespace f4m_141d0b020
