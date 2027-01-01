#include "bscore/bstarray.h"
#include "bsdevices/xprefsettings.h"
#include "bsmain/bscullingprocess.h"
#include "bsshader/bsfadenode.h"
#include "bsshader/bslight.h"
#include "bsshader/shadowscenenode.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

SettingT<INIPrefSettingCollection> bEnableWetnessMaterials("bEnableWetnessMaterials:Display", true);

void ShadowSceneNode::PostOnVisible(BSCullingProcess &arCuller) {}

void ShadowSceneNode::RemoveFadeNodeFromPropertyLights(BSFadeNode *apFadeNode) {
    if (apFadeNode)
        apFadeNode->QLightData()->RemoveFromLights(apFadeNode);
}

namespace {

void AddToLight(BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> *apTArray, NiAVObject *apAVObject, BSLight *apLight,
                BSCullingProcess *apCullingProcess, bool abValue) {
    apLight->AddObject(apAVObject, apCullingProcess, abValue);
}

}  // namespace
