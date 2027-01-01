#include "bsgraphics/bsgraphicsrenderer.h"
#include "bsshader/bslight.h"
#include "bsshader/bsrenderpass.h"
#include "bsshader/bsshaderaccumulator.h"
#include "bsshader/bsshadermanager.h"
#include "bsshader/bsshaderproperty.h"
#include "gamebryo/corelibs/nimain/bsgeometry.h"
#include "gamebryo/corelibs/nimain/niaccumulator.h"
#include "gamebryo/corelibs/nimain/nialphaaccumulator.h"
#include "gamebryo/corelibs/nimain/nibacktofrontaccumulator.h"
#include "gamebryo/corelibs/nimain/nibound.h"
#include "gamebryo/corelibs/nimain/nicamera.h"

namespace BSGraphics { extern Renderer gRenderer; }

void BSShaderAccumulator::StartAccumulating(const NiCamera *apCamera) {
    m_pkCamera = apCamera;
}

bool BSShaderAccumulator::RegisterObject_Frozen(BSShaderAccumulator *apShaderAccumulator, BSGeometry *apGeometry,
                                                BSShaderProperty *apShaderProperty) {
    return true;
}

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

void BSShaderAccumulator::FinishAccumulating_LODOnly(BSShaderAccumulator *apAccumulator) {
    if (apAccumulator->m_pkCamera) {
        BSShaderManager::bLODLandscapeNoise = false;
        apAccumulator->RenderGeometryGroup(0, false);
        apAccumulator->RenderGeometryGroup(1, false);
        BSShaderManager::bLODLandscapeNoise = true;
    }
}

void BSShaderAccumulator::ClearDebugStats() {}

void BSShaderAccumulator::StartGroupingAlphas(const NiBound &aBound, bool abZPrePass) {
    BatchRenderer.StartGroupingAlphas(aBound, abZPrePass, m_pkCamera, m_bSortByClosestPoint);
}

void BSShaderAccumulator::StopGroupingAlphas() {
    BatchRenderer.StopGroupingAlphas();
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

void BSShaderAccumulator::SortAlphaPasses() {
    BatchRenderer.SortAlphaPasses(m_pkCamera, m_bSortByClosestPoint);
}

bool BSShaderAccumulator::QPassesWithinRange(int aiShader, unsigned int auiStartRange, unsigned int auiEndRange) {
    return BatchRenderer.QPassesWithinRange(aiShader, auiStartRange, auiEndRange);
}

void BSShaderAccumulator::SetShadowLight(BSLight *apLight) {
    spShadowLight = apLight;
}
