#include "scaleform/gfx/gfx_drawingcontext.h"
#include "scaleform/gfx/gfx_fontcompactor.h"
#include "scaleform/gfx/gfx_fontresource.h"
#include "scaleform/gfx/gfx_fontresource.local.h"
#include "scaleform/gfx/gfx_loader.h"
#include "scaleform/gfx/gfx_log.h"
#include "scaleform/gfx/gfx_resource.h"
#include "scaleform/gfx/gfx_shapeswf.h"
#include "scaleform/gfx/gfx_stream.h"
#include "scaleform/gfx/gfx_tags.h"
#include "scaleform/kernel/sf_allocator.h"
#include "scaleform/kernel/sf_array.h"
#include "scaleform/kernel/sf_arraypaged.h"
#include "scaleform/kernel/sf_log.h"
#include "scaleform/kernel/sf_memory.h"
#include "scaleform/kernel/sf_memoryheap.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/kernel/sf_string.h"
#include "scaleform/render/render_font.h"
#include "scaleform/render/render_shapedatadefs.h"
#include "scaleform/render/render_types2d.h"
#include "sdk/zlib/zlib127/inftrees.h"

namespace Scaleform { namespace GFx { template <class T> Scaleform::String GetCharRanges(const T &); } }
namespace Scaleform { namespace GFx { template <class T> bool GetGlyphShape(const T &, unsigned int, Scaleform::Render::GlyphShape *); } }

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

}}  // namespace Scaleform::GFx

float Scaleform::GFx::FontData::GetTextureGlyphHeight() const {
    TextureGlyphData *pTextureGlyphData = pTGData;
    if (pTextureGlyphData) {
        double converted = pTextureGlyphData->GetNominalSize();
        converted *= 1024.0;
        converted /= 1536.0;
        return converted;
    }
    return 0.0f;
}

void Scaleform::GFx::FontData::ReadFontInfo(Scaleform::GFx::Stream *in, Scaleform::GFx::TagType tagType) {
    if (Name) {
        Memory::pGlobalHeap->Free(Name);
        Name = 0;
    }
    Name = in->ReadStringWithLength(in->GetHeap());
    unsigned char fontFlags = in->ReadU8();
    unsigned char language = 0;
    if (tagType == Tag_DefineFontInfo2)
        language = in->ReadU8();
    if (fontFlags & 0x10) {
        SetCodePage(FF_CodePage_ShiftJis);
    } else if (fontFlags & 8)
        SetCodePage(FF_CodePage_Ansi);
    else
        SetCodePage(FF_CodePage_Unicode);
    SetItalic((fontFlags & 4) != 0);
    SetBold((fontFlags & 2) != 0);
    SetWideCodes((fontFlags & 1) != 0);
    if (in->IsVerboseParse()) {
        if (tagType == Tag_DefineFontInfo)
            in->LogParse("reading DefineFontInfo\n");
        else
            in->LogParse("reading DefineFontInfo2\n");
        in->LogParse("  Name = %s\n", Name ? Name : const_cast<char *>("(none)"));
        const char *codePageName = "Unicode";
        if (GetCodePage() == FF_CodePage_ShiftJis) {
            codePageName = "ShiftJIS";
        } else if (GetCodePage() == FF_CodePage_Ansi)
            codePageName = "ANSI";
        in->LogParse("  CodePage = %s, Italic = %d, Bold = %d\n", codePageName, static_cast<int>(IsItalic()), static_cast<int>(IsBold()));
        if (tagType == Tag_DefineFontInfo2)
            in->LogParse("  LangCode = %d\n", static_cast<int>(language));
    }
    ReadCodeTable(in);
}

namespace Scaleform { namespace GFx {

const Render::ShapeDataInterface *FontData::GetPermanentGlyphShape(unsigned int auiValue) const {
    if (auiValue < Glyphs.GetSize())
        return Glyphs[auiValue];
    return 0;
}

}}  // namespace Scaleform::GFx

float Scaleform::GFx::FontData::GetGlyphWidth(unsigned int aIndex) const {
    if ((aIndex & 0xFFFF) == 65535)
        return const_cast<FontData *>(this)->GetNominalGlyphWidth();
    if (aIndex < AdvanceTable.GetSize()) {
        float fValue = AdvanceTable.GetDataPtr()[aIndex].Width / 20.0f;
        if (fValue != 0.0f)
            return fValue;
    }
    return const_cast<FontData *>(this)->GetAdvance(aIndex);
}

namespace Scaleform { namespace GFx {

Normalizer::Normalizer(unsigned int auiValue) : NominalSize(auiValue) {}

FontDataCompactedSwf::~FontDataCompactedSwf() {}

int FontDataCompactedSwf::GetGlyphIndex(unsigned short ausValue) {
    return CompactedFontValue.GetGlyphIndex(ausValue);
}

}}  // namespace Scaleform::GFx

bool Scaleform::GFx::FontDataCompactedSwf::GetTemporaryGlyphShape(unsigned int apArg2, unsigned int apArg3,
    Scaleform::Render::GlyphShape *apArg4) {
    return GFx::GetGlyphShape(*this, apArg2, apArg4);
}

