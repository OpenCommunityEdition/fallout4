#include "bscore/bstarray.h"
#include "bsdevices/xprefsettings.h"
#include "bsmain/bscullingprocess.h"
#include "bsshader/bslight.h"
#include "bsshader/bsshadowlight.h"
#include "bsshader/bsshadowparaboliclight.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/nilight.h"

SettingT<INIPrefSettingCollection> flocalShadowMapHalveEveryXUnit("flocalShadowMapHalveEveryXUnit:Display", 750.0f);

BSShadowParabolicLight::~BSShadowParabolicLight() {
    delete lShadowMapData[0].pCullingProcess;
    lShadowMapData[0].pCullingProcess = 0;
    pCullingProcess = 0;
    if (uiShadowMapCount == 2)
        lShadowMapData[1].pCullingProcess = 0;
}

void BSShadowParabolicLight::Render(unsigned int auiIndexFlags) {
    for (unsigned int i = 0; i < uiShadowMapCount; ++i) {
        if ((auiIndexFlags & (1 << i)) != 0) {
            fCurrentDir = -1.0f;
            if (i != 1)
                fCurrentDir = 1.0f;
            fCurrentRenderRadius = spLight->GetSpecularColor().r;
            RenderShadowMap(lShadowMapData[i]);
            fCurrentRenderRadius = -1.0f;
        }
    }
}
