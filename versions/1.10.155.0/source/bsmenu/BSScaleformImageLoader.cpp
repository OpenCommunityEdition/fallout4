#include "bscore/bsthashmap.h"
#include "bsmenu/bsscaleformimageloader.h"
#include "bsmenu/ui.h"
#include "scaleform/gfx/gfx_imagecreator.h"
#include "scaleform/render/render_image.h"

BSScaleformImageLoader::TextureEntry::TextureEntry() : pGamebryoTexture(0), uiUseCount(0) {}

BSScaleformImageLoader::TextureEntry::~TextureEntry() {}

BSScaleformImageLoader::BSScaleformImageLoader(Scaleform::Render::TextureManager *apTextureManager) :
                                               Scaleform::GFx::ImageCreator(apTextureManager) {}

BSScaleformImageLoader::~BSScaleformImageLoader() {}

Scaleform::Render::Image *BSScaleformImageLoader::CreateImage(const Scaleform::GFx::ImageCreateInfo &info,
    Scaleform::Render::ImageSource *source) {
    if (UI::QInstance().QMenuMode())
        return Scaleform::GFx::ImageCreator::CreateImage(info, source);
    return 0;
}
