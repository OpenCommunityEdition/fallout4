#include "bsshader/imagespacetexture.h"

ImageSpaceTexture::ImageSpaceTexture(ImageSpaceTexture &aTex) : bForceAniso(aTex.bForceAniso), pTexture(aTex.pTexture), iRenderTarget(aTex.iRenderTarget), iDepthBuffer(aTex.iDepthBuffer), iStencilBuffer(aTex.iStencilBuffer), iFilterMode(aTex.iFilterMode), iClampMode(aTex.iClampMode), AcquiredTarget(false) {}
