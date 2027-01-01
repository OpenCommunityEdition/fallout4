#include <intrin.h>
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bsgraphics/bsgraphicsrenderer.h"
#include "bsgraphics/bsgraphicsstate.h"
#include "bsgraphics/win32/bsgraphicsrenderer_win32.h"
#include "bsshader/bsbatchrenderer.h"
#include "bsshader/bslight.h"
#include "bsshader/bsrenderpass.h"
#include "bsshader/bsshaderaccumulator.h"
#include "bsshader/bsshadermanager.h"
#include "bsshader/bsshaderproperty.h"
#include "bsshader/debrisinstancegroup.h"
#include "bsshader/shaders/bsskyshader.h"
#include "gamebryo/corelibs/nimain/bsgeometry.h"
#include "gamebryo/corelibs/nimain/niaccumulator.h"
#include "gamebryo/corelibs/nimain/nialphaaccumulator.h"
#include "gamebryo/corelibs/nimain/nibacktofrontaccumulator.h"
#include "gamebryo/corelibs/nimain/nibound.h"
#include "gamebryo/corelibs/nimain/nicamera.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

#undef BS_FILE
#define BS_FILE "BSShaderAccumulator.cpp"
namespace BSGraphics { extern BSGraphics::Renderer gRenderer; }
namespace BSGraphics { extern Renderer gRenderer; }
namespace BSGraphics {
extern Renderer gRenderer;
}
const unsigned int GEOMETRY_GROUP_ZPREPASS = 20;

BSShaderAccumulator::~BSShaderAccumulator() {
    AutoMemContext tempMemContext(MC_RENDER_ACCUMULATOR, true, BS_FILE, 165);
    for (int i = 0; i < 3; ++i) {
        if (pSunTests[i].pOcclusionQuery) {
            BSGraphics::gRenderer.DestroyOcclusionQuery(pSunTests[i].pOcclusionQuery);
            pSunTests[i].pOcclusionQuery = 0;
        }
    }
    if (spShadowLight)
        spShadowLight = 0;
}

void BSShaderAccumulator::StartAccumulating(const NiCamera *apCamera) {
    m_pkCamera = apCamera;
}

bool BSShaderAccumulator::RegisterObject_Frozen(BSShaderAccumulator *apShaderAccumulator, BSGeometry *apGeometry,
                                                BSShaderProperty *apShaderProperty) {
    return true;
}

bool BSShaderAccumulator::RegisterObject_ScreenSplatter(BSShaderAccumulator *apAccumulator, BSGeometry *apGeometry,
    BSShaderProperty *apShaderProp) {
    BSShaderProperty::RenderPassArray *ppasslist = apShaderProp->GetRenderPasses(apGeometry, apAccumulator->eRenderMode, apAccumulator);
    bool bResult = ppasslist && ppasslist->QHead();
    if (bResult) {
        apShaderProp->SetLastAccumTime(BSShaderManager::QState().uiFrameCount);
        for (BSRenderPass *ppass = ppasslist->QHead(); ppass; ppass = ppass->GetNext()) {
            if (ppass->uiPassEnum != -1)
                apAccumulator->BatchRenderer.RegisterPassGeometryGroup(ppass, BSBatchRenderer::GG_NONE, false);
        }
    }
    return true;
}

namespace {

bool GetGeometryHasSegmentData(BSGeometry *apGeometry) {
    return apGeometry ? apGeometry->GetSegmentData() != 0 : false;
}

}  // namespace

void BSShaderAccumulator::IncrementPerGeomStats(BSShaderAccumulator *apAccumulator, BSRenderPass *apPass) {}

void BSShaderAccumulator::FinishAccumulating() {
    FinishAccumulatingPreResolveDepth();
    FinishAccumulatingPostResolveDepth();
}

void BSShaderAccumulator::FinishAccumulatingPreResolveDepth() {
    BSShaderManager::SetRenderMode(eRenderMode);
    if (eRenderMode == BSShaderManager::BSSM_RENDER_NORMAL)
        FinishAccumulating_Standard_PreResolveDepth(this);
    else if (pFinishAccumulatingFunc[eRenderMode])
        pFinishAccumulatingFunc[eRenderMode](this);
    else
        pFinishAccumulatingFunc[0](this);
}

void BSShaderAccumulator::FinishAccumulatingPostResolveDepth() {
    if (eRenderMode == BSShaderManager::BSSM_RENDER_NORMAL)
        FinishAccumulating_Standard_PostResolveDepth(this);
    else
        BatchRenderer.ResetGroupingAlphaGroups();
    NiAccumulator::FinishAccumulating();
}

void BSShaderAccumulator::FinishAccumulating_Standard(BSShaderAccumulator *apAccumulator) {
    FinishAccumulating_Standard_PreResolveDepth(apAccumulator);
    FinishAccumulating_Standard_PostResolveDepth(apAccumulator);
}

