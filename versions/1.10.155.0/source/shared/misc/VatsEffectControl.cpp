#include "bscore/bstsmallarray.h"
#include "bsgraphics/bsgraphicsrenderer.h"
#include "bsgraphics/bsgraphicsrendertargetmanager.h"
#include "bsgraphics/bsgraphicstypes.h"
#include "bsmain/xinisetting.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nicamera.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/misc/vatseffectcontrol.h"

namespace { extern bool ClearMaskRequested; }
namespace BSGraphics { extern RenderTargetManager gRenderTargetManager; }
namespace BSGraphics { extern Renderer gRenderer; }
namespace { extern NiPointer<NiCamera> spCustomCamera; }

SettingT<INISettingCollection> fVatsEffectBurstIntensity("fVatsEffectBurstIntensity:VATS", 1.5f);
SettingT<INISettingCollection> fVatsEffectBurstFadeRate("fVatsEffectBurstFadeRate:VATS", 5.0f);
SettingT<INISettingCollection> fVatsEffectPulseIntensity("fVatsEffectPulseIntensity:VATS", 0.5f);
SettingT<INISettingCollection> fVatsEffectPulseRate("fVatsEffectPulseRate:VATS", 0.5f);
SettingT<INISettingCollection> fVatsEffectFlickerFrequency("fVatsEffectFlickerFrequency:VATS", 22.0f);
SettingT<INISettingCollection> fVatsEffectFlickerBrightness("fVatsEffectFlickerBrightness:VATS", -0.1f);
SettingT<INISettingCollection> fVatsEffectFlickerDelayMin("fVatsEffectFlickerDelayMin:VATS", 5.0f);
SettingT<INISettingCollection> fVatsEffectFlickerDelayMax("fVatsEffectFlickerDelayMax:VATS", 15.0f);
SettingT<INISettingCollection> fVatsEffectFlickerDurationMin("fVatsEffectFlickerDurationMin:VATS", 0.1f);
SettingT<INISettingCollection> fVatsEffectFlickerDurationMax("fVatsEffectFlickerDurationMax:VATS", 0.6f);
SettingT<INISettingCollection> fVatsEffectVerticalScanRate("fVatsEffectVerticalScanRate:VATS", 0.5f);
SettingT<INISettingCollection> fVatsEffectVerticalScanDelayMin("fVatsEffectVerticalScanDelayMin:VATS", 1.0f);
SettingT<INISettingCollection> fVatsEffectVerticalScanDelayMax("fVatsEffectVerticalScanDelayMax:VATS", 5.0f);

void VatsEffectTarget::AddTargetObject(const NiPointer<NiAVObject> &aspObj) {
    Objects.Add(aspObj);
}

void VatsEffectTarget::CreateOcclusionQueries() {
    for (unsigned int i = 0; i < 2; ++i) {
        OcclusionQueries[i] = BSGraphics::gRenderer.CreateOcclusionQuery();
        QueryResults[i] = 0xFFFFFFFF;
    }
}

void VatsEffectTarget::RetrieveOcclusionResults() {
    for (unsigned int i = 0; i < 2; ++i) {
        if (OcclusionQueries[i])
            QueryResults[i] = BSGraphics::gRenderer.GetOcclusionQueryResults(OcclusionQueries[i], false, false);
        if (QueryResults[i] < 0xFFFFFFFF) {
            BSGraphics::gRenderer.DestroyOcclusionQuery(OcclusionQueries[i]);
            OcclusionQueries[i] = 0;
        }
    }
}

namespace {

void ClearMask() {
    BSGraphics::gRenderTargetManager.SetCurrentRenderTarget(0, 15, BSGraphics::SRTM_CLEAR);
    BSGraphics::gRenderer.ClearColor();
    BSGraphics::gRenderer.Flush();
    ClearMaskRequested = false;
}

}  // namespace

void VatsEffectControl::RequestClearMask() {
    ClearMaskRequested = true;
}

void VatsEffectControl::SetCustomCamera(NiCamera *apCamera) {
    spCustomCamera = apCamera;
}
