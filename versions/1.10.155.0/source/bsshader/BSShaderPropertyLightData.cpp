#include "bscore/bscoremath.h"
#include "bscore/bstarray.h"
#include "bsshader/bslight.h"
#include "bsshader/bsshaderproperty.h"
#include "bsshader/bsshaderpropertylightdata.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nibound.h"
#include "gamebryo/corelibs/nimain/niflags.h"
#include "gamebryo/corelibs/nimain/nilight.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

bool BSShaderPropertyLightData::IsAttachedToLight(BSLight *apSSLight, NiBound *, unsigned int &auiInsertPosition) const {
    unsigned int count = lLightList.QSize();
    unsigned int index = 0xFFFFFFFF;
    for (unsigned int i = 0; i < count && index == 0xFFFFFFFF; ++i) {
        if (lLightList[i] == apSSLight)
            index = i;
    }
    auiInsertPosition = index;
    return index != 0xFFFFFFFF;
}

bool BSShaderPropertyLightData::AreLightsSorted(NiBound *apObjBound) {
    unsigned int uiend = BSMIN(lLightList.QSize(), uiLightListFence);
    float fcurrent = -1000.0f;
    bool bsorted = true;
    for (unsigned int ui = 0; ui < uiend; ++ui) {
        BSLight *plight = lLightList[ui];
        if (plight) {
            float ftest = plight->GetLuminanceToBound(apObjBound);
            bsorted = fcurrent > ftest;
            fcurrent = ftest;
        }
    }
    return bsorted;
}

float BSShaderPropertyLightData::GetTotaledLuminanceAtPoint(const NiPoint3 &arPoint, NiLight *apTorch, unsigned int auiStartIndex) const {
    float ftotaledLuminance = 0.0f;
    for (unsigned int ui = auiStartIndex; ui < lLightList.QSize(); ++ui)
        ftotaledLuminance += (&lLightList.GetFirst())[ui]->GetLuminanceAtPoint(arPoint, apTorch);
    return ftotaledLuminance;
}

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
