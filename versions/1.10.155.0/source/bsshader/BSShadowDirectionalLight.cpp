#include "bscore/bstarray.h"
#include "bsdevices/xprefsettings.h"
#include "bsmain/bscullingprocess.h"
#include "bsmain/bsgeometrylistcullingprocess.h"
#include "bsmain/xinisetting.h"
#include "bsshader/bsshadowdirectionallight.h"
#include "bsshader/bsshadowlight.h"
#include "gamebryo/corelibs/nimain/nicamera.h"

namespace CullingJob { bool QBatchEnabled(); }
namespace CullingJob { void WaitBatch(); }

SettingT<INIPrefSettingCollection> fShadowDistance("fShadowDistance:Display", 3000.0f);
SettingT<INIPrefSettingCollection> fDirShadowDistance("fDirShadowDistance:Display", 3000.0f);
SettingT<INISettingCollection> fSunUpdateThreshold("fSunUpdateThreshold:Display", 0.5f);
SettingT<INISettingCollection> fSunShadowUpdateTime("fSunShadowUpdateTime:Display", 1.0f);
SettingT<INIPrefSettingCollection> fShadowBiasScale("fShadowBiasScale:Display", 1.0f);

BSShadowDirectionalLight::~BSShadowDirectionalLight() {
    pFullFrustumCullProc->SetPortalGraphEntry(0);
    delete pFullFrustumCullProc;
    spFullFrustumCamera = 0;
    for (unsigned int i = 0; i < uiShadowMapCount; ++i) {
        delete lShadowMapData[i].pCullingProcess;
        lShadowMapData[i].pCullingProcess = 0;
    }
}

void BSShadowDirectionalLight::Accumulate(BSCullingGroup *apCullingGroup) {}

void BSShadowDirectionalLight::Render(unsigned int auiIndexFlags) {
    if (CullingJob::QBatchEnabled())
        CullingJob::WaitBatch();
    for (unsigned int i = 0; i < uiShadowMapCount; ++i) {
        if (((1 << i) & auiIndexFlags) != 0)
            RenderShadowMap(lShadowMapData[i]);
    }
}

unsigned int BSShadowDirectionalLight::GetPassExtraParam(unsigned int auiAccumFlag) const {
    return auiAccumFlag;
}

void BSShadowDirectionalLight::ResetShadowMapScale() {
    for (unsigned int i = 0; i < uiShadowMapCount; ++i)
        lShadowMapData[i].fUnitsPerTexel = 0.01f;
}
