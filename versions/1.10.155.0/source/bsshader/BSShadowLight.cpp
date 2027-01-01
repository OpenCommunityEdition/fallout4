#include "bscore/bsassert.h"
#include "bscore/bstarray.h"
#include "bsdevices/xprefsettings.h"
#include "bsgraphics/bsgraphicsrendertargetmanager.h"
#include "bsmain/setting.h"
#include "bsshader/bsshaderaccumulator.h"
#include "bsshader/bsshadowlight.h"
#include "gamebryo/corelibs/nimain/bsgeometry.h"
#include "gamebryo/corelibs/nimain/nicamera.h"
#include "gamebryo/corelibs/nimain/nilight.h"
#include "gamebryo/corelibs/nimain/nirect.h"
#include "gamebryo/corelibs/nimain/nitexture.h"

extern SettingT<INIPrefSettingCollection> fShadowBiasScale;
namespace BSGraphics { extern BSGraphics::RenderTargetManager gRenderTargetManager; }
#undef BS_FILE
#define BS_FILE "BSShadowLight.cpp"

BSShadowLight::ShadowMapData::ShadowMapData() : fUnitsPerTexel(0.0f), iUnitsPerTexel(0), kShadowMapRect(0, 0, 0, 0), pCullingProcess(0),
    bVisible(false), bClearRenderTarget(false), bResolveRenderTarget(false) {
    iShadowMap = BSGraphics::gRenderTargetManager.QShadowMapArrayDepthStencil();
    iShadowMapIndex = 0;
}

BSShadowLight::BSShadowLight() : uiAccumulationIndex(0), fVolumetricLightIntensity(0.0f), kProjectedBoundingBox(0, 0, 0, 0) {
    uiShadowMapCount = 0;
    bIsGodrayEmitter = false;
    uiMaskIndex = 255;
    fGodrayIntensity = 1.0f;
    fGodrayNearClipDistance = -1.0f;
    uiGodrayGridResolution = 1;
    fShadowBias = fShadowBiasScale.uValue.f;
    bVolumetricLight = false;
}

void BSShadowLight::ClearShadowMapData(unsigned int auiClearIndex) {
    BSASSERT(101, auiClearIndex < uiShadowMapCount, "BSShadowLight::ClearShadowMapData - invalid index");
}

void BSShadowLight::SetShadowMapCount(unsigned int auiMapCount) {
    if (auiMapCount > uiShadowMapCount) {
        lShadowMapData.SetSize(auiMapCount);
        for (unsigned int imap = uiShadowMapCount; imap < auiMapCount; ++imap) {
            lShadowMapData[imap].fUnitsPerTexel = 0.01f;
            lShadowMapData[imap].bClearRenderTarget = true;
            lShadowMapData[imap].bResolveRenderTarget = true;
            lShadowMapData[imap].spAccumulator = 0;
            lShadowMapData[imap].pCullingProcess = 0;
        }
    } else if (auiMapCount < uiShadowMapCount)
        lShadowMapData.SetSize(auiMapCount);
    uiShadowMapCount = auiMapCount;
}

void BSShadowLight::SetGodrayEmitter(bool abIsEmitter) {
    bIsGodrayEmitter = abIsEmitter;
}

bool BSShadowLight::QIsGodrayEmitter() const {
    return bIsGodrayEmitter;
}

void BSShadowLight::SetGodrayIntensity(float afIntensity) {
    fGodrayIntensity = afIntensity;
}

float BSShadowLight::QGodrayIntensity() const {
    return fGodrayIntensity;
}

void BSShadowLight::SetGodrayNearClipDistance(float afNearClipDistance) {
    fGodrayNearClipDistance = afNearClipDistance;
}

float BSShadowLight::QGodrayNearClipDistance() const {
    return fGodrayNearClipDistance;
}

void BSShadowLight::SetGodrayGridResolution(unsigned int auiGridResolution) {
    BSASSERT(327, auiGridResolution != 0, "Attempted to set a Godray grid resolution of 0");
    uiGodrayGridResolution = auiGridResolution;
}

unsigned int BSShadowLight::QGodrayGridResolution() const {
    return uiGodrayGridResolution;
}