void BSShaderAccumulator::FinishAccumulating_ScreenSplatter(BSShaderAccumulator *apAccumulator) {
    apAccumulator->RenderAllBatches();
}

void BSShaderAccumulator::FinishAccumulating_VatsQuery(BSShaderAccumulator *apAccumulator) {
    apAccumulator->RenderGeometryGroup(16, false);
    if (apAccumulator->BatchRenderer.GetGroup(BSBatchRenderer::GG_VATS_MASK_DEPTHONLY))
        apAccumulator->BatchRenderer.GetGroup(BSBatchRenderer::GG_VATS_MASK_DEPTHONLY)->ClearAndFreePasses(13);
}

void BSShaderAccumulator::FinishAccumulating_LODOnly(BSShaderAccumulator *apAccumulator) {
    if (apAccumulator->m_pkCamera) {
        BSShaderManager::bLODLandscapeNoise = false;
        apAccumulator->RenderGeometryGroup(0, false);
        apAccumulator->RenderGeometryGroup(1, false);
        BSShaderManager::bLODLandscapeNoise = true;
    }
}

void BSShaderAccumulator::ClearDebugStats() {}

void BSShaderAccumulator::ClearActivePasses(bool abForce) {
    bool bResult = abForce || BatchRenderer.QAutoClearPasses();
    if (bResult) {
        for (int i = 0; i < 13; ++i)
            BatchRenderer.ClearActivePasses(i);
    }
    BatchRenderer.ClearPassGroups();
    for (int j = 0; j < 23; ++j) {
        if (BatchRenderer.GetGroup(static_cast<BSBatchRenderer::GEOMETRY_GROUP_ENUM>(j)))
            BatchRenderer.GetGroup(static_cast<BSBatchRenderer::GEOMETRY_GROUP_ENUM>(j))->ClearPasses(13);
    }
}

void BSShaderAccumulator::StartGroupingAlphas(const NiBound &aBound, bool abZPrePass) {
    BatchRenderer.StartGroupingAlphas(aBound, abZPrePass, m_pkCamera, m_bSortByClosestPoint);
}

void BSShaderAccumulator::StopGroupingAlphas() {
    BatchRenderer.StopGroupingAlphas();
}

void BSShaderAccumulator::DoSunOcclusionQueury(BSGeometry *apSunGeometry, unsigned int aiTestNumber, NiCamera *apCamera) {
    AutoMemContext tempMemContext(MC_GAME_SKY, true, BS_FILE, 2051);
    if (!(bWaitingForSunQueury || aiTestNumber >= 3)) {
        unsigned __int64 uiValue = aiTestNumber;
        if (!pSunTests[uiValue].bWaiting) {
            BSGraphics::OcclusionQuery *pquery = pSunTests[uiValue].pOcclusionQuery;
            if (!pquery) {
                pquery = BSGraphics::gRenderer.CreateOcclusionQuery();
                pSunTests[uiValue].pOcclusionQuery = pquery;
            }
            if (pquery) {
                BSGraphics::gRenderer.BeginOcclusionQuery(pquery);
                BSGraphics::gState.SetCameraData(apCamera, false, 0.0f, 1.0f);
                BSRenderPass krenderPass(BSSkyShader::pInstance, static_cast<BSShaderProperty *>(apSunGeometry->QProperty(1)),
                    apSunGeometry, 0, 0, 0);
                BSBatchRenderer::RenderPassImmediately(&krenderPass, 0, false);
                BSBatchRenderer::EndPass();
                BSGraphics::gRenderer.EndOcclusionQuery(pquery);
                pSunTests[uiValue].uiFrameCount = 0;
                pSunTests[uiValue].bWaiting = true;
            } else {
                pSunTests[uiValue].bWaiting = false;
                pSunTests[uiValue].uiFrameCount = 0;
                pSunTests[uiValue].fPercentOccluded = 0.0f;
                return;
            }
        } else {
            return;
        }
    } else {
        return;
    }
}

void BSShaderAccumulator::ResetSunOcclusion() {
    unsigned int uipixelCounter = 0x7FFFFFFF;
    float fpercentSunOccluded = 0.0f;
    bool bfinished = true;
    for (int i = 0; i < 3; ++i) {
        if (pSunTests[i].bWaiting) {
            EvaluateSunOcclusionResults(i);
            if (pSunTests[i].bWaiting) {
                ++pSunTests[i].uiFrameCount;
                bWaitingForSunQueury = true;
                bfinished = false;
            }
        }
        float fValue = pSunTests[i].fPercentOccluded;
        if (fValue > 0.0f || pSunTests[i].uiPixelCount > 0) {
            if (pSunTests[i].uiPixelCount < uipixelCounter)
                uipixelCounter = pSunTests[i].uiPixelCount;
            if (fValue > fpercentSunOccluded)
                fpercentSunOccluded = fValue;
        }
    }
    if (bfinished) {
        fPercentSunOccludedStored = fpercentSunOccluded;
        bWaitingForSunQueury = false;
        if (uipixelCounter < 10)
            fPercentSunOccludedStored = 1.0f;
        uiSunPixelCount = uipixelCounter;
        for (int j = 0; j < 3; ++j) {
            pSunTests[j].fPercentOccluded = 0.0f;
            pSunTests[j].uiPixelCount = 0;
        }
    }
}