namespace Scaleform { namespace GFx {

float FontDataCompactedSwf::GetKerningAdjustment(unsigned int auiValue, unsigned int auiValue2) const {
    return CompactedFontValue.GetKerningAdjustment(auiValue, auiValue2) * 1024.0f / static_cast<float>(CompactedFontValue.GetNominalSize());
}

unsigned int FontDataCompactedSwf::GetGlyphShapeCount() const {
    return NumGlyphs;
}

}}  // namespace Scaleform::GFx

float Scaleform::GFx::FontDataCompactedSwf::GetGlyphWidth(unsigned int index) const {
    if ((index & 0xFFFF) == 65535 || index >= CompactedFontValue.GetNumGlyphs())
        return GetNominalGlyphWidth();
    __int64 d = CompactedFontValue.GetNominalSize();
    return CompactedFontValue.GetGlyphWidth(index) * 1024.0f / d;
}

namespace Scaleform { namespace GFx {

const char *FontDataCompactedSwf::GetName() const {
    return CompactedFontValue.GetName();
}

}}  // namespace Scaleform::GFx

Scaleform::String Scaleform::GFx::FontDataCompactedSwf::GetCharRanges() const {
    return GFx::GetCharRanges<FontDataCompactedSwf>(*this);
}

bool Scaleform::GFx::FontDataCompactedSwf::HasVectorOrRasterGlyphs() const {
    return NumGlyphs != 0;
}

namespace Scaleform { namespace GFx {

int FontDataCompactedGfx::GetGlyphIndex(unsigned short ausValue) {
    return CompactedFontValue.GetGlyphIndex(ausValue);
}

}}  // namespace Scaleform::GFx

bool Scaleform::GFx::FontDataCompactedGfx::GetTemporaryGlyphShape(unsigned int apArg2, unsigned int apArg3,
    Scaleform::Render::GlyphShape *apArg4) {
    return GFx::GetGlyphShape(*this, apArg2, apArg4);
}

namespace Scaleform { namespace GFx {

float FontDataCompactedGfx::GetKerningAdjustment(unsigned int auiValue, unsigned int auiValue2) const {
    return CompactedFontValue.GetKerningAdjustment(auiValue, auiValue2) * 1024.0f / static_cast<float>(CompactedFontValue.GetNominalSize());
}

unsigned int FontDataCompactedGfx::GetGlyphShapeCount() const {
    return CompactedFontValue.GetNumGlyphs();
}

const char *FontDataCompactedGfx::GetName() const {
    return CompactedFontValue.GetName();
}

}}  // namespace Scaleform::GFx

Scaleform::String Scaleform::GFx::FontDataCompactedGfx::GetCharRanges() const {
    return GFx::GetCharRanges<FontDataCompactedGfx>(*this);
}

bool Scaleform::GFx::FontDataCompactedGfx::HasVectorOrRasterGlyphs() const {
    return CompactedFontValue.GetNumGlyphs() != 0;
}

namespace Scaleform { namespace GFx {

TextureGlyphBinder::TextureGlyphBinder(ResourceBinding *apResourceBinding) : ResBinding(apResourceBinding) {}

const Render::TextureGlyph *FontDataBound::GetTextureGlyph(unsigned int auiValue) const {
    if (pTGData && auiValue < pTGData->GetTextureGlyphCount())
        return &pTGData->GetTextureGlyph(auiValue);
    return 0;
}

}}  // namespace Scaleform::GFx

unsigned short Scaleform::GFx::FontResource::calcTopBound(unsigned short code) {
    Scaleform::Render::Rect<float> bounds;
    int glyphIndex = (*pFont).GetGlyphIndex(code);
    if (glyphIndex != -1) {
        (*pFont).GetGlyphBounds(glyphIndex, &bounds);
        return static_cast<unsigned short>(-bounds.y1);
    }
    return 0;
}

void Scaleform::GFx::FontResource::calcLowerUpperTop(Scaleform::Log *log) {
    if (pFont && !LowerCaseTop && !UpperCaseTop) {
        const char upperCaseCandidates[10] = "HEFTUVWXZ";
        const char lowerCaseCandidates[6] = "zxvwy";
        for (const char *pcString = upperCaseCandidates; *pcString; ++pcString) {
            unsigned short upperTop = calcTopBound(static_cast<unsigned char>(*pcString));
            if (upperTop) {
                for (const char *otherPcString = lowerCaseCandidates; *otherPcString; ++otherPcString) {
                    Scaleform::Render::Rect<float> bounds;
                    bounds.x1 = 0.0f;
                    bounds.y1 = 0.0f;
                    bounds.x2 = 0.0f;
                    bounds.y2 = 0.0f;
                    int glyphIndex = (*pFont).GetGlyphIndex(static_cast<unsigned char>(*otherPcString));
                    if (glyphIndex != -1) {
                        (*pFont).GetGlyphBounds(glyphIndex, &bounds);
                        unsigned short lowerTop = static_cast<unsigned int>(-bounds.y1);
                        if (lowerTop) {
                            UpperCaseTop = upperTop;
                            LowerCaseTop = lowerTop;
                            return;
                        }
                    }
                }
                break;
            }
        }
    }
    if (log)
        log->LogWarning("Font '%s%s%s' has no hinting chars (any of 'HEFTUVWXZ' and 'zxvwy'). Auto-Hinting disabled.",
            (*pFont).GetName(), (*pFont).IsBold() ? " Bold" : "", (*pFont).IsItalic() ? " Italic" : "");
    UpperCaseTop = -1;
    LowerCaseTop = -1;
}

namespace Scaleform { namespace GFx {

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
