#include "scaleform/render/render_glyphcache.h"
#include "scaleform/render/render_glyphcache.local.h"
#include "scaleform/render/render_glyphcacheconfig.h"
#include "scaleform/render/render_hal.h"
#include "scaleform/render/render_image.h"
#include "scaleform/render/render_textmeshprovider.h"

namespace Scaleform { namespace Render {

void GlyphTextureImage::TextureLost(Image::TextureLossReason aeTextureLossReason) {
    releaseTexture();
    pCache->TextureLost(TextureId, aeTextureLossReason);
}

Image *GlyphTextureMapper::GetImage() {
    if (!pRawImg)
        return pTexImg;
    return pRawImg;
}

bool GlyphCache::SetParams(const GlyphCacheParams &arGlyphCacheParams) {
    Param = arGlyphCacheParams;
    if (pRenderer && pRenderer->IsInitialized())
        initialize();
    return true;
}

void GlyphCache::PrintMemStats() {
    Queue.PrintMemStats();
}

unsigned int GlyphCache::GetNumTextures() const {
    unsigned int uiValue = 0;
    for (unsigned int i = 0; i < MaxNumTextures; ++i) {
        unsigned int uiValue2 = Textures[i].IsValid() ? uiValue + 1 : uiValue;
        uiValue = uiValue2;
    }
    return uiValue;
}

void GlyphCache::Initialize(HAL *apHAL, PrimitiveFillManager *apPrimitiveFillManager) {
    pRenderer = apHAL;
    pFillMan = apPrimitiveFillManager;
    if (apHAL->IsInitialized())
        initialize();
}

void GlyphCache::MergeCacheSlots() {
    Queue.MergeEmptySlots();
}

void GlyphCache::OnEndFrame() {}

void GlyphCache::EvictText(TextMeshProvider *apTextMeshProvider) {
    apTextMeshProvider->OnEvictSlots();
}

ImgBlurWrapperX::ImgBlurWrapperX(unsigned char *apValue, unsigned int auiValue, unsigned int auiValue2, unsigned int auiValue3,
                                 unsigned int auiValue4, unsigned int auiValue5) : Img(apValue), Pitch(auiValue), Sx(auiValue2),
                                 Sy(auiValue3), W(auiValue4), H(auiValue5) {}

unsigned int ImgBlurWrapperX::GetWidth() const {
    return W;
}

unsigned int ImgBlurWrapperX::GetHeight() const {
    return H;
}

unsigned char ImgBlurWrapperX::GetPixel(unsigned int auiValue, unsigned int auiValue2) const {
    return Img[auiValue + ((Sy + auiValue2) * Pitch + Sx)];
}

ImgBlurWrapperY::ImgBlurWrapperY(unsigned char *apValue, unsigned int auiValue, unsigned int auiValue2, unsigned int auiValue3,
                                 unsigned int auiValue4, unsigned int auiValue5) : Img(apValue), Pitch(auiValue), Sx(auiValue2),
                                 Sy(auiValue3), W(auiValue4), H(auiValue5) {}

unsigned int ImgBlurWrapperY::GetWidth() const {
    return H;
}

unsigned int ImgBlurWrapperY::GetHeight() const {
    return W;
}

unsigned char ImgBlurWrapperY::GetPixel(unsigned int auiValue, unsigned int auiValue2) const {
    return Img[(auiValue + Sy) * Pitch + Sx + auiValue2];
}

bool GlyphCache::GlyphFits(unsigned int auiValue) const {
    return static_cast<float>(auiValue) < static_cast<float>(MaxSlotHeight) * Param.MaxRasterScale;
}

void GlyphCache::cacheFullWarning() {
    if (RasterCacheWarning) {
        LogWarning("Warning: Increase raster glyph cache capacity - see GlyphCacheParams");
        RasterCacheWarning = false;
    }
}

void GlyphCache::rasterTooBigWarning() {
    if (RasterTooBigWarning) {
        LogWarning("Warning: Raster glyph is too big - increase GlyphCacheParams.MaxSlotHeight");
        RasterTooBigWarning = false;
    }
}

}}  // namespace Scaleform::Render