void BSShaderAccumulator::EvaluateSunOcclusionResults(unsigned int aiTestNumber) {
    if (aiTestNumber < 3 && pSunTests[aiTestNumber].bWaiting && pSunTests[aiTestNumber].pOcclusionQuery) {
        unsigned int uiOcclusionQueryResults = BSGraphics::gRenderer.GetOcclusionQueryResults(pSunTests[aiTestNumber].pOcclusionQuery,
            false, true);
        if (uiOcclusionQueryResults != 0xFFFFFFFF) {
            if (uiOcclusionQueryResults == 0)
                pSunTests[aiTestNumber].fPercentOccluded = 1.0f;
            else
                pSunTests[aiTestNumber].fPercentOccluded = 1.0f - static_cast<float>(uiOcclusionQueryResults > 1500 ? 1500 :
                    uiOcclusionQueryResults) * 0.00066666666f;
            pSunTests[aiTestNumber].uiPixelCount = uiOcclusionQueryResults;
            pSunTests[aiTestNumber].bWaiting = false;
        }
    }
}

void BSShaderAccumulator::ClearSunQueries() {
    for (unsigned int i = 0; i < 3; ++i) {
        if (pSunTests[i].pOcclusionQuery) {
            BSGraphics::gRenderer.DestroyOcclusionQuery(pSunTests[i].pOcclusionQuery);
            pSunTests[i].pOcclusionQuery = 0;
            pSunTests[i].bWaiting = false;
        }
    }
    bWaitingForSunQueury = false;
}

void BSShaderAccumulator::ClearBloodSplatter() {
    BatchRenderer.ClearRenderPasses(9, false, false);
}

void BSShaderAccumulator::ClearEffectPasses() {
    BatchRenderer.ClearRenderPasses(0, false, false);
}

void BSShaderAccumulator::RenderBatches(int aiShader, bool abAlphaPass, int aeGroup) {
    BSShaderManager::SetCurrentAccumulator(this);
    BSBatchRenderer::GeometryGroup *pgeometryGroup = 0;
    BSBatchRenderer *pbr = &BatchRenderer;
    if (aeGroup > -1) {
        pgeometryGroup = BatchRenderer.GetGroup(static_cast<BSBatchRenderer::GEOMETRY_GROUP_ENUM>(aeGroup));
        pbr = pgeometryGroup->GetBatchRenderer();
    }
    bool bResult = pbr && pbr->QHasActivePasses(aiShader);
    if (bResult)
        pbr->RenderBatches(aiShader, abAlphaPass, aeGroup);
    if (pgeometryGroup && pbr && pbr->QAutoClearPasses())
        pgeometryGroup->ClearPasses(aiShader);
    BSBatchRenderer::EndPass();
}

void BSShaderAccumulator::RenderZPrepass() {
    BSGraphics::gRenderer.DepthStencilStateSetDepthMode(BSGraphics::DEPTH_STENCIL_DEPTH_MODE_TEST_WRITE);
    RenderGeometryGroup(GEOMETRY_GROUP_ZPREPASS, false);
}

void BSShaderAccumulator::SortAlphaPasses() {
    BatchRenderer.SortAlphaPasses(m_pkCamera, m_bSortByClosestPoint);
}

bool BSShaderAccumulator::QPassesWithinRange(int aiShader, unsigned int auiStartRange, unsigned int auiEndRange) {
    return BatchRenderer.QPassesWithinRange(aiShader, auiStartRange, auiEndRange);
}

bool BSShaderAccumulator::GetPassesInGroup(int aiGroup) {
    return BatchRenderer.GetGroupCount(static_cast<BSBatchRenderer::GEOMETRY_GROUP_ENUM>(aiGroup)) > 0;
}

unsigned int BSShaderAccumulator::GetRefractivePassCount() {
    return BatchRenderer.GetGroupCount(BSBatchRenderer::GG_REFRACTIVE);
}

void BSShaderAccumulator::ClearGroupPasses(int aeGroup, bool abFreePasses) {
    BSBatchRenderer::GeometryGroup *s = BatchRenderer.GetGroup(static_cast<BSBatchRenderer::GEOMETRY_GROUP_ENUM>(aeGroup));
    if (s) {
        if (abFreePasses)
            s->ClearAndFreePasses(13);
        else
            s->ClearPasses(13);
    }
}

void BSShaderAccumulator::SetShadowLight(BSLight *apLight) {
    spShadowLight = apLight;
}
