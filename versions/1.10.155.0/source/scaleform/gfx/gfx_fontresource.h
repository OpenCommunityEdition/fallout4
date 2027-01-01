#pragma once
#include "scaleform/gfx/gfx_fontcompactor.h"
#include "scaleform/gfx/gfx_loader.h"
#include "scaleform/gfx/gfx_resource.h"
#include "scaleform/gfx/gfx_resourcehandle.h"
#include "scaleform/gfx/gfx_tags.h"
#include "scaleform/kernel/sf_array.h"
#include "scaleform/kernel/sf_arraypaged.h"
#include "scaleform/kernel/sf_arrayunsafe.h"
#include "scaleform/kernel/sf_hash.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/render/render_font.h"
#include "scaleform/render/render_glyphparam.h"

namespace Scaleform { class Log; class String; struct ArrayDefaultPolicy; template <class T, class U> class HashsetCachedNodeEntry; template <class T> class FixedSizeHash; template <class T> class IdentityHash; }
namespace Scaleform { namespace GFx { class FontProvider; class FontResource; class ImageResource; class LoadProcess; class ResourceBinding; class ResourceHandle; class ResourceId; class ResourceWeakLib; class ShapeDataBase; class Stream; class TextureGlyphData; struct TagInfo; template <class T> class ResourcePtr; }}
namespace Scaleform { namespace Render { class GlyphRaster; class GlyphShape; class ShapeDataInterface; struct TextureGlyph; template <class T> class Rect; }}

namespace Scaleform {

namespace GFx {

class TextureGlyphData : public Scaleform::RefCountBaseNTS<Scaleform::GFx::TextureGlyphData, 261> {
public:
    struct TextureGlyphVisitor {
        virtual ~TextureGlyphVisitor() { }
        virtual void Visit(unsigned int, Scaleform::Render::TextureGlyph *) = 0;
    };
    struct TexturesVisitor {
        virtual ~TexturesVisitor();
        virtual void Visit(Scaleform::GFx::ResourceId, Scaleform::GFx::ImageResource *) = 0;
    };
    typedef Scaleform::HashLH<Scaleform::GFx::ResourceId, Scaleform::GFx::ResourcePtr<Scaleform::GFx::ImageResource>, Scaleform::FixedSizeHash<Scaleform::GFx::ResourceId>, 261, Scaleform::HashNode<Scaleform::GFx::ResourceId, Scaleform::GFx::ResourcePtr<Scaleform::GFx::ImageResource>, Scaleform::FixedSizeHash<Scaleform::GFx::ResourceId> >, Scaleform::HashsetCachedNodeEntry<Scaleform::HashNode<Scaleform::GFx::ResourceId, Scaleform::GFx::ResourcePtr<Scaleform::GFx::ImageResource>, Scaleform::FixedSizeHash<Scaleform::GFx::ResourceId> >, Scaleform::HashNode<Scaleform::GFx::ResourceId, Scaleform::GFx::ResourcePtr<Scaleform::GFx::ImageResource>, Scaleform::FixedSizeHash<Scaleform::GFx::ResourceId> >::NodeHashF> > ImageResourceHash;
    TextureGlyphData(const Scaleform::GFx::TextureGlyphData &);
    TextureGlyphData(unsigned int textureGlyphCount, bool fileCreation) : FileCreation(fileCreation) {
        TextureGlyphs.Resize(textureGlyphCount);
    }

