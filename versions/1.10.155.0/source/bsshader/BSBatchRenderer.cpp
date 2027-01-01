#include <float.h>
#include <stdlib.h>
#include "bscore/bstarray.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "bsgraphics/bsgraphicsrenderer.h"
#include "bsgraphics/bsgraphicsstate.h"
#include "bsshader/bsbatchrenderer.h"
#include "bsshader/bsbatchrenderer.local.h"
#include "bsshader/bsrenderpass.h"
#include "bsshader/bsshader.h"
#include "bsshader/shaders/bsskyshader.h"
#include "gamebryo/corelibs/nimain/bsgeometry.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nibound.h"
#include "gamebryo/corelibs/nimain/nicamera.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

namespace { int GroupingAlphaCompare(const void *a, const void *b); }
extern MEM_CONTEXT etMemContextS;
namespace BSMTAManager { bool QEnabled(); }
namespace BSMTAManager { bool QIsExecuting(); }
namespace BSMTAManager { void DeferRegisterBatchRendererPass(BSBatchRenderer *, BSRenderPass *); }
namespace BSGraphics { extern Renderer gRenderer; }
extern __declspec(thread) MEM_CONTEXT etMemContextS;
namespace BSGraphics { extern State gState; }

BSBatchRenderer::CommandBufferPassesDataEntry::CommandBufferPassesDataEntry() : pData(0), uiGroupAndPass(0) {}

BSBatchRenderer::CommandBufferPassesData::CommandBufferPassesData() : pCurrentBuffer(pBuffer), pNext(nullptr), uiFrame(BSGraphics::gState.uiFrameCount) {}

BSBatchRenderer::CommandBufferPassesData::~CommandBufferPassesData() {}

void BSBatchRenderer::CommandBufferPassesData::Reset() {
    pCurrentBuffer = pBuffer;
    uiFrame = BSGraphics::gState.uiFrameCount;
}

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

void BSBatchRenderer::GeometryGroup::RegisterPass(BSRenderPass *apRenderPass, bool abAddToFront, bool abAutoClearPasses) {
    AutoMemContext memContext(MC_RENDER_ACCUMULATOR, true, __FILE__, __LINE__);
    if (static_cast<unsigned char>(ucFlags & 1) > 0) {
        if (abAddToFront) {
            if (!PassList.pHead)
                PassList.pTail = apRenderPass;
            apRenderPass->SetPassGroupNext(PassList.pHead);
            PassList.pHead = apRenderPass;
        } else {
            if (!PassList.pHead)
                PassList.pHead = apRenderPass;
            else
                PassList.pTail->SetPassGroupNext(apRenderPass);
            PassList.pTail = apRenderPass;
            apRenderPass->SetPassGroupNext(0);
        }
    } else {
        if (!pBatchRenderer)
            pBatchRenderer = new BSBatchRenderer(BRCM_NO_GROUPS);
        pBatchRenderer->bAutoClearPasses = abAutoClearPasses;
        pBatchRenderer->RegisterPassGeometryGroup(apRenderPass, BSBatchRenderer::GG_NONE, false);
    }
    ++uiCount;
}

void BSBatchRenderer::RenderPersistentPassList(PersistentPassList &arPassList, bool abAlphaPass) {
    if (arPassList.pHead)
        RenderPersistentPassListImpl(arPassList, abAlphaPass);
}

BSBatchRenderer::GeometryGroup *BSBatchRenderer::GetNextGroupingAlphasGroup() {
    unsigned int uiindex = uiGroupingAlphasGroupCount;
    if (uiindex < 511) {
        unsigned int next = uiindex + 1;
        unsigned int limit = 511;
        uiGroupingAlphasGroupCount = next;
        if (next < limit)
            limit = next;
        uiindex = limit;
    }
    return &pGroupingAlphasGroup[uiindex - 1];
}

void BSBatchRenderer::SortGroupingAlphaGroups() {
    qsort(pGroupingAlphasGroup, uiGroupingAlphasGroupCount, 40, GroupingAlphaCompare);
}

