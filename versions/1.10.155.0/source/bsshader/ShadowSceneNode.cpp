#include "bscore/bstarray.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bsdevices/xprefsettings.h"
#include "bsmain/bscompoundfrustum.h"
#include "bsmain/bscullingprocess.h"
#include "bsmain/bsportalgraph.h"
#include "bsshader/bsfadenode.h"
#include "bsshader/bslight.h"
#include "bsshader/bsshaderpropertylightdata.h"
#include "bsshader/bsshaderutil.h"
#include "bsshader/bsshadowlight.h"
#include "bsshader/shadowscenenode.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nicamera.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

#undef BS_FILE
#define BS_FILE "ShadowSceneNode.cpp"
extern __declspec(thread) MEM_CONTEXT etMemContextS;

SettingT<INIPrefSettingCollection> bEnableWetnessMaterials("bEnableWetnessMaterials:Display", true);

void ShadowSceneNode::PostOnVisible(BSCullingProcess &arCuller) {}

void ShadowSceneNode::RemoveFadeNodeFromPropertyLights(BSFadeNode *apFadeNode) {
    if (apFadeNode)
        apFadeNode->QLightData()->RemoveFromLights(apFadeNode);
}

void ShadowSceneNode::RemoveObject(BSFadeNode *apObject, bool abAlwaysRenderChild, bool abQueueAlwaysRenderDetach) {
    if (apObject) {
        AutoMemContext memContext(MC_RENDER_ACCUMULATOR, true, BS_FILE, 1042);
        BSShaderUtil::ClearRenderPasses(apObject);
        if (abAlwaysRenderChild && pBSPortalGraph) {
            if (abQueueAlwaysRenderDetach)
                pBSPortalGraph->DetachAlwaysRenderChild(apObject);
            else
                pBSPortalGraph->DetachQAlwaysRenderChild(apObject);
        }
        BSShaderPropertyLightData *pShaderPropertyLightData = apObject->QLightData();
        if (pShaderPropertyLightData)
            pShaderPropertyLightData->RemoveFromLights(apObject);
    }
}

namespace {

void AddToLight(BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> *apTArray, NiAVObject *apAVObject, BSLight *apLight,
                BSCullingProcess *apCullingProcess, bool abValue) {
    apLight->AddObject(apAVObject, apCullingProcess, abValue);
}

}  // namespace

bool ShadowSceneNode::UpdateQueuedObjectLighting(BSFadeNode *apFadeNode, const ShadowSceneNode *apSceneNode, bool, const BSMultiBoundRoom *apRoom, const BSPortalSharedNode *apPortal,
                                                 bool abLockLightAdd) {
    return abLockLightAdd ? UpdateQueuedObjectLightingT<true>(apFadeNode, apSceneNode, apRoom, apPortal) : UpdateQueuedObjectLightingT<false>(apFadeNode, apSceneNode, apRoom, apPortal);
}

bool ShadowSceneNode::UpdateQueuedObjectLightingList(BSFadeNode *apFadeNode, const ShadowSceneNode *, LightListEntry *apLightList, bool, bool abLockLightAdd) {
    return abLockLightAdd ? UpdateQueuedObjectLightingListT<true>(apFadeNode, apLightList) : UpdateQueuedObjectLightingListT<false>(apFadeNode, apLightList);
}

BSLight *ShadowSceneNode::GetLight(unsigned int apLight) const {
    return lLightList[apLight];
}

BSLight *ShadowSceneNode::GetAmbientLight(unsigned int auiIndex) const {
    return lAmbientLightList[auiIndex];
}

void ShadowSceneNode::FindAndCullLight(NiNode *apNode, bool abCull, bool abRemove) {
    if (apNode)
        FindAndCullLightRecurse(apNode, abCull, abRemove);
}

BSShadowLight *ShadowSceneNode::GetShadowLightForAccumIndex(unsigned int auiAccumIndex) {
    return lShadowLightAccum[auiAccumIndex];
}

void ShadowSceneNode::EnableTestLight(unsigned int auiIndex, NiCamera *apCamera, float afRadius, float afMagnitude) {}

void ShadowSceneNode::ClearVisibilityData() {
    pBSPortalGraph = 0;
}

namespace {

BSCompoundFrustum kTempFrustum;

}  // namespace
