#pragma once
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class NiTexture;

class BSScaleformExternalTexture {
public:
    BSScaleformExternalTexture();
    ~BSScaleformExternalTexture();
    void ReleaseTexture();
    bool SetTexture(NiTexture * apNewTexture);
    bool SetTextureRenderTarget(const BSFixedString & arName, const unsigned int auiTarget);
    NiTexture * QGamebryoTexture() const;
    unsigned int QRenderTarget() const;
    bool LoadPNG(const BSFixedString & arTexturePath);
    const char * GetTextureName() const;
private:
    NiPointer<NiTexture> spGamebryoTexture;  // 0x0
    unsigned int uiRenderTarget;  // 0x8
    BSFixedString TexturePath;  // 0x10
};
