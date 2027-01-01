#include <windows.h>
#include "bscore/bseventflags.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bsgraphics/bsgraphicsrenderer.h"
#include "bsshader/bsfadenode.h"
#include "bsshader/bslight.h"
#include "bsshader/bspreculledobjects.h"
#include "bsshader/visibility/bsdynamicobjectquerymanager.local.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bsjobs.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "sdk/umbra/interface/umbradefs.hpp"

namespace BSDynamicObjectQueryManager { extern BSDynamicObjectQueryManager::JobData JobDataA[3]; }
namespace BSDynamicObjectQueryManager { extern BSJobs::JobList *pJobList; }
namespace BSDynamicObjectQueryManager { void JobFunc(void *apData); }
namespace BSDynamicObjectQueryManager { extern BSEventFlag FinishedEvent; }
namespace BSGraphics { extern BSGraphics::Renderer gRenderer; }
namespace BSDynamicObjectQueryManager { extern BSDynamicObjectQueryManager::JobData Data; }
namespace BSDynamicObjectQueryManager { extern BSScrapArray<BSDynamicObjectQueryManager::QueryData> QueriesA; }
namespace BSDynamicObjectQueryManager { extern bool Active; }
namespace BSDynamicObjectQueryManager { extern bool Enabled; }
namespace BSDynamicObjectQueryManager { extern __declspec(thread) JobData *pJobDataTLS; }
namespace BSDynamicObjectQueryManager { extern BSScrapArray<QueryData> QueriesA; }
namespace BSPreCulledObjects { void TrackVisibility(NiAVObject *); }
class NiCamera;
namespace BSDynamicObjectQueryManager {
extern const NiCamera *pCamera;
extern bool UpdateFadeNodes;
extern bool WantDynamicBounds;
}

namespace BSDynamicObjectQueryManager {

BSFixedString JobListNameC("BSDynamicObjectQueryManager");

#ifdef BETAVERSION
static BSFixedString JobNameC("BSDynamicObjectQueryManager-Job");
#endif

AddFadeNodeToLightTask::AddFadeNodeToLightTask(BSLight *apLight, BSFadeNode *apFadeNode) : pLight(apLight), pFadeNode(apFadeNode) {}

void AddFadeNodeToLightTask::Execute() {
    pLight->AddFadeNode(pFadeNode);
}

RemoveFencedLightsTask::RemoveFencedLightsTask(BSFadeNode *apFadeNode) : pFadeNode(apFadeNode) {}

void RemoveFencedLightsTask::Execute() {
    pFadeNode->QLightData()->RemoveFencedLights(pFadeNode);
}

}  // namespace BSDynamicObjectQueryManager

void BSDynamicObjectQueryManager::JobData::Kill() {
    Deferred.Kill();
    DynamicObjectA.Clear(true);
    DynamicBoundsA.Clear(true);
}

void BSDynamicObjectQueryManager::JobData::Reset() {
    Deferred.Reset();
    DynamicObjectA.Clear();
    DynamicBoundsA.Clear();
}

namespace BSDynamicObjectQueryManager {

QueryData::QueryData(NiAVObject *ap3d) : p3d(ap3d), AnyVisible(false), pOwner(0), DynamicObjectIndex(0), DynamicObjectCount(0),
                     DynamicBoundsIndex(0), DynamicBoundsCount(0) {}

BSScrapArray<BSDynamicObjectQueryManager::QueryData> QueriesA;

void SetEnabled(bool aEnabled) {
    Enabled = aEnabled;
}

bool QEnabled() {
    return Enabled;
}

void SetActive(bool aActive) {
    Active = aActive;
}

bool QActive() {
    return Active;
}

void SetSharedData(const NiCamera *apCamera, const bool aUpdateFadeNodes, BSScrapArray<Umbra::Vector3> *const apDynamicObjectBoundsA) {
    pCamera = apCamera;
    UpdateFadeNodes = aUpdateFadeNodes;
    WantDynamicBounds = apDynamicObjectBoundsA != nullptr;
}

void SetJobDataTLS(JobData &arJobData) {
    pJobDataTLS = &arJobData;
}

void SubmitJobs() {
    JobData *slot = JobDataA;
    for (__int64 i = 3; i; --i) {
        pJobList->AddJob(JobFunc, slot, 0);
        ++slot;
    }
    pJobList->Submit(0, false);
}

void WaitForJobs() {
    bool wasLocked = BSGraphics::gRenderer.TryUnlockForDebugGeometry();
    FinishedEvent.Wait(0xFFFFFFFF, false);
    pJobList->Wait();
    if (wasLocked)
        BSGraphics::gRenderer.LockForDebugGeometry();
}

void UpdateTrackVisibility() {
    unsigned int uiSize = QueriesA.QSize();
    for (unsigned int i = 0; i < uiSize; ++i) {
        unsigned int uiValue = uiSize;
        if (QueriesA[i].AnyVisible) {
            BSPreCulledObjects::TrackVisibility(QueriesA[i].p3d);
            uiValue = QueriesA.QSize();
        }
        uiSize = uiValue;
    }
}

void Reset() {
    QueriesA.Clear(true);
    Data.Reset();
    for (unsigned __int64 index = 0; index < 3; ++index)
        JobDataA[index].Reset();
}

}  // namespace BSDynamicObjectQueryManager
