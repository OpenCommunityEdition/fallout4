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
    float GetFontSize() const;
    bool IsOptRead() const { return Flags & 1; }
    bool IsAutoFit() const { return (Flags >> 1) & 1; }
    bool IsBitmapFont() const { return (Flags >> 8) & 1; }
    float GetStretch() const;
    bool GetUseRaster() const;
    bool IsFauxBold() const { return (Flags >> 3) & 1; }
    bool IsFauxItalic() const { return (Flags >> 4) & 1; }
    bool IsKnockOut() const { return (Flags >> 5) & 1; }
    bool IsHiddenObject() const;
    bool IsFineBlur() const;
    float GetBlurX() const;
    float GetBlurY() const;
    float GetBlurStrength() const;
    unsigned int GetOutline() const { return Flags >> 12; }
    void SetFontSize(float);
    void SetOptRead(bool);
    void SetAutoFit(bool);
    void SetStretch(bool);
    void SetUseRaster(bool);
    void SetFauxBold(bool);
    void SetFauxItalic(bool);
    void SetKnockOut(bool);
    void SetHideObject(bool);
    void SetFineBlur(bool);
    void SetBlurX(float);
    void SetBlurY(float);
    void SetBlurStrength(float);
    void SetBitmapFont(bool);
    void SetOutline(unsigned int);
    Scaleform::Render::FontCacheHandle * pFont;  // 0x0
    unsigned short GlyphIndex;  // 0x8
    unsigned short FontSize;  // 0xa
    unsigned short Flags;  // 0xc
    unsigned short BlurX;  // 0xe
    unsigned short BlurY;  // 0x10
    unsigned short BlurStrength;  // 0x12
};

struct TextFieldParam {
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
