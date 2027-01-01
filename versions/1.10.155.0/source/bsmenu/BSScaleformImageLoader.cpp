#include "bscore/bsthashmap.h"
#include "bsmenu/bsscaleformimageloader.h"
#include "scaleform/gfx/gfx_imagecreator.h"
#include "scaleform/render/render_image.h"

BSScaleformImageLoader::TextureEntry::TextureEntry() {
    spScaleformTexture = 0;
    pGamebryoTexture = 0;
    uiUseCount = 0;
}

BSScaleformImageLoader::TextureEntry::~TextureEntry() {}

BSScaleformImageLoader::BSScaleformImageLoader(Scaleform::Render::TextureManager *apTextureManager) :
                                               Scaleform::GFx::ImageCreator(apTextureManager) {}

BSScaleformImageLoader::~BSScaleformImageLoader() {}
