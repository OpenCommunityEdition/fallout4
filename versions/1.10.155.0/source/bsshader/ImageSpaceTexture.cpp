#include "bsgraphics/bsgraphicstypes.h"
#include "bsshader/imagespacetexture.h"
#include "gamebryo/corelibs/nimain/nitexture.h"

ImageSpaceTexture::ImageSpaceTexture(ImageSpaceTexture &aTex) : bForceAniso(aTex.bForceAniso), pTexture(aTex.pTexture),
                                     iRenderTarget(aTex.iRenderTarget), iDepthBuffer(aTex.iDepthBuffer),
                                     iStencilBuffer(aTex.iStencilBuffer), iFilterMode(aTex.iFilterMode), iClampMode(aTex.iClampMode),
                                     AcquiredTarget(false) {}

ImageSpaceTexture::~ImageSpaceTexture() {
    pTexture = 0;
}

int ImageSpaceTexture::GetRenderTarget() const {
    return iRenderTarget;
}

int ImageSpaceTexture::GetDepthBuffer() const {
    return iDepthBuffer;
}

int ImageSpaceTexture::GetStencilBuffer() const {
    return iStencilBuffer;
}

NiTexture *ImageSpaceTexture::GetTexture() const {
    return pTexture;
}

void ImageSpaceTexture::SetTextureRenderTarget(int aiRenderTarget) {
    iRenderTarget = aiRenderTarget;
    pTexture = 0;
    iDepthBuffer = -1;
    iStencilBuffer = -1;
}

void ImageSpaceTexture::SetTextureDepthBuffer(int aiDepthBuffer) {
    iRenderTarget = -1;
    iStencilBuffer = -1;
    pTexture = 0;
    iDepthBuffer = aiDepthBuffer;
}

void ImageSpaceTexture::SetTextureStencilBuffer(int aiStencilBuffer) {
    iRenderTarget = -1;
    iDepthBuffer = -1;
    pTexture = 0;
    iStencilBuffer = aiStencilBuffer;
}

void ImageSpaceTexture::SetTexture(NiTexture *apTex) {
    pTexture = apTex;
    iRenderTarget = -1;
    iDepthBuffer = -1;
    iStencilBuffer = -1;
}

void ImageSpaceTexture::ClearTexture() {
    iRenderTarget = -1;
    iDepthBuffer = -1;
    iStencilBuffer = -1;
    pTexture = 0;
    iFilterMode = BSGraphics::TEXTURE_FILTER_MODE_NEAREST;
    iClampMode = BSGraphics::TEXTURE_ADDRESS_MODE_CLAMP_S_CLAMP_T;
}

void ImageSpaceTexture::SetFilterMode(BSGraphics::TextureFilterMode aiMode) {
    iFilterMode = aiMode;
}

void ImageSpaceTexture::SetClampMode(BSGraphics::TextureAddressMode aiMode) {
    iClampMode = aiMode;
}

ImageSpaceTexture &ImageSpaceTexture::operator=(ImageSpaceTexture &aTex) {
    bForceAniso = aTex.bForceAniso;
    iRenderTarget = aTex.iRenderTarget;
    iDepthBuffer = aTex.iDepthBuffer;
    iStencilBuffer = aTex.iStencilBuffer;
    pTexture = aTex.pTexture;
    iFilterMode = aTex.iFilterMode;
    iClampMode = aTex.iClampMode;
    return *this;
}
