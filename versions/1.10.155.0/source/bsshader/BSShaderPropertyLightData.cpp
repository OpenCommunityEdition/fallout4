#include "bscore/bstarray.h"
#include "bsshader/bslight.h"
#include "bsshader/bsshaderproperty.h"
#include "bsshader/bsshaderpropertylightdata.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/niflags.h"
#include "gamebryo/corelibs/nimain/nilight.h"

unsigned int BSShaderPropertyLightData::GetNumberofLights() const {
    return lLightList.QSize();
}

unsigned int BSShaderPropertyLightData::GetNumberofActiveLights() const {
    unsigned int uiValue = 0;
    for (unsigned int i = 0; i < lLightList.QSize(); ++i) {
        unsigned int uiValue2 = lLightList[i] && lLightList[i]->GetFrustumCull() != 255 &&
            (lLightList[i]->GetLight()->QFlags() & 1) == 0 ? uiValue + 1 : uiValue;
        uiValue = uiValue2;
    }
    return uiValue;
}

unsigned int BSShaderPropertyLightData::GetNumberofShadowLights(BSShaderProperty *apProperty) {
    return 0;
}

void BSShaderPropertyLightData::FenceAllLights() {
    uiLightListFence = 0;
}