    void GetTextureConfig(Scaleform::GFx::FontPackParams::TextureConfig *) const;
    void SetTextureConfig(const Scaleform::GFx::FontPackParams::TextureConfig & textureConfig) {
        PackTextureConfig.NominalSize = textureConfig.NominalSize;
        PackTextureConfig.PadPixels = textureConfig.PadPixels;
        PackTextureConfig.TextureWidth = textureConfig.TextureWidth;
        PackTextureConfig.TextureHeight = textureConfig.TextureHeight;
    }
    float GetTextureGlyphScale() const;
    bool IsLoadedFromFile() const;
    unsigned int GetTextureGlyphCount() const { return static_cast<unsigned>(TextureGlyphs.GetSize()); }
    const Scaleform::Render::TextureGlyph & GetTextureGlyph(unsigned int) const;
    void WipeTextureGlyphs();
    void AddTextureGlyph(unsigned int, const Scaleform::Render::TextureGlyph &);
    void AddTexture(Scaleform::GFx::ResourceId, const Scaleform::GFx::ResourceHandle &);
    void AddTexture(Scaleform::GFx::ResourceId, Scaleform::GFx::ImageResource *);
    unsigned int GetConfigTextureWidth() const;
    unsigned int GetConfigTextureHeight() const;
    int GetNominalSize() const { return PackTextureConfig.NominalSize; }
    void VisitTextureGlyphs(Scaleform::GFx::TextureGlyphData::TextureGlyphVisitor *);
    void VisitTextures(Scaleform::GFx::TextureGlyphData::TexturesVisitor *, Scaleform::GFx::ResourceBinding *);
private:
    Scaleform::GFx::FontPackParams::TextureConfig PackTextureConfig;  // 0x10
    Scaleform::ArrayLH<Scaleform::Render::TextureGlyph, 261, Scaleform::ArrayDefaultPolicy> TextureGlyphs;  // 0x20
    Scaleform::HashLH<Scaleform::GFx::ResourceId, Scaleform::GFx::ResourcePtr<Scaleform::GFx::ImageResource>, Scaleform::FixedSizeHash<Scaleform::GFx::ResourceId>, 261, Scaleform::HashNode<Scaleform::GFx::ResourceId, Scaleform::GFx::ResourcePtr<Scaleform::GFx::ImageResource>, Scaleform::FixedSizeHash<Scaleform::GFx::ResourceId> >, Scaleform::HashsetCachedNodeEntry<Scaleform::HashNode<Scaleform::GFx::ResourceId, Scaleform::GFx::ResourcePtr<Scaleform::GFx::ImageResource>, Scaleform::FixedSizeHash<Scaleform::GFx::ResourceId> >, Scaleform::HashNode<Scaleform::GFx::ResourceId, Scaleform::GFx::ResourcePtr<Scaleform::GFx::ImageResource>, Scaleform::FixedSizeHash<Scaleform::GFx::ResourceId> >::NodeHashF> > GlyphsTextures;  // 0x38
    bool FileCreation;  // 0x40
};

class FontData : public Scaleform::Render::Font {
public:
    struct AdvanceEntry {
        float Advance;  // 0x0
        short Left;  // 0x4
        short Top;  // 0x6
        unsigned short Width;  // 0x8
        unsigned short Height;  // 0xa
    };
    struct KerningPair {
        bool operator==(const Scaleform::GFx::FontData::KerningPair & other) const { return Char0 == other.Char0 && Char1 == other.Char1; }
        unsigned short Char0;  // 0x0
        unsigned short Char1;  // 0x2
    };
    typedef Scaleform::HashIdentityLH<unsigned short, unsigned short, 261, Scaleform::IdentityHash<unsigned short> > CodeTableType;
    FontData(const char *, unsigned int);
    FontData();
    virtual ~FontData();
    void Read(Scaleform::GFx::LoadProcess *, const Scaleform::GFx::TagInfo &);
    void ReadFontInfo(Scaleform::GFx::Stream *, Scaleform::GFx::TagType);
    virtual int GetGlyphIndex(unsigned short);
    virtual float GetAdvance(unsigned int) const;
    virtual float GetKerningAdjustment(unsigned int, unsigned int) const;
    virtual int GetCharValue(unsigned int) const;
    virtual unsigned int GetGlyphShapeCount() const { return static_cast<unsigned>(Glyphs.GetSize()); }
    virtual float GetGlyphWidth(unsigned int) const;
    virtual float GetGlyphHeight(unsigned int) const;
    virtual Scaleform::Render::Rect<float> & GetGlyphBounds(unsigned int, Scaleform::Render::Rect<float> *) const;
    virtual const char * GetName() const { return Name; }
    virtual Scaleform::String GetCharRanges() const;
    virtual const Scaleform::Render::TextureGlyph * GetTextureGlyph(unsigned int) const;
    virtual float GetTextureGlyphHeight() const;
    virtual void * GetTextureGlyphData() const { return pTGData; }
    virtual void SetTextureGlyphData(void * pdata) { pTGData = static_cast<TextureGlyphData *>(pdata); }
    virtual const Scaleform::Render::ShapeDataInterface * GetPermanentGlyphShape(unsigned int) const;
    virtual bool HasVectorOrRasterGlyphs() const { return CodeTable.GetSize() != 0; }
private:
    void ReadCodeTable(Scaleform::GFx::Stream *);
    char * Name;  // 0x38
    Scaleform::Ptr<Scaleform::GFx::TextureGlyphData> pTGData;  // 0x40
    Scaleform::ArrayLH<Scaleform::Ptr<Scaleform::GFx::ShapeDataBase>, 261, Scaleform::ArrayDefaultPolicy> Glyphs;  // 0x48
    Scaleform::HashIdentityLH<unsigned short, unsigned short, 261, Scaleform::IdentityHash<unsigned short> > CodeTable;  // 0x60
    Scaleform::ArrayLH<Scaleform::GFx::FontData::AdvanceEntry, 261, Scaleform::ArrayDefaultPolicy> AdvanceTable;  // 0x68
    Scaleform::HashLH<Scaleform::GFx::FontData::KerningPair, float, Scaleform::FixedSizeHash<Scaleform::GFx::FontData::KerningPair>, 261, Scaleform::HashNode<Scaleform::GFx::FontData::KerningPair, float, Scaleform::FixedSizeHash<Scaleform::GFx::FontData::KerningPair> >, Scaleform::HashsetCachedNodeEntry<Scaleform::HashNode<Scaleform::GFx::FontData::KerningPair, float, Scaleform::FixedSizeHash<Scaleform::GFx::FontData::KerningPair> >, Scaleform::HashNode<Scaleform::GFx::FontData::KerningPair, float, Scaleform::FixedSizeHash<Scaleform::GFx::FontData::KerningPair> >::NodeHashF> > KerningPairs;  // 0x80
};

class FontDataCompactedSwf : public Scaleform::Render::Font {
public:
    typedef Scaleform::ArrayPagedLH_POD<unsigned char, 12, 256, 261> ContainerType;
    typedef Scaleform::GFx::CompactedFont<Scaleform::ArrayPagedLH_POD<unsigned char, 12, 256, 261> > CompactedFontType;
    FontDataCompactedSwf();
    virtual ~FontDataCompactedSwf();
    void Read(Scaleform::GFx::LoadProcess *, const Scaleform::GFx::TagInfo &);
    virtual const char * GetName() const;
    virtual int GetGlyphIndex(unsigned short);
    virtual float GetAdvance(unsigned int) const;
    virtual float GetKerningAdjustment(unsigned int, unsigned int) const;
    virtual float GetGlyphWidth(unsigned int) const;
    virtual float GetGlyphHeight(unsigned int) const;
    virtual Scaleform::Render::Rect<float> & GetGlyphBounds(unsigned int, Scaleform::Render::Rect<float> *) const;
    virtual const Scaleform::Render::ShapeDataInterface * GetPermanentGlyphShape(unsigned int) const { return 0; }
    virtual bool GetTemporaryGlyphShape(unsigned int, unsigned int, Scaleform::Render::GlyphShape *);
    virtual int GetCharValue(unsigned int) const;
    virtual unsigned int GetGlyphShapeCount() const;
    virtual Scaleform::String GetCharRanges() const;
    virtual bool HasVectorOrRasterGlyphs() const;
    const Scaleform::ArrayPagedLH_POD<unsigned char, 12, 256, 261> & GetContainer() const { return Container; }
    const Scaleform::GFx::CompactedFont<Scaleform::ArrayPagedLH_POD<unsigned char, 12, 256, 261> > & GetCompactedFont() const {
        return CompactedFontValue;
    }
private:
    Scaleform::ArrayPagedLH_POD<unsigned char, 12, 256, 261> Container;  // 0x38
    Scaleform::GFx::CompactedFont<Scaleform::ArrayPagedLH_POD<unsigned char, 12, 256, 261> > CompactedFontValue;  // 0x60
    unsigned int NumGlyphs;  // 0xb8
};

class FontDataCompactedGfx : public Scaleform::Render::Font {
public:
    typedef Scaleform::ArrayUnsafeLH_POD<unsigned char, 261> ContainerType;
    typedef Scaleform::GFx::CompactedFont<Scaleform::ArrayUnsafeLH_POD<unsigned char, 261> > CompactedFontType;
    FontDataCompactedGfx();
    virtual ~FontDataCompactedGfx();
    void Read(Scaleform::GFx::LoadProcess *, const Scaleform::GFx::TagInfo &);
    virtual const char * GetName() const;
    virtual int GetGlyphIndex(unsigned short);
    virtual float GetAdvance(unsigned int) const;
    virtual float GetKerningAdjustment(unsigned int, unsigned int) const;
    virtual float GetGlyphWidth(unsigned int) const;
    virtual float GetGlyphHeight(unsigned int) const;
    virtual Scaleform::Render::Rect<float> & GetGlyphBounds(unsigned int, Scaleform::Render::Rect<float> *) const;
    virtual const Scaleform::Render::ShapeDataInterface * GetPermanentGlyphShape(unsigned int) const { return 0; }
    virtual bool GetTemporaryGlyphShape(unsigned int, unsigned int, Scaleform::Render::GlyphShape *);
    virtual int GetCharValue(unsigned int) const;
    virtual unsigned int GetGlyphShapeCount() const;
    virtual Scaleform::String GetCharRanges() const;
    virtual bool HasVectorOrRasterGlyphs() const;
    const Scaleform::ArrayUnsafeLH_POD<unsigned char, 261> & GetContainer() const { return Container; }
    const Scaleform::GFx::CompactedFont<Scaleform::ArrayUnsafeLH_POD<unsigned char, 261> > & GetCompactedFont() const {
        return CompactedFontValue;
    }
private:
    Scaleform::ArrayUnsafeLH_POD<unsigned char, 261> Container;  // 0x38
    Scaleform::GFx::CompactedFont<Scaleform::ArrayUnsafeLH_POD<unsigned char, 261> > CompactedFontValue;  // 0x50
};

class FontDataBound : public Scaleform::Render::Font {
public:
    FontDataBound(Scaleform::Render::Font *, Scaleform::GFx::ResourceBinding *);
    virtual const char * GetName() const { return pFont->GetName(); }
    virtual int GetGlyphIndex(unsigned short code) { return pFont->GetGlyphIndex(code); }
    virtual float GetAdvance(unsigned int glyphIndex) const { return pFont->GetAdvance(glyphIndex); }
    virtual float GetKerningAdjustment(unsigned int lastCode, unsigned int thisCode) const {
        return pFont->GetKerningAdjustment(lastCode, thisCode);
    }

