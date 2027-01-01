#include "bsmenu/idebugtext.h"
#include "bsshader/bsshadermanager.h"
#include "bsshader/bsshaderproperty.h"
#include "bsshader/shaders/bsskyshaderproperty.h"
#include "bsshader/shadowscenenode.h"
#include "game/debug/debugtextpages/debugtextsky.h"
#include "gamebryo/corelibs/nimain/bsgeometry.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "shared/fileio/tes.h"
#include "shared/sky/clouds.h"
#include "shared/sky/precipitation.h"
#include "shared/sky/sky.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#include "shared/tesforms/world/tesweather.h"

extern NiColorA DTSColorRed;
extern NiColorA DTSColorWhite;

IMPLEMENT_DEBUG_TEXT_PAGE(DebugTextSky, "Sky")

DebugTextSky::DebugTextSky(TESObjectREFR *apSelectedReference) {
    if (apSelectedReference)
        hSelectedRefHandle = apSelectedReference->GetHandle();
}

void DebugTextSky::RenderPage(IDebugText *apDebugText, int aiSubPage) {
    PrepareToRender(apDebugText, aiSubPage);

    Clouds *pclouds = tes->GetSky()->GetClouds();
    TESWeather *pcweather = tes->GetSky()->GetCurrentWeather();
    TESWeather *plweather = tes->GetSky()->GetLastWeather();
    float fweather = tes->GetSky()->GetCurrentWeatherPct();

    apDebugText->PrintLine(DTL_CENTER, DTJ_LEFT, "Current weather: %s", pcweather ? pcweather->GetFormEditorID() : "");
    apDebugText->PrintLine(DTL_CENTER, DTJ_LEFT, "Previous weather: %s", plweather ? plweather->GetFormEditorID() : "");
    apDebugText->PrintLine(DTL_CENTER, DTJ_LEFT, " Current transition: %.2f", fweather);

    apDebugText->SkipLine(DTL_RIGHT, 1);

    apDebugText->PrintLine(DTL_CENTER, DTJ_LEFT, "World wetness: %f", BSShaderManager::GetShadowSceneNode(0)->QWetnessLevel());
    apDebugText->PrintLine(DTL_CENTER, DTJ_LEFT, "World rain: %f", BSShaderManager::GetShadowSceneNode(0)->QRainLevel());
    apDebugText->PrintLine(DTL_CENTER, DTJ_LEFT, "Rain occlusion update: %s", Precipitation::QRainOcclusion() ? "true" : "false");

    // Culled layers are red.
    apDebugText->PrintLine(DTL_LEFT, DTJ_LEFT, "Cloud Layers (Cloud object): ");
    for (int uicloud = 0; uicloud < pclouds->GetNumLayers(); ++uicloud) {
        NiColorA kcolor = pclouds->GetCloudsGeo(uicloud)->GetAppCulled() ? DTSColorRed : DTSColorWhite;
        apDebugText->PrintXC(50, kcolor, DTL_LEFT, DTJ_LEFT, "%i : %s", uicloud, pcweather ? pcweather->GetCloudTexture(uicloud)->GetTextureName() : "");
        apDebugText->SkipLine(DTL_LEFT, 1);
        apDebugText->PrintXC(75, kcolor, DTL_LEFT, DTJ_LEFT, "%s", plweather ? plweather->GetCloudTexture(uicloud)->GetTextureName() : "");
        apDebugText->SkipLine(DTL_LEFT, 1);
    }

    apDebugText->PrintLine(DTL_LEFT, DTJ_LEFT, "Cloud Layers (Shader Properties): ");
    for (int uicloud = 0; uicloud < pclouds->GetNumLayers(); ++uicloud) {
        BSGeometry *pcloudgeom = pclouds->GetCloudsGeo(uicloud);
        BSShaderProperty *pprop = pcloudgeom->QShaderProperty();
        BSSkyShaderProperty *pskyprop = NiDynamicCast(BSSkyShaderProperty, pprop);
        if (pskyprop) {
            NiColorA kcolor = pcloudgeom->GetAppCulled() ? DTSColorRed : DTSColorWhite;
            apDebugText->PrintXC(50, kcolor, DTL_LEFT, DTJ_LEFT, "%i : %s", uicloud,
                                 pskyprop->GetTexture(0) ? pskyprop->GetTexture(0)->GetName().QString() : "null");
            apDebugText->SkipLine(DTL_LEFT, 1);
            apDebugText->PrintXC(75, kcolor, DTL_LEFT, DTJ_LEFT, "%s", pskyprop->GetTexture(1) ? pskyprop->GetTexture(1)->GetName().QString() : "null");
            apDebugText->SkipLine(DTL_LEFT, 1);
        }
    }
}
