#pragma once
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/render/render_types2d.h"

namespace Scaleform { namespace Render { class FontCacheHandle; class Image; struct TextureGlyph; }}

namespace Scaleform {

namespace Render {

enum TextLayerType {
    TextLayer_Background,
    TextLayer_Selection,
    TextLayer_Shadow,
    TextLayer_ShadowText,
    TextLayer_RasterText,
    TextLayer_PackedText,
    TextLayer_PackedDFAText,
    TextLayer_Images,
    TextLayer_Shapes,
    TextLayer_Underline,
    TextLayer_Cursor,
    TextLayer_Mask,
    TextLayer_Shapes_Masked,
    TextLayer_Underline_Masked,
};

enum TextUnderlineStyle {
    TextUnderline_Single,
    TextUnderline_Thick,
    TextUnderline_Dotted,
    TextUnderline_DottedThick,
    TextUnderline_Dithered,
    TextUnderline_DitheredThick,
};

struct TextureGlyph : public Scaleform::RefCountBase<Scaleform::Render::TextureGlyph, 2> {
    TextureGlyph();
    Scaleform::Ptr<Scaleform::Render::Image> pImage;  // 0x10
    Scaleform::Render::Rect<float> UvBounds;  // 0x20
    Scaleform::Render::Point<float> UvOrigin;  // 0x30
    unsigned int BindIndex;  // 0x38
};

struct GlyphParam {
    enum FlagsType {
        OptRead = 1,
        AutoFit,
        Stretch = 4,
        FauxBold = 8,
        FauxItalic = 16,
        KnockOut = 32,
        HideObject = 64,
        FineBlur = 128,
        BitmapFont = 256,
        UseRaster = 512,
        OutlineMask = 0xf000,
    };
    void Clear();
    float GetFontSize() const { return static_cast<float>(FontSize) * 0.0625f; }
    bool IsOptRead() const { return Flags & 1; }
    bool IsAutoFit() const { return (Flags >> 1) & 1; }
    bool IsBitmapFont() const { return (Flags >> 8) & 1; }
    float GetStretch() const {
        if ((Flags & Stretch) != 0)
            return 2.5f;
        return 1.0f;
    }
    bool GetUseRaster() const;
    bool IsFauxBold() const { return (Flags >> 3) & 1; }
    bool IsFauxItalic() const { return (Flags >> 4) & 1; }
    bool IsKnockOut() const { return (Flags >> 5) & 1; }
    bool IsHiddenObject() const;
    bool IsFineBlur() const;
    float GetBlurX() const { return static_cast<float>(BlurX) * 0.0625f; }
    float GetBlurY() const { return static_cast<float>(BlurY) * 0.0625f; }
    float GetBlurStrength() const { return static_cast<float>(BlurStrength) * 0.0625f; }
    unsigned int GetOutline() const { return Flags >> 12; }
    void SetFontSize(float afValue) {
        FontSize = static_cast<unsigned short>(static_cast<__int64>(floor(static_cast<double>(afValue) * 16.0)));
    }
    void SetOptRead(bool abValue) {
        if (abValue)
            Flags |= OptRead;
        else
            Flags &= ~OptRead;
    }
    void SetAutoFit(bool abValue) {
        if (abValue)
            Flags |= AutoFit;
        else
            Flags &= ~AutoFit;
    }
    void SetStretch(bool abValue) {
        if (abValue)
            Flags |= Stretch;
        else
            Flags &= ~Stretch;
    }
    void SetUseRaster(bool abValue) {
        if (abValue)
            Flags |= UseRaster;
        else
            Flags &= ~UseRaster;
    }
    void SetFauxBold(bool abValue) {
        if (abValue)
            Flags |= FauxBold;
        else
            Flags &= ~FauxBold;
    }
    void SetFauxItalic(bool abValue) {
        if (abValue)
            Flags |= FauxItalic;
        else
            Flags &= ~FauxItalic;
    }
    void SetKnockOut(bool);
    void SetHideObject(bool);
    void SetFineBlur(bool);
    void SetBlurX(float afValue) { BlurX = static_cast<unsigned short>(static_cast<__int64>(afValue * 16.0f + 0.5f)); }
    void SetBlurY(float afValue) { BlurY = static_cast<unsigned short>(static_cast<__int64>(afValue * 16.0f + 0.5f)); }
    void SetBlurStrength(float afValue) { BlurStrength = static_cast<unsigned short>(static_cast<__int64>(afValue * 16.0f + 0.5f)); }
    void SetBitmapFont(bool);
    void SetOutline(unsigned int auiValue) {
        Flags &= ~OutlineMask;
        Flags |= static_cast<unsigned short>(auiValue) << 12;
    }
    Scaleform::Render::FontCacheHandle * pFont;  // 0x0
    unsigned short GlyphIndex;  // 0x8
    unsigned short FontSize;  // 0xa
    unsigned short Flags;  // 0xc
    unsigned short BlurX;  // 0xe
    unsigned short BlurY;  // 0x10
    unsigned short BlurStrength;  // 0x12
};

struct TextFieldParam {
    enum {
        ShadowDisabled = 1,
    };

    void Clear();
    TextFieldParam();
    Scaleform::Render::GlyphParam TextParam;  // 0x0
    Scaleform::Render::GlyphParam ShadowParam;  // 0x18
    unsigned long ShadowColor;  // 0x30
    float ShadowOffsetX;  // 0x34
    float ShadowOffsetY;  // 0x38
};

}  // namespace Render

}  // namespace Scaleform
