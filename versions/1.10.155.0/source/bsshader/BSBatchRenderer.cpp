#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bsgraphics/bsgraphicsrenderer.h"
#include "bsshader/bsbatchrenderer.h"
#include "bsshader/bsbatchrenderer.local.h"
#include "bsshader/bsrenderpass.h"
#include "bsshader/bsshader.h"
#include "bsshader/shaders/bsskyshader.h"
#include "gamebryo/corelibs/nimain/bsgeometry.h"
#include "gamebryo/corelibs/nimain/nicamera.h"

extern MEM_CONTEXT etMemContextS;
namespace BSMTAManager { bool QEnabled(); }
namespace BSMTAManager { bool QIsExecuting(); }
namespace BSMTAManager { void DeferRegisterBatchRendererPass(BSBatchRenderer *, BSRenderPass *); }
namespace BSGraphics { extern Renderer gRenderer; }

BSBatchRenderer::CommandBufferPassesDataEntry::CommandBufferPassesDataEntry() : pData(0), uiGroupAndPass(0) {}

BSBatchRenderer::CommandBufferPassesData::~CommandBufferPassesData() {}

BSBatchRenderer::CommandBufferPassesDataEntry::~CommandBufferPassesDataEntry() {}

void BSBatchRenderer::InitSDM() {
    pLastShader = 0;
    uiLastPass = 0;
    pLastMaterial = 0;
}

int IndexIntCompare(unsigned int apitem1, unsigned int apitem2) {
    return apitem1 < apitem2 ? -1 : 1;
}

void BSBatchRenderer::ShaderSetup(BSRenderPass *apRenderPass, BSShader *apShader, bool abAlphaPass) {
    if (apShader != BSSkyShader::pInstance && abAlphaPass)
        apShader->SetupGeometryAlphaBlending(apRenderPass->GetAlphaProperty(), apRenderPass->pShaderProperty);
    apShader->SetupGeometry(apRenderPass);
}

void BSBatchRenderer::ShaderSetup(BSRenderPass *apRenderPass, BSShader *apShader) {
    apShader->SetupGeometry(apRenderPass);
    apShader->SetupGeometryAlphaBlending(apRenderPass->GetAlphaProperty(), apRenderPass->pShaderProperty);
}

void BSBatchRenderer::RenderPassImmediately_Standard(BSRenderPass *apRenderPass, bool abAlphaPass) {
    AutoMemContext memContext(MC_RENDER_SYSTEM, true, __FILE__, __LINE__);
    BSShader *pShader = apRenderPass->pShader;
    if (pShader != BSSkyShader::pInstance && abAlphaPass)
        pShader->SetupGeometryAlphaBlending(apRenderPass->GetAlphaProperty(), apRenderPass->pShaderProperty);
    pShader->SetupGeometry(apRenderPass);
    Draw(apRenderPass);
    pShader->RestoreGeometry(apRenderPass);
}

void BSBatchRenderer::RenderPassImmediately_Custom(BSRenderPass *apRenderPass) {
    BSShader *pShader = apRenderPass->pShader;
    pShader->SetupGeometry(apRenderPass);
    pShader->SetupGeometryAlphaBlending(apRenderPass->GetAlphaProperty(), apRenderPass->pShaderProperty);
    Draw(apRenderPass);
    pShader->RestoreGeometry(apRenderPass);
}

void BSBatchRenderer::RenderPassImmediately_Skinned(BSRenderPass *apRenderPass, bool abAlphaPass) {
    BSGeometry *pGeometry = apRenderPass->pGeometry;
    BSShader *pShader = apRenderPass->pShader;
    BSShader::InvalidateSkinInstance();
    if (pShader != BSSkyShader::pInstance && abAlphaPass)
        pShader->SetupGeometryAlphaBlending(apRenderPass->GetAlphaProperty(), apRenderPass->pShaderProperty);
    pShader->SetupGeometry(apRenderPass);
    pShader->FlushBoneMatrices(*pGeometry);
    Draw(apRenderPass);
    pShader->RestoreGeometry(apRenderPass);
}

void BSBatchRenderer::EndPass() {
    if (pLastShader)
        pLastShader->RestoreTechnique(uiLastPass);
    if (bPIXEventStarted)
        BSGraphics::gRenderer.PopDebugMarker();
    pLastShader = 0;
    uiLastPass = 0;
    pLastMaterial = 0;
}

BSBatchRenderer::GeometryGroup::~GeometryGroup() {
    if (pBatchRenderer) {
        delete pBatchRenderer;
        pBatchRenderer = 0;
    }
}

void BSBatchRenderer::RenderPersistentPassList(PersistentPassList &arPassList, bool abAlphaPass) {
    if (arPassList.pHead)
        RenderPersistentPassListImpl(arPassList, abAlphaPass);
}

void BSBatchRenderer::ResetGroupingAlphaGroups() {
    uiGroupingAlphasGroupCount = 0;
}

namespace {

RenderPassDepthSortFunctor::~RenderPassDepthSortFunctor() {}

}  // namespace

void BSBatchRenderer::SortAlphaPasses(const NiCamera *apCamera, bool abGetSortByClosestPoint) {
    pAlphaGroup->PassList.AlphaSort(apCamera, abGetSortByClosestPoint);
}

void BSBatchRenderer::RenderPassImpl(BSRenderPass *apPass, unsigned int auiPass, bool abAlphaPass) {
    if (RenderPassImmediately(apPass, auiPass, abAlphaPass) && apPass->GetPassGroupNext()) {
        BSRenderPass *pPassGroupNext = apPass->GetPassGroupNext();
        do {
            RenderPassImmediatelySameTechnique(pPassGroupNext, abAlphaPass);
            pPassGroupNext = pPassGroupNext->GetPassGroupNext();
        } while (pPassGroupNext);
    }
    if (pLastShader)
        pLastShader->RestoreTechnique(uiLastPass);
    if (bPIXEventStarted)
        BSGraphics::gRenderer.PopDebugMarker();
    pLastShader = 0;
    uiLastPass = 0;
    pLastMaterial = 0;
}

void BSBatchRenderer::ResetShadowState() {
    pLastShader = 0;
    uiLastPass = 0;
    pLastMaterial = 0;
}

void BSBatchRenderer::RegisterPass(BSRenderPass *apRenderPass) {
    if (BSMTAManager::QEnabled() && BSMTAManager::QIsExecuting())
        BSMTAManager::DeferRegisterBatchRendererPass(this, apRenderPass);
    else
        RegisterPassImpl(apRenderPass);
}

void BSBatchRenderer::RegisterGeometryGroupPassImpl(BSRenderPass *apRenderPass, BSBatchRenderer::GEOMETRY_GROUP_ENUM aGroup,
                                                    BSBatchRenderer::GeometryGroup *apGeometryGroup, bool aAddToFront) {
    if (apRenderPass->pCommandBuffer && bRegisterCommandBuffers)
        (pGeometryGroupsA[aGroup]->pBatchRenderer ? pGeometryGroupsA[aGroup]->pBatchRenderer : this)->UpdateCommandBufferPasses(aGroup,
            apRenderPass->uiPassEnum, apRenderPass->pCommandBuffer, 0);
    apGeometryGroup->RegisterPass(apRenderPass, aAddToFront, true);
}