    virtual float GetGlyphWidth(unsigned int glyphIndex) const { return pFont->GetGlyphWidth(glyphIndex); }
    virtual float GetGlyphHeight(unsigned int glyphIndex) const { return pFont->GetGlyphHeight(glyphIndex); }
    virtual Scaleform::Render::Rect<float> & GetGlyphBounds(unsigned int glyphIndex, Scaleform::Render::Rect<float> * prect) const {
        return pFont->GetGlyphBounds(glyphIndex, prect);
    }

    virtual bool IsHintedVectorGlyph(unsigned int glyphIndex, unsigned int glyphSize) const {
        return pFont->IsHintedVectorGlyph(glyphIndex, glyphSize);
    }

    virtual bool IsHintedRasterGlyph(unsigned int glyphIndex, unsigned int glyphSize) const {
        return pFont->IsHintedRasterGlyph(glyphIndex, glyphSize);
    }

    virtual const Scaleform::Render::TextureGlyph * GetTextureGlyph(unsigned int) const;
    virtual void * GetTextureGlyphData() const { return pTGData; }
    virtual float GetTextureGlyphHeight() const { return pFont->GetTextureGlyphHeight(); }
    virtual const Scaleform::Render::ShapeDataInterface * GetPermanentGlyphShape(unsigned int glyphIndex) const {
        return pFont->GetPermanentGlyphShape(glyphIndex);
    }

