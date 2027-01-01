#include "bscore/bstarray.h"
#include "bsdevices/xprefsettings.h"
#include "bsgraphics/bsgraphicsrendertargetmanager.h"
#include "bsmain/bscullingprocess.h"
#include "bsshader/bslight.h"
#include "bsshader/bsshadowfrustumlight.h"
#include "bsshader/bsshadowlight.h"
#include "gamebryo/corelibs/nimain/nicamera.h"

namespace BSGraphics { extern RenderTargetManager gRenderTargetManager; }

SettingT<INIPrefSettingCollection> focusShadowMapDoubleEveryXUnit("focusShadowMapDoubleEveryXUnit:Display", 450.0f);

BSShadowFrustumLight::~BSShadowFrustumLight() {
    lShadowMapData[0].spCamera = 0;
    delete lShadowMapData[0].pCullingProcess;
    lShadowMapData[0].pCullingProcess = 0;
    pCullingProcess = 0;
}

void BSShadowFrustumLight::Render(unsigned int auiIndexFlags) {
    lShadowMapData[0].iShadowMap = BSGraphics::gRenderTargetManager.QShadowMapArrayDepthStencil();
    RenderShadowMap(lShadowMapData[0]);
}
