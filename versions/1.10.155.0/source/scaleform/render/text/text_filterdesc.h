#pragma once
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/render/render_filterparams.h"

namespace Scaleform { namespace Render { class Filter; }}
namespace Scaleform { namespace Render { namespace Text { struct TextFilter; }}}

namespace Scaleform {

namespace Render {

namespace Text {

struct TextFilter : public Scaleform::RefCountBaseNTS<Scaleform::Render::Text::TextFilter, 74> {
    TextFilter() { SetDefaultShadow(); }
    void SetDefaultShadow();
    void UpdateShadowOffset() {
        ShadowParams.Offset.x = cosf(ShadowAngle) * ShadowDistance;
        ShadowParams.Offset.y = sinf(ShadowAngle) * ShadowDistance;
    }
    void LoadFilterDesc(const Scaleform::Render::Filter *);
    bool operator==(const TextFilter &other) {
        return BlurX == other.BlurX && BlurY == other.BlurY && BlurStrength == other.BlurStrength && ShadowParams.EqualsAll(other.ShadowParams) &&
               ShadowFlags == other.ShadowFlags && ShadowAlpha == other.ShadowAlpha && ShadowAngle == other.ShadowAngle &&
               ShadowDistance == other.ShadowDistance;
    }
    float BlurX;  // 0x10
    float BlurY;  // 0x14
    float BlurStrength;  // 0x18
    Scaleform::Render::BlurFilterParams ShadowParams;  // 0x1c
    unsigned int ShadowFlags;  // 0x40
    float ShadowAngle;  // 0x44
    float ShadowDistance;  // 0x48
    unsigned char ShadowAlpha;  // 0x4c
};

}  // namespace Text

}  // namespace Render

}  // namespace Scaleform
