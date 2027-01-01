#include "bsmenu/bsscaleformexternaltexture.h"
#include "bsmenu/bsscaleformimageloader.h"
#include "bsmenu/bsscaleformmanager.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/nitexture.h"

BSScaleformExternalTexture::BSScaleformExternalTexture() : uiRenderTarget(0) {}

BSScaleformExternalTexture::~BSScaleformExternalTexture() {
    if (spGamebryoTexture || TexturePath.QLength() != 0)
        BSScaleformManager::QInstance().QImageLoader()->RemoveTexture(*this);
    spGamebryoTexture = 0;
    TexturePath << 0;
}

void BSScaleformExternalTexture::ReleaseTexture() {
    if (spGamebryoTexture || TexturePath.QLength() != 0)
        BSScaleformManager::QInstance().QImageLoader()->RemoveTexture(*this);
    spGamebryoTexture = 0;
    TexturePath << 0;
}

bool BSScaleformExternalTexture::SetTexture(NiTexture *apNewTexture) {
    if (spGamebryoTexture != apNewTexture) {
        if (spGamebryoTexture || TexturePath.QLength() != 0)
            BSScaleformManager::QInstance().QImageLoader()->RemoveTexture(*this);
        spGamebryoTexture = 0;
        TexturePath << 0;
        spGamebryoTexture = apNewTexture;
        if (spGamebryoTexture)
            return BSScaleformManager::QInstance().QImageLoader()->AddTexture(*this);
        return false;
    }
    return false;
}

bool BSScaleformExternalTexture::SetTextureRenderTarget(const BSFixedString &arName, unsigned int auiTarget) {
    uiRenderTarget = auiTarget;
    TexturePath = arName;
    return BSScaleformManager::QInstance().QImageLoader()->AddTexture(*this);
}

NiTexture *BSScaleformExternalTexture::QGamebryoTexture() const {
    return spGamebryoTexture;
}

bool BSScaleformExternalTexture::LoadPNG(const BSFixedString &arTexturePath) {
    if (spGamebryoTexture || TexturePath.QLength() != 0)
        BSScaleformManager::QInstance().QImageLoader()->RemoveTexture(*this);
    spGamebryoTexture = 0;
    TexturePath << 0;
    TexturePath = arTexturePath;
    return BSScaleformManager::QInstance().QImageLoader()->AddTexture(*this);
}

const char *BSScaleformExternalTexture::GetTextureName() const {
    if (spGamebryoTexture)
        return spGamebryoTexture->GetName().QString();
    return TexturePath.QString();
}
