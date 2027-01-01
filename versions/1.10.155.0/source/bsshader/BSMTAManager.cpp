#include "bscore/bstarray.h"
#include "bsshader/bsbatchrenderer.h"
#include "bsshader/bsmtamanager.local.h"
#include "bsshader/bsrenderpass.h"
#include "gamebryo/corelibs/nimain/bsgeometry.h"
#include "gamebryo/corelibs/nimain/bsskininstance.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"
#ifdef BETAVERSION
#include "bsshader/bsshaderaccumulator.h"
#include "bssystem/bsfixedstring.h"
#endif

namespace BSMTAManager { extern bool Enabled; }
namespace BSMTAManager { extern __declspec(thread) JobData *pJobDataTLS; }
namespace BSGraphics { namespace Utility { void CalculateBoneMatrices(const BSGeometry &); } }
namespace BSMTAManager { extern BSTArray<CalculateBoneMatricesTask, BSTArrayHeapAllocator> CalculateBoneMatricesTasksA; }

namespace BSMTAManager {

#ifdef BETAVERSION
static BSFixedString JobNameC("MTA-Job");
#endif

RegisterObjectTask::RegisterObjectTask(BSGeometry *apGeometry, int aGroupingAlphas, BSBatchRenderer::GeometryGroup *apCurrentAlphaGroup,
                                       bool aAlphaGroupZPrePass) : pGeometry(apGeometry), GroupingAlphas(aGroupingAlphas),
                                       pCurrentAlphaGroup(apCurrentAlphaGroup), AlphaGroupZPrePass(aAlphaGroupZPrePass), pOwner(0),
                                       RegisterBatchRendererPassIndex(0), RegisterBatchRendererPassCount(0),
                                       RegisterGeometryGroupPassIndex(0), RegisterGeometryGroupPassCount(0) {}

CalculateBoneMatricesTask::CalculateBoneMatricesTask(BSGeometry *apGeometry) : pGeometry(apGeometry) {}

bool CalculateBoneMatricesTask::operator==(const CalculateBoneMatricesTask &arRhs) const {
    return pGeometry->QSkinInstance() == arRhs.pGeometry->QSkinInstance();
}

void CalculateBoneMatricesTask::Execute() {
    BSGraphics::Utility::CalculateBoneMatrices(*pGeometry);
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

void CalculateBoneMatrices() {
    for (unsigned int i = 0; i < CalculateBoneMatricesTasksA.QSize(); ++i)
        BSGraphics::Utility::CalculateBoneMatrices(*CalculateBoneMatricesTasksA[i].pGeometry);
}

#ifdef BETAVERSION
BSShaderAccumulator::DebugStats &GetStats() {
    return pJobDataTLS->Stats;
}
#endif

bool HasSharedSkinInstance(const BSGeometry &arGeometry) {
    return arGeometry.QSkinInstance() && arGeometry.QSkinInstance()->GetRefCount() > 1;
}

void DeferRegisterGeometryGroupPass(BSBatchRenderer *apBatchRenderer, BSRenderPass *apRenderPass,
                                    BSBatchRenderer::GEOMETRY_GROUP_ENUM aGroup, BSBatchRenderer::GeometryGroup *apGeometryGroup,
                                    bool aAddToFront) {
    pJobDataTLS->RegisterGeometryGroupPassA.Add(apBatchRenderer, apRenderPass, aGroup, apGeometryGroup, aAddToFront);
}

}  // namespace BSMTAManager
