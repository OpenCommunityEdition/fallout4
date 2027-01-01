#include "bsshader/imagespaceeffect.h"
#include "bsshader/imagespaceeffectblurcs.h"
#include "bsshader/imagespaceeffectparam.h"
#include "bsshader/imagespaceshaderparam.h"
#include "bsshader/imagespacetexture.h"
#include "gamebryo/corelibs/nimain/nitarray.h"
#include "gamebryo/corelibs/nimain/nitcollection.h"

ImageSpaceEffectBlurCS::ImageSpaceEffectBlurCS() : iBlurWidth(0), iBlurHeight(0) {
    pTextures.SetSize(4);
    iRadius = -1;
    bBrightPass = false;
    bHDRPass = true;
}

bool ImageSpaceEffectBlurCS::UpdateParams(ImageSpaceEffectParam *) {
    int iwidth;
    int iheight;
    pTextures.GetAt(2)->GetDimensions(iwidth, iheight);
    float fWidth = iwidth;
    float fHeight = iheight;
    ImageSpaceEffectParam *pImageSpaceEffectParam = *pEffectParamList.QBase();
    static_cast<ImageSpaceShaderParam *>(pImageSpaceEffectParam)->SetBlurClearMode();
    static_cast<ImageSpaceShaderParam *>(pImageSpaceEffectParam)->SetPixelConstant(1, fBrightPassThresh, fBrightPassOffset, 0.0f, 0.0f);
    float fInvHeight = 1.0f / fHeight;
    static_cast<ImageSpaceShaderParam *>(pImageSpaceEffectParam)->SetPixelConstant(2, 0.0f, fInvHeight, 0.0f, 0.0f);
    float fInvWidth = 1.0f / fWidth;
    static_cast<ImageSpaceShaderParam *>(pImageSpaceEffectParam)->SetPixelConstant(0, iwidth, iheight, fInvWidth, fInvHeight);
    static_cast<ImageSpaceShaderParam *>(pImageSpaceEffectParam)->uiDispatchX = iwidth;
    static_cast<ImageSpaceShaderParam *>(pImageSpaceEffectParam)->uiDispatchY = 1;
    pImageSpaceEffectParam = pEffectParamList.GetAt(1);
    static_cast<ImageSpaceShaderParam *>(pImageSpaceEffectParam)->SetBlurClearMode();
    static_cast<ImageSpaceShaderParam *>(pImageSpaceEffectParam)->SetPixelConstant(1, fInvWidth, 0.0f, 0.0f, 0.0f);
    static_cast<ImageSpaceShaderParam *>(pImageSpaceEffectParam)->SetPixelConstant(0, iwidth, iheight, fInvWidth, fInvHeight);
    static_cast<ImageSpaceShaderParam *>(pImageSpaceEffectParam)->uiDispatchX = 1;
    static_cast<ImageSpaceShaderParam *>(pImageSpaceEffectParam)->uiDispatchY = iheight;
    return false;
}
