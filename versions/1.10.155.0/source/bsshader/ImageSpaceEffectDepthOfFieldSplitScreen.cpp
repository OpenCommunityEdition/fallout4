#include "bsshader/imagespaceeffect.h"
#include "bsshader/imagespaceeffectdepthoffieldsplitscreen.h"
#include "bsshader/imagespacemanager.h"
#include "bsshader/imagespacetexture.h"
#include "gamebryo/corelibs/nimain/nitarray.h"
#include "gamebryo/corelibs/nimain/nitcollection.h"

const unsigned int MODIFIER_DOF_STRENGTH = 13;

ImageSpaceEffectDepthOfFieldSplitScreen::ImageSpaceEffectDepthOfFieldSplitScreen() {
    pTextures.SetSize(8);
    pEffectOn.SetSize(7);
    DoStandard();
}

bool ImageSpaceEffectDepthOfFieldSplitScreen::DoDepth() const {
    return ImageSpaceManager::pInstance->QModParameterDataFloat(MODIFIER_DOF_STRENGTH) > 0.0f;
}
