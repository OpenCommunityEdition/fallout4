#pragma once

namespace Scaleform { namespace Render { struct GlyphCacheParams; }}

namespace Scaleform {

namespace Render {

struct GlyphCacheParams {
    GlyphCacheParams(unsigned int auiValue, unsigned int auiValue2, unsigned int auiValue3, unsigned int auiValue4) :
        TextureWidth(auiValue2),
        TextureHeight(auiValue3),
        NumTextures(auiValue),
        MaxSlotHeight(auiValue4),
        SlotPadding(2),
        TexUpdWidth(256),
        TexUpdHeight(512),
        MaxRasterScale(1.0f),
        MaxVectorCacheSize(500),
        FauxItalicAngle(0.25f),
        FauxBoldRatio(0.045f),
        OutlineRatio(0.01f),
        ShadowQuality(1.0f),
        UseAutoFit(true),
        UseVectorOnFullCache(true),
        FenceWaitOnFullCache(true) {
    }
    unsigned int TextureWidth;  // 0x0
    unsigned int TextureHeight;  // 0x4
    unsigned int NumTextures;  // 0x8
    unsigned int MaxSlotHeight;  // 0xc
    unsigned int SlotPadding;  // 0x10
    unsigned int TexUpdWidth;  // 0x14
    unsigned int TexUpdHeight;  // 0x18
    float MaxRasterScale;  // 0x1c
    unsigned int MaxVectorCacheSize;  // 0x20
    float FauxItalicAngle;  // 0x24
    float FauxBoldRatio;  // 0x28
    float OutlineRatio;  // 0x2c
    float ShadowQuality;  // 0x30
    bool UseAutoFit;  // 0x34
    bool UseVectorOnFullCache;  // 0x35
    bool FenceWaitOnFullCache;  // 0x36
};

class GlyphCacheConfig {
public:
    virtual ~GlyphCacheConfig() {}
    virtual bool SetParams(const Scaleform::Render::GlyphCacheParams &) = 0;
    virtual const Scaleform::Render::GlyphCacheParams & GetParams() const = 0;
    virtual void ClearCache() = 0;
};

}  // namespace Render

}  // namespace Scaleform
