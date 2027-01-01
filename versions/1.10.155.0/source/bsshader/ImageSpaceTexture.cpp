#include "bscore/bsassert.h"
#include "bsgraphics/bsgraphicsrendertargetmanager.h"
#include "bsgraphics/bsgraphicstypes.h"
#include "bsshader/imagespacetexture.h"
#include "gamebryo/corelibs/nimain/nitexture.h"

namespace BSGraphics { extern BSGraphics::RenderTargetManager gRenderTargetManager; }
#undef BS_FILE
#define BS_FILE "ImageSpaceTexture.cpp"

ImageSpaceTexture::ImageSpaceTexture(ImageSpaceTexture &aTex) : bForceAniso(aTex.bForceAniso), pTexture(aTex.pTexture),
                                     iRenderTarget(aTex.iRenderTarget), iDepthBuffer(aTex.iDepthBuffer),
                                     iStencilBuffer(aTex.iStencilBuffer), iFilterMode(aTex.iFilterMode), iClampMode(aTex.iClampMode),
                                     AcquiredTarget(false) {}

ImageSpaceTexture::~ImageSpaceTexture() {
    pTexture = 0;
}

int ImageSpaceTexture::GetRenderTarget() const {
    BSASSERT(49, iRenderTarget >= 0, "ImageSpaceTexture::GetRenderTarget(): This is not a render target.  Use QIsRenderTarget() first.");
    return iRenderTarget;
}

int ImageSpaceTexture::GetDepthBuffer() const {
    BSASSERT(55, iDepthBuffer >= 0,
        "ImageSpaceTexture::GetDepthStencilBuffer(): This is not depth stencil buffer.  Use QIsDepthStencilBuffer() first.");
    return iDepthBuffer;
}

int ImageSpaceTexture::GetStencilBuffer() const {
    BSASSERT(61, iStencilBuffer >= 0,
        "ImageSpaceTexture::GetDepthStencilBuffer(): This is not depth stencil buffer.  Use QIsDepthStencilBuffer() first.");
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

void ImageSpaceTexture::GetDimensions(int &auiWidth_out, int &auiHeight_out) const {
    if (QIsTexture())
        return;
    if (QIsRenderTarget()) {
        __int64 index = iRenderTarget;
        auiWidth_out = BSGraphics::gRenderTargetManager.QRenderTargetTextureWidth(index);
        index = iRenderTarget;
        auiHeight_out = BSGraphics::gRenderTargetManager.QRenderTargetTextureHeight(index);
        return;
    }
    if (QIsDepthBuffer()) {
        __int64 iValue = iDepthBuffer;
        auiWidth_out = BSGraphics::gRenderTargetManager.QDepthStencilTargetWidth(iValue);
        iValue = iDepthBuffer;
        auiHeight_out = BSGraphics::gRenderTargetManager.QDepthStencilTargetHeight(iValue);
        return;
    }
    if (QIsStencilBuffer()) {
        __int64 otherIndex = iStencilBuffer;
        auiWidth_out = BSGraphics::gRenderTargetManager.QDepthStencilTargetWidth(otherIndex);
        otherIndex = iStencilBuffer;
        auiHeight_out = BSGraphics::gRenderTargetManager.QDepthStencilTargetHeight(otherIndex);
    }
}
