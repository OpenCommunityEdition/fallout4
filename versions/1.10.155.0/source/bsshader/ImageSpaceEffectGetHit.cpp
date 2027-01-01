#include <math.h>
#include "bsshader/bsshadermanager.h"
#include "bsshader/imagespacedata.h"
#include "bsshader/imagespaceeffect.h"
#include "bsshader/imagespaceeffectblur.h"
#include "bsshader/imagespaceeffectgethit.h"
#include "bsshader/imagespaceeffectparam.h"
#include "bsshader/imagespacemanager.h"
#include "bsshader/imagespaceshaderparam.h"
#include "bsshader/imagespacetexture.h"
#include "gamebryo/corelibs/nimain/nitarray.h"
#include "gamebryo/corelibs/nimain/nitcollection.h"

ImageSpaceEffectGetHit::ImageSpaceEffectGetHit() : pfData(0) {
    pTextures.SetSize(4);
}

bool ImageSpaceEffectGetHit::UpdateParams(ImageSpaceEffectParam *) {
    ImageSpaceShaderParam *pparam = static_cast<ImageSpaceShaderParam *>(pEffectParamList.GetAt(3));
    float famplitude = BSShaderManager::QState().fTimerValues[0] * 0.00027777778f * 6.28318f;
    float ftime = ImageSpaceManager::pInstance->QModParameterDataFloat(5);
    pparam->SetPixelConstant(0, 0.0f, 0.0f, fBlurAmount * fTriggerValue, fTriggerValue);
    pparam->SetPixelConstant(1, sinf(famplitude) * ftime, cosf(famplitude) * ftime, 1.0f, 1.0f);
    ImageSpaceEffectBlur::fBlurRadius = 2.0f;
    return true;
}

bool ImageSpaceEffectGetHit::IsActive() const {
    return !bDisable && ImageSpaceManager::pInstance->QModParameterDataFloat(5) > 0.0f;
}
