#include "bsdevices/xprefsettings.h"
#include "bsmain/xinisetting.h"
#include "bsshader/bsshaderaccumulator.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

namespace DrawWorld { extern void (*OcclusionMapRenderFn)(); }
namespace DrawWorld { extern NiPointer<BSShaderAccumulator> spDrawWorldAccum; }
namespace DrawWorld { void DeferredLightsImpl(); }

SettingT<INIPrefSettingCollection> bSinglePassDirShadow("bSinglePassDirShadow:Display", true);
SettingT<INIPrefSettingCollection> fBlendSplitDirShadow("fBlendSplitDirShadow:Display", 100.0f);
SettingT<INIPrefSettingCollection> bForceIgnoreSmoothness("bForceIgnoreSmoothness:Display", false);
SettingT<INIPrefSettingCollection> iMaxFocusShadows("iMaxFocusShadows:Display", 1);
SettingT<INIPrefSettingCollection> iMaxFocusShadowsDialogue("iMaxFocusShadowsDialogue:Display", 4);
SettingT<INIPrefSettingCollection> bComputeShaderDeferredTiledLighting("bComputeShaderDeferredTiledLighting:Display", true);
SettingT<INIPrefSettingCollection> iTiledLightingMinLights("iTiledLightingMinLights:Display", 40);
SettingT<INISettingCollection> bZPrePass("bZPrePass:Display", true);
SettingT<INIPrefSettingCollection> bNVGodrays_ForceCasters("bVolumetricLightingForceCasters:Display", false);
SettingT<INISettingCollection> bUseAutoDynamicResolution("bUseAutoDynamicResolution:Display", false);

namespace DrawWorld {

void UpdateOcclusionMap() {
    OcclusionMapRenderFn();
}

void SetDebugDisplayNode(const NiPointer<NiNode> &aspDebugDisplayNode) {}

void DeferredPrePassMain() {
    spDrawWorldAccum->RenderBatches(4, false, -1);
}

void DeferredLights() {
    DeferredLightsImpl();
}

void GBufferDebug() {}

}  // namespace DrawWorld
