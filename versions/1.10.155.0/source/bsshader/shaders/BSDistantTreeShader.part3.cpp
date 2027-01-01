#include "f4_common.h"
#include <intrin.h>
#include <d3d11.h>
#include <DirectXMath.h>
#include "NiPoint3A.h"

// @f4 0x142889990
// BSDistantTreeShader::SetupGeometry   bsdistanttreeshader.cpp:206
namespace f4m_1428899a0 {
class BSShader;
class BSShaderProperty;

// src: reasoned (NiAVObject world transform at 0x70: rotation rows, then translate with scale in w)
class BSGeometry {
public:
    uint8_t pad_0000[0x70];
    DirectX::XMVECTOR kWorldRotate[3];
    DirectX::XMVECTOR kWorldTranslateScale;
};

class BSRenderPass {
public:
    char* pCommandBuffer;
    BSShader* pShader;
    BSShaderProperty* pShaderProperty;
    BSGeometry* pGeometry;
};

namespace BSGraphics {

enum ConstantGroupLevel {
    CONSTANT_GROUP_LEVEL_GEOMETRY = 2
};

class ConstantGroup {
public:
    ID3D11Buffer* pBuffer;
    float* pData;
};

class VertexShader {
public:
    uint8_t pad_0000[0x58];
    uint8_t ucConstantOffsets[20];
};

struct RendererShadowState {
    uint8_t pad_0000[0x620];
    ID3D11Buffer* pVSConstantBuffers[3];
    uint8_t pad_0638[0x6b0 - 0x638];
    NiPoint3A kPosAdjust;
    uint8_t pad_06c0[0x7a0 - 0x6c0];
    DirectX::XMMATRIX kViewProj;
};

class Context {
public:
    ConstantGroup& GetConstantBuffer(VertexShader* apShader, ConstantGroupLevel aeLevel);

    uint8_t pad_0000[0x1b70];
    RendererShadowState kCurrentState;
};

void CheckCurrentThread();

extern __declspec(thread) ID3D11DeviceContext* BSGraphics_pContext;
extern __declspec(thread) Context* BSGraphics_pCurContext;
extern Context* BSGraphics_pDefaultContext;

class Renderer {
public:
    const NiPoint3A& QPosAdjust() const;
};

// @f4-second-body 0x141c95a70
inline const NiPoint3A& Renderer::QPosAdjust() const {
    Context* pContext = BSGraphics_pCurContext;
    RendererShadowState* pState = pContext ? &pContext->kCurrentState : &BSGraphics_pDefaultContext->kCurrentState;
    return pState->kPosAdjust;
}

} // namespace BSGraphics

extern BSGraphics::Renderer BSGraphics_gRenderer;
extern BSGraphics::VertexShader* BSShader_pCurrentVertexShader;
extern float DAT_146722200[];

class BSDistantTreeShader {
public:
    virtual void SetupGeometry(BSRenderPass* apCurrentPass);
};

// src: PC_PDB_2019 0x1428899a0
void BSDistantTreeShader::SetupGeometry(BSRenderPass* apCurrentPass) {
    using namespace DirectX;
    BSGeometry* pGeometry = apCurrentPass->pGeometry;

    XMMATRIX kobjmat;
    XMVECTOR kTranslateScale = pGeometry->kWorldTranslateScale;
    const NiPoint3A& kPosAdjust = BSGraphics_gRenderer.QPosAdjust();
    XMVECTOR kScale = XMVectorSplatW(kTranslateScale);
    XMVECTOR kPos = XMVectorSubtract(kTranslateScale, _mm_load_ps(&kPosAdjust.x));
    kPos = XM_PERMUTE_PS(kPos, _MM_SHUFFLE(0, 2, 1, 3));
    kPos = _mm_move_ss(kPos, g_XMOne);
    kobjmat.r[1] = XMVectorMultiply(pGeometry->kWorldRotate[1], kScale);
    kobjmat.r[0] = XMVectorMultiply(pGeometry->kWorldRotate[0], kScale);
    kobjmat.r[3] = XM_PERMUTE_PS(kPos, _MM_SHUFFLE(0, 2, 1, 3));
    kobjmat.r[2] = XMVectorMultiply(pGeometry->kWorldRotate[2], kScale);

    BSGraphics::VertexShader* pShader = BSShader_pCurrentVertexShader;
    BSGraphics::CheckCurrentThread();
    BSGraphics::ConstantGroup& kGroup = BSGraphics::BSGraphics_pCurContext->GetConstantBuffer(pShader, BSGraphics::CONSTANT_GROUP_LEVEL_GEOMETRY);
    if (kGroup.pBuffer) {
        D3D11_MAPPED_SUBRESOURCE kMapped;
        BSGraphics::BSGraphics_pContext->Map(kGroup.pBuffer, 0, D3D11_MAP_WRITE_DISCARD, 0, &kMapped);
        kGroup.pData = static_cast<float*>(kMapped.pData);
    }

    uint8_t ucOffset = BSShader_pCurrentVertexShader->ucConstantOffsets[17];
    XMMATRIX* pDest = reinterpret_cast<XMMATRIX*>((ucOffset != 0xff) ? (kGroup.pData + ucOffset) : DAT_146722200);
    BSGraphics::Context* pContext = BSGraphics::BSGraphics_pCurContext;
    BSGraphics::RendererShadowState* pState = pContext ? &pContext->kCurrentState : &BSGraphics::BSGraphics_pDefaultContext->kCurrentState;
    *pDest = XMMatrixMultiplyTranspose(kobjmat, pState->kViewProj);

    BSGraphics::CheckCurrentThread();
    if (kGroup.pBuffer)
        BSGraphics::BSGraphics_pContext->Unmap(kGroup.pBuffer, 0);

    BSGraphics::CheckCurrentThread();
    pContext = BSGraphics::BSGraphics_pCurContext;
    BSGraphics::RendererShadowState* pCurrent = pContext ? &pContext->kCurrentState : &BSGraphics::BSGraphics_pDefaultContext->kCurrentState;
    if (kGroup.pBuffer != pCurrent->pVSConstantBuffers[BSGraphics::CONSTANT_GROUP_LEVEL_GEOMETRY]) {
        BSGraphics::BSGraphics_pContext->VSSetConstantBuffers(BSGraphics::CONSTANT_GROUP_LEVEL_GEOMETRY, 1, &kGroup.pBuffer);
        pCurrent->pVSConstantBuffers[BSGraphics::CONSTANT_GROUP_LEVEL_GEOMETRY] = kGroup.pBuffer;
    }
}
}   // namespace f4m_1428899a0
