#include "scaleform/gfx/gfx_fontcompactor.h"
#include "scaleform/gfx/gfx_fontresource.h"
#include "scaleform/gfx/gfx_fontresource.local.h"
#include "scaleform/gfx/gfx_loader.h"
#include "scaleform/gfx/gfx_resource.h"
#include "scaleform/gfx/gfx_shapeswf.h"
#include "scaleform/kernel/sf_array.h"
#include "scaleform/render/render_shapedatadefs.h"

namespace Scaleform { namespace GFx {

void TextureGlyphData::VisitTextureGlyphs(TextureGlyphData::TextureGlyphVisitor *apTextureGlyphVisitor) {
    unsigned __int64 uiSize = TextureGlyphs.GetSize();
    for (unsigned __int64 i = 0; i < uiSize; ++i)
        apTextureGlyphVisitor->Visit(static_cast<unsigned int>(i), &TextureGlyphs[i]);
}

float TextureGlyphData::GetTextureGlyphScale() const {
    return FontPackParams::GlyphBoundBox / static_cast<float>(PackTextureConfig.NominalSize);
}

const Render::TextureGlyph *FontData::GetTextureGlyph(unsigned int auiValue) const {
    if (pTGData && auiValue < pTGData->GetTextureGlyphCount())
        return &pTGData->GetTextureGlyph(auiValue);
    return 0;
}

const Render::ShapeDataInterface *FontData::GetPermanentGlyphShape(unsigned int auiValue) const {
    if (auiValue < Glyphs.GetSize())
        return Glyphs[auiValue];
    return 0;
}

Normalizer::Normalizer(unsigned int auiValue) : NominalSize(auiValue) {}

FontDataCompactedSwf::~FontDataCompactedSwf() {}

int FontDataCompactedSwf::GetGlyphIndex(unsigned short ausValue) {
    return CompactedFontValue.GetGlyphIndex(ausValue);
}

float FontDataCompactedSwf::GetKerningAdjustment(unsigned int auiValue, unsigned int auiValue2) const {
    return CompactedFontValue.GetKerningAdjustment(auiValue, auiValue2) * 1024.0f / static_cast<float>(CompactedFontValue.GetNominalSize());
}

unsigned int FontDataCompactedSwf::GetGlyphShapeCount() const {
    return NumGlyphs;
}

const char *FontDataCompactedSwf::GetName() const {
    return CompactedFontValue.GetName();
}

int FontDataCompactedGfx::GetGlyphIndex(unsigned short ausValue) {
    return CompactedFontValue.GetGlyphIndex(ausValue);
}

float FontDataCompactedGfx::GetKerningAdjustment(unsigned int auiValue, unsigned int auiValue2) const {
    return CompactedFontValue.GetKerningAdjustment(auiValue, auiValue2) * 1024.0f / static_cast<float>(CompactedFontValue.GetNominalSize());
}

unsigned int FontDataCompactedGfx::GetGlyphShapeCount() const {
    return CompactedFontValue.GetNumGlyphs();
}

const char *FontDataCompactedGfx::GetName() const {
    return CompactedFontValue.GetName();
}

TextureGlyphBinder::TextureGlyphBinder(ResourceBinding *apResourceBinding) : ResBinding(apResourceBinding) {}

const Render::TextureGlyph *FontDataBound::GetTextureGlyph(unsigned int auiValue) const {
    if (pTGData && auiValue < pTGData->GetTextureGlyphCount())
        return &pTGData->GetTextureGlyph(auiValue);
    return 0;
}

void GFxSystemFontResourceKeyInterface::AddRef(void *apBuffer) {
    static_cast<RefCountImpl *>(apBuffer)->AddRef();
}

void GFxSystemFontResourceKeyInterface::Release(void *apBuffer) {
    static_cast<RefCountImpl *>(apBuffer)->Release();
}

ResourceKey::KeyType GFxSystemFontResourceKeyInterface::GetKeyType(void *apBuffer) const {
    return ResourceKey::Key_None;
}

}}  // namespace Scaleform::GFx
