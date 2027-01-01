#pragma once
#include "bsgraphics/bsgraphicstypes.h"

class ImageSpaceTexture;
class NiTexture;

class ImageSpaceTexture {
public:
    ImageSpaceTexture(ImageSpaceTexture & aTex);
    ImageSpaceTexture();
    ~ImageSpaceTexture();
    void SetTextureRenderTarget(int aiRenderTarget);
    void SetTextureDepthBuffer(int aiDepthBuffer);
    void SetTextureStencilBuffer(int aiStencilBuffer);
    void SetTexture(NiTexture * apTex);
    void GetDimensions(int & auiWidth_out, int & auiHeight_out) const;
    NiTexture * GetTexture() const;
    int GetRenderTarget() const;
    int GetDepthBuffer() const;
    int GetStencilBuffer() const;
    void ClearTexture();
    void SetFilterMode(BSGraphics::TextureFilterMode aiMode);
    void SetClampMode(BSGraphics::TextureAddressMode aiMode);
    void SetToDevice(unsigned int auiStage);
    void SetCSTextureToDevice(unsigned int auiStage);
    void SetVSTextureToDevice(unsigned int auiStage);
    void ClearFromDevice(unsigned int auiStage);
    bool QIsTexture() const { return pTexture != 0; }
    bool QIsRenderTarget() const { return iRenderTarget >= 0; }
    bool QIsDepthBuffer() const { return iDepthBuffer >= 0; }
    bool QIsStencilBuffer() const { return iStencilBuffer >= 0; }
    ImageSpaceTexture & operator=(ImageSpaceTexture & aTex);
    void AcquireTarget();
    void ReleaseTarget();
    bool bForceAniso;  // 0x0
protected:
    NiTexture * pTexture;  // 0x8
    int iRenderTarget;  // 0x10
    int iDepthBuffer;  // 0x14
    int iStencilBuffer;  // 0x18
    BSGraphics::TextureFilterMode iFilterMode;  // 0x1c
    BSGraphics::TextureAddressMode iClampMode;  // 0x20
    bool AcquiredTarget;  // 0x24
};
