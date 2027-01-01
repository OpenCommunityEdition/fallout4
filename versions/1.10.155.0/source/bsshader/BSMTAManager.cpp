#include "bsshader/bsbatchrenderer.h"
#include "bsshader/bsmtamanager.local.h"
#include "bsshader/bsrenderpass.h"
#include "gamebryo/corelibs/nimain/bsgeometry.h"

namespace BSMTAManager {

RegisterObjectTask::RegisterObjectTask(BSGeometry *apGeometry, int aGroupingAlphas, BSBatchRenderer::GeometryGroup *apCurrentAlphaGroup, bool aAlphaGroupZPrePass) : pGeometry(apGeometry), GroupingAlphas(aGroupingAlphas), pCurrentAlphaGroup(apCurrentAlphaGroup), AlphaGroupZPrePass(aAlphaGroupZPrePass), pOwner(0), RegisterBatchRendererPassIndex(0), RegisterBatchRendererPassCount(0), RegisterGeometryGroupPassIndex(0), RegisterGeometryGroupPassCount(0) {}

CalculateBoneMatricesTask::CalculateBoneMatricesTask(BSGeometry *apGeometry) : pGeometry(apGeometry) {}

bool CalculateBoneMatricesTask::operator==(const CalculateBoneMatricesTask &arRhs) const {
    return pGeometry->QSkinInstance() == arRhs.pGeometry->QSkinInstance();
}

RegisterBatchRendererPassTask::RegisterBatchRendererPassTask(BSBatchRenderer *apBatchRenderer, BSRenderPass *apRenderPass) : pBatchRenderer(apBatchRenderer), pRenderPass(apRenderPass) {}

RegisterGeometryGroupPassTask::RegisterGeometryGroupPassTask(BSBatchRenderer *apBatchRenderer, BSRenderPass *apRenderPass, BSBatchRenderer::GEOMETRY_GROUP_ENUM aGroup, BSBatchRenderer::GeometryGroup *apGeometryGroup, bool aAddToFront) : pBatchRenderer(apBatchRenderer), pRenderPass(apRenderPass), pGeometryGroup(apGeometryGroup), Group(aGroup), AddToFront(aAddToFront) {}

void JobData::Init() {}

}  // namespace BSMTAManager