void BSBatchRenderer::ResetGroupingAlphaGroups() {
    uiGroupingAlphasGroupCount = 0;
}

namespace {

RenderPassDepthSortFunctor::RenderPassDepthSortFunctor(const NiCamera *apCamera, bool abGetSortByClosestPoint) :
    kViewDir(apCamera->GetWorldDirection()), bSortByClosestPoint(abGetSortByClosestPoint) {
}

RenderPassDepthSortFunctor::~RenderPassDepthSortFunctor() {}

int RenderPassDepthSortFunctor::operator()(const BSRenderPass *apFirst, const BSRenderPass *apSecond) const {
    const NiBound &firstBound = apFirst->pGeometry->GetWorldBound();
    const NiBound &secondBound = apSecond->pGeometry->GetWorldBound();
    float fFirst = firstBound.GetCenter() * kViewDir;
    float fSecond = secondBound.GetCenter() * kViewDir;
    if (bSortByClosestPoint) {
        fFirst -= firstBound.GetRadius();
        fSecond -= secondBound.GetRadius();
    }
    return fFirst == fSecond ? 0 : fFirst < fSecond ? 1 : -1;
}

}  // namespace

void BSBatchRenderer::SortAlphaPasses(const NiCamera *apCamera, bool abGetSortByClosestPoint) {
    pAlphaGroup->PassList.AlphaSort(apCamera, abGetSortByClosestPoint);
}

float BSBatchRenderer::GetNextAlphaDepth(const NiPoint3 &arViewDir, float afRadiusMultiplier) {
    float fnextAlphaDepth = -FLT_MAX;
    BSRenderPass *pPass = pAlphaGroup->PassList.pHead;
    bool bResult = pPass && pPass->pGeometry;
    if (bResult) {
        fnextAlphaDepth = arViewDir * pPass->pGeometry->GetWorldBound().m_kCenter - afRadiusMultiplier * pPass->pGeometry->GetWorldBoundRadius();
        if (uiGroupingAlphasGroupCount) {
            float fgroupDepth = pGroupingAlphasGroup[uiGroupingAlphasGroupCount - 1].QDepth();
            if (fgroupDepth > fnextAlphaDepth)
                fnextAlphaDepth = fgroupDepth;
        }
    } else if (uiGroupingAlphasGroupCount)
        fnextAlphaDepth = pGroupingAlphasGroup[uiGroupingAlphasGroupCount - 1].QDepth();
    return fnextAlphaDepth;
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

void BSBatchRenderer::RegisterPassImpl(BSRenderPass *apRenderPass) {
    unsigned int uigroupIndex = apRenderPass->uiPassEnum;
    int tableIndex = apRenderPass->pShader->QShaderType();
    unsigned int slot = 0;
    AddToPassMap(slot, tableIndex, uigroupIndex);
    bool bResult = apRenderPass->pCommandBuffer && bRegisterCommandBuffers;
    if (bResult)
        UpdateCommandBufferPasses(-1, apRenderPass->uiPassEnum, apRenderPass->pCommandBuffer,
            &RenderPassA[apRenderPass->pShader->QShaderType()][slot]);
    PassGroup *bucket = &RenderPassA[apRenderPass->pShader->QShaderType()][slot];
    bucket->AddUnsorted(apRenderPass);
}

void BSBatchRenderer::RegisterGeometryGroupPassImpl(BSRenderPass *apRenderPass, BSBatchRenderer::GEOMETRY_GROUP_ENUM aGroup,
                                                    BSBatchRenderer::GeometryGroup *apGeometryGroup, bool aAddToFront) {
    if (apRenderPass->pCommandBuffer && bRegisterCommandBuffers)
        (pGeometryGroupsA[aGroup]->pBatchRenderer ? pGeometryGroupsA[aGroup]->pBatchRenderer : this)->UpdateCommandBufferPasses(aGroup,
            apRenderPass->uiPassEnum, apRenderPass->pCommandBuffer, 0);
    apGeometryGroup->RegisterPass(apRenderPass, aAddToFront, true);
}
