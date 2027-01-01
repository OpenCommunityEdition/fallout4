#include "bsshader/bsfadenode.h"
#include "bsshader/bslight.h"
#include "bsshader/visibility/bsdynamicobjectquerymanager.local.h"
#include "gamebryo/corelibs/nimain/niavobject.h"

namespace BSDynamicObjectQueryManager { extern bool Active; }
namespace BSDynamicObjectQueryManager { extern bool Enabled; }
namespace BSDynamicObjectQueryManager { extern __declspec(thread) JobData *pJobDataTLS; }

namespace BSDynamicObjectQueryManager {

AddFadeNodeToLightTask::AddFadeNodeToLightTask(BSLight *apLight, BSFadeNode *apFadeNode) : pLight(apLight), pFadeNode(apFadeNode) {}

void AddFadeNodeToLightTask::Execute() {
    pLight->AddFadeNode(pFadeNode);
}

RemoveFencedLightsTask::RemoveFencedLightsTask(BSFadeNode *apFadeNode) : pFadeNode(apFadeNode) {}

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

}  // namespace BSDynamicObjectQueryManager
