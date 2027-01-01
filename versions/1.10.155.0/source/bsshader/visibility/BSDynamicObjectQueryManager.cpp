#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bsshader/bsfadenode.h"
#include "bsshader/bslight.h"
#include "bsshader/visibility/bsdynamicobjectquerymanager.local.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#ifdef BETAVERSION
#include "bssystem/bsfixedstring.h"
#endif

namespace BSDynamicObjectQueryManager { extern bool Active; }
namespace BSDynamicObjectQueryManager { extern bool Enabled; }
namespace BSDynamicObjectQueryManager { extern __declspec(thread) JobData *pJobDataTLS; }
namespace BSDynamicObjectQueryManager { extern BSScrapArray<QueryData> QueriesA; }
namespace BSPreCulledObjects { void TrackVisibility(NiAVObject *); }

namespace BSDynamicObjectQueryManager {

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

QueryData::QueryData(NiAVObject *ap3d) : p3d(ap3d), AnyVisible(false), pOwner(0), DynamicObjectIndex(0), DynamicObjectCount(0),
                     DynamicBoundsIndex(0), DynamicBoundsCount(0) {}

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

void SetJobDataTLS(JobData &arJobData) {
    pJobDataTLS = &arJobData;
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

}  // namespace BSDynamicObjectQueryManager
