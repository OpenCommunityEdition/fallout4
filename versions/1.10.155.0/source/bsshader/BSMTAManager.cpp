#include "bsshader/bsbatchrenderer.h"
#include "bsshader/bsmtamanager.local.h"
#include "bsshader/bsrenderpass.h"
#include "gamebryo/corelibs/nimain/bsgeometry.h"

namespace BSMTAManager { extern bool Enabled; }
namespace BSMTAManager { extern __declspec(thread) JobData *pJobDataTLS; }

namespace BSMTAManager {

RegisterObjectTask::RegisterObjectTask(BSGeometry *apGeometry, int aGroupingAlphas, BSBatchRenderer::GeometryGroup *apCurrentAlphaGroup,
                                       bool aAlphaGroupZPrePass) : pGeometry(apGeometry), GroupingAlphas(aGroupingAlphas),
                                       pCurrentAlphaGroup(apCurrentAlphaGroup), AlphaGroupZPrePass(aAlphaGroupZPrePass), pOwner(0),
                                       RegisterBatchRendererPassIndex(0), RegisterBatchRendererPassCount(0),
                                       RegisterGeometryGroupPassIndex(0), RegisterGeometryGroupPassCount(0) {}

CalculateBoneMatricesTask::CalculateBoneMatricesTask(BSGeometry *apGeometry) : pGeometry(apGeometry) {}

bool CalculateBoneMatricesTask::operator==(const CalculateBoneMatricesTask &arRhs) const {
    return pGeometry->QSkinInstance() == arRhs.pGeometry->QSkinInstance();
}

RegisterBatchRendererPassTask::RegisterBatchRendererPassTask(BSBatchRenderer *apBatchRenderer, BSRenderPass *apRenderPass) :
                                                             pBatchRenderer(apBatchRenderer), pRenderPass(apRenderPass) {}

void RegisterBatchRendererPassTask::Execute() {
    pBatchRenderer->RegisterPass(pRenderPass);
}

RegisterGeometryGroupPassTask::RegisterGeometryGroupPassTask(BSBatchRenderer *apBatchRenderer, BSRenderPass *apRenderPass,
                                                             BSBatchRenderer::GEOMETRY_GROUP_ENUM aGroup,
                                                             BSBatchRenderer::GeometryGroup *apGeometryGroup, bool aAddToFront) :
                                                             pBatchRenderer(apBatchRenderer), pRenderPass(apRenderPass),
                                                             pGeometryGroup(apGeometryGroup), Group(aGroup), AddToFront(aAddToFront) {}

void RegisterGeometryGroupPassTask::Execute() {
    pBatchRenderer->RegisterGeometryGroupPass(pRenderPass, Group, pGeometryGroup, AddToFront);
}

void JobData::Init() {}

void SetEnabled(bool aEnabled) {
    Enabled = aEnabled;
}

bool QEnabled() {
    return Enabled;
}

void SetJobDataTLS(JobData *apJobData) {
    pJobDataTLS = apJobData;
}

}  // namespace BSMTAManager
