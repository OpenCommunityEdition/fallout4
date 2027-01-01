#include <windows.h>
#include "bscore/bseventflags.h"
#include "bscore/bstarray.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bsgraphics/bsgraphicsrenderer.h"
#include "bsshader/bsbatchrenderer.h"
#include "bsshader/bsmtamanager.local.h"
#include "bsshader/bsrenderpass.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bsjobs.h"
#include "gamebryo/corelibs/nimain/bsgeometry.h"
#include "gamebryo/corelibs/nimain/bsskininstance.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"
#ifdef BETAVERSION
#include "bsshader/bsshaderaccumulator.h"
#endif

namespace BSMTAManager { extern BSJobs::JobList *pJobList; }
namespace BSMTAManager { extern BSMTAManager::JobData JobDataA[3]; }
namespace BSMTAManager { void JobFunc(void *apData); }
namespace BSGraphics { extern BSGraphics::Renderer gRenderer; }
namespace BSMTAManager { extern BSTArray<BSMTAManager::RegisterObjectTask> RegisterObjectTasksA; }
namespace BSMTAManager { extern bool Enabled; }
namespace BSMTAManager { extern __declspec(thread) JobData *pJobDataTLS; }
namespace BSGraphics { namespace Utility { void CalculateBoneMatrices(const BSGeometry &); } }
namespace BSMTAManager { extern BSTArray<CalculateBoneMatricesTask, BSTArrayHeapAllocator> CalculateBoneMatricesTasksA; }

namespace BSMTAManager {

BSFixedString JobListNameC("MTA");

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

}  // namespace BSMTAManager

BSMTAManager::JobData::JobData() : FinishedEvent(0, 0, 0) {
}

namespace BSMTAManager {

void JobData::Init() {}

}  // namespace BSMTAManager

void BSMTAManager::JobData::Kill() {
    RegisterBatchRendererPassA.Clear(true);
    RegisterGeometryGroupPassA.Clear(true);
}

namespace BSMTAManager {

void JobData::Reset() {
    RegisterBatchRendererPassA.Clear();
    RegisterGeometryGroupPassA.Clear();
}

BSTArray<BSMTAManager::RegisterObjectTask, BSTArrayHeapAllocator> RegisterObjectTasksA;
BSTArray<BSMTAManager::CalculateBoneMatricesTask, BSTArrayHeapAllocator> CalculateBoneMatricesTasksA;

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

void ExecuteDeferredTasks() {
    AutoMemContext tempMemContext(MC_RENDER_ACCUMULATOR, false, __FILE__, __LINE__);
    for (unsigned int i = 0; i < RegisterObjectTasksA.QSize(); ++i) {
        RegisterObjectTask *s = &(&RegisterObjectTasksA.GetFirst())[i];
        for (unsigned int j = 0; j < s->RegisterBatchRendererPassCount; ++j) {
            RegisterBatchRendererPassTask *e = &(&s->pOwner->RegisterBatchRendererPassA.GetFirst())[s->RegisterBatchRendererPassIndex + j];
            e->pBatchRenderer->RegisterPass(e->pRenderPass);
        }
        for (unsigned int k = 0; k < s->RegisterGeometryGroupPassCount; ++k) {
            RegisterGeometryGroupPassTask *pRegisterGeometryGroupPassTask = &(&s->pOwner->RegisterGeometryGroupPassA.GetFirst())[s->RegisterGeometryGroupPassIndex + k];
            pRegisterGeometryGroupPassTask->pBatchRenderer->RegisterGeometryGroupPass(pRegisterGeometryGroupPassTask->pRenderPass,
                pRegisterGeometryGroupPassTask->Group, pRegisterGeometryGroupPassTask->pGeometryGroup,
                pRegisterGeometryGroupPassTask->AddToFront);
        }
        s->pGeometry->SetRegistered(false);
    }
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

void SubmitJobs() {
    JobData *job = JobDataA;
    for (unsigned __int64 n = 3; n; --n) {
        pJobList->AddJob(JobFunc, job, 0);
        ++job;
    }
    pJobList->Submit(0, false);
}

void WaitForJobs() {
    bool wasLocked = BSGraphics::gRenderer.TryUnlockForDebugGeometry();
    BSEventFlag *rbx = &JobDataA[0].FinishedEvent;
    unsigned __int64 count = 3;
    do {
        rbx->Wait(0xFFFFFFFF, false);
        rbx += 7;
        --count;
    } while (count);
    pJobList->Wait();
    if (wasLocked)
        BSGraphics::gRenderer.LockForDebugGeometry();
}

}  // namespace BSMTAManager
