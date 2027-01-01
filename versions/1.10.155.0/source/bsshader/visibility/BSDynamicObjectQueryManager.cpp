#include "bsshader/bsfadenode.h"
#include "bsshader/bslight.h"
#include "bsshader/visibility/bsdynamicobjectquerymanager.local.h"
#include "gamebryo/corelibs/nimain/niavobject.h"

namespace BSDynamicObjectQueryManager { extern bool Active; }

namespace BSDynamicObjectQueryManager {

AddFadeNodeToLightTask::AddFadeNodeToLightTask(BSLight *apLight, BSFadeNode *apFadeNode) : pLight(apLight), pFadeNode(apFadeNode) {}

RemoveFencedLightsTask::RemoveFencedLightsTask(BSFadeNode *apFadeNode) : pFadeNode(apFadeNode) {}

QueryData::QueryData(NiAVObject *ap3d) : p3d(ap3d), AnyVisible(false), pOwner(0), DynamicObjectIndex(0), DynamicObjectCount(0), DynamicBoundsIndex(0), DynamicBoundsCount(0) {}

void SetActive(bool aActive) {
    Active = aActive;
}

}  // namespace BSDynamicObjectQueryManager