    virtual bool GetTemporaryGlyphShape(unsigned int glyphIndex, unsigned int glyphSize, Scaleform::Render::GlyphShape * pshape) {
        return pFont->GetTemporaryGlyphShape(glyphIndex, glyphSize, pshape);
    }

    virtual bool GetGlyphRaster(unsigned int glyphIndex, unsigned int glyphSize, Scaleform::Render::GlyphRaster * praster) {
        return pFont->GetGlyphRaster(glyphIndex, glyphSize, praster);
    }

    virtual int GetCharValue(unsigned int glyphIndex) const { return pFont->GetCharValue(glyphIndex); }
    virtual unsigned int GetGlyphShapeCount() const { return pFont->GetGlyphShapeCount(); }
    virtual bool HasVectorOrRasterGlyphs() const { return pFont->HasVectorOrRasterGlyphs(); }
    virtual Scaleform::String GetCharRanges() const { return pFont->GetCharRanges(); }
    virtual float GetNominalGlyphWidth() const { return pFont->GetNominalGlyphWidth(); }
    virtual float GetNominalGlyphHeight() const { return pFont->GetNominalGlyphHeight(); }
protected:
    Scaleform::Ptr<Scaleform::Render::Font> pFont;  // 0x38
    Scaleform::Ptr<Scaleform::GFx::TextureGlyphData> pTGData;  // 0x40
};

class FontResource : public Scaleform::GFx::Resource {
public:
    FontResource(Scaleform::Render::Font *, const Scaleform::GFx::ResourceKey &);
    FontResource(Scaleform::Render::Font *, Scaleform::GFx::ResourceBinding *);
    virtual ~FontResource();
    Scaleform::Render::Font * GetFont() const { return pFont; }
    Scaleform::GFx::ResourceBinding * GetBinding() const { return pBinding; }
    bool MatchFont(const char *, unsigned int) const;
    bool MatchFontFlags(unsigned int) const;
    const char * GetName() const { return pFont->GetName(); }
    unsigned int GetGlyphShapeCount() const { return pFont->GetGlyphShapeCount(); }
    int GetGlyphIndex(unsigned short) const;
    bool IsHintedVectorGlyph(unsigned int, unsigned int) const;
    bool IsHintedRasterGlyph(unsigned int, unsigned int) const;
    float GetAdvance(unsigned int) const;
    float GetKerningAdjustment(unsigned int, unsigned int) const;
    float GetGlyphWidth(unsigned int) const;
    float GetGlyphHeight(unsigned int) const;
    Scaleform::Render::Rect<float> & GetGlyphBounds(unsigned int, Scaleform::Render::Rect<float> *) const;
    float GetLeading() const;
    float GetDescent() const;
    float GetAscent() const;
    unsigned int GetFontFlags() const;
    unsigned int GetFontStyleFlags() const;
    unsigned int GetCreateFontFlags() const;
    bool IsItalic() const;
    bool IsBold() const;
    bool IsDeviceFont() const;
    bool HasNativeHinting() const;
    bool AreUnicodeChars() const;
    Scaleform::Render::Font::FontFlags GetCodePage() const;
    bool GlyphShapesStripped() const;
    bool HasLayout() const;
    bool AreWideCodes() const;
    bool IsPixelAligned() const;
    unsigned short GetLowerCaseTop(Scaleform::Log *);
    unsigned short GetUpperCaseTop(Scaleform::Log *);
    virtual unsigned int GetResourceTypeCode() const { return 512; }
    virtual Scaleform::GFx::ResourceKey GetKey() { return FontKey; }
    static Scaleform::GFx::FontResource * CreateFontResource(const char *, unsigned int, Scaleform::GFx::FontProvider *, Scaleform::GFx::ResourceWeakLib *);
    static Scaleform::GFx::ResourceKey CreateFontResourceKey(const char *, unsigned int, Scaleform::GFx::FontProvider *);
    void ResolveTextureGlyphs();
private:
    unsigned short calcTopBound(unsigned short);
    void calcLowerUpperTop(Scaleform::Log *);
    Scaleform::Ptr<Scaleform::Render::Font> pFont;  // 0x18
    Scaleform::GFx::ResourceBinding * pBinding;  // 0x20
    Scaleform::GFx::ResourceKey FontKey;  // 0x28
    short LowerCaseTop;  // 0x38
    short UpperCaseTop;  // 0x3a
};

}  // namespace GFx

}  // namespace Scaleform
